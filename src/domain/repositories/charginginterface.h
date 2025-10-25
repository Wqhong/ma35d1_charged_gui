#ifndef CHARGINGINTERFACE_H
#define CHARGINGINTERFACE_H

#include "interfacedefinitions.h"
#include <string>
#include <vector>

/**
 * @brief 充电中界面数据接口
 * 
 * 定义业务进程与充电中界面之间交互的数据结构和接口
 */
namespace ChargingInterface {
    
    /**
     * @brief 电池信息
     */
    struct BatteryInfo {
        int soc;                // 充电状态(%)
        float current;          // 电流(A)
        float voltage;          // 电压(V)
        float power;            // 功率(kW)
        float energy;           // 已充电能量(kWh)
        int temperature;        // 电池温度(°C)
        int fullCapacity;       // 电池满容量(kWh)
    };
    
    /**
     * @brief 充电设置
     */
    struct ChargingSettings {
        int targetSoc;          // 目标SOC(%)
        float maxCurrent;       // 最大电流(A)
        float maxVoltage;       // 最大电压(V)
        float maxPower;         // 最大功率(kW)
        ChargerDataTypes::ChargingMode mode; // 充电模式
    };
    
    /**
     * @brief 充电中界面数据结构
     * 
     * 业务进程需要提供给充电中界面的数据
     */
    struct ChargingData {
        int gunId;              // 充电枪ID
        BatteryInfo batteryInfo; // 电池信息
        ChargingSettings settings; // 充电设置
        int chargingTime;       // 已充电时间(分钟)
        int remainingTime;      // 预计剩余时间(分钟)
        double cost;            // 当前费用(元)
        double estimatedTotalCost; // 预计总费用(元)
        bool isEmergencyStopAvailable; // 是否可紧急停止
        bool isPauseAvailable;  // 是否可暂停
        std::vector<ChargerDataTypes::AlarmInfo> activeAlarms; // 活动告警
    };
    
    /**
     * @brief 充电中界面操作请求
     * 
     * 充电中界面发送给业务进程的操作请求
     */
    struct ChargingOperation {
        enum class Type {
            STOP_CHARGING,       // 停止充电
            PAUSE_CHARGING,      // 暂停充电
            RESUME_CHARGING,     // 恢复充电
            ADJUST_SETTINGS,     // 调整充电设置
            EMERGENCY_STOP       // 紧急停止
        };
        
        Type type;             // 操作类型
        ChargingSettings newSettings; // 新的充电设置
        std::string parameters; // 附加参数
    };
    
    /**
     * @brief 充电中界面事件监听器
     * 
     * 业务进程需要实现的回调接口，用于接收充电中界面的事件
     */
    class ChargingEventListener {
    public:
        virtual ~ChargingEventListener() = default;
        
        // 处理停止充电请求
        virtual void onStopChargingRequested(int gunId) = 0;
        
        // 处理暂停/恢复充电请求
        virtual void onPauseResumeRequested(bool pause, int gunId) = 0;
        
        // 处理充电设置调整请求
        virtual void onSettingsAdjusted(const ChargingSettings &settings, int gunId) = 0;
        
        // 处理紧急停止请求
        virtual void onEmergencyStopRequested(int gunId) = 0;
    };
} // namespace ChargingInterface

#endif // CHARGINGINTERFACE_H