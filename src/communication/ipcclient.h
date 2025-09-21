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
#include <QTime>
#include <QElapsedTimer>
#include "../../api/appstates.h"

// 定义UNIX域套接字路径
#define SOCKET_PATH "/tmp/charger_status_socket"

// 消息类型枚举
enum class MessageType {
    HEARTBEAT = 0,
    STATUS = 1,
    COMMAND = 2
};

// 定义消息头结构体
typedef struct {
    MessageType type;       // 消息类型
    size_t payloadSize;     // 有效载荷大小
} MessageHeader;

// 定义心跳包结构体
typedef struct {
    qint64 timestamp;       // 时间戳
    int sequenceId;         // 序列号
} HeartbeatPacket;

// 定义状态消息结构体
typedef struct {
    int gunId;              // 充电枪ID
    AppState state;         // 充电状态（使用公共的AppState枚举）
    float batteryLevel;     // 电池电量百分比
    float current;          // 充电电流(A)
    float voltage;          // 充电电压(V)
    int chargingTime;       // 充电时间(分钟)
} StatusMessage;

/**
 * @brief IPC客户端类
 *
 * 负责与测试进程进行通信，接收充电桩状态信息，提供心跳机制确保连接可靠性
 */
class IPCClient : public QObject
{
    Q_OBJECT
public:
    explicit IPCClient(QObject *parent = nullptr);
    ~IPCClient();

    // 连接到服务器
    bool connectToServer();

    // 断开连接
    void disconnectFromServer();

    // 发送消息给服务器
    bool sendMessage(const char *message, size_t length);

    // 发送心跳包
    bool sendHeartbeat();

    // 检查连接状态
    bool isConnected() const;

    // 设置心跳超时时间(毫秒)
    void setHeartbeatTimeout(int timeoutMs);

    // 获取上次收到心跳的时间
    qint64 lastHeartbeatReceived() const;


signals:
    // 连接状态变化信号
    void connected();
    void disconnected();

    // 接收到状态信息信号
    void statusReceived(const StatusMessage &status);

    // 错误信号
    void errorOccurred(const QString &errorMsg);

    // 心跳超时信号
    void heartbeatTimeout();

private slots:
    // 处理套接字数据
    void onSocketReadyRead();

    // 检查连接健康状态
    void checkConnectionHealth();

    // 处理接收到的心跳包
    void processHeartbeat(const HeartbeatPacket &packet);

private:
    // 套接字文件描述符
    int m_socketFd;

    // 套接字通知器
    QSocketNotifier *m_socketNotifier;

    // 互斥锁，保护共享数据
    QMutex m_mutex;

    // 连接状态
    std::atomic<bool> m_isConnected;

    // 连接健康检查定时器
    QTimer *m_healthCheckTimer;

    // 心跳相关
    int m_heartbeatSequence;      // 心跳序列号
    QElapsedTimer m_lastHeartbeatReceived; // 上次收到心跳的时间
    int m_heartbeatTimeoutMs;     // 心跳超时时间(毫秒)

    // 发送带消息头的完整消息
    bool sendMessageWithHeader(MessageType type, const char *payload, size_t payloadSize);
};

#endif // IPCCLIENT_H