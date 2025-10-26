#include "chargerbusiness.h"
#include <QTimer>
#include <sys/stat.h>
#include <unistd.h>
#include <QThread>
#include "../infrastructure/logging/logmacros.h"

ChargerBusiness::ChargerBusiness(BusinessInterface *businessInterface, QObject *parent)
    : QObject(parent)
    , m_businessInterface(businessInterface)
    , m_isRunning(false)
{
    // 创建IPC客户端
    m_ipcClient = new IPCClient(this);

    // 配置IPCClient的自动重连参数
    m_ipcClient->setAutoReconnectEnabled(true);
    m_ipcClient->setReconnectInterval(3000);  // 3秒间隔
    m_ipcClient->setMaxReconnectAttempts(10); // 最大10次重连尝试

    // 连接信号和槽
    connect(m_ipcClient, &IPCClient::connected, this, &ChargerBusiness::onConnected);
    connect(m_ipcClient, &IPCClient::disconnected, this, &ChargerBusiness::onDisconnected);
    connect(m_ipcClient, &IPCClient::statusReceived, this, &ChargerBusiness::onStatusReceived);
    connect(m_ipcClient, &IPCClient::errorOccurred, this, &ChargerBusiness::onErrorOccurred);

    // 连接业务操作请求信号，添加类型转换
    connect(m_businessInterface, &BusinessInterface::operationRequested, this, &ChargerBusiness::onOperationRequested);

    // 不再需要ChargerBusiness自己的重连定时器，统一使用IPCClient的重连机制
    LOG_I("ChargerBusiness: 已配置IPCClient自动重连功能");
}

ChargerBusiness::~ChargerBusiness()
{
    stop();
}

