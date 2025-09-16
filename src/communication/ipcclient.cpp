#include "ipcclient.h"
#include <QDebug>
#include <cstring>
#include <errno.h>

// 将AppState转换为ChargeState
ChargeState convertToChargeState(AppState state) {
    switch(state) {
        case AppState::Maintenance: return ChargeState::MAINTENANCE;
        case AppState::Standby: return ChargeState::STANDBY;
        case AppState::Starting: return ChargeState::STARTING;
        case AppState::Charging: return ChargeState::CHARGING;
        case AppState::Charged: return ChargeState::CHARGED;
        default: return ChargeState::STANDBY;
    }
}

IPCClient::IPCClient(QObject *parent)
    : QObject(parent)
    , m_socketFd(-1)
    , m_socketNotifier(nullptr)
    , m_isConnected(false)
{
}

IPCClient::~IPCClient()
{
    disconnectFromServer();
}

bool IPCClient::connectToServer()
{
    QMutexLocker locker(&m_mutex);

    if (m_isConnected) {
        return true;
    }

    // 创建UNIX域套接字
    m_socketFd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (m_socketFd < 0) {
        emit errorOccurred(QString("创建套接字失败: %1").arg(strerror(errno)));
        return false;
    }

    // 设置套接字地址
    struct sockaddr_un serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sun_family = AF_UNIX;
    strncpy(serverAddr.sun_path, SOCKET_PATH, sizeof(serverAddr.sun_path) - 1);

    // 连接到服务器 - 使用::connect明确调用POSIX函数而不是Qt的connect
    if (::connect(m_socketFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        emit errorOccurred(QString("连接服务器失败: %1").arg(strerror(errno)));
        close(m_socketFd);
        m_socketFd = -1;
        return false;
    }

    // 创建套接字通知器
    m_socketNotifier = new QSocketNotifier(m_socketFd, QSocketNotifier::Read, this);
    connect(m_socketNotifier, &QSocketNotifier::activated, this, &IPCClient::onSocketReadyRead);

    m_isConnected = true;
    emit connected();

    return true;
}

void IPCClient::disconnectFromServer()
{
    QMutexLocker locker(&m_mutex);

    if (!m_isConnected) {
        return;
    }

    // 移除套接字通知器
    if (m_socketNotifier) {
        delete m_socketNotifier;
        m_socketNotifier = nullptr;
    }

    // 关闭套接字
    if (m_socketFd >= 0) {
        close(m_socketFd);
        m_socketFd = -1;
    }

    m_isConnected = false;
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

void IPCClient::onSocketReadyRead()
{
    QMutexLocker locker(&m_mutex);

    if (!m_isConnected || m_socketFd < 0) {
        return;
    }

    // 读取状态消息
    StatusMessage status;
    ssize_t bytesRead = read(m_socketFd, &status, sizeof(status));

    if (bytesRead < 0) {
        emit errorOccurred(QString("读取消息失败: %1").arg(strerror(errno)));
        disconnectFromServer();
        return;
    } else if (bytesRead == 0) {
        // 连接关闭
        disconnectFromServer();
        return;
    }

    // 确保读取了完整的消息
    if (bytesRead == sizeof(status)) {
        // 发送状态信息信号
        emit statusReceived(status);
    }
}