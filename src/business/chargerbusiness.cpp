#include "chargerbusiness.h"
#include <QDebug>
#include <QTimer>

ChargerBusiness::ChargerBusiness(BusinessInterface *businessInterface, QObject *parent)
    : QObject(parent)
    , m_businessInterface(businessInterface)
    , m_isRunning(false)
    , m_reconnectTimer(nullptr)
{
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
    m_reconnectTimer->setInterval(2000); // 每2秒尝试重连一次
    connect(m_reconnectTimer, &QTimer::timeout, this, [this]() {
        if (m_isRunning && !m_ipcClient->isConnected()) {
            qInfo() << "尝试重新连接测试进程...";
            m_ipcClient->connectToServer();
        }
    });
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
        
        // 初始状态为维护状态
        BusinessData maintenanceData;
        m_businessInterface->triggerStateChange(AppState::Maintenance, maintenanceData);
        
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
    }
    
    // 连接成功后，如果当前状态是维护状态，发送待机状态
    // 这确保即使测试进程没有立即发送状态，UI也能正确显示
    if (m_businessInterface->getCurrentState() == AppState::Maintenance) {
        qInfo() << "连接成功，从维护状态切换到待机状态";
        BusinessData standbyData;
        standbyData.message = "待机状态，等待充电请求";
        m_businessInterface->triggerStateChange(AppState::Standby, standbyData);
    }
}

void ChargerBusiness::onDisconnected()
{
    qInfo() << "与测试进程断开连接";
    
    // 连接断开时，先切换到维护状态
    qInfo() << "切换到维护状态";
    BusinessData maintenanceData;
    maintenanceData.message = "连接已断开，系统进入维护状态";
    m_businessInterface->triggerStateChange(AppState::Maintenance, maintenanceData);
    
    // 维护状态切换完成后，再启动自动重连机制
    if (m_isRunning) {
        qInfo() << "启动自动重连机制";
        m_reconnectTimer->start();
    }
}

void ChargerBusiness::onStatusReceived(const StatusMessage &status)
{
    // 现在status.state已经是AppState类型，不需要转换
    AppState appState = status.state;
    BusinessData businessData = convertToBusinessData(status);
    
    // 触发状态变化
    m_businessInterface->triggerStateChange(appState, businessData);
}

void ChargerBusiness::onErrorOccurred(const QString &errorMsg)
{
    qWarning() << "IPC错误: " << errorMsg;
    
    // 如果是连接相关的错误，先切换到维护状态
    if (errorMsg.contains("连接失败") || errorMsg.contains("连接已关闭") || errorMsg.contains("读取数据错误")) {
        qInfo() << "连接错误";
        qInfo() << "切换到维护状态";
        
        // 切换到维护状态
        BusinessData maintenanceData;
        maintenanceData.message = QString("连接错误: %1，系统进入维护状态").arg(errorMsg);
        m_businessInterface->triggerStateChange(AppState::Maintenance, maintenanceData);
        
        // 维护状态切换完成后，再启动自动重连机制
        if (m_isRunning) {
            qInfo() << "启动自动重连机制";
            m_reconnectTimer->start();
        }
    }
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