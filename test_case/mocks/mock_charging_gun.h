#ifndef MOCK_CHARGING_GUN_H
#define MOCK_CHARGING_GUN_H

#include <string>
#include <memory>

// 模拟数据类型
namespace ChargerDataTypes {
    enum class GunState {
        IDLE,
        CONNECTED,
        CHARGING,
        ERROR
    };
    
    enum class AppState {
        IDLE,
        ACTIVE,
        ERROR
    };
}

/**
 * @brief 模拟充电枪类
 */
class ChargingGun {
public:
    using ChargingGunPtr = std::shared_ptr<ChargingGun>;
    
    explicit ChargingGun(int id) : m_id(id), 
                                  m_state(ChargerDataTypes::GunState::IDLE),
                                  m_appState(ChargerDataTypes::AppState::IDLE),
                                  m_isCharging(false) {}
    
    virtual ~ChargingGun() = default;
    
    // 获取充电枪ID
    int getId() const { return m_id; }
    
    // 设置/获取状态
    void setState(ChargerDataTypes::GunState state) { m_state = state; }
    ChargerDataTypes::GunState getState() const { return m_state; }
    
    // 设置/获取应用状态
    void setAppState(ChargerDataTypes::AppState state) { m_appState = state; }
    ChargerDataTypes::AppState getAppState() const { return m_appState; }
    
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
    ChargerDataTypes::AppState m_appState;
    bool m_isCharging;
};

#endif // MOCK_CHARGING_GUN_H