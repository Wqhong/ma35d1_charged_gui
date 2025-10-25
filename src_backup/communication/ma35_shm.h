#ifndef MA35_SHM_H
#define MA35_SHM_H

#include <stdint.h>
#include <string>
#include "ishared_memory.h"

// 共享内存配置参数
#define SHM_BLOCK_SIZE  256  // 固定块大小
#define SHM_BLOCK_COUNT 32   // 最大32块
#define SHM_NAME        "/ma35d1_charger_shm"  // 共享内存名称
#define SHM_DEFAULT_SIZE (sizeof(shm_pool))

// 共享内存结构
#pragma pack(push, 1)
struct shm_pool {
    uint8_t  index;           // 当前使用的块索引
    uint8_t  reserved[3];     // 预留字节
    uint64_t timestamp;       // 时间戳（用于数据同步）
    uint8_t  data[SHM_BLOCK_SIZE * SHM_BLOCK_COUNT]; // 数据区域
    uint8_t  checksum;        // 简单校验和
};
#pragma pack(pop)

/**
 * @brief 共享内存管理器类
 * 
 * 负责共享内存的创建、映射、读写和清理，实现轻量级的进程间数据共享
 * 特别优化用于MA35D1平台的资源受限环境
 */
class SharedMemoryManager : public ISharedMemory {
public:
    SharedMemoryManager();
    ~SharedMemoryManager();
    
    /**
     * @brief 初始化共享内存
     * @param size 共享内存大小，默认为sizeof(shm_pool)
     * @return 初始化是否成功
     */
    bool initialize(size_t size = SHM_DEFAULT_SIZE);
    
    /**
     * @brief 清理共享内存资源
     */
    void cleanup();
    
    /**
     * @brief 写入数据到共享内存
     * @param data 要写入的数据指针
     * @param size 要写入的数据大小
     * @return 写入是否成功
     */
    bool writeData(const void* data, size_t size);
    
    /**
     * @brief 从共享内存读取数据
     * @param buffer 接收数据的缓冲区
     * @param size 缓冲区大小
     * @return 读取是否成功
     */
    bool readData(void* buffer, size_t size);
    
    /**
     * @brief 检查是否有新数据
     * @param lastTimestamp 上次读取的时间戳
     * @return 是否有新数据
     */
    bool hasNewData(uint64_t lastTimestamp) const;
    
    /**
     * @brief 获取当前共享内存的时间戳
     * @return 当前时间戳
     */
    uint64_t getCurrentTimestamp() const;
    
    /**
     * @brief 检查共享内存是否已初始化
     * @return 是否已初始化
     */
    bool isInitialized() const { return m_isInitialized; }
    
    /**
     * @brief 获取共享内存中的数据校验和
     * @return 校验和值
     */
    uint8_t getChecksum() const;
    
    /**
     * @brief 计算数据校验和
     * @param data 数据指针
     * @param size 数据大小
     * @return 校验和值
     */
    uint8_t calculateChecksum(const void* data, size_t size) override;
    
    /**
     * @brief 静态方法，计算数据校验和（保持向后兼容性）
     * @param data 数据指针
     * @param size 数据大小
     * @return 校验和值
     */
    static uint8_t calculateChecksumStatic(const void* data, size_t size);
    
private:
    int m_shmFd;              // 共享内存文件描述符
    void* m_shmAddr;          // 共享内存映射地址
    shm_pool* m_shmPool;      // 共享内存池指针
    size_t m_shmSize;         // 共享内存大小
    bool m_isInitialized;     // 是否已初始化
    
    /**
     * @brief 获取系统当前时间戳（毫秒）
     * @return 时间戳
     */
    static uint64_t getSystemTimestamp();
};

#endif // MA35_SHM_H