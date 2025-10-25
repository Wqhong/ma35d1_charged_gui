#ifndef ICOMMUNICATION_H
#define ICOMMUNICATION_H

#include <vector>
#include <string>
#include <functional>
#include <memory>

/**
 * @brief 通信接口基类
 * 
 * 定义统一的通信操作接口，使不同的通信实现（如IPC、Network等）能够保持一致的接口
 */
class ICommunication {
public:
    virtual ~ICommunication() = default;

    /**
     * @brief 连接到目标服务器
     * @return 连接是否成功
     */
    virtual bool connect() = 0;

    /**
     * @brief 断开与服务器的连接
     * @return 断开是否成功
     */
    virtual bool disconnect() = 0;

    /**
     * @brief 检查是否已连接
     * @return 是否已连接
     */
    virtual bool isConnected() const = 0;

    /**
     * @brief 发送二进制数据
     * @param data 要发送的数据
     * @return 发送是否成功
     */
    virtual bool sendData(const std::vector<uint8_t>& data) = 0;

    /**
     * @brief 发送字符串数据
     * @param data 要发送的字符串数据
     * @return 发送是否成功
     */
    virtual bool sendData(const std::string& data) = 0;

    /**
     * @brief 接收二进制数据
     * @param maxSize 最大接收数据大小
     * @return 接收到的数据
     */
    virtual std::vector<uint8_t> receiveData(size_t maxSize) = 0;

    /**
     * @brief 接收字符串数据
     * @param maxSize 最大接收数据大小
     * @return 接收到的字符串数据
     */
    virtual std::string receiveString(size_t maxSize) = 0;

    /**
     * @brief 设置数据接收回调函数
     * @param callback 数据接收时的回调函数
     */
    virtual void setReceiveCallback(std::function<void(const std::vector<uint8_t>&)> callback) = 0;

    /**
     * @brief 获取最后一次错误的错误码
     * @return 错误码
     */
    virtual int getLastError() const = 0;

    /**
     * @brief 获取最后一次错误的描述字符串
     * @return 错误描述字符串
     */
    virtual std::string getLastErrorString() const = 0;
};

/**
 * @brief 通信工厂类
 * 
 * 负责创建不同类型的通信客户端实例
 */
class CommunicationFactory {
public:
    /**
     * @brief 通信类型枚举
     */
    enum CommunicationType {
        IPC,        // 进程间通信
        NETWORK     // 网络通信
    };

    /**
     * @brief 创建通信客户端实例
     * @param type 通信类型
     * @param connectionString 连接字符串（如套接字路径、网络地址等）
     * @return 通信客户端实例
     */
    static std::shared_ptr<ICommunication> createCommunication(CommunicationType type, const std::string& connectionString);
};

#endif // ICOMMUNICATION_H