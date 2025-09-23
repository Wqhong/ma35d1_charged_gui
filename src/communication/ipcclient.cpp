#include "ipcclient.h"
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <cstring>
#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>


IPCClient::IPCClient(QObject *parent)
    : QObject(parent)
    , m_socketFd(-1)
    , m_socketNotifier(nullptr)
    , m_isConnected(false)
    , m_heartbeatSequence(0)
    , m_heartbeatTimeoutMs(15000) // 默认15秒超时
{
    // 创建连接健康检查定时器
    m_healthCheckTimer = new QTimer(this);
    m_healthCheckTimer->setInterval(5000); // 每5秒检查一次
    connect(m_healthCheckTimer, &QTimer::timeout, this, &IPCClient::checkConnectionHealth);

    // 初始化上次心跳接收时间
    m_lastHeartbeatReceived.start();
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

    qDebug() << "IPCClient: 开始连接到服务器，套接字路径: " << SOCKET_PATH;

    // 检查服务器套接字文件是否存在
    struct stat socketStat;
    if (stat(SOCKET_PATH, &socketStat) != 0) {
        qWarning() << "IPCClient: 服务器套接字文件不存在: " << strerror(errno);
        // 创建一个状态文件，记录连接前的状态
        QFile statusFile("/tmp/ipcclient_status.txt");
        if (statusFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&statusFile);
            out << "连接前状态:\n";
            out << "Socket Path: " << SOCKET_PATH << "\n";
            out << "Socket Exists: No\n";
            out << "Error: " << strerror(errno) << "\n";
            statusFile.close();
            qDebug() << "IPCClient: 状态文件已创建在 /tmp/ipcclient_status.txt";
        }
    } else {
        qDebug() << "IPCClient: 服务器套接字文件存在，inode: " << socketStat.st_ino;
        // 创建一个状态文件，记录连接前的状态
        QFile statusFile("/tmp/ipcclient_status.txt");
        if (statusFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&statusFile);
            out << "连接前状态:\n";
            out << "Socket Path: " << SOCKET_PATH << "\n";
            out << "Socket Exists: Yes\n";
            out << "Socket Inode: " << socketStat.st_ino << "\n";
            out << "Socket Permissions: " << (socketStat.st_mode & 0777) << "\n";
            statusFile.close();
            qDebug() << "IPCClient: 状态文件已创建在 /tmp/ipcclient_status.txt";
        }
    }

    // 创建UNIX域套接字
    m_socketFd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (m_socketFd < 0) {
        QString errorMsg = QString("创建套接字失败: %1").arg(strerror(errno));
        emit errorOccurred(errorMsg);
        qWarning() << "IPCClient:" << errorMsg;
        return false;
    }
    qInfo() << "IPCClient: 成功创建套接字，文件描述符: " << m_socketFd;

    // 设置套接字地址
    struct sockaddr_un serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sun_family = AF_UNIX;
    strncpy(serverAddr.sun_path, SOCKET_PATH, sizeof(serverAddr.sun_path) - 1);
    qDebug() << "IPCClient: 套接字地址设置完成，路径: " << serverAddr.sun_path;

    // 设置套接字选项：允许重用地址，这在重连时很重要
    int reuseAddr = 1;
    if (setsockopt(m_socketFd, SOL_SOCKET, SO_REUSEADDR, &reuseAddr, sizeof(reuseAddr)) < 0) {
        qWarning() << "IPCClient: 设置套接字选项失败: " << strerror(errno);
        // 继续执行，不因为这个错误而失败
    } else {
        qDebug() << "IPCClient: 成功设置套接字重用选项";
    }

    // 检查当前用户权限
    uid_t currentUid = getuid();
    gid_t currentGid = getgid();
    qDebug() << "IPCClient: 当前用户ID: " << currentUid << ", 组ID: " << currentGid;

    // 连接到服务器 - 使用::connect明确调用POSIX函数而不是Qt的connect
    qDebug() << "IPCClient: 开始尝试连接到服务器...";
    if (::connect(m_socketFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        // 连接失败时，记录错误信息
        QString errorMsg = QString("连接服务器失败: %1").arg(strerror(errno));
        emit errorOccurred(errorMsg);
        qWarning() << "IPCClient:" << errorMsg;
        
        // 再次检查套接字文件是否存在
        if (stat(SOCKET_PATH, &socketStat) != 0) {
            qCritical() << "IPCClient: 连接失败，套接字文件不存在: " << strerror(errno);
        } else {
            qCritical() << "IPCClient: 连接失败，但套接字文件存在，inode: " << socketStat.st_ino;
        }

        // 清理资源
        close(m_socketFd);
        m_socketFd = -1;
        return false;
    }

    // 创建套接字通知器
    m_socketNotifier = new QSocketNotifier(m_socketFd, QSocketNotifier::Read, this);
    connect(m_socketNotifier, &QSocketNotifier::activated, this, &IPCClient::onSocketReadyRead);

    m_isConnected = true;
    qInfo() << "IPCClient: 成功连接到服务器";
    emit connected();

    // 重置心跳相关参数
    m_heartbeatSequence = 0;
    m_lastHeartbeatReceived.restart();

    // 启动连接健康检查
    m_healthCheckTimer->start();

    // 立即发送第一个心跳包
    sendHeartbeat();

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
        qInfo() << "IPCClient: 关闭套接字连接";
        close(m_socketFd);
        m_socketFd = -1;
    }

    m_isConnected = false;
    qInfo() << "IPCClient: 已从服务器断开连接";
    emit disconnected();
}

