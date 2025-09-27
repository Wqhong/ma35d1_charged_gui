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
#include "../../api/appstates.h"
#include "../../api/uistatedata.h"
#include "../../api/interfacedefinitions.h"

// 定义UNIX域套接字路径
#define SOCKET_PATH "/tmp/charger_status_socket"

// 定义状态消息结构体
typedef struct {
    int gunId;              // 充电枪ID
    AppState state;         // 充电状态（使用公共的AppState枚举）
    int gunState;           // 充电枪连接状态（使用int类型避免二进制传输问题）
    float batteryLevel;     // 电池电量百分比
    float current;          // 充电电流(A)
    float voltage;          // 充电电压(V)
    int chargingTime;       // 充电时间(分钟)
} StatusMessage;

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

    // 断开连接
    void disconnectFromServer();

    // 发送消息给服务器
    bool sendMessage(const char *message, size_t length);
    
    // 检查连接状态
    bool isConnected() const;


signals:
    // 连接状态变化信号
    void connected();
    void disconnected();

    // 接收到状态信息信号
    void statusReceived(const StatusMessage &status);

    // 错误信号
    void errorOccurred(const QString &errorMsg);

private slots:
    // 处理套接字数据
    void onSocketReadyRead();
    
    // 检查连接健康状态
    void checkConnectionHealth();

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
};

#endif // IPCCLIENT_H