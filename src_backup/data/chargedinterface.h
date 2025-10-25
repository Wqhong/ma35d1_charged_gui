#ifndef CHARGEDINTERFACE_H
#define CHARGEDINTERFACE_H

#include "interfacedefinitions.h"
#include <string>
#include <vector>

/**
 * @brief 充电完成界面数据接口
 * 
 * 定义业务进程与充电完成界面之间交互的数据结构和接口
 */
namespace ChargedInterface {
    
    /**
     * @brief 充电结束原因
     */
    enum class EndReason {
        COMPLETED,            // 充电完成
        USER_STOPPED,         // 用户停止
        EMERGENCY_STOP,       // 紧急停止
        ERROR_OCCURRED,       // 发生错误
        TIMEOUT,              // 超时
        POWER_LIMIT_REACHED,  // 功率限制达到
        CURRENT_LIMIT_REACHED // 电流限制达到
    };
    
    /**
     * @brief 充电统计信息
     */
    struct ChargingStatistics {
        double totalEnergy;    // 总充电量(kWh)
        double totalCost;      // 总费用(元)
        int totalTime;         // 总充电时间(分钟)
        int startSoc;          // 开始SOC(%)
        int endSoc;            // 结束SOC(%)
        std::string startTime; // 开始时间
        std::string endTime;   // 结束时间
        EndReason reason;      // 充电结束原因
    };
    
    /**
     * @brief 充电建议
     */
    struct ChargingRecommendation {
        std::string title;     // 建议标题
        std::string content;   // 建议内容
        int priority;          // 优先级(1-10)
    };
    
    /**
     * @brief 充电完成界面数据结构
     * 
     * 业务进程需要提供给充电完成界面的数据
     */
    struct ChargedData {
        int gunId;              // 充电枪ID
        ChargerDataTypes::GunState gunState; // 充电枪状态
        ChargingStatistics statistics; // 充电统计信息
        std::vector<ChargingRecommendation> recommendations; // 充电建议
        bool isContinueAvailable; // 是否可继续充电
        double estimatedCostSavings; // 预计节省费用(元)
        std::string paymentMethod; // 支付方式
        std::string receiptNumber; // 收据编号
    };
    
    /**
     * @brief 充电完成界面操作请求
     * 
     * 充电完成界面发送给业务进程的操作请求
     */
    struct ChargedOperation {
        enum class Type {
            RETURN_TO_STANDBY,   // 返回待机
            CONTINUE_CHARGING,   // 继续充电
            PRINT_RECEIPT,       // 打印收据
            SAVE_REPORT,         // 保存报告
            FEEDBACK             // 提交反馈
        };
        
        Type type;             // 操作类型
        std::string parameters; // 附加参数
    };
    
    /**
     * @brief 充电完成界面事件监听器
     * 
     * 业务进程需要实现的回调接口，用于接收充电完成界面的事件
     */
    class ChargedEventListener {
    public:
        virtual ~ChargedEventListener() = default;
        
        // 处理返回待机请求
        virtual void onReturnToStandbyRequested() = 0;
        
        // 处理继续充电请求
        virtual void onContinueChargingRequested(int gunId) = 0;
        
        // 处理打印收据请求
        virtual void onPrintReceiptRequested(const std::string &receiptNumber) = 0;
        
        // 处理保存报告请求
        virtual void onSaveReportRequested(const ChargingStatistics &statistics) = 0;
    };
} // namespace ChargedInterface

#endif // CHARGEDINTERFACE_H