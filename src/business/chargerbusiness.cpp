#include "chargerbusiness.h"
#include <QTimer>
#include <QDebug>
#include <sys/stat.h>
#include <unistd.h>
#include <QThread>

ChargerBusiness::ChargerBusiness(BusinessInterface *businessInterface, QObject *parent)
    : QObject(parent)
    , m_businessInterface(businessInterface)
    , m_isRunning(false)
    , m_reconnectTimer(nullptr)
{
    m_reconnectAttempts = 0;
    // 创建IPC客户端
    m_ipcClient = new IPCClient(this);
    
    // 连接信号和槽
    connect(m_ipcClient, &IPCClient::connected, this, &ChargerBusiness::onConnected);
    connect(m_ipcClient, &IPCClient::disconnected, this, &ChargerBusiness::onDisconnected);
    connect(m_ipcClient, &IPCClient::statusReceived, this, &ChargerBusiness::onStatusReceived);
    connect(m_ipcClient, &IPCClient::errorOccurred, this, &ChargerBusiness::onErrorOccurred);
    
    // 连接业务操作请求信号
    connect(m_businessInterface, &BusinessInterface::operationRequested, this, &ChargerBusiness::onOperationRequested);
    
    // 创建重连定时器
    m_reconnectTimer = new QTimer(this);
    m_reconnectTimer->setInterval(1000); // 初始每1秒尝试重连一次，加快重连速度
    m_reconnectAttempts = 0;
    
    // 连接定时器的timeout信号，使用Qt::DirectConnection确保在同一线程中执行
    connect(m_reconnectTimer, &QTimer::timeout, this, &ChargerBusiness::attemptReconnect, Qt::DirectConnection);
    qInfo() << "重连定时器信号槽连接完成，使用attemptReconnect()方法";
}

ChargerBusiness::~ChargerBusiness()
{
    stop();
}

bool ChargerBusiness::initialize()
{
    // 初始化业务接口
    if (!m_businessInterface) {
        qCritical() << "业务接口未初始化";
        return false;
    }
    
    return true;
}

void ChargerBusiness::start()
{
    if (!m_isRunning) {
        m_isRunning = true;
        
        // 明确设置初始状态为维护状态，确保UI不会黑屏
        qInfo() << "设置初始状态为维护状态";
        BusinessData maintenanceData;
        maintenanceData.message = "系统初始化中，等待连接";
        
        if (m_businessInterface) {
            m_businessInterface->triggerStateChange(AppState::Maintenance, maintenanceData);
            qInfo() << "已触发初始状态变化到维护状态";
        }
        
        // 尝试连接到测试进程
        if (!m_ipcClient->connectToServer()) {
            qWarning() << "连接测试进程失败，将持续尝试重连";
            // 启动重连定时器
            m_reconnectTimer->start();
        }
    }
}

void ChargerBusiness::stop()
{
    if (m_isRunning) {
        m_isRunning = false;
        
        // 停止重连定时器
        if (m_reconnectTimer) {
            m_reconnectTimer->stop();
        }
        
        // 断开与测试进程的连接
        m_ipcClient->disconnectFromServer();
    }
}

void ChargerBusiness::onConnected()
{
    qInfo() << "已连接到测试进程";
    
    // 停止重连定时器
    if (m_reconnectTimer) {
        m_reconnectTimer->stop();
        qInfo() << "停止重连定时器";
    }
    
    // 重置重连尝试次数和间隔
    m_reconnectAttempts = 0;
    if (m_reconnectTimer) {
        m_reconnectTimer->setInterval(2000);
    }
    qInfo() << "重置重连参数: 尝试次数=0, 间隔=2000ms";
    
    // 确保businessInterface有效
    if (m_businessInterface) {
        // 无论当前是什么状态，连接成功后都强制切换到待机状态
        // 这确保即使测试进程没有立即发送状态，UI也能正确显示
        qInfo() << "连接成功，从当前状态" << static_cast<int>(m_businessInterface->getCurrentState()) << "切换到待机状态";
        BusinessData standbyData;
        standbyData.message = "待机状态，等待充电请求";
        
        // 为了确保UI能显示内容，使用BusinessData的正确成员设置模拟数据
        standbyData.voltage = 0.0;
        standbyData.current = 0.0;
        standbyData.power = 0.0;
        standbyData.soc = 0.0;
        standbyData.gunId = 1;
        
        m_businessInterface->triggerStateChange(AppState::Standby, standbyData);
    } else {
        qWarning() << "业务接口无效，无法切换到待机状态";
    }
}

