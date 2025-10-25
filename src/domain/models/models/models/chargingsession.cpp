#include "chargingsession.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <stdexcept>
#include "../../infrastructure/logging/logmanager.h"

ChargingSession::ChargingSession(ChargingGunPtr gun) 
    : m_gun(std::move(gun)),
      m_current(0.0f),
      m_voltage(0.0f),
      m_batteryLevel(0.0f),
      m_energy(0.0f),
      m_chargedAmount(0.0f),
      m_isActive(false)
{
    if (!m_gun) {
        throw std::invalid_argument("ChargingSession: 无效的充电枪指针");
    }
    
    m_sessionId = generateSessionId();
    LOG_INFO("创建充电会话: ID=%s, 枪ID=%d", m_sessionId.c_str(), m_gun->getId());
}

bool ChargingSession::start()
{
    if (m_isActive) {
        LOG_WARNING("充电会话 %s 已经开始", m_sessionId.c_str());
        return true;
    }
    
    // 检查充电枪是否可用
    if (!m_gun->isAvailable()) {
        LOG_ERROR("充电枪 %d 不可用，无法开始充电会话", m_gun->getId());
        return false;
    }
    
    // 开始充电
    if (!m_gun->startCharging()) {
        LOG_ERROR("充电枪 %d 无法开始充电", m_gun->getId());
        return false;
    }
    
    // 初始化会话参数
    m_startTime = std::chrono::system_clock::now();
    m_endTime = m_startTime;
    m_energy = 0.0f;
    m_chargedAmount = 0.0f;
    m_isActive = true;
    
    LOG_INFO("充电会话 %s 开始", m_sessionId.c_str());
    return true;
}

bool ChargingSession::stop()
{
    if (!m_isActive) {
        LOG_WARNING("充电会话 %s 未激活", m_sessionId.c_str());
        return true;
    }
    
    // 停止充电
    if (!m_gun->stopCharging()) {
        LOG_ERROR("充电枪 %d 无法停止充电", m_gun->getId());
        return false;
    }
    
    // 更新会话结束时间
    m_endTime = std::chrono::system_clock::now();
    m_isActive = false;
    
    // 计算最终费用
    m_chargedAmount = calculateChargingCost();
    
    LOG_INFO("充电会话 %s 结束: 能量=%.2fkWh, 金额=%.2f元", 
             m_sessionId.c_str(), m_energy, m_chargedAmount);
    
    return true;
}

void ChargingSession::updateData(float current, float voltage, float batteryLevel)
{
    if (!m_isActive) {
        LOG_WARNING("尝试更新非活跃会话 %s 的数据", m_sessionId.c_str());
        return;
    }
    
    // 更新充电参数
    m_current = current;
    m_voltage = voltage;
    m_batteryLevel = batteryLevel;
    m_endTime = std::chrono::system_clock::now();
    
    // 计算累积能量 (P = U*I, E = P*t)
    auto duration = std::chrono::duration_cast<std::chrono::minutes>(
        m_endTime - m_startTime).count();
    
    float power = (m_current * m_voltage) / 1000.0f; // 转换为kW
    m_energy = power * duration / 60.0f;             // 转换为kWh
    
    // 更新充电金额
    m_chargedAmount = calculateChargingCost();
    
    LOG_DEBUG("更新充电会话 %s 数据: 电流=%.2fA, 电压=%.2fV, 功率=%.2fkW, 电量=%.2f%%, 时长=%d分钟, 能量=%.2fkWh, 金额=%.2f元",
              m_sessionId.c_str(), m_current, m_voltage, power, m_batteryLevel, duration,
              m_energy, m_chargedAmount);
}

int ChargingSession::getGunId() const
{
    return m_gun->getId();
}

std::string ChargingSession::getSessionId() const
{
    return m_sessionId;
}

int ChargingSession::getChargingTime() const
{
    auto endTime = m_isActive ? std::chrono::system_clock::now() : m_endTime;
    return static_cast<int>(std::chrono::duration_cast<std::chrono::minutes>(
        endTime - m_startTime).count());
}

float ChargingSession::getBatteryLevel() const
{
    return m_batteryLevel;
}

float ChargingSession::getCurrent() const
{
    return m_current;
}

float ChargingSession::getVoltage() const
{
    return m_voltage;
}

float ChargingSession::getPower() const
{
    return (m_current * m_voltage) / 1000.0f; // 转换为kW
}

float ChargingSession::getEnergy() const
{
    return m_energy;
}

float ChargingSession::getChargedAmount() const
{
    return m_chargedAmount;
}

bool ChargingSession::isActive() const
{
    return m_isActive;
}

float ChargingSession::calculateChargingCost() const
{
    // 简单的计费逻辑：假设电价为1.5元/kWh
    const float PRICE_PER_KWH = 1.5f;
    return m_energy * PRICE_PER_KWH;
}

std::string ChargingSession::generateSessionId() const
{
    std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm localTime;
    
    #ifdef _WIN32
        localtime_s(&localTime, &now);
    #else
        localtime_r(&now, &localTime);
    #endif
    
    std::stringstream ss;
    ss << "S" 
       << (localTime.tm_year + 1900) 
       << std::setw(2) << std::setfill('0') << (localTime.tm_mon + 1) 
       << std::setw(2) << std::setfill('0') << localTime.tm_mday 
       << "." 
       << std::setw(2) << std::setfill('0') << localTime.tm_hour 
       << std::setw(2) << std::setfill('0') << localTime.tm_min 
       << std::setw(2) << std::setfill('0') << localTime.tm_sec 
       << ".G" << m_gun->getId();
    
    return ss.str();
}