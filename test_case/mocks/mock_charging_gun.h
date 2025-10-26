#ifndef MOCK_CHARGING_GUN_H
#define MOCK_CHARGING_GUN_H

#include <string>
#include <memory>

// 引用根目录api中的定义，避免重复定义
#include "../../api/interfacedefinitions.h"
#include "../../api/appstates.h"

/**
 * @brief 模拟充电枪类
 */
class ChargingGun {
public:
    using ChargingGunPtr = std::shared_ptr<ChargingGun>;
    
    explicit ChargingGun(int id) : m_id(id), 
                                  m_state(ChargerDataTypes::GunState::OFFLINE),
                                  m_appState(AppState::Maintenance),
                                   m_isCharging(false) {}
    
    virtual ~ChargingGun() = default;
    
    // 获取充电枪ID
    int getId() const { return m_id; }
    
    // 设置/获取状态
    void setState(ChargerDataTypes::GunState state) { m_state = state; }
    ChargerDataTypes::GunState getState() const { return m_state; }
    
    // 设置/获取应用状态
    void setAppState(AppState state) { m_appState = state; }
    AppState getAppState() const { return m_appState; }
    
    // 开始充电
    bool startCharging() {
        if (m_state != ChargerDataTypes::GunState::CONNECTED) {
            return false;
        }
        
        m_state = ChargerDataTypes::GunState::CHARGING;
        m_isCharging = true;
        return true;
    }
    
    // 停止充电
    bool stopCharging() {
        if (!m_isCharging) {
            return false;
        }
        
        m_state = ChargerDataTypes::GunState::CONNECTED;
        m_isCharging = false;
        return true;
    }
    
    // 检查是否正在充电
    bool isCharging() const { return m_isCharging; }
    
private:
    int m_id;
    ChargerDataTypes::GunState m_state;
    AppState m_appState;
    bool m_isCharging;
};

#endif // MOCK_CHARGING_GUN_H