void ChargerBusiness::onDisconnected()
{
    qInfo() << "=======================================";
    qInfo() << "onDisconnected()方法被调用";
    qInfo() << "=======================================";
    qInfo() << "=======================================";
    
    // 连接断开时，先切换到维护状态
    qInfo() << "切换到维护状态";
    BusinessData maintenanceData;
    maintenanceData.message = "连接已断开，系统进入维护状态";
    
    // 确保触发状态变化信号
    if (m_businessInterface) {
        m_businessInterface->triggerStateChange(AppState::Maintenance, maintenanceData);
        qInfo() << "已触发状态变化到维护状态";
    } else {
        qWarning() << "警告：m_businessInterface为空，无法触发状态变化";
    }
    
    // 维护状态切换完成后，启动自动重连机制
    qInfo() << "检查自动重连条件：";
    qInfo() << "- m_isRunning=" << m_isRunning;
    qInfo() << "- m_reconnectTimer=" << (m_reconnectTimer ? "有效" : "无效");
    qInfo() << "- m_ipcClient=" << (m_ipcClient ? "有效" : "无效");
    
    // 确保所有必要的对象都有效
    if (!m_isRunning) {
        qWarning() << "未能启动自动重连机制：服务未运行";
        return;
    }
    
    if (!m_reconnectTimer) {
        qWarning() << "未能启动自动重连机制：重连定时器为空";
        return;
    }
    
    if (!m_ipcClient) {
        qWarning() << "未能启动自动重连机制：IPC客户端为空";
        return;
    }
    
    // 所有条件都满足，开始重连尝试
    qInfo() << "所有条件都满足，开始执行重连逻辑";
    
    // 重置重连参数
    m_reconnectAttempts = 0;
    m_reconnectTimer->setInterval(1000);
    qInfo() << "已重置重连参数：尝试次数=0, 间隔=1000ms";
    
    // 立即执行重连尝试（不依赖定时器）
    qInfo() << "直接执行重连逻辑，不依赖定时器";
    
    // 检查并清理套接字文件
    struct stat socketStat;
    if (stat("/tmp/charger_status_socket", &socketStat) == 0) {
        qWarning() << "检测到残留的套接字文件，尝试清理...";
        unlink("/tmp/charger_status_socket");
        qInfo() << "已清理残留的套接字文件";
    } else {
        qInfo() << "套接字文件不存在，服务器可能尚未启动";
    }
    
    // 尝试连接
    qInfo() << "执行connectToServer()";
    bool connected = m_ipcClient->connectToServer();
    qInfo() << "连接结果: " << (connected ? "成功" : "失败");
    
    if (connected) {
        qInfo() << "重连成功";
        m_reconnectAttempts = 0;
        qInfo() << "已重置重连尝试次数";
    } else {
        qWarning() << "重连失败，将在1秒后再次尝试";
        
        // 设置定时器进行后续重连尝试
        m_reconnectTimer->stop();
        qInfo() << "已停止重连定时器";
        
        // 确保信号槽连接正确
        if (!connect(m_reconnectTimer, &QTimer::timeout, this, &ChargerBusiness::attemptReconnect, Qt::DirectConnection)) {
            qWarning() << "警告：重连定时器信号槽连接失败！";
        } else {
            qInfo() << "确认重连定时器信号槽连接成功";
        }
        
        m_reconnectTimer->start();
        qInfo() << "重连定时器已启动，间隔=" << m_reconnectTimer->interval() << "ms";
        qInfo() << "重连定时器状态: 活动=" << m_reconnectTimer->isActive();
    }
    
    // 添加一个单触发定时器进行额外的重连尝试
    qInfo() << "设置1秒后通过单触发定时器再次尝试重连";
    QTimer::singleShot(1000, this, [this]() {
        qInfo() << "单触发定时器触发，执行重连尝试";
        attemptReconnect();
    });
    
    qInfo() << "onDisconnected()方法执行完成";
    qInfo() << "=======================================";
}

