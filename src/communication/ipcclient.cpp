#include "ipcclient.h"
#include "../log/logmanager.h"
#include <cstring>
#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>


IPCClient::IPCClient(QObject *parent)
    : QObject(parent)
    , m_socketFd(-1)
    , m_socketNotifier(nullptr)
    , m_isConnected(false)
{
    // 创建连接健康检查定时器
    m_healthCheckTimer = new QTimer(this);
    m_healthCheckTimer->setInterval(5000); // 每5秒检查一次
    connect(m_healthCheckTimer, &QTimer::timeout, this, &IPCClient::checkConnectionHealth);
}

IPCClient::~IPCClient()
{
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
        LOG_WARNING("IPCClient: %s", qPrintable(errorMsg));
        return false;
    }
    LOG_INFO("IPCClient: 成功创建套接字，文件描述符: %d", m_socketFd);

    // 设置套接字地址
    struct sockaddr_un serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sun_family = AF_UNIX;
    strncpy(serverAddr.sun_path, SOCKET_PATH, sizeof(serverAddr.sun_path) - 1);

    // 设置套接字选项：允许重用地址，这在重连时很重要
    int reuseAddr = 1;
    if (setsockopt(m_socketFd, SOL_SOCKET, SO_REUSEADDR, &reuseAddr, sizeof(reuseAddr)) < 0) {
        LOG_WARNING("IPCClient: 设置套接字选项失败: %s", strerror(errno));
        // 继续执行，不因为这个错误而失败
    }

    // 连接到服务器 - 使用::connect明确调用POSIX函数而不是Qt的connect
    if (::connect(m_socketFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        // 连接失败时，记录错误信息
        QString errorMsg = QString("连接服务器失败: %1").arg(strerror(errno));
        emit errorOccurred(errorMsg);
        LOG_WARNING("IPCClient: %s", qPrintable(errorMsg));
        
        // 清理资源
        close(m_socketFd);
        m_socketFd = -1;
        return false;
    }

    // 创建套接字通知器
    m_socketNotifier = new QSocketNotifier(m_socketFd, QSocketNotifier::Read, this);
    connect(m_socketNotifier, &QSocketNotifier::activated, this, &IPCClient::onSocketReadyRead);

    m_isConnected = true;
    LOG_INFO("IPCClient: 成功连接到服务器");
    emit connected();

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

    // 移除套接字通知器
    if (m_socketNotifier) {
        delete m_socketNotifier;
        m_socketNotifier = nullptr;
    }

    // 关闭套接字
    if (m_socketFd >= 0) {
        LOG_INFO("IPCClient: 关闭套接字连接");
        close(m_socketFd);
        m_socketFd = -1;
    }

    m_isConnected = false;
    LOG_INFO("IPCClient: 已从服务器断开连接");
    emit disconnected();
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
        LOG_WARNING("IPCClient: %s", qPrintable(errorMsg));
        emit errorOccurred(errorMsg);
        disconnectFromServer();
        return;
    } else if (bytesRead == 0) {
        // 连接正常关闭（EOF）
        LOG_INFO("IPCClient: 检测到服务器连接关闭");
        emit errorOccurred("服务器连接已关闭");
        disconnectFromServer();
        return;
    }

    // 确保读取了完整的消息
    if (bytesRead == sizeof(status)) {
        // 发送状态信息信号
        emit statusReceived(status);
        
        LOG_DEBUG("IPCClient: 收到状态数据 - 充电枪ID: %d, 电量: %d, 电流: %.2f, 电压: %.2f", 
                 status.gunId, status.batteryLevel, status.current, status.voltage);
    } else {
        // 收到不完整的消息，可能是连接出现问题
        LOG_WARNING("IPCClient: 收到不完整的消息，字节数: %zd", bytesRead);
        // 不立即断开连接，但记录警告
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
        LOG_WARNING("IPCClient: 检测到套接字文件不存在，可能连接已断开");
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
            LOG_WARNING("IPCClient: %s", qPrintable(errorMsg));
            emit errorOccurred(errorMsg);
            disconnectFromServer();
        }
    }
}