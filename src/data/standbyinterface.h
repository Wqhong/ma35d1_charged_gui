#ifndef STANDBYINTERFACE_H
#define STANDBYINTERFACE_H

#include "interfacedefinitions.h"

/**
 * @brief 待机界面数据接口
 * 
 * 定义业务进程与待机界面之间交互的数据结构和接口
 */
namespace StandbyInterface {
    
    /**
     * @brief 待机界面数据结构
     * 
     * 业务进程需要提供给待机界面的数据
     */
    struct StandbyData {
        ChargerDataTypes::GunState gunState;  // 充电枪状态
        int availableGunCount;                // 可用充电枪数量
        double ambientTemperature;            // 环境温度(°C)
        bool isMaintenanceMode;               // 是否处于维护模式
        std::string welcomeMessage;           // 欢迎信息
    };
    
    /**
     * @brief 待机界面操作请求
     * 
     * 待机界面发送给业务进程的操作请求
     */
    struct StandbyOperation {
        enum class Type {
            START_CHARGING,      // 开始充电
            CHECK_GUN_STATUS,    // 检查充电枪状态
            ENTER_MAINTENANCE    // 进入维护模式
        };
        
        Type type;             // 操作类型
        int gunId;             // 充电枪ID
        std::string parameters; // 附加参数
    };
    
    /**
     * @brief 待机界面事件监听器
     * 
     * 业务进程需要实现的回调接口，用于接收待机界面的事件
     */
    class StandbyEventListener {
    public:
        virtual ~StandbyEventListener() = default;
        
        // 处理充电枪连接状态变化
        virtual void onGunConnectionChanged(int gunId, ChargerDataTypes::GunState state) = 0;
        
        // 处理开始充电请求
        virtual void onStartChargingRequest(int gunId) = 0;
        
        // 处理维护模式请求
        virtual void onMaintenanceModeRequest(bool enter) = 0;
    };
} // namespace StandbyInterface

#endif // STANDBYINTERFACE_H