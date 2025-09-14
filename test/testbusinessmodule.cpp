#include "testbusinessmodule.h"
#include <QRandomGenerator>
#include <QDebug>

TestBusinessModule::TestBusinessModule(BusinessInterface *businessInterface, QObject *parent)
    : QObject(parent)
    , m_businessInterface(businessInterface)
    , m_isSimulationRunning(false)
{
    // 初始化模拟数据
    m_currentData = generateRandomBusinessData();
    
    // 创建模拟定时器
    m_simulationTimer = new QTimer(this);
    connect(m_simulationTimer, &QTimer::timeout, this, &TestBusinessModule::updateSimulationData);
    
    // 连接业务操作请求信号
    connect(m_businessInterface, &BusinessInterface::operationRequested, this, &TestBusinessModule::onOperationRequested);
}

TestBusinessModule::~TestBusinessModule()
{
    stopSimulation();
}

void TestBusinessModule::startSimulation()
{
    if (!m_isSimulationRunning) {
        m_isSimulationRunning = true;
        
        // 初始状态为待机
        m_businessInterface->triggerStateChange(AppState::Standby, m_currentData);
        
        // 启动定时器，每3秒更新一次模拟数据
        m_simulationTimer->start(3000);
    }
}

void TestBusinessModule::stopSimulation()
{
    if (m_isSimulationRunning) {
        m_isSimulationRunning = false;
        m_simulationTimer->stop();
    }
}

void TestBusinessModule::triggerStateChange(AppState state)
{
    // 更新模拟数据
    m_currentData = generateRandomBusinessData();
    
    // 根据状态更新特定数据
    switch (state) {
    case AppState::Standby:
        m_currentData.soc = 0;
        m_currentData.current = 0;
        m_currentData.voltage = 0;
        m_currentData.power = 0;
        m_currentData.chargingTime = 0;
        m_currentData.message = "待机状态，等待充电请求";
        break;
    case AppState::Starting:
        m_currentData.message = "系统启动中，准备充电";
        break;
    case AppState::Charging:
        m_currentData.soc = QRandomGenerator::global()->bounded(20, 80);
        m_currentData.current = QRandomGenerator::global()->bounded(5, 50);
        m_currentData.voltage = 380 + QRandomGenerator::global()->bounded(0, 50);
        m_currentData.power = m_currentData.current * m_currentData.voltage / 1000;
        m_currentData.chargingTime = QRandomGenerator::global()->bounded(5, 60);
        m_currentData.chargedAmount = m_currentData.energy * 1.5; // 假设电价为1.5元/kWh
        m_currentData.message = "充电中，请不要断开连接";
        break;
    case AppState::Charged:
        m_currentData.soc = 100;
        m_currentData.current = 0;
        m_currentData.power = 0;
        m_currentData.chargedAmount = m_currentData.energy * 1.5;
        m_currentData.message = "充电完成，感谢使用";
        break;
    case AppState::Maintenance:
        m_currentData.message = "系统维护中，请稍后再试";
        break;
    }
    
    // 触发状态变化
    m_businessInterface->triggerStateChange(state, m_currentData);
}

void TestBusinessModule::triggerChargingCompletedTest()
{
    // 生成充电完成的数据
    m_currentData.soc = 100;
    m_currentData.current = 0;
    m_currentData.power = 0;
    m_currentData.chargingTime = 60;
    m_currentData.energy = 50;
    m_currentData.chargedAmount = 75;
    m_currentData.message = "充电完成测试";
    
    // 切换到维护状态
    m_businessInterface->triggerStateChange(AppState::Maintenance, m_currentData);
}

void TestBusinessModule::onOperationRequested(const QString &operation, int gunId, const QString &param)
{
    // 处理业务操作请求
    if (operation == "startCharging") {
        m_currentData.gunId = gunId;
        triggerStateChange(AppState::Charging);
    } else if (operation == "stopCharging") {
        triggerStateChange(AppState::Standby);
    } else if (operation == "continueCharging") {
        triggerStateChange(AppState::Charging);
    } else if (operation == "returnToStandby") {
        triggerStateChange(AppState::Standby);
    }
    
    // 记录操作日志
    qDebug() << "TestBusinessModule: Operation requested -" << operation << "Gun ID:" << gunId << "Param:" << param;
}

void TestBusinessModule::updateSimulationData()
{
    if (m_isSimulationRunning) {
        // 只有在充电状态下才更新数据
        if (m_businessInterface->getCurrentState() == AppState::Charging) {
            // 更新充电相关数据
            m_currentData.soc += QRandomGenerator::global()->bounded(1, 5);
            if (m_currentData.soc > 100) {
                m_currentData.soc = 100;
            }
            
            m_currentData.chargingTime += 3; // 每3秒增加3分钟（模拟）
            m_currentData.energy += m_currentData.power * 0.05; // 每3秒增加约0.05小时的电量
            m_currentData.chargedAmount = m_currentData.energy * 1.5;
            
            // 随机波动电流和电压
            m_currentData.current += (QRandomGenerator::global()->bounded(10) - 5) * 0.5;
            m_currentData.voltage += (QRandomGenerator::global()->bounded(10) - 5) * 2;
            
            // 确保数值在合理范围内
            if (m_currentData.current < 1) m_currentData.current = 1;
            if (m_currentData.current > 100) m_currentData.current = 100;
            if (m_currentData.voltage < 200) m_currentData.voltage = 200;
            if (m_currentData.voltage > 500) m_currentData.voltage = 500;
            
            // 更新功率
            m_currentData.power = m_currentData.current * m_currentData.voltage / 1000;
            
            // 更新当前数据，但不主动触发状态变化
            // 状态变化由UI事件触发
        }
    }
}

BusinessData TestBusinessModule::generateRandomBusinessData(int gunId)
{
    BusinessData data;
    data.gunId = gunId;
    data.soc = QRandomGenerator::global()->bounded(0, 101);
    data.current = QRandomGenerator::global()->bounded(0, 100);
    data.voltage = 380 + QRandomGenerator::global()->bounded(0, 50);
    data.power = data.current * data.voltage / 1000;
    data.energy = QRandomGenerator::global()->bounded(0, 100);
    data.chargingTime = QRandomGenerator::global()->bounded(0, 120);
    data.chargedAmount = data.energy * 1.5; // 假设电价为1.5元/kWh
    data.message = "正常运行中";
    
    return data;
}