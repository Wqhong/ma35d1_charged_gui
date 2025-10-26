#ifndef IPCCLIENT_H
#define IPCCLIENT_H

#include <QObject>
#include <QThread>
#include <QSocketNotifier>
#include <QMutex>
#include <QTimer>
#include <atomic>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <QString>
// 引用API定义
#include "appstates.h"
#include "interfacedefinitions.h"
#include "uistatedata.h"

// 定义UNIX域套接字路径
#define SOCKET_PATH "/tmp/charger_status_socket"

/**
 * @brief IPC客户端类
 *
 * 负责与测试进程进行通信，接收充电桩状态信息
 */
class IPCClient : public QObject
{
    Q_OBJECT
public:
    explicit IPCClient(QObject *parent = nullptr);
    ~IPCClient();

    // 连接到服务器
    bool connectToServer();

    // 断开与服务器的连接
    void disconnectFromServer();

    // 发送消息
    bool sendMessage(const char *message, size_t length);

    // 检查是否已连接
    bool isConnected() const;

    // 设置自动重连功能
    void setAutoReconnectEnabled(bool enable);
    
    // 获取自动重连功能状态
    bool autoReconnectEnabled() const;

    // 设置重连间隔
    void setReconnectInterval(int interval);

    // 设置最大重连尝试次数
    void setMaxReconnectAttempts(int attempts);

signals:
    // 连接成功信号
    void connected();

    // 断开连接信号
    void disconnected();

    // 接收到状态消息信号
    void statusReceived(const StatusMessage &status);

    // 错误发生信号
    void errorOccurred(const QString &errorMsg);

    // 达到最大重连尝试次数信号
    void maxReconnectAttemptsReached();

private slots:
    // 处理套接字可读事件
    void onSocketReadyRead();

    // 处理重连定时器
    void onReconnectTimer();

    // 检查连接健康状态
    void checkConnectionHealth();

private:
    // 套接字文件描述符
    int m_socketFd;

    // 套接字通知器
    QSocketNotifier *m_socketNotifier;

    // 连接状态
    bool m_isConnected;

    // 是否启用自动重连
    bool m_autoReconnectEnabled;

    // 重连间隔（毫秒）
    int m_reconnectInterval;

    // 最大重连尝试次数
    int m_maxReconnectAttempts;

    // 当前重连尝试次数
    int m_reconnectAttempts;

    // 重连定时器
    QTimer *m_reconnectTimer;

    // 连接健康检查定时器
    QTimer *m_healthCheckTimer;

    // 互斥锁，保护共享资源
    QMutex m_mutex;
};

#endif // IPCCLIENT_H