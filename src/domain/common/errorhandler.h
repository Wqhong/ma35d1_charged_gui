#ifndef ERRORHANDLER_H
#define ERRORHANDLER_H

#include "../models/errorcodes.h"
#include "../../infrastructure/errorhandling/IErrorHandler.h"
#include "../../infrastructure/errorhandling/ErrorHandlerManager.h"
#include <string>

namespace Domain {
namespace Common {

/**
 * @brief 领域层错误处理工具类
 * 
 * 封装基础设施层的错误处理功能，为领域层提供统一的错误处理接口。
 * 保持领域层与基础设施层的松散耦合。
 */
class ErrorHandler {
public:
    /**
     * @brief 报告错误
     * 
     * @param errorCode 错误代码
     * @param additionalMessage 额外的错误消息
     * @param errorLevel 错误级别
     * @param moduleName 模块名称
     * @return 是否成功报告错误
     */
    static bool reportError(int errorCode, 
                           const std::string& additionalMessage = "",
                           Infrastructure::ErrorHandling::ErrorLevel errorLevel = Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                           const std::string& moduleName = "Domain") {
        // 获取错误描述
        std::string errorMessage = Models::ErrorCodes::getErrorMessage(errorCode);
        
        // 添加额外消息（如果有）
        if (!additionalMessage.empty()) {
            errorMessage += ": " + additionalMessage;
        }
        
        // 通过错误处理管理器报告错误
        return Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance()
            .handleError(errorCode, errorMessage, errorLevel, moduleName);
    }
    
    /**
     * @brief 报告异常
     * 
     * @param exception 异常对象
     * @param errorLevel 错误级别
     * @param moduleName 模块名称
     * @return 是否成功报告异常
     */
    static bool reportException(const std::exception& exception,
                               Infrastructure::ErrorHandling::ErrorLevel errorLevel = Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                               const std::string& moduleName = "Domain") {
        return Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance()
            .handleException(exception, errorLevel, moduleName);
    }
    
    /**
     * @brief 添加自定义错误处理器
     * 
     * @param handler 错误处理器
     * @return 是否添加成功
     */
    static bool addCustomHandler(const Infrastructure::ErrorHandling::IErrorHandlerPtr& handler) {
        return Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance()
            .addErrorHandler(handler);
    }
    
    /**
     * @brief 设置所有处理器的最小错误级别
     * 
     * @param level 最小错误级别
     */
    static void setMinErrorLevel(Infrastructure::ErrorHandling::ErrorLevel level) {
        Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance()
            .setAllHandlersMinLevel(level);
    }
    
    /**
     * @brief 设置所有处理器的激活状态
     * 
     * @param active 是否激活
     */
    static void setHandlersActive(bool active) {
        Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance()
            .setAllHandlersActive(active);
    }
};

} // namespace Common
} // namespace Domain

#endif // ERRORHANDLER_H