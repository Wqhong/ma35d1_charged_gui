#include "ipc_communication_adapter.h"
#include <cstring>
#include <chrono>

IpcCommunicationAdapter::IpcCommunicationAdapter(const std::string& socketPath, QObject *parent)
    : QObject(parent)
    , m_socketPath(socketPath)
    , m_lastError(0)
    , m_dataReady(false)
{
    // 创建IPCClient实例
    m_ipcClient = new IPCClient(this);
    
    // 连接信号和槽
    QObject::connect(m_ipcClient, &IPCClient::statusReceived, this, &IpcCommunicationAdapter::onStatusReceived);
    QObject::connect(m_ipcClient, &IPCClient::errorOccurred, this, &IpcCommunicationAdapter::onErrorOccurred);
}

IpcCommunicationAdapter::~IpcCommunicationAdapter()
{
    // 断开连接
    disconnect();
    // 释放资源
    if (m_ipcClient) {
        delete m_ipcClient;
        m_ipcClient = nullptr;
    }
}

bool IpcCommunicationAdapter::connect() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 调用底层IPCClient的连接方法
    bool result = m_ipcClient->connectToServer();
    
    if (!result) {
        m_lastError = -1;
        m_lastErrorString = "连接失败";
    }
    
    return result;
}

bool IpcCommunicationAdapter::disconnect()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 调用底层IPCClient的断开连接方法
    m_ipcClient->disconnectFromServer();
    
    // 清除接收缓冲区
    m_receivedData.clear();
    m_dataReady = false;
    
    return true;
}

bool IpcCommunicationAdapter::isConnected() const
{
    return m_ipcClient->isConnected();
}

bool IpcCommunicationAdapter::sendData(const std::vector<uint8_t>& data)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_ipcClient->isConnected()) {
        m_lastError = -2;
        m_lastErrorString = "未连接到服务器";
        return false;
    }
    
    // 发送数据
    bool result = m_ipcClient->sendMessage(reinterpret_cast<const char*>(data.data()), data.size());
    
    if (!result) {
        m_lastError = -3;
        m_lastErrorString = "发送数据失败";
    }
    
    return result;
}

bool IpcCommunicationAdapter::sendData(const std::string& data)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_ipcClient->isConnected()) {
        m_lastError = -2;
        m_lastErrorString = "未连接到服务器";
        return false;
    }
    
    // 发送字符串数据
    bool result = m_ipcClient->sendMessage(data.c_str(), data.size());
    
    if (!result) {
        m_lastError = -3;
        m_lastErrorString = "发送数据失败";
    }
    
    return result;
}

std::vector<uint8_t> IpcCommunicationAdapter::receiveData(size_t maxSize)
{
    std::unique_lock<std::mutex> lock(m_mutex);
    
    // 等待数据到达或超时
    bool received = m_dataCondition.wait_for(lock, std::chrono::seconds(5), 
        [this] { return m_dataReady; });
    
    if (!received) {
        m_lastError = -4;
        m_lastErrorString = "接收数据超时";
        return {};
    }
    
    // 复制接收到的数据（不超过maxSize）
    size_t copySize = std::min(m_receivedData.size(), maxSize);
    std::vector<uint8_t> result(m_receivedData.begin(), m_receivedData.begin() + copySize);
    
    // 清除缓冲区和标志
    m_receivedData.clear();
    m_dataReady = false;
    
    return result;
}

std::string IpcCommunicationAdapter::receiveString(size_t maxSize)
{
    std::vector<uint8_t> data = receiveData(maxSize);
    
    if (data.empty()) {
        return "";
    }
    
    // 转换为字符串
    return std::string(data.begin(), data.end());
}

void IpcCommunicationAdapter::setReceiveCallback(std::function<void(const std::vector<uint8_t>&)> callback)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_receiveCallback = callback;
}

int IpcCommunicationAdapter::getLastError() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_lastError;
}

std::string IpcCommunicationAdapter::getLastErrorString() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_lastErrorString;
}

IPCClient* IpcCommunicationAdapter::getIPCClient()
{
    return m_ipcClient;
}

void IpcCommunicationAdapter::onStatusReceived(const StatusMessage &status)
{
    // 复制数据以避免在回调中访问被锁保护的数据
    std::vector<uint8_t> dataCopy;
    
    // 获取回调的副本
    std::function<void(const std::vector<uint8_t>&)> callback;
    
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        // 将StatusMessage转换为二进制数据
        size_t dataSize = sizeof(status);
        m_receivedData.resize(dataSize);
        memcpy(m_receivedData.data(), &status, dataSize);
        
        // 设置数据就绪标志
        m_dataReady = true;
        
        // 通知等待的线程
        m_dataCondition.notify_one();
        
        // 复制数据和回调
        dataCopy = m_receivedData;
        callback = m_receiveCallback;
    }
    
    // 在锁外调用回调，避免死锁
    if (callback) {
        callback(dataCopy);
    }
}

void IpcCommunicationAdapter::onErrorOccurred(const QString &errorMsg)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_lastError = -5;
    m_lastErrorString = errorMsg.toStdString();
}