bool IPCClient::sendMessage(const char *message, size_t length)
{
    // 封装为COMMAND类型的消息并发送
    return sendMessageWithHeader(MessageType::COMMAND, message, length);
}

bool IPCClient::sendHeartbeat()
{
    HeartbeatPacket heartbeat;
    heartbeat.timestamp = QDateTime::currentMSecsSinceEpoch();
    heartbeat.sequenceId = m_heartbeatSequence++;

    bool result = sendMessageWithHeader(MessageType::HEARTBEAT, reinterpret_cast<const char*>(&heartbeat), sizeof(heartbeat));

    if (result) {
        qDebug() << "IPCClient: 发送心跳包成功，序列号: " << heartbeat.sequenceId;
    } else {
        qWarning() << "IPCClient: 发送心跳包失败";
    }

    return result;
}

bool IPCClient::isConnected() const
{
    return m_isConnected;
}

void IPCClient::setHeartbeatTimeout(int timeoutMs)
{
    QMutexLocker locker(&m_mutex);
    m_heartbeatTimeoutMs = timeoutMs;
    qInfo() << "IPCClient: 设置心跳超时时间为" << timeoutMs << "毫秒";
}

qint64 IPCClient::lastHeartbeatReceived() const
{
    return m_lastHeartbeatReceived.elapsed();
}