bool ChargerBusiness::initialize()
{
    // 初始化业务接口
    if (!m_businessInterface) {
        LOG_E("业务接口未初始化");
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
        maintenanceData.message = QStringLiteral("系统维护中...");
        m_businessInterface->triggerStateChange(AppState::Maintenance, maintenanceData);

        // 尝试连接到测试进程
        if (!m_ipcClient->connectToServer()) {
            LOG_W("连接测试进程失败，将使用IPCClient的自动重连功能");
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
    LOG_I("已连接到测试进程");

    // 确保businessInterface有效
    if (m_businessInterface) {
        // 无论当前是什么状态，连接成功后都强制切换到待机状态
        LOG_I("连接成功，从当前状态 %d 切换到待机状态", static_cast<int>(m_businessInterface->getCurrentState()));

        // 初始化两个充电枪，设置为断开连接状态（而不是离线状态）
        BusinessData standbyData;
        standbyData.message = QStringLiteral("待机状态，等待充电请求");
        standbyData.voltage = 0.0;
        standbyData.current = 0.0;
        standbyData.power = 0.0;
        standbyData.soc = 0.0;

        // 设置充电枪1为断开连接状态
        standbyData.gunId = 1;
        standbyData.gunState = ChargerDataTypes::GunState::DISCONNECTED;
        m_businessInterface->triggerStateChange(AppState::Standby, standbyData);

        // 设置充电枪2为断开连接状态
        standbyData.gunId = 2;
        standbyData.gunState = ChargerDataTypes::GunState::DISCONNECTED;
        m_businessInterface->triggerStateChange(AppState::Standby, standbyData);
    }
}

void ChargerBusiness::onDisconnected()
{
    LOG_I("=======================================");
    LOG_I("检测到与测试进程的连接已断开");
    LOG_I("=======================================");

    // 连接断开时，切换到维护状态
    LOG_I("切换到维护状态");
    BusinessData maintenanceData;
    maintenanceData.message = QStringLiteral("连接已断开，系统进入维护状态");

    // 确保触发状态变化信号时UI组件有效
    if (m_businessInterface) {
        m_businessInterface->triggerStateChange(AppState::Maintenance, maintenanceData);
        LOG_I("已触发状态变化到维护状态");
    }

    LOG_I("IPCClient自动重连机制已启动");
}

void ChargerBusiness::onStatusReceived(const StatusMessage &status)
{
    LOG_D("ChargerBusiness: 接收到状态消息 - 充电枪ID: %d, 状态: %d, 电池电量: %.2f%%, 电流: %.2fA, 电压: %.2fV, 充电时间: %d分钟",
         status.gunId, static_cast<int>(status.state), status.batteryLevel, status.current, status.voltage, status.chargingTime);

    // 转换状态消息为业务数据
    BusinessData businessData = convertToBusinessData(status);

    // 触发状态变化
    AppState appState = static_cast<AppState>(status.state);
    m_businessInterface->triggerStateChange(appState, businessData);
}

void ChargerBusiness::onErrorOccurred(const QString &errorMsg)
{
    LOG_W("IPC错误: %s", qPrintable(errorMsg));

    // 连接相关的错误
    if (errorMsg.contains("连接失败") || errorMsg.contains("连接已关闭") || errorMsg.contains("读取数据错误") ||
        errorMsg.contains("No such file or directory") || errorMsg.contains("Connection refused") ||
        errorMsg.contains("套接字文件不存在")) {

        // 检查当前是否已经是维护状态，如果不是则切换
        if (m_businessInterface->getCurrentState() != AppState::Maintenance) {
            LOG_I("连接错误");
            LOG_I("切换到维护状态");

            // 切换到维护状态
            BusinessData maintenanceData;
            maintenanceData.message = QString("连接错误: %1，系统进入维护状态").arg(errorMsg);
            m_businessInterface->triggerStateChange(AppState::Maintenance, maintenanceData);
        }

        // 确保IPCClient的自动重连功能已启用
        if (m_isRunning && !m_ipcClient->autoReconnectEnabled()) {
            LOG_I("启用IPCClient自动重连机制");
            m_ipcClient->setAutoReconnectEnabled(true);
        }
    }
}

// 删除ChargerBusiness自己的attemptReconnect方法，统一使用IPCClient的重连机制

void ChargerBusiness::resetIPCConnection()
{
    LOG_I("重置IPC连接开始");

    // 先切换到维护状态
    if (m_businessInterface->getCurrentState() != AppState::Maintenance) {
        LOG_I("切换到维护状态以进行连接重置");
        BusinessData maintenanceData;
        maintenanceData.message = QStringLiteral("系统正在重置连接，请稍候...");
        m_businessInterface->triggerStateChange(AppState::Maintenance, maintenanceData);
    }

    // 断开当前连接
    m_ipcClient->disconnectFromServer();

    // 等待一小段时间，确保连接完全断开
    QThread::sleep(1);

    // 立即尝试第一次连接
    LOG_I("开始尝试重新连接测试进程");
    m_ipcClient->connectToServer();

    LOG_I("IPC连接重置完成");
}

void ChargerBusiness::onOperationRequested(const QString &operation, int gunId, const QString &param)
{
    LOG_I("接收到业务操作请求: %s，枪ID: %d，参数: %s", qPrintable(operation), gunId, qPrintable(param));

    // 这里可以根据需要实现各种业务操作
    // 例如开始充电、停止充电、查询状态等

    // 目前我们只是记录日志，因为实际的操作由测试进程控制
}



BusinessData ChargerBusiness::convertToBusinessData(const StatusMessage &status)
{
    LOG_D("ChargerBusiness: 开始转换状态消息到业务数据");
    BusinessData data;

    // 填充业务数据
    data.soc = status.batteryLevel;
    data.current = status.current;
    data.voltage = status.voltage;
    data.power = status.current * status.voltage / 1000.0;  // 转换为kW
    data.chargingTime = status.chargingTime;
    data.gunId = status.gunId;
    
    LOG_D("ChargerBusiness: 转换数据 - 充电枪ID: %d, 电量: %.2f%%, 电流: %.2fA, 电压: %.2fV", 
             data.gunId, data.soc, data.current, data.voltage);
              
    // 将接收到的int类型gunState转换回ChargerDataTypes::GunState枚举类型
    // 使用switch语句确保所有状态都正确处理
    int gunStateValue = status.gunState;
    switch(static_cast<ChargerDataTypes::GunState>(gunStateValue)) {
    case ChargerDataTypes::GunState::OFFLINE:
    case ChargerDataTypes::GunState::DISCONNECTED:
    case ChargerDataTypes::GunState::CONNECTED:
    case ChargerDataTypes::GunState::CHARGING:
    case ChargerDataTypes::GunState::CHARGED:
    case ChargerDataTypes::GunState::UNRETURNED:
        // 有效状态，执行转换
        data.gunState = static_cast<ChargerDataTypes::GunState>(gunStateValue);
        LOG_D("ChargerBusiness: 转换充电枪状态成功 - 原状态值: %d, 转换后状态: %d", 
                 gunStateValue, static_cast<int>(data.gunState));
        break;
    default:
        // 如果值不在有效范围内，默认为离线状态
        LOG_W("ChargerBusiness: 接收到无效的gunState值: %d，将使用默认值OFFLINE", gunStateValue);
        data.gunState = ChargerDataTypes::GunState::OFFLINE;
        break;
    }

    // 根据状态设置消息
    LOG_D("ChargerBusiness: 应用状态: %d", static_cast<int>(status.state));
    AppState appState = static_cast<AppState>(status.state);
    switch (appState) {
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
        LOG_D("ChargerBusiness: 充电中 - 功率: %.2fkW, 充电时间: %d分钟, 能量: %.2fkWh, 金额: %.2f元", 
                 data.power, data.chargingTime, data.energy, data.chargedAmount);
        break;
    case AppState::Charged:
        data.message = "充电完成，感谢使用";
        data.energy = data.power * status.chargingTime / 60.0;
        data.chargedAmount = data.energy * 1.5;
        LOG_D("ChargerBusiness: 充电完成 - 总能量: %.2fkWh, 总金额: %.2f元", 
                 data.energy, data.chargedAmount);
        break;
    case AppState::Maintenance:
        data.message = "系统维护中，请稍后再试";
        break;
    default:
        LOG_W("ChargerBusiness: 接收到未知的应用状态: %d", static_cast<int>(status.state));
        data.message = "系统运行中";
        break;
    }

    LOG_D("ChargerBusiness: 状态消息转换完成，返回业务数据");
    return data;
}