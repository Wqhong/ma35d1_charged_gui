#ifndef MAINTENANCEINTERFACE_H
#define MAINTENANCEINTERFACE_H

#include "interfacedefinitions.h"
#include <string>
#include <vector>

/**
 * @brief 维护界面数据接口
 * 
 * 定义业务进程与维护界面之间交互的数据结构和接口
 */
namespace MaintenanceInterface {
    
    /**
     * @brief 维护类型
     */
    enum class MaintenanceType {
        REGULAR,          // 常规维护
        DIAGNOSTIC,       // 诊断维护
        REPAIR,           // 修复维护
        UPGRADE,          // 升级维护
        EMERGENCY_REPAIR  // 紧急修复
    };
    
    /**
     * @brief 维护任务
     */
    struct MaintenanceTask {
        int taskId;         // 任务ID
        std::string name;   // 任务名称
        std::string description; // 任务描述
        int progress;       // 任务进度(0-100)
        bool isCompleted;   // 是否完成
        bool isFailed;      // 是否失败
        std::string failureReason; // 失败原因
    };
    
    /**
     * @brief 设备诊断信息
     */
    struct DeviceDiagnostic {
        std::string componentName; // 组件名称
        bool isHealthy;     // 是否健康
        int statusCode;     // 状态码
        std::string message; // 状态消息
        int temperature;    // 温度(°C)
        double voltage;     // 电压(V)
        double current;     // 电流(A)
    };
    
    /**
     * @brief 维护界面数据结构
     * 
     * 业务进程需要提供给维护界面的数据
     */
    struct MaintenanceData {
        MaintenanceType type; // 维护类型
        std::string operatorId; // 操作员ID
        std::string maintenanceId; // 维护记录ID
        std::vector<MaintenanceTask> tasks; // 维护任务列表
        std::vector<DeviceDiagnostic> diagnostics; // 设备诊断信息
        bool isAutoCompleteEnabled; // 是否启用自动完成
        int remainingAutoCompleteTime; // 自动完成剩余时间(秒)
        std::string firmwareVersion; // 当前固件版本
        std::string nextScheduledMaintenance; // 下次计划维护时间
    };
    
    /**
     * @brief 维护界面操作请求
     * 
     * 维护界面发送给业务进程的操作请求
     */
    struct MaintenanceOperation {
        enum class Type {
            START_MAINTENANCE,   // 开始维护
            COMPLETE_MAINTENANCE, // 完成维护
            CANCEL_MAINTENANCE,  // 取消维护
            RUN_DIAGNOSTIC,      // 运行诊断
            UPDATE_FIRMWARE,     // 更新固件
            RESET_DEVICE         // 重置设备
        };
        
        Type type;             // 操作类型
        int taskId;            // 任务ID（如果适用）
        std::string parameters; // 附加参数
    };
    
    /**
     * @brief 维护界面事件监听器
     * 
     * 业务进程需要实现的回调接口，用于接收维护界面的事件
     */
    class MaintenanceEventListener {
    public:
        virtual ~MaintenanceEventListener() = default;
        
        // 处理完成维护请求
        virtual void onCompleteMaintenanceRequested(const std::string &maintenanceId) = 0;
        
        // 处理取消维护请求
        virtual void onCancelMaintenanceRequested(const std::string &maintenanceId) = 0;
        
        // 处理运行诊断请求
        virtual void onRunDiagnosticRequested() = 0;
        
        // 处理更新固件请求
        virtual void onUpdateFirmwareRequested(const std::string &firmwarePath) = 0;
    };
} // namespace MaintenanceInterface

#endif // MAINTENANCEINTERFACE_H