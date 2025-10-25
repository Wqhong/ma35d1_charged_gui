#include "ipcclient.h"
#include <cstring>
#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>
#include <iostream>

// 临时定义LOG宏用于测试
#define LOG_W(msg, ...) std::cout << "WARNING: " << msg << std::endl
#define LOG_I(msg, ...) std::cout << "INFO: " << msg << std::endl
#define LOG_E(msg, ...) std::cout << "ERROR: " << msg << std::endl
#define LOG_D(msg, ...) std::cout << "DEBUG: " << msg << std::endl


IPCClient::IPCClient(QObject *parent)
    : QObject(parent)
    , m_socketFd(-1)
    , m_socketNotifier(nullptr)
    , m_isConnected(false)
    , m_autoReconnectEnabled(true)
    , m_reconnectInterval(3000) // 默认3秒后重连
    , m_maxReconnectAttempts(5) // 默认最大重连次数
    , m_reconnectAttempts(0)
{
    // 创建连接健康检查定时器
    m_healthCheckTimer = new QTimer(this);
    m_healthCheckTimer->setInterval(5000); // 每5秒检查一次
    connect(m_healthCheckTimer, &QTimer::timeout, this, &IPCClient::checkConnectionHealth);
    
    // 创建自动重连定时器
    m_reconnectTimer = new QTimer(this);
    m_reconnectTimer->setSingleShot(true);
    connect(m_reconnectTimer, &QTimer::timeout, this, &IPCClient::onReconnectTimer);
}

IPCClient::~IPCClient()
{
    // 停止所有定时器
    m_healthCheckTimer->stop();
    m_reconnectTimer->stop();
    
    disconnectFromServer();
}

