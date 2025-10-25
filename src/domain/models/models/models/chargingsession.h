#ifndef CHARGINGSESSION_H
#define CHARGINGSESSION_H

#include <chrono>
#include <memory>
#include "../../api/interfacedefinitions.h"
#include "charginggun.h"

/**
 * @brief 充电会话类
 * 
 * 表示一个完整的充电过程，包含会话状态、充电参数和计费信息
 */
class ChargingSession {
public:
    /**
     * @brief 创建充电会话
     * 
     * @param gun 关联的充电枪
     */
    explicit ChargingSession(ChargingGunPtr gun);
    
    /**
     * @brief 开始充电会话
     * 
     * @return 是否成功开始
     */
    bool start();
    
    /**
     * @brief 停止充电会话
     * 
     * @return 是否成功停止
     */
    bool stop();
    
    /**
     * @brief 更新充电会话数据
     * 
     * @param current 当前电流(A)
     * @param voltage 当前电压(V)
     * @param batteryLevel 电池电量(%))
     */
    void updateData(float current, float voltage, float batteryLevel);
    
    /**
     * @brief 获取充电枪ID
     * 
     * @return 充电枪唯一标识符
     */
    int getGunId() const;
    
    /**
     * @brief 获取充电会话ID
     * 
     * @return 会话唯一标识符
     */
    std::string getSessionId() const;
    
    /**
     * @brief 获取充电时间(分钟)
     * 
     * @return 充电时长
     */
    int getChargingTime() const;
    
    /**
     * @brief 获取当前电量
     * 
     * @return 电池电量百分比
     */
    float getBatteryLevel() const;
    
    /**
     * @brief 获取当前电流
     * 
     * @return 充电电流(A)
     */
    float getCurrent() const;
    
    /**
     * @brief 获取当前电压
     * 
     * @return 充电电压(V)
     */
    float getVoltage() const;
    
    /**
     * @brief 获取当前功率
     * 
     * @return 充电功率(kW)
     */
    float getPower() const;
    
    /**
     * @brief 获取充电能量
     * 
     * @return 充电能量(kWh)
     */
    float getEnergy() const;
    
    /**
     * @brief 获取充电金额
     * 
     * @return 充电金额(元)
     */
    float getChargedAmount() const;
    
    /**
     * @brief 检查会话是否正在进行
     * 
     * @return 会话是否活跃
     */
    bool isActive() const;
    
private:
    std::string m_sessionId;                 // 会话唯一标识符
    ChargingGunPtr m_gun;                    // 关联的充电枪
    
    // 充电参数
    float m_current;                         // 电流(A)
    float m_voltage;                         // 电压(V)
    float m_batteryLevel;                    // 电池电量(%))
    
    // 会话时间
    std::chrono::system_clock::time_point m_startTime;  // 开始时间
    std::chrono::system_clock::time_point m_endTime;    // 结束时间
    
    // 计费信息
    float m_energy;                          // 充电能量(kWh)
    float m_chargedAmount;                   // 充电金额(元)
    
    // 会话状态
    bool m_isActive;                         // 会话是否活跃
    
    // 计算充电费用
    float calculateChargingCost() const;
    
    // 生成会话ID
    std::string generateSessionId() const;
};

// 智能指针类型定义
using ChargingSessionPtr = std::shared_ptr<ChargingSession>;

#endif // CHARGINGSESSION_H