void ChargerBusiness::onStatusReceived(const StatusMessage &status) {    // 添加详细调试信息，确认状态消息被正确接收    qDebug() << "ChargerBusiness: 接收到状态更新消息 - 充电枪ID: " << status.gunId             << ", 状态: " << stateToString(status.state)             << ", 电量: " << status.batteryLevel << "%"             << ", 电流: " << status.current << "A"             << ", 电压: " << status.voltage << "V"             << ", 充电时间: " << status.chargingTime << "分钟";    
    // 使用convertToBusinessData方法将StatusMessage转换为BusinessData    BusinessData businessData = convertToBusinessData(status);    
    // 发送状态变化信号 - 修复：使用businessInterface调用triggerStateChange    qDebug() << "ChargerBusiness: 即将通过businessInterface触发triggerStateChange，当前状态: " << static_cast<int>(status.state);    if (m_businessInterface) {        m_businessInterface->triggerStateChange(status.state, businessData);        qDebug() << "ChargerBusiness: 通过businessInterface触发triggerStateChange成功，状态: " << static_cast<int>(status.state);    } else {        qWarning() << "ChargerBusiness: m_businessInterface为空，无法触发状态变化！";    }    
    // 发送业务数据更新信号 - 直接使用BusinessInterface的信号    if (m_businessInterface) {        emit m_businessInterface->businessDataUpdated(businessData);    }    
}

// 添加一个辅助函数，将AppState转换为字符串以便调试
QString ChargerBusiness::stateToString(AppState state) {
    switch (state) {
    case AppState::Standby:     return "Standby";
    case AppState::Starting:    return "Starting";
    case AppState::Charging:    return "Charging";
    case AppState::Charged:     return "Charged";
    case AppState::Maintenance: return "Maintenance";
    default:                    return "Unknown";
    }
}

void ChargerBusiness::onErrorOccurred(const QString &errorMsg)
{
    qWarning() << "IPC错误: " << errorMsg;
    
    // 连接相关的错误
    if (errorMsg.contains("连接失败") || errorMsg.contains("连接已关闭") || errorMsg.contains("读取数据错误") || 
        errorMsg.contains("No such file or directory") || errorMsg.contains("Connection refused") ||
        errorMsg.contains("套接字文件不存在")) {
        
        // 检查当前是否已经是维护状态，如果不是则切换
        if (m_businessInterface && m_businessInterface->getCurrentState() != AppState::Maintenance) {
            qInfo() << "连接错误";
            qInfo() << "切换到维护状态";
            
            // 切换到维护状态
            BusinessData maintenanceData;
            maintenanceData.message = QString("连接错误: %1，系统进入维护状态").arg(errorMsg);
            m_businessInterface->triggerStateChange(AppState::Maintenance, maintenanceData);
        }
        
        // 维护状态切换完成后，确保自动重连机制已启动
        if (m_isRunning && !m_reconnectTimer->isActive()) {
            qInfo() << "启动自动重连机制";
            
            // 根据错误类型动态调整重连间隔
            if (errorMsg.contains("No such file or directory")) {
                // 服务器可能尚未启动，使用较长间隔
                m_reconnectTimer->setInterval(3000);
            } else if (errorMsg.contains("Connection refused")) {
                // 服务器拒绝连接，可能是过载，使用中等间隔
                m_reconnectTimer->setInterval(2000);
            } else {
                // 其他错误使用默认间隔
                m_reconnectTimer->setInterval(1500);
            }
            
            m_reconnectTimer->start();
        }
    }
}

void ChargerBusiness::attemptReconnect()
{
    qInfo() << "=======================================";
    qInfo() << "attemptReconnect()方法被调用";
    qInfo() << "=======================================";
    
    // 检查所有必要的对象是否有效
    if (!m_isRunning) {
        qWarning() << "跳过重连尝试：服务未运行";
        return;
    }
    
    if (!m_ipcClient) {
        qWarning() << "跳过重连尝试：IPC客户端为空";
        return;
    }
    
    if (m_ipcClient->isConnected()) {
        qInfo() << "跳过重连尝试：已经连接";
        return;
    }
    
    // 增加重连尝试次数
    m_reconnectAttempts++;
    qInfo() << QString("尝试重新连接测试进程... (第 %1 次尝试)").arg(m_reconnectAttempts);
    
    // 连接前先检查并清理可能残留的套接字文件
    struct stat socketStat;
    if (stat("/tmp/charger_status_socket", &socketStat) == 0) {
        qWarning() << "检测到残留的套接字文件，尝试清理...";
        unlink("/tmp/charger_status_socket");
        qInfo() << "已清理残留的套接字文件";
    } else {
        qInfo() << "套接字文件不存在，服务器可能尚未启动";
    }
    
    // 动态调整重连间隔
    if (m_reconnectTimer && m_reconnectAttempts > 5 && m_reconnectTimer->interval() != 2000) {
        m_reconnectTimer->setInterval(2000);
        qInfo() << "调整重连间隔为2秒";
    }
    
    // 尝试连接
    qInfo() << "执行connectToServer()";
    bool connected = m_ipcClient->connectToServer();
    qInfo() << "连接结果: " << (connected ? "成功" : "失败");
    
    if (connected) {
        qInfo() << "重连成功！";
        m_reconnectAttempts = 0;
        
        // 停止重连定时器
        if (m_reconnectTimer) {
            m_reconnectTimer->stop();
            qInfo() << "重连成功，已停止重连定时器";
        }
        
        // 移除直接状态切换，由onConnected信号处理状态切换
        qInfo() << "重连成功，等待onConnected信号处理状态切换";
    } else {
        qWarning() << "重连失败";
        qInfo() << "当前运行状态: m_isRunning=" << m_isRunning;
        qInfo() << "IPC客户端状态: isConnected=" << m_ipcClient->isConnected();
        qInfo() << "将在" << (m_reconnectTimer ? QString::number(m_reconnectTimer->interval()) : "未设置") << "ms后再次尝试";
    }
    
    qInfo() << "attemptReconnect()方法执行完成";
    qInfo() << "=======================================";
}

