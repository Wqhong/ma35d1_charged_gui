#ifndef STARTINGINTERFACE_H
#define STARTINGINTERFACE_H

#include "interfacedefinitions.h"
#include <string>
#include <vector>

/**
 * @brief 启动界面数据接口
 * 
 * 定义业务进程与启动界面之间交互的数据结构和接口
 */
namespace StartingInterface {
    
    /**
     * @brief 支付方式
     */
    enum class PaymentMethod {
        WECHAT_PAY,       // 微信支付
        ALIPAY,           // 支付宝
        CREDIT_CARD,      // 信用卡
        MEMBER_CARD,      // 会员卡
        QR_CODE           // 二维码支付
    };
    
    /**
     * @brief 启动界面数据结构
     * 
     * 业务进程需要提供给启动界面的数据
     */
    struct StartingData {
        int progress;                     // 启动进度(0-100)
        std::string progressMessage;      // 进度描述消息
        std::string qrCodeData;           // 二维码数据
        std::vector<PaymentMethod> availablePaymentMethods; // 可用支付方式
        int estimatedChargingTime;        // 预计充电时间(分钟)
        double estimatedCost;             // 预计费用(元)
        std::string deviceId;             // 设备ID
        bool isEmergencyStopAvailable;    // 是否可紧急停止
    };
    
    /**
     * @brief 启动界面操作请求
     * 
     * 启动界面发送给业务进程的操作请求
     */
    struct StartingOperation {
        enum class Type {
            PAYMENT_SELECTED,     // 选择支付方式
            EMERGENCY_STOP,       // 紧急停止
            RETRY_STARTUP         // 重试启动
        };
        
        Type type;             // 操作类型
        PaymentMethod paymentMethod; // 支付方式
        std::string parameters; // 附加参数
    };
    
    /**
     * @brief 启动界面事件监听器
     * 
     * 业务进程需要实现的回调接口，用于接收启动界面的事件
     */
    class StartingEventListener {
    public:
        virtual ~StartingEventListener() = default;
        
        // 处理支付方式选择
        virtual void onPaymentMethodSelected(PaymentMethod method) = 0;
        
        // 处理紧急停止请求
        virtual void onEmergencyStopRequested() = 0;
        
        // 处理启动进度更新请求
        virtual void onProgressUpdateRequest() = 0;
    };
} // namespace StartingInterface

#endif // STARTINGINTERFACE_H