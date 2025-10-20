#ifndef ERRORCODES_H
#define ERRORCODES_H

#include <string>

namespace Domain {
namespace Models {

/**
 * @brief 充电领域错误码定义
 */
class ErrorCodes {
public:
    // 成功
    static constexpr int SUCCESS = 0;
    
    // 充电枪相关错误（1000-1099）
    static constexpr int GUN_NOT_FOUND = 1001;             // 充电枪不存在
    static constexpr int GUN_STATE_INVALID = 1002;         // 充电枪状态无效
    static constexpr int GUN_OPERATION_FAILED = 1003;      // 充电枪操作失败
    static constexpr int GUN_COMMUNICATION_ERROR = 1004;   // 充电枪通信错误
    
    // 充电会话相关错误（1100-1199）
    static constexpr int SESSION_NOT_FOUND = 1101;         // 会话不存在
    static constexpr int SESSION_CREATE_FAILED = 1102;     // 会话创建失败
    static constexpr int SESSION_END_FAILED = 1103;        // 会话结束失败
    static constexpr int SESSION_INVALID_STATE = 1104;     // 会话状态无效
    
    // 充电操作相关错误（1200-1299）
    static constexpr int CHARGING_NOT_STARTED = 1201;      // 充电未开始
    static constexpr int CHARGING_ALREADY_STARTED = 1202;  // 充电已开始
    static constexpr int CHARGING_STOP_FAILED = 1203;      // 充电停止失败
    static constexpr int CHARGING_PARAM_INVALID = 1204;    // 充电参数无效
    
    // 系统相关错误（1300-1399）
    static constexpr int SYSTEM_BUSY = 1301;               // 系统繁忙
    static constexpr int SYSTEM_INTERNAL_ERROR = 1302;     // 系统内部错误
    static constexpr int SYSTEM_INIT_FAILED = 1303;        // 系统初始化失败
    
    // 配置相关错误（1400-1499）
    static constexpr int CONFIG_INVALID = 1401;            // 配置无效
    static constexpr int CONFIG_NOT_FOUND = 1402;          // 配置未找到
    
    /**
     * @brief 根据错误码获取错误描述
     * @param errorCode 错误码
     * @return 错误描述
     */
    static std::string getErrorMessage(int errorCode) {
        switch (errorCode) {
            case SUCCESS:
                return "操作成功";
            case GUN_NOT_FOUND:
                return "充电枪不存在";
            case GUN_STATE_INVALID:
                return "充电枪状态无效";
            case GUN_OPERATION_FAILED:
                return "充电枪操作失败";
            case GUN_COMMUNICATION_ERROR:
                return "充电枪通信错误";
            case SESSION_NOT_FOUND:
                return "充电会话不存在";
            case SESSION_CREATE_FAILED:
                return "充电会话创建失败";
            case SESSION_END_FAILED:
                return "充电会话结束失败";
            case SESSION_INVALID_STATE:
                return "充电会话状态无效";
            case CHARGING_NOT_STARTED:
                return "充电未开始";
            case CHARGING_ALREADY_STARTED:
                return "充电已开始";
            case CHARGING_STOP_FAILED:
                return "充电停止失败";
            case CHARGING_PARAM_INVALID:
                return "充电参数无效";
            case SYSTEM_BUSY:
                return "系统繁忙";
            case SYSTEM_INTERNAL_ERROR:
                return "系统内部错误";
            case SYSTEM_INIT_FAILED:
                return "系统初始化失败";
            case CONFIG_INVALID:
                return "配置无效";
            case CONFIG_NOT_FOUND:
                return "配置未找到";
            default:
                return "未知错误";
        }
    }
};

} // namespace Models
} // namespace Domain

#endif // ERRORCODES_H