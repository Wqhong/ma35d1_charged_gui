#ifndef ISHARED_MEMORY_H
#define ISHARED_MEMORY_H

#include <stdint.h>

/**
 * @brief 共享内存接口定义
 * 
 * 定义共享内存操作的标准接口，遵循接口分离原则，便于不同实现的切换和测试
 */
class ISharedMemory {
public:
    virtual ~ISharedMemory() = default;
    
    /**
     * @brief 初始化共享内存
     * @param size 共享内存大小
     * @return 初始化是否成功
     */
    virtual bool initialize(size_t size) = 0;
    
    /**
     * @brief 清理共享内存资源
     */
    virtual void cleanup() = 0;
    
    /**
     * @brief 写入数据到共享内存
     * @param data 要写入的数据指针
     * @param size 要写入的数据大小
     * @return 写入是否成功
     */
    virtual bool writeData(const void* data, size_t size) = 0;
    
    /**
     * @brief 从共享内存读取数据
     * @param buffer 接收数据的缓冲区
     * @param size 缓冲区大小
     * @return 读取是否成功
     */
    virtual bool readData(void* buffer, size_t size) = 0;
    
    /**
     * @brief 检查是否有新数据
     * @param lastTimestamp 上次读取的时间戳
     * @return 是否有新数据
     */
    virtual bool hasNewData(uint64_t lastTimestamp) const = 0;
    
    /**
     * @brief 获取当前共享内存的时间戳
     * @return 当前时间戳
     */
    virtual uint64_t getCurrentTimestamp() const = 0;
    
    /**
     * @brief 检查共享内存是否已初始化
     * @return 是否已初始化
     */
    virtual bool isInitialized() const = 0;
    
    /**
     * @brief 获取共享内存中的数据校验和
     * @return 校验和值
     */
    virtual uint8_t getChecksum() const = 0;
    
    /**
     * @brief 计算数据校验和
     * @param data 数据指针
     * @param size 数据大小
     * @return 校验和值
     */
    virtual uint8_t calculateChecksum(const void* data, size_t size) = 0;
};

#endif // ISHARED_MEMORY_H