bool IPCClient::connectToServer()
{
    QMutexLocker locker(&m_mutex);

    // 如果已经连接，先断开再重连
    if (m_isConnected) {
        disconnectFromServer();
    }

    // 确保之前的资源已清理
    if (m_socketFd >= 0) {
        close(m_socketFd);
        m_socketFd = -1;
    }
    if (m_socketNotifier) {
        delete m_socketNotifier;
        m_socketNotifier = nullptr;
    }

    // 创建UNIX域套接字
    m_socketFd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (m_socketFd < 0) {
        QString errorMsg = QString("创建套接字失败: %1").arg(strerror(errno));
        emit errorOccurred(errorMsg);
        LOG_W("IPCClient: %s", qPrintable(errorMsg));
        return false;
    }
    LOG_I("IPCClient: 成功创建套接字，文件描述符: %d", m_socketFd);

    // 设置套接字地址
    struct sockaddr_un serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sun_family = AF_UNIX;
    strncpy(serverAddr.sun_path, SOCKET_PATH, sizeof(serverAddr.sun_path) - 1);

    // 设置套接字选项：允许重用地址，这在重连时很重要
    int reuseAddr = 1;
    if (setsockopt(m_socketFd, SOL_SOCKET, SO_REUSEADDR, &reuseAddr, sizeof(reuseAddr)) < 0) {
        LOG_W("IPCClient: 设置套接字选项失败: %s", strerror(errno));
        // 继续执行，不因为这个错误而失败
    }

    // 连接到服务器 - 使用::connect明确调用POSIX函数而不是Qt的connect
    if (::connect(m_socketFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        // 连接失败时，记录错误信息
        QString errorMsg = QString("连接服务器失败: %1").arg(strerror(errno));
        emit errorOccurred(errorMsg);
        LOG_W("IPCClient: %s", qPrintable(errorMsg));
        
        // 清理资源
        close(m_socketFd);
        m_socketFd = -1;
        return false;
    }

    // 创建套接字通知器
    m_socketNotifier = new QSocketNotifier(m_socketFd, QSocketNotifier::Read, this);
    connect(m_socketNotifier, &QSocketNotifier::activated, this, &IPCClient::onSocketReadyRead);

    m_isConnected = true;
    LOG_I("IPCClient: 成功连接到服务器");
    emit connected();

    // 重置重连计数器
    m_reconnectAttempts = 0;
    
    // 启动连接健康检查
    m_healthCheckTimer->start();

    return true;
}

void IPCClient::disconnectFromServer()
{
    QMutexLocker locker(&m_mutex);

    if (!m_isConnected) {
        return;
    }

    // 停止健康检查定时器
    m_healthCheckTimer->stop();
    
    // 停止重连定时器（避免在断开连接过程中触发重连）
    m_reconnectTimer->stop();

    // 移除套接字通知器
    if (m_socketNotifier) {
        delete m_socketNotifier;
        m_socketNotifier = nullptr;
    }

    // 关闭套接字
    if (m_socketFd >= 0) {
        LOG_I("IPCClient: 关闭套接字连接");
        close(m_socketFd);
        m_socketFd = -1;
    }

    m_isConnected = false;
    LOG_I("IPCClient: 已从服务器断开连接");
    emit disconnected();
    
    // 如果启用了自动重连且未达到最大重连次数，启动重连定时器
    if (m_autoReconnectEnabled && m_reconnectAttempts < m_maxReconnectAttempts) {
        m_reconnectAttempts++;
        // 计算重连间隔：首次使用默认间隔，之后每次翻倍但不超过60秒
        int nextInterval = (m_reconnectAttempts == 1) ? m_reconnectInterval : std::min(m_reconnectInterval * (1 << (m_reconnectAttempts - 1)), 60000);
        LOG_I("IPCClient: 计划在 %dms 后进行第 %d 次重连", nextInterval, m_reconnectAttempts);
        m_reconnectTimer->start(nextInterval);
    }
}

bool IPCClient::sendMessage(const char *message, size_t length)
{
    QMutexLocker locker(&m_mutex);

    if (!m_isConnected || m_socketFd < 0) {
        return false;
    }

    // 发送消息
    ssize_t sentBytes = send(m_socketFd, message, length, 0);
    if (sentBytes < 0) {
        emit errorOccurred(QString("发送消息失败: %1").arg(strerror(errno)));
        disconnectFromServer();
        return false;
    }

    return sentBytes == static_cast<ssize_t>(length);
}

bool IPCClient::isConnected() const
{
    return m_isConnected;
}

void IPCClient::setAutoReconnectEnabled(bool enable)
{
    QMutexLocker locker(&m_mutex);
    m_autoReconnectEnabled = enable;
    
    if (!enable) {
        // 如果禁用自动重连，停止当前的重连定时器
        m_reconnectTimer->stop();
    }
    
    LOG_I("IPCClient: 自动重连功能已%s", enable ? "启用" : "禁用");
}

bool IPCClient::autoReconnectEnabled() const
{
    return m_autoReconnectEnabled;
}

void IPCClient::setReconnectInterval(int interval)
{
    QMutexLocker locker(&m_mutex);
    
    if (interval < 500) { // 最小间隔为500毫秒
        interval = 500;
    } else if (interval > 60000) { // 最大间隔为60秒
        interval = 60000;
    }
    
    m_reconnectInterval = interval;
    m_reconnectTimer->setInterval(interval);
    
    LOG_I("IPCClient: 重连间隔已设置为 %d 毫秒", interval);
}

void IPCClient::setMaxReconnectAttempts(int attempts)
{
    QMutexLocker locker(&m_mutex);
    
    if (attempts < 0) {
        attempts = 0;
    } else if (attempts > 10) { // 最大重连次数为10次
        attempts = 10;
    }
    
    m_maxReconnectAttempts = attempts;
    
    LOG_I("IPCClient: 最大重连次数已设置为 %d 次", attempts);
}

void IPCClient::onSocketReadyRead()
{
    QMutexLocker locker(&m_mutex);

    if (!m_isConnected || m_socketFd < 0) {
        return;
    }

    // 读取状态消息 - 使用简单的StatusMessage结构体进行二进制传输
    StatusMessage status;
    ssize_t bytesRead = read(m_socketFd, &status, sizeof(status));

    if (bytesRead < 0) {
        // 读取错误，可能是连接断开
        QString errorMsg = QString("读取消息失败: %1").arg(strerror(errno));
        LOG_W("IPCClient: %s", qPrintable(errorMsg));
        emit errorOccurred(errorMsg);
        disconnectFromServer();
        return;
    } else if (bytesRead == 0) {
        // 连接正常关闭（EOF）
        LOG_I("IPCClient: 检测到服务器连接关闭");
        emit errorOccurred("服务器连接已关闭");
        disconnectFromServer();
        return;
    }

    // 确保读取了完整的消息
    if (bytesRead == sizeof(status)) {
        // 发送状态信息信号
        emit statusReceived(status);
        
        LOG_D("IPCClient: 收到状态数据 - 充电枪ID: %d, 电量: %f, 电流: %f, 电压: %f", 
                 status.gunId, status.batteryLevel, status.current, status.voltage);
    } else {
        // 收到不完整的消息，可能是连接出现问题
        LOG_W("IPCClient: 收到不完整的消息，字节数: %zd", bytesRead);
        QString errorMsg = QString("收到不完整的消息，字节数: %1")
                            .arg(static_cast<int>(bytesRead));
        emit errorOccurred(errorMsg);
        disconnectFromServer();
    }
}

void IPCClient::onReconnectTimer()
{
    if (!m_autoReconnectEnabled) {
        return;
    }
    
    LOG_I("IPCClient: 执行第 %d 次自动重连尝试", m_reconnectAttempts);
    
    // 尝试重新连接
    if (connectToServer()) {
        LOG_I("IPCClient: 自动重连成功");
    } else {
        LOG_W("IPCClient: 自动重连失败，剩余重连次数");
        
        // 如果未达到最大重连次数，继续安排下一次重连
        if (m_reconnectAttempts < m_maxReconnectAttempts) {
            // 计算重连间隔：首次使用默认间隔，之后每次翻倍但不超过60秒
            int nextInterval = (m_reconnectAttempts == 1) ? m_reconnectInterval : std::min(m_reconnectInterval * (1 << (m_reconnectAttempts - 1)), 60000);
            LOG_I("IPCClient: 计划进行下一次重连");
            m_reconnectTimer->start(nextInterval);
        } else {
            LOG_E("IPCClient: 已达到最大重连次数，停止自动重连");
            emit maxReconnectAttemptsReached();
        }
    }
}

void IPCClient::checkConnectionHealth()
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_isConnected) {
        return;
    }
    
    // 检查套接字文件是否存在
    struct stat socketStat;
    if (stat(SOCKET_PATH, &socketStat) != 0) {
        // 套接字文件不存在，说明服务器可能已崩溃或套接字被删除
        LOG_W("IPCClient: 检测到套接字文件不存在，可能连接已断开");
        emit errorOccurred("检测到套接字文件不存在，连接已断开");
        disconnectFromServer();
        return;
    }
    
    // 尝试发送心跳包以验证连接状态
    char heartbeat = 'H';
    ssize_t sentBytes = send(m_socketFd, &heartbeat, sizeof(heartbeat), MSG_DONTWAIT | MSG_NOSIGNAL);
    if (sentBytes < 0) {
        // 判断错误类型是否是EWOULDBLOCK/EAGAIN（表示非阻塞模式下暂时无法发送）
        if (errno != EWOULDBLOCK && errno != EAGAIN) {
            // 其他错误表示连接可能已断开
            QString errorMsg = QString("连接健康检查失败: %1").arg(strerror(errno));
            LOG_W("IPCClient: 连接健康检查失败");
            emit errorOccurred(errorMsg);
            disconnectFromServer();
        }
    }
}