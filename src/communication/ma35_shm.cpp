#include "ma35_shm.h"
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <ctime>
#include <iostream>

SharedMemoryManager::SharedMemoryManager()
    : m_shmFd(-1)
    , m_shmAddr(nullptr)
    , m_shmPool(nullptr)
    , m_shmSize(0)
    , m_isInitialized(false)
{
}

SharedMemoryManager::~SharedMemoryManager()
{
    cleanup();
}

bool SharedMemoryManager::initialize(size_t size)
{
    // 避免重复初始化
    if (m_isInitialized) {
        return true;
    }

    m_shmSize = size;

    // 创建或打开共享内存对象
    m_shmFd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (m_shmFd < 0) {
        std::cerr << "Failed to open shared memory: " << strerror(errno) << std::endl;
        return false;
    }

    // 设置共享内存大小
    if (ftruncate(m_shmFd, m_shmSize) < 0) {
        std::cerr << "Failed to set shared memory size: " << strerror(errno) << std::endl;
        close(m_shmFd);
        m_shmFd = -1;
        return false;
    }

    // 映射共享内存到进程地址空间
    m_shmAddr = mmap(NULL, m_shmSize, PROT_READ | PROT_WRITE, MAP_SHARED, m_shmFd, 0);
    if (m_shmAddr == MAP_FAILED) {
        std::cerr << "Failed to map shared memory: " << strerror(errno) << std::endl;
        close(m_shmFd);
        m_shmFd = -1;
        m_shmAddr = nullptr;
        return false;
    }

    m_shmPool = static_cast<shm_pool*>(m_shmAddr);

    // 初始化共享内存池（如果是首次创建）
    if (m_shmPool->timestamp == 0) {
        m_shmPool->index = 0;
        memset(m_shmPool->reserved, 0, sizeof(m_shmPool->reserved));
        m_shmPool->timestamp = getSystemTimestamp();
        memset(m_shmPool->data, 0, sizeof(m_shmPool->data));
        m_shmPool->checksum = 0;
    }

    m_isInitialized = true;
    return true;
}

void SharedMemoryManager::cleanup()
{
    if (m_shmAddr != nullptr && m_shmAddr != MAP_FAILED) {
        munmap(m_shmAddr, m_shmSize);
        m_shmAddr = nullptr;
        m_shmPool = nullptr;
    }

    if (m_shmFd >= 0) {
        close(m_shmFd);
        m_shmFd = -1;
    }

    m_shmSize = 0;
    m_isInitialized = false;
}

bool SharedMemoryManager::writeData(const void* data, size_t size)
{
    if (!m_isInitialized || !m_shmPool || !data || size > SHM_BLOCK_SIZE) {
        return false;
    }

    // 计算下一个可用块索引（环形缓冲区）
    uint8_t nextIndex = (m_shmPool->index + 1) % SHM_BLOCK_COUNT;

    // 计算写入位置
    uint8_t* writePos = m_shmPool->data + (nextIndex * SHM_BLOCK_SIZE);

    // 复制数据到共享内存
    memcpy(writePos, data, size);

    // 如果数据不足一个块，填充剩余空间为0
    if (size < SHM_BLOCK_SIZE) {
        memset(writePos + size, 0, SHM_BLOCK_SIZE - size);
    }

    // 更新索引和时间戳
    m_shmPool->index = nextIndex;
    m_shmPool->timestamp = getSystemTimestamp();

    // 计算并更新校验和
    m_shmPool->checksum = calculateChecksum(m_shmPool->data, sizeof(m_shmPool->data));

    return true;
}

bool SharedMemoryManager::readData(void* buffer, size_t size)
{
    if (!m_isInitialized || !m_shmPool || !buffer || size > SHM_BLOCK_SIZE) {
        return false;
    }

    // 验证数据完整性
    uint8_t calculatedChecksum = calculateChecksum(m_shmPool->data, sizeof(m_shmPool->data));
    if (calculatedChecksum != m_shmPool->checksum) {
        std::cerr << "Shared memory data corruption detected!" << std::endl;
        return false;
    }

    // 计算读取位置（当前索引位置）
    uint8_t* readPos = m_shmPool->data + (m_shmPool->index * SHM_BLOCK_SIZE);

    // 从共享内存复制数据
    memcpy(buffer, readPos, size);

    return true;
}

bool SharedMemoryManager::hasNewData(uint64_t lastTimestamp) const
{
    if (!m_isInitialized || !m_shmPool) {
        return false;
    }

    // 如果当前时间戳大于上次读取的时间戳，则有新数据
    return (m_shmPool->timestamp > lastTimestamp);
}

uint64_t SharedMemoryManager::getCurrentTimestamp() const
{
    if (!m_isInitialized || !m_shmPool) {
        return 0;
    }

    return m_shmPool->timestamp;
}

uint8_t SharedMemoryManager::getChecksum() const
{
    if (!m_isInitialized || !m_shmPool) {
        return 0;
    }

    return m_shmPool->checksum;
}

uint8_t SharedMemoryManager::calculateChecksum(const void* data, size_t size)
{
    if (!data || size == 0) {
        return 0;
    }

    const uint8_t* byteData = static_cast<const uint8_t*>(data);
    uint8_t checksum = 0;

    // 简单的异或校验和算法
    for (size_t i = 0; i < size; ++i) {
        checksum ^= byteData[i];
    }

    return checksum;
}

uint8_t SharedMemoryManager::calculateChecksumStatic(const void* data, size_t size)
{
    // 直接调用普通成员方法的实现
    SharedMemoryManager temp;
    return temp.calculateChecksum(data, size);
}

uint64_t SharedMemoryManager::getSystemTimestamp()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    // 转换为毫秒级时间戳
    return static_cast<uint64_t>(ts.tv_sec) * 1000 + static_cast<uint64_t>(ts.tv_nsec) / 1000000;
}