void IPCClient::onSocketReadyRead()
{
    QMutexLocker locker(&m_mutex);

    if (!m_isConnected || m_socketFd < 0) {
        qDebug() << "IPCClient: 未连接或套接字无效，跳过数据读取";
        return;
    }

    // 直接写入文件日志，确保信息被记录
    QFile debugFile("/tmp/ipcclient_debug.log");
    if (debugFile.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&debugFile);
        out << "===== " << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz") << " =====\n";
        out << "IPCClient: 检测到套接字可读，开始读取数据\n";
        debugFile.close();
    }

    qDebug() << "IPCClient: 检测到套接字可读，开始读取数据";

    // 首先读取消息头
    MessageHeader header;
    ssize_t headerBytesRead = read(m_socketFd, &header, sizeof(MessageHeader));

    // 记录读取消息头的结果到文件日志
    if (debugFile.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&debugFile);
        out << "IPCClient: 读取消息头结果 - 字节数: " << headerBytesRead;
        if (headerBytesRead >= 0) {
            out << ", 类型: " << static_cast<int>(header.type) 
                << ", payloadSize: " << header.payloadSize;
        } else {
            out << ", 错误: " << strerror(errno);
        }
        out << "\n";
        debugFile.close();
    }

    if (headerBytesRead < 0) {
        // 读取错误，可能是连接断开
        QString errorMsg = QString("读取消息头失败: %1").arg(strerror(errno));
        qWarning() << "IPCClient: " << errorMsg;
        emit errorOccurred(errorMsg);
        disconnectFromServer();
        return;
    } else if (headerBytesRead == 0) {
        // 连接正常关闭（EOF）
        qInfo() << "IPCClient: 检测到服务器连接关闭";
        emit errorOccurred("服务器连接已关闭");
        disconnectFromServer();
        return;
    }

    qDebug() << "IPCClient: 读取到消息头，字节数: " << headerBytesRead;
    qDebug() << "IPCClient: 消息头内容 - type: " << static_cast<int>(header.type) 
             << ", payloadSize: " << header.payloadSize;

    // 确保读取了完整的消息头
    if (headerBytesRead == sizeof(MessageHeader)) {
        qDebug() << "IPCClient: 消息头完整，准备读取消息体";
        // 读取消息体
        QByteArray payload;
        payload.resize(header.payloadSize);

        ssize_t payloadBytesRead = read(m_socketFd, payload.data(), header.payloadSize);

        // 记录读取消息体的结果到文件日志
        if (debugFile.open(QIODevice::Append | QIODevice::Text)) {
            QTextStream out(&debugFile);
            out << "IPCClient: 读取消息体结果 - 请求大小: " << header.payloadSize 
                << ", 实际读取: " << payloadBytesRead;
            if (payloadBytesRead < 0) {
                out << ", 错误: " << strerror(errno);
            }
            out << "\n";
            debugFile.close();
        }

        if (payloadBytesRead < 0) {
            QString errorMsg = QString("读取消息体失败: %1").arg(strerror(errno));
            qWarning() << "IPCClient: " << errorMsg;
            emit errorOccurred(errorMsg);
            disconnectFromServer();
            return;
        }

        qDebug() << "IPCClient: 读取到消息体，请求大小: " << header.payloadSize 
                 << ", 实际读取: " << payloadBytesRead;

        // 根据消息类型处理不同的消息
        switch (header.type) {
        case MessageType::STATUS:
            qDebug() << "IPCClient: 处理状态消息";
            if (payloadBytesRead == sizeof(StatusMessage)) {
                StatusMessage status;
                memcpy(&status, payload.data(), sizeof(StatusMessage));
                
                // 记录状态消息内容到文件日志
                if (debugFile.open(QIODevice::Append | QIODevice::Text)) {
                    QTextStream out(&debugFile);
                    out << "IPCClient: 接收到状态消息 - gunId: " << status.gunId 
                        << ", state: " << static_cast<int>(status.state) 
                        << ", batteryLevel: " << status.batteryLevel << "%\n";
                    debugFile.close();
                }
                
                qDebug() << "IPCClient: 状态消息完整，准备触发statusReceived信号";
                qDebug() << "IPCClient: 状态消息内容 - gunId: " << status.gunId 
                         << ", state: " << static_cast<int>(status.state) 
                         << ", batteryLevel: " << status.batteryLevel;
                
                // 添加延时确保信号能够被正确接收
                QThread::msleep(10);
                emit statusReceived(status);
                qDebug() << "IPCClient: statusReceived信号已触发";

                qDebug() << "IPCClient: 收到状态数据 - 充电枪ID: " << status.gunId
                         << ", 电量: " << status.batteryLevel
                         << ", 电流: " << status.current
                         << ", 电压: " << status.voltage;
            } else {
                qWarning() << "IPCClient: 收到不完整的状态消息，字节数: " << payloadBytesRead;
                qWarning() << "IPCClient: 期望字节数: " << sizeof(StatusMessage);
            }
            break;

        case MessageType::HEARTBEAT:
            qDebug() << "IPCClient: 处理心跳消息";
            if (payloadBytesRead == sizeof(HeartbeatPacket)) {
                HeartbeatPacket heartbeat;
                memcpy(&heartbeat, payload.data(), sizeof(HeartbeatPacket));
                processHeartbeat(heartbeat);
            } else {
                qWarning() << "IPCClient: 收到不完整的心跳消息，字节数: " << payloadBytesRead;
            }
            break;

        case MessageType::COMMAND:
            // 处理命令消息
            qDebug() << "IPCClient: 收到命令消息，长度: " << payloadBytesRead;
            // 这里可以添加命令处理逻辑
            break;

        default:
            qWarning() << "IPCClient: 收到未知类型的消息: " << static_cast<int>(header.type);
            break;
        }
    } else {
        // 收到不完整的消息头
        qWarning() << "IPCClient: 收到不完整的消息头，字节数: " << headerBytesRead;
        qWarning() << "IPCClient: 期望字节数: " << sizeof(MessageHeader);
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
        qWarning() << "IPCClient: 检测到套接字文件不存在，可能连接已断开";
        emit errorOccurred("检测到套接字文件不存在，连接已断开");
        disconnectFromServer();
        return;
    }

    // 检查心跳是否超时
    qint64 elapsed = m_lastHeartbeatReceived.elapsed();
    if (elapsed > m_heartbeatTimeoutMs) {
        qWarning() << "IPCClient: 心跳超时，上次收到心跳已超过" << elapsed << "毫秒";
        emit heartbeatTimeout();
        emit errorOccurred(QString("心跳超时，上次收到心跳已超过%1毫秒").arg(elapsed));
        disconnectFromServer();
        return;
    }

    // 定期发送心跳包
    static int sendCounter = 0;
    if (++sendCounter >= 3) { // 每3次检查发送一次心跳包（约15秒）
        sendCounter = 0;
        sendHeartbeat();
    }
}

void IPCClient::processHeartbeat(const HeartbeatPacket &packet)
{
    // 更新上次收到心跳的时间
    m_lastHeartbeatReceived.restart();

    qDebug() << "IPCClient: 收到心跳包，序列号: " << packet.sequenceId
             << ", 时间戳: " << packet.timestamp;
}

bool IPCClient::sendMessageWithHeader(MessageType type, const char *payload, size_t payloadSize)
{
    QMutexLocker locker(&m_mutex);

    if (!m_isConnected || m_socketFd < 0) {
        return false;
    }

    // 构建消息头
    MessageHeader header;
    header.type = type;
    header.payloadSize = payloadSize;

    // 先发送消息头
    ssize_t headerSent = send(m_socketFd, &header, sizeof(MessageHeader), 0);
    if (headerSent < 0) {
        emit errorOccurred(QString("发送消息头失败: %1").arg(strerror(errno)));
        disconnectFromServer();
        return false;
    }

    // 再发送消息体
    ssize_t payloadSent = send(m_socketFd, payload, payloadSize, 0);
    if (payloadSent < 0) {
        emit errorOccurred(QString("发送消息体失败: %1").arg(strerror(errno)));
        disconnectFromServer();
        return false;
    }

    return headerSent == static_cast<ssize_t>(sizeof(MessageHeader)) &&
           payloadSent == static_cast<ssize_t>(payloadSize);
}