void ChargerBusiness::resetIPCConnection()
{
    qInfo() << "重置IPC连接开始";
    
    // 先切换到维护状态
    if (m_businessInterface && m_businessInterface->getCurrentState() != AppState::Maintenance) {
        qInfo() << "切换到维护状态以进行连接重置";
        BusinessData maintenanceData;
        maintenanceData.message = "系统正在重置连接，请稍候...";
        m_businessInterface->triggerStateChange(AppState::Maintenance, maintenanceData);
    } else {
        qWarning() << "业务接口无效，无法切换到维护状态";
    }
    
    // 停止重连定时器
    if (m_reconnectTimer) {
        m_reconnectTimer->stop();
    }
    
    // 断开当前连接
    m_ipcClient->disconnectFromServer();
    
    // 重置重连参数
    m_reconnectAttempts = 0;
    if (m_reconnectTimer) {
        m_reconnectTimer->setInterval(2000);
    }
    
    // 等待一小段时间，确保连接完全断开
    QThread::sleep(1);
    
    // 清理可能残留的套接字文件
    struct stat socketStat;
    if (stat("/tmp/charger_status_socket", &socketStat) == 0) {
        qWarning() << "检测到残留的套接字文件，尝试清理...";
        unlink("/tmp/charger_status_socket");
    }
    
    // 立即尝试第一次连接，而不是等待定时器
    qInfo() << "开始尝试重新连接测试进程";
    bool connected = m_ipcClient->connectToServer();
    
    if (!connected) {
        // 如果第一次连接失败，启动重连定时器
        qWarning() << "首次重连失败，启动重连定时器";
        if (m_reconnectTimer) {
            m_reconnectTimer->start();
        }
    }
    
    qInfo() << "IPC连接重置完成";
}

void ChargerBusiness::onOperationRequested(const QString &operation, int gunId, const QString &param)
{
    qInfo() << "接收到业务操作请求: " << operation << "，枪ID: " << gunId << "，参数: " << param;
    
    // 这里可以根据需要实现各种业务操作
    // 例如开始充电、停止充电、查询状态等
    
    // 目前我们只是记录日志，因为实际的操作由测试进程控制
}



BusinessData ChargerBusiness::convertToBusinessData(const StatusMessage &status)
{
    BusinessData data;
    
    // 填充业务数据
    data.soc = status.batteryLevel;
    data.current = status.current;
    data.voltage = status.voltage;
    data.power = status.current * status.voltage / 1000.0;  // 转换为kW
    data.chargingTime = status.chargingTime;
    data.gunId = status.gunId;
    
    // 根据状态设置消息
    switch (status.state) {
    case AppState::Standby:
        data.message = "待机状态，等待充电请求";
        break;
    case AppState::Starting:
        data.message = "系统启动中，准备充电";
        break;
    case AppState::Charging:
        data.message = "充电中，请不要断开连接";
        data.energy = data.power * status.chargingTime / 60.0;  // 计算能量
        data.chargedAmount = data.energy * 1.5;  // 假设电价为1.5元/kWh
        break;
    case AppState::Charged:
        data.message = "充电完成，感谢使用";
        data.energy = data.power * status.chargingTime / 60.0;
        data.chargedAmount = data.energy * 1.5;
        break;
    case AppState::Maintenance:
        data.message = "系统维护中，请稍后再试";
        break;
    }
    
    return data;
}