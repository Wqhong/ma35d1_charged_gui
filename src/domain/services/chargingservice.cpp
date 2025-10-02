#include "chargingservice.h"
#include "../../log/logmanager.h"
#include <stdexcept>

ChargingService::ChargingService(QObject *parent) 
    : QObject(parent),
      m_isRunning(false)
{
    LOG_INFO("创建充电服务");
}

ChargingService::~ChargingService()
{
    stop();
    LOG_INFO("销毁充电服务");
}

bool ChargingService::initialize(int gunCount)
{
    if (gunCount <= 0 || gunCount > 10) {
        LOG_ERROR("无效的充电枪数量: %d", gunCount);
        return false;
    }
    
    try {
        // 清理现有资源
        m_guns.clear();
        m_activeSessions.clear();
        
        // 创建充电枪
        for (int i = 1; i <= gunCount; ++i) {
            auto gun = std::make_shared<ChargingGun>(i);
            m_guns[i] = gun;
            LOG_INFO("初始化充电枪: ID=%d", i);
        }
        
        m_isRunning = true;
        LOG_INFO("充电服务初始化成功，共初始化 %d 个充电枪", gunCount);
        return true;
    } catch (const std::exception &e) {
        LOG_ERROR("充电服务初始化失败: %s", e.what());
        m_isRunning = false;
        return false;
    }
}

void ChargingService::start()
{
    if (!m_isRunning) {
        LOG_WARNING("充电服务尚未初始化，无法启动");
        return;
    }
    
    LOG_INFO("启动充电服务");
    // 在这里可以添加服务启动时需要执行的初始化操作
    
    // 更新所有充电枪为待机状态
    for (auto &[id, gun] : m_guns) {
        gun->setState(ChargerDataTypes::GunState::STANDBY);
        updateAppState(id, AppState::Standby);
    }
}

void ChargingService::stop()
{
    if (!m_isRunning) {
        return;
    }
    
    LOG_INFO("停止充电服务");
    
    // 停止所有活跃会话
    for (auto &[id, session] : m_activeSessions) {
        if (session->isActive()) {
            session->stop();
            LOG_INFO("停止充电会话: 枪ID=%d", id);
        }
    }
    
    // 重置所有充电枪
    resetAll();
    
    m_isRunning = false;
}

ChargingGunPtr ChargingService::getGun(int gunId) const
{
    auto it = m_guns.find(gunId);
    if (it != m_guns.end()) {
        return it->second;
    }
    
    LOG_WARNING("找不到充电枪: ID=%d", gunId);
    return nullptr;
}

ChargingSessionPtr ChargingService::getSession(int gunId) const
{
    auto it = m_activeSessions.find(gunId);
    if (it != m_activeSessions.end()) {
        return it->second;
    }
    
    LOG_WARNING("找不到充电会话: 枪ID=%d", gunId);
    return nullptr;
}

void ChargingService::processStatusUpdate(const StatusMessage &status)
{
    if (!m_isRunning) {
        LOG_WARNING("充电服务未运行，忽略状态更新");
        return;
    }
    
    int gunId = status.gunId;
    auto gun = getGun(gunId);
    
    if (!gun) {
        LOG_WARNING("无法处理状态更新: 无效的充电枪ID=%d", gunId);
        return;
    }
    
    // 更新充电枪状态
    ChargerDataTypes::GunState newState = static_cast<ChargerDataTypes::GunState>(status.gunState);
    gun->setState(newState);
    
    // 发送充电枪状态变化信号
    emit gunStateChanged(gunId, newState);
    
    // 处理充电会话
    auto session = getSession(gunId);
    
    if (newState == ChargerDataTypes::GunState::CHARGING) {
        // 如果当前状态是充电，但没有活跃会话，则创建会话
        if (!session || !session->isActive()) {
            session = createSession(gun);
            if (session) {
                session->start();
                m_activeSessions[gunId] = session;
                updateAppState(gunId, AppState::Charging);
            }
        }
        
        // 更新会话数据
        if (session && session->isActive()) {
            session->updateData(status.current, status.voltage, status.batteryLevel);
            
            // 发送状态变化信号
            BusinessData data = convertToBusinessData(session);
            emit stateChanged(AppState::Charging, data);
        }
    } else if (newState == ChargerDataTypes::GunState::CHARGING_COMPLETED) {
        // 充电完成，停止会话
        if (session && session->isActive()) {
            session->stop();
            
            // 发送状态变化信号
            BusinessData data = convertToBusinessData(session);
            emit stateChanged(AppState::ChargingCompleted, data);
            
            // 从活跃会话中移除
            m_activeSessions.erase(gunId);
        }
    } else if (newState == ChargerDataTypes::GunState::STANDBY) {
        // 待机状态
        if (session && session->isActive()) {
            session->stop();
            m_activeSessions.erase(gunId);
        }
        
        updateAppState(gunId, AppState::Standby);
    } else if (newState == ChargerDataTypes::GunState::FAULT) {
        // 故障状态
        if (session && session->isActive()) {
            session->stop();
            m_activeSessions.erase(gunId);
        }
        
        updateAppState(gunId, AppState::Maintenance);
    }
    
    LOG_DEBUG("处理充电枪 %d 状态更新: 新状态=%d, 电流=%.2fA, 电压=%.2fV, 电量=%.2f%%",
              gunId, newState, status.current, status.voltage, status.batteryLevel);
}

bool ChargingService::attemptStartCharging(int gunId)
{
    if (!m_isRunning) {
        LOG_WARNING("充电服务未运行，无法启动充电");
        return false;
    }
    
    auto gun = getGun(gunId);
    
    if (!gun) {
        LOG_WARNING("无法启动充电: 无效的充电枪ID=%d", gunId);
        return false;
    }
    
    // 检查充电枪是否可用
    if (!gun->isAvailable()) {
        LOG_ERROR("充电枪 %d 不可用，无法启动充电", gunId);
        return false;
    }
    
    // 检查是否已有活跃会话
    auto session = getSession(gunId);
    if (session && session->isActive()) {
        LOG_WARNING("充电枪 %d 已有活跃会话", gunId);
        return true;
    }
    
    // 创建并启动新会话
    session = createSession(gun);
    if (!session || !session->start()) {
        LOG_ERROR("充电枪 %d 无法启动充电会话", gunId);
        return false;
    }
    
    m_activeSessions[gunId] = session;
    updateAppState(gunId, AppState::Charging);
    
    LOG_INFO("成功启动充电枪 %d 的充电会话", gunId);
    return true;
}

bool ChargingService::attemptStopCharging(int gunId)
{
    if (!m_isRunning) {
        LOG_WARNING("充电服务未运行，无法停止充电");
        return false;
    }
    
    auto gun = getGun(gunId);
    
    if (!gun) {
        LOG_WARNING("无法停止充电: 无效的充电枪ID=%d", gunId);
        return false;
    }
    
    // 检查是否有活跃会话
    auto session = getSession(gunId);
    if (!session || !session->isActive()) {
        LOG_WARNING("充电枪 %d 没有活跃会话", gunId);
        return true;
    }
    
    // 停止会话
    if (!session->stop()) {
        LOG_ERROR("充电枪 %d 无法停止充电会话", gunId);
        return false;
    }
    
    // 从活跃会话中移除
    m_activeSessions.erase(gunId);
    updateAppState(gunId, AppState::ChargingCompleted);
    
    LOG_INFO("成功停止充电枪 %d 的充电会话", gunId);
    return true;
}

void ChargingService::resetAll()
{
    LOG_INFO("重置所有充电枪和会话");
    
    // 停止所有活跃会话
    for (auto &[id, session] : m_activeSessions) {
        if (session->isActive()) {
            session->stop();
        }
    }
    
    m_activeSessions.clear();
    
    // 重置所有充电枪
    for (auto &[id, gun] : m_guns) {
        gun->reset();
        updateAppState(id, AppState::Standby);
    }
}

ChargingSessionPtr ChargingService::createSession(ChargingGunPtr gun)
{
    if (!gun) {
        LOG_ERROR("无法创建充电会话: 无效的充电枪指针");
        return nullptr;
    }
    
    try {
        return std::make_shared<ChargingSession>(gun);
    } catch (const std::exception &e) {
        LOG_ERROR("创建充电会话失败: %s", e.what());
        return nullptr;
    }
}

BusinessData ChargingService::convertToBusinessData(const ChargingSessionPtr &session) const
{
    BusinessData data;
    
    if (!session) {
        return data;
    }
    
    data.gunId = session->getGunId();
    data.current = session->getCurrent();
    data.voltage = session->getVoltage();
    data.batteryLevel = session->getBatteryLevel();
    data.chargingTime = session->getChargingTime();
    data.energy = session->getEnergy();
    data.amount = session->getChargedAmount();
    data.isActive = session->isActive();
    
    return data;
}

void ChargingService::updateAppState(int gunId, AppState newState)
{
    auto session = getSession(gunId);
    BusinessData data;
    
    if (session) {
        data = convertToBusinessData(session);
    } else {
        data.gunId = gunId;
        data.isActive = false;
    }
    
    emit stateChanged(newState, data);
    LOG_INFO("更新充电枪 %d 应用状态: %d", gunId, newState);
}