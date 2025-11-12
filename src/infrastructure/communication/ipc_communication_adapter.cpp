#include "ipc_communication_adapter.h"
#include <cstring>
#include <chrono>
#include <iostream>
#include <thread>
#include "logmacros.h" // 使用项目中的正确日志系统

IpcCommunicationAdapter::IpcCommunicationAdapter(const std::string& socketPath, QObject *parent)
    : QObject(parent)
    , m_socketPath(socketPath)
    , m_lastError(0)
    , m_dataReady(false)
    , m_maxRetryAttempts(3) // 添加最大重试次数
    , m_retryInterval(1000) // 添加重试间隔(ms)
{
    // 创建IPCClient实例
    m_ipcClient = new IPCClient(this);
    
    // 连接信号和槽
    QObject::connect(m_ipcClient, &IPCClient::statusReceived, this, &IpcCommunicationAdapter::onStatusReceived);
    QObject::connect(m_ipcClient, &IPCClient::errorOccurred, this, &IpcCommunicationAdapter::onErrorOccurred);
    QObject::connect(m_ipcClient, &IPCClient::connected, this, &IpcCommunicationAdapter::onConnected);
    QObject::connect(m_ipcClient, &IPCClient::disconnected, this, &IpcCommunicationAdapter::onDisconnected);
    
    // 使用日志管理器替代临时LOG宏
    // 日志系统已通过logmacros.h集成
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
    
    LOG_MODULE_INFO("IpcCommunicationAdapter", "尝试连接到服务器，路径: %s", m_socketPath.c_str());
    
    int retryCount = 0;
    bool connected = false;
    
    // 实现带重试的连接逻辑
    while (retryCount <= m_maxRetryAttempts && !connected) {
        if (retryCount > 0) {
            LOG_MODULE_INFO("IpcCommunicationAdapter", "连接重试 %d/%d，等待 %dms", retryCount, m_maxRetryAttempts, m_retryInterval);
              std::this_thread::sleep_for(std::chrono::milliseconds(m_retryInterval));
        }
        
        // 调用底层IPCClient的连接方法
        connected = m_ipcClient->connectToServer();
        
        if (!connected) {
            retryCount++;
            m_lastError = -1;
            m_lastErrorString = "连接失败，尝试次数: " + std::to_string(retryCount);
            LOG_MODULE_WARNING("IpcCommunicationAdapter", "连接失败: %s", m_lastErrorString.c_str());
        }
    }
    
    if (connected) {
        LOG_MODULE_INFO("IpcCommunicationAdapter", "成功连接到服务器");
        return true;
    } else {
        LOG_MODULE_ERROR("IpcCommunicationAdapter", "达到最大重试次数，连接失败");
        return false;
    }
}

bool IpcCommunicationAdapter::disconnect()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    LOG_MODULE_INFO("IpcCommunicationAdapter", "断开连接");
    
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
        LOG_MODULE_ERROR("IpcCommunicationAdapter", "发送失败: %s", m_lastErrorString.c_str());
        return false;
    }
    
    // 记录发送的数据大小
    LOG_MODULE_DEBUG("IpcCommunicationAdapter", "发送数据，大小: %zu 字节", data.size());
    
    // 实现带重试的发送逻辑
    int retryCount = 0;
    bool sent = false;
    
    while (retryCount <= m_maxRetryAttempts && !sent) {
        if (retryCount > 0) {
            LOG_MODULE_INFO("IpcCommunicationAdapter", "发送重试 %d/%d，等待 %dms", retryCount, m_maxRetryAttempts, m_retryInterval);
              std::this_thread::sleep_for(std::chrono::milliseconds(m_retryInterval));
        }
        
        // 发送数据
        sent = m_ipcClient->sendMessage(reinterpret_cast<const char*>(data.data()), data.size());
        
        if (!sent) {
            retryCount++;
            m_lastError = -3;
            m_lastErrorString = "发送数据失败，尝试次数: " + std::to_string(retryCount);
            LOG_MODULE_WARNING("IpcCommunicationAdapter", "发送失败: %s", m_lastErrorString.c_str());
            
            // 如果连接断开，尝试重连
            if (!m_ipcClient->isConnected() && retryCount <= m_maxRetryAttempts) {
                LOG_MODULE_INFO("IpcCommunicationAdapter", "检测到连接断开，尝试重新连接");
                if (!m_ipcClient->connectToServer()) {
                    LOG_MODULE_ERROR("IpcCommunicationAdapter", "重连失败");
                    break;
                }
            }
        }
    }
    
    if (sent) {
        LOG_MODULE_DEBUG("IpcCommunicationAdapter", "发送成功");
        return true;
    } else {
        LOG_MODULE_ERROR("IpcCommunicationAdapter", "达到最大重试次数，发送失败");
        return false;
    }
}

bool IpcCommunicationAdapter::sendData(const std::string& data)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_ipcClient->isConnected()) {
        m_lastError = -2;
        m_lastErrorString = "未连接到服务器";
        LOG_MODULE_ERROR("IpcCommunicationAdapter", "发送失败: %s", m_lastErrorString.c_str());
        return false;
    }
    
    // 记录发送的字符串
    LOG_MODULE_DEBUG("IpcCommunicationAdapter", "发送字符串数据，长度: %zu 字节", data.size());
    
    // 实现带重试的发送逻辑
    int retryCount = 0;
    bool sent = false;
    
    while (retryCount <= m_maxRetryAttempts && !sent) {
        if (retryCount > 0) {
            LOG_MODULE_INFO("IpcCommunicationAdapter", "发送重试 %d/%d，等待 %dms", retryCount, m_maxRetryAttempts, m_retryInterval);
            std::this_thread::sleep_for(std::chrono::milliseconds(m_retryInterval));
        }
        
        // 发送字符串数据
        sent = m_ipcClient->sendMessage(data.c_str(), data.size());
        
        if (!sent) {
            retryCount++;
            m_lastError = -3;
            m_lastErrorString = "发送数据失败，尝试次数: " + std::to_string(retryCount);
            LOG_MODULE_WARNING("IpcCommunicationAdapter", "发送失败: %s", m_lastErrorString.c_str());
            
            // 如果连接断开，尝试重连
            if (!m_ipcClient->isConnected() && retryCount <= m_maxRetryAttempts) {
                LOG_MODULE_INFO("IpcCommunicationAdapter", "检测到连接断开，尝试重新连接");
                if (!m_ipcClient->connectToServer()) {
                    LOG_MODULE_ERROR("IpcCommunicationAdapter", "重连失败");
                    break;
                }
            }
        }
    }
    
    if (sent) {
        LOG_MODULE_DEBUG("IpcCommunicationAdapter", "发送成功");
        return true;
    } else {
        LOG_MODULE_ERROR("IpcCommunicationAdapter", "达到最大重试次数，发送失败");
        return false;
    }
}

std::vector<uint8_t> IpcCommunicationAdapter::receiveData(size_t maxSize)
{
    std::unique_lock<std::mutex> lock(m_mutex);
    
    LOG_MODULE_DEBUG("IpcCommunicationAdapter", "等待接收数据，最大大小: %zu 字节", maxSize);
    
    // 等待数据到达或超时
    bool received = m_dataCondition.wait_for(lock, std::chrono::seconds(5), 
        [this] { return m_dataReady; });
    
    if (!received) {
        m_lastError = -4;
        m_lastErrorString = "接收数据超时";
        LOG_MODULE_WARNING("IpcCommunicationAdapter", "接收超时: %s", m_lastErrorString.c_str());
        return {};
    }
    
    // 复制接收到的数据（不超过maxSize）
    size_t copySize = std::min(m_receivedData.size(), maxSize);
    std::vector<uint8_t> result(m_receivedData.begin(), m_receivedData.begin() + copySize);
    
    LOG_MODULE_DEBUG("IpcCommunicationAdapter", "成功接收数据，大小: %zu 字节", result.size());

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
    std::string result(data.begin(), data.end());
    LOG_MODULE_DEBUG("IpcCommunicationAdapter", "转换为字符串，内容长度: %zu 字节", result.size());
    return result;
}

void IpcCommunicationAdapter::setReceiveCallback(std::function<void(const std::vector<uint8_t>&)> callback)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_receiveCallback = callback;
    LOG_MODULE_INFO("IpcCommunicationAdapter", "设置数据接收回调函数");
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
        LOG_MODULE_DEBUG("IpcCommunicationAdapter", "调用数据接收回调函数");
        try {
            callback(dataCopy);
        } catch (const std::exception& e) {
            LOG_MODULE_ERROR("IpcCommunicationAdapter", "回调函数执行异常: %s", e.what());
        } catch (...) {
            LOG_MODULE_ERROR("IpcCommunicationAdapter", "回调函数执行未知异常");
        }
    }
}

void IpcCommunicationAdapter::onErrorOccurred(const QString &errorMsg)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::string errorStr = errorMsg.toStdString();
    m_lastError = -5;
    m_lastErrorString = errorStr;
    
    LOG_MODULE_ERROR("IpcCommunicationAdapter", "通信错误: %s", errorStr.c_str());
}

void IpcCommunicationAdapter::onConnected()
{
    LOG_MODULE_INFO("IpcCommunicationAdapter", "连接建立成功");
}

void IpcCommunicationAdapter::onDisconnected()
{
    LOG_MODULE_INFO("IpcCommunicationAdapter", "连接已断开");
}

void IpcCommunicationAdapter::setMaxRetryAttempts(int attempts)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_maxRetryAttempts = std::max(1, std::min(10, attempts)); // 限制在1-10之间
    LOG_MODULE_INFO("IpcCommunicationAdapter", "设置最大重试次数: %d", m_maxRetryAttempts);
}

void IpcCommunicationAdapter::setRetryInterval(int milliseconds)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_retryInterval = std::max(100, std::min(5000, milliseconds)); // 限制在100-5000ms之间
    LOG_MODULE_INFO("IpcCommunicationAdapter", "设置重试间隔: %dms", m_retryInterval);
}