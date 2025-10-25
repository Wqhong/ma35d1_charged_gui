#ifndef IPC_COMMUNICATION_ADAPTER_H
#define IPC_COMMUNICATION_ADAPTER_H

#include "icommunication.h"
#include "ipcclient.h"
#include <QObject>
#include <mutex>
#include <condition_variable>

/**
 * @brief IPC通信适配器类
 * 
 * 适配器模式，将Qt的IPCClient类适配到ICommunication接口
 */
class IpcCommunicationAdapter : public QObject, public ICommunication {
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param socketPath UNIX域套接字路径
     * @param parent 父对象
     */
    explicit IpcCommunicationAdapter(const std::string& socketPath, QObject *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~IpcCommunicationAdapter() override;
    
    // ICommunication接口实现
    bool connect() override;
    bool disconnect() override;
    bool isConnected() const override;
    bool sendData(const std::vector<uint8_t>& data) override;
    bool sendData(const std::string& data) override;
    std::vector<uint8_t> receiveData(size_t maxSize) override;
    std::string receiveString(size_t maxSize) override;
    void setReceiveCallback(std::function<void(const std::vector<uint8_t>&)> callback) override;
    int getLastError() const override;
    std::string getLastErrorString() const override;
    
    /**
     * @brief 获取底层IPCClient实例
     * @return IPCClient指针
     */
    IPCClient* getIPCClient();
    
private slots:
    /**
     * @brief 处理接收到的状态消息
     * @param status 状态消息
     */
    void onStatusReceived(const StatusMessage &status);
    
    /**
     * @brief 处理错误消息
     * @param errorMsg 错误消息
     */
    void onErrorOccurred(const QString &errorMsg);
    
private:
    IPCClient* m_ipcClient;                       // 底层IPCClient实例
    std::string m_socketPath;                     // 套接字路径
    std::function<void(const std::vector<uint8_t>&)> m_receiveCallback; // 接收回调
    mutable std::mutex m_mutex;                   // 互斥锁
    mutable std::condition_variable m_dataCondition; // 数据接收条件变量
    std::vector<uint8_t> m_receivedData;          // 接收到的数据缓冲区
    int m_lastError;                              // 最后错误码
    std::string m_lastErrorString;                // 最后错误描述
    bool m_dataReady;                             // 数据就绪标志
};

#endif // IPC_COMMUNICATION_ADAPTER_H