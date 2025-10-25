#ifndef INTERFACEDEFINITIONS_H
#define INTERFACEDEFINITIONS_H

#include <string>

/**
 * @brief 充电器数据类型命名空间
 * 
 * 包含所有与充电器相关的数据类型定义
 */
namespace ChargerDataTypes {
    
    /**
     * @brief 充电枪状态枚举
     * 
     * 定义充电枪的不同连接状态
     */
    enum class GunState {
        OFFLINE,       // 离线状态
        DISCONNECTED,  // 未连接状态
        CONNECTED,     // 已连接状态
        CHARGING,      // 充电中状态
        CHARGED,       // 充电完成状态
        UNRETURNED     // 未归还状态
    };
    
    /**
     * @brief 转换GunState到字符串
     * 
     * @param state 充电枪状态
     * @return 对应的字符串表示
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
     * @brief 转换字符串到GunState
     * 
     * @param stateStr 状态字符串
     * @return 对应的枚举值，如果字符串无效则返回OFFLINE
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
} // namespace ChargerDataTypes

#endif // INTERFACEDEFINITIONS_H