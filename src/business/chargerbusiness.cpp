#include "chargerbusiness.h"
#include <QDebug>
#include <QTimer>

ChargerBusiness::ChargerBusiness(BusinessInterface *businessInterface, QObject *parent)
    : QObject(parent)
    , m_businessInterface(businessInterface)
    , m_isRunning(false)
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
        
        // 尝试连接到测试进程
        if (!m_ipcClient->connectToServer()) {
            qWarning() << "连接测试进程失败，将在稍后重试";
            
            // 设置定时器，稍后重试连接
            QTimer::singleShot(2000, this, [this]() {
                if (m_isRunning) {
                    m_ipcClient->connectToServer();
                }
            });
        }
    }
}

void ChargerBusiness::stop()
{
    if (m_isRunning) {
        m_isRunning = false;
        
        // 断开与测试进程的连接
        m_ipcClient->disconnectFromServer();
    }
}

void ChargerBusiness::onConnected()
{
    qInfo() << "已连接到测试进程";
}

void ChargerBusiness::onDisconnected()
{
    qInfo() << "与测试进程断开连接";
    
    // 如果业务逻辑仍在运行，尝试重新连接
    if (m_isRunning) {
        qInfo() << "尝试重新连接测试进程";
        QTimer::singleShot(2000, this, [this]() {
            if (m_isRunning) {
                m_ipcClient->connectToServer();
            }
        });
    }
}

void ChargerBusiness::onStatusReceived(const StatusMessage &status)
{
    // 转换状态信息
    AppState appState = convertToAppState(status.state);
    BusinessData businessData = convertToBusinessData(status);
    
    // 触发状态变化
    m_businessInterface->triggerStateChange(appState, businessData);
}

void ChargerBusiness::onErrorOccurred(const QString &errorMsg)
{
    qWarning() << "IPC错误: " << errorMsg;
}

void ChargerBusiness::onOperationRequested(const QString &operation, int gunId, const QString &param)
{
    qInfo() << "接收到业务操作请求: " << operation << "，枪ID: " << gunId << "，参数: " << param;
    
    // 这里可以根据需要实现各种业务操作
    // 例如开始充电、停止充电、查询状态等
    
    // 目前我们只是记录日志，因为实际的操作由测试进程控制
}

AppState ChargerBusiness::convertToAppState(ChargeState state)
{
    // 根据ChargeState枚举值转换为AppState枚举值
    switch (state) {
    case ChargeState::STANDBY:
        return AppState::Standby;
    case ChargeState::STARTING:
        return AppState::Starting;
    case ChargeState::CHARGING:
        return AppState::Charging;
    case ChargeState::CHARGED:
        return AppState::Charged;
    case ChargeState::MAINTENANCE:
        return AppState::Maintenance;
    default:
        return AppState::Standby;
    }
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
    case ChargeState::STANDBY:
        data.message = "待机状态，等待充电请求";
        break;
    case ChargeState::STARTING:
        data.message = "系统启动中，准备充电";
        break;
    case ChargeState::CHARGING:
        data.message = "充电中，请不要断开连接";
        data.energy = data.power * status.chargingTime / 60.0;  // 计算能量
        data.chargedAmount = data.energy * 1.5;  // 假设电价为1.5元/kWh
        break;
    case ChargeState::CHARGED:
        data.message = "充电完成，感谢使用";
        data.energy = data.power * status.chargingTime / 60.0;
        data.chargedAmount = data.energy * 1.5;
        break;
    case ChargeState::MAINTENANCE:
        data.message = "系统维护中，请稍后再试";
        break;
    }
    
    return data;
}