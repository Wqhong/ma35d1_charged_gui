#ifndef INTERFACEDEFINITIONS_H
#define INTERFACEDEFINITIONS_H

#include <string>
#include <vector>

/**
 * @brief 基础数据类型定义
 * 
 * 此头文件定义了业务进程和测试进程使用的基础数据类型
 */
namespace ChargerDataTypes {
    
    // 充电枪状态
    enum class GunState {
        OFFLINE,        // 离线
        DISCONNECTED,   // 未连接
        CONNECTED,      // 已连接
        CHARGING,       // 充电中
        CHARGED,        // 充电完成
        UNRETURNED      // 未归位
    };
    
    /**
     * @brief 转换GunState枚举值到字符串表示
     */
    inline std::string gunStateToString(GunState state) {
        switch (state) {
            case GunState::OFFLINE: return "OFFLINE";
            case GunState::DISCONNECTED: return "DISCONNECTED";
            case GunState::CONNECTED: return "CONNECTED";
            case GunState::CHARGING: return "CHARGING";
            case GunState::CHARGED: return "CHARGED";
            case GunState::UNRETURNED: return "UNRETURNED";
            default: return "UNKNOWN";
        }
    }
    
    /**
     * @brief 将字符串转换为GunState枚举值
     */
    inline GunState stringToGunState(const std::string &stateStr) {
        if (stateStr == "OFFLINE") return GunState::OFFLINE;
        if (stateStr == "DISCONNECTED") return GunState::DISCONNECTED;
        if (stateStr == "CONNECTED") return GunState::CONNECTED;
        if (stateStr == "CHARGING") return GunState::CHARGING;
        if (stateStr == "CHARGED") return GunState::CHARGED;
        if (stateStr == "UNRETURNED") return GunState::UNRETURNED;
        return GunState::OFFLINE;
    }
    
    // 充电模式
    enum class ChargingMode {
        CONSTANT_CURRENT,  // 恒流充电
        CONSTANT_VOLTAGE,  // 恒压充电
        SMART_CHARGE       // 智能充电
    };
    
    // 错误码定义
    enum class ErrorCode {
        NO_ERROR = 0,
        CONNECTION_ERROR = 1001,
        COMMUNICATION_ERROR = 1002,
        POWER_ERROR = 1003,
        TEMPERATURE_ERROR = 1004,
        OVER_CURRENT_ERROR = 1005,
        OVER_VOLTAGE_ERROR = 1006,
        SOFTWARE_ERROR = 2001
    };
    
    // 设备信息
    struct DeviceInfo {
        std::string deviceId;      // 设备ID
        std::string firmwareVersion; // 固件版本
        std::string hardwareVersion; // 硬件版本
        std::string serialNumber;  // 序列号
        int gunCount;              // 充电枪数量
    };
    
    // 告警信息
    struct AlarmInfo {
        ErrorCode code;            // 错误码
        std::string message;       // 错误消息
        long timestamp;            // 时间戳
        bool isCritical;           // 是否严重错误
    };
} // namespace ChargerDataTypes

#endif // INTERFACEDEFINITIONS_H