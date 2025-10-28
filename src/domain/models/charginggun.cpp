#include "charginggun.h"
#include <stdexcept>

#ifdef USE_LOGMANAGER_MOCK
#include "../../test_case/mocks/logmanager_mock.h"
// 简单的日志宏实现
#define LOG_INFO(format, ...) LogManager::getInstance()->info(format, ##__VA_ARGS__)
#define LOG_DEBUG(format, ...) LogManager::getInstance()->debug(format, ##__VA_ARGS__)
#define LOG_WARNING(format, ...) LogManager::getInstance()->warning(format, ##__VA_ARGS__)
#define LOG_ERROR(format, ...) LogManager::getInstance()->error(format, ##__VA_ARGS__)
#else
#include "infrastructure/logging/log_adapter.h"
#include "infrastructure/logging/new_logmacros.h"
#endif

ChargingGun::ChargingGun(int id) 
    : m_id(id),
      m_state(ChargerDataTypes::GunState::OFFLINE),
      m_appState(AppState::Maintenance),
      m_isInUse(false)
{
    LOG_INFO("创建充电枪: ID=%d", id);
}

int ChargingGun::getId() const
{
    return m_id;
}

ChargerDataTypes::GunState ChargingGun::getState() const
{
    return m_state;
}

void ChargingGun::setState(ChargerDataTypes::GunState newState)
{
    LOG_DEBUG("充电枪 %d 状态变更: %d -> %d", 
              m_id, 
              static_cast<int>(m_state), 
              static_cast<int>(newState));
    
    m_state = newState;
    
    // 根据充电枪状态更新使用状态
    switch (newState) {
    case ChargerDataTypes::GunState::OFFLINE:
    case ChargerDataTypes::GunState::DISCONNECTED:
    case ChargerDataTypes::GunState::UNRETURNED:
        m_isInUse = false;
        break;
    case ChargerDataTypes::GunState::CONNECTED:
    case ChargerDataTypes::GunState::CHARGING:
    case ChargerDataTypes::GunState::CHARGED:
        m_isInUse = true;
        break;
    }
}

AppState ChargingGun::getAppState() const
{
    return m_appState;
}

void ChargingGun::setAppState(AppState newAppState)
{
    LOG_DEBUG("充电枪 %d 应用状态变更: %d -> %d", 
              m_id, 
              static_cast<int>(m_appState), 
              static_cast<int>(newAppState));
    
    m_appState = newAppState;
}

bool ChargingGun::isAvailable() const
{
    // 充电枪可用状态：离线、未连接、充电完成
    return m_state == ChargerDataTypes::GunState::OFFLINE ||
           m_state == ChargerDataTypes::GunState::DISCONNECTED ||
           m_state == ChargerDataTypes::GunState::CHARGED;
}

bool ChargingGun::isCharging() const
{
    return m_state == ChargerDataTypes::GunState::CHARGING &&
           m_appState == AppState::Charging;
}

bool ChargingGun::startCharging()
{
    // 检查是否可以开始充电
    if (!isAvailable() || isCharging()) {
        LOG_WARNING("充电枪 %d 无法开始充电: 当前状态=%d", m_id, static_cast<int>(m_state));
        return false;
    }
    
    // 开始充电前的状态检查和准备
    if (m_state == ChargerDataTypes::GunState::CONNECTED) {
        // 已连接，可以直接开始充电
        setState(ChargerDataTypes::GunState::CHARGING);
        setAppState(AppState::Charging);
        LOG_INFO("充电枪 %d 开始充电", m_id);
        return true;
    }
    
    LOG_WARNING("充电枪 %d 未连接，无法开始充电", m_id);
    return false;
}

bool ChargingGun::stopCharging()
{
    // 检查是否可以停止充电
    if (!isCharging()) {
        LOG_WARNING("充电枪 %d 未在充电状态，无法停止充电", m_id);
        return false;
    }
    
    // 停止充电，更新状态
    setState(ChargerDataTypes::GunState::CHARGED);
    setAppState(AppState::Charged);
    LOG_INFO("充电枪 %d 停止充电", m_id);
    return true;
}

void ChargingGun::reset()
{
    LOG_INFO("重置充电枪 %d 状态", m_id);
    m_state = ChargerDataTypes::GunState::OFFLINE;
    m_appState = AppState::Maintenance;
    m_isInUse = false;
}