#ifndef IERRORHANDLER_H
#define IERRORHANDLER_H

#include <string>
#include <memory>

namespace Infrastructure {
namespace ErrorHandling {

/**
 * @brief 错误级别枚举
 */
enum class ErrorLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

/**
 * @brief 错误处理接口
 * 
 * 定义错误处理的抽象接口，作为所有错误处理器的基础。
 */
class IErrorHandler {
public:
    virtual ~IErrorHandler() = default;

    /**
     * @brief 处理错误
     * 
     * @param errorCode 错误代码
     * @param errorMessage 错误消息
     * @param errorLevel 错误级别
     * @param moduleName 模块名称
     * @return 是否成功处理错误
     */
    virtual bool handleError(int errorCode, 
                            const std::string& errorMessage, 
                            ErrorLevel errorLevel, 
                            const std::string& moduleName) = 0;

    /**
     * @brief 处理异常
     * 
     * @param exception 异常对象
     * @param errorLevel 错误级别
     * @param moduleName 模块名称
     * @return 是否成功处理异常
     */
    virtual bool handleException(const std::exception& exception, 
                                ErrorLevel errorLevel, 
                                const std::string& moduleName) = 0;

    /**
     * @brief 设置错误处理器的激活状态
     * 
     * @param active 是否激活
     */
    virtual void setActive(bool active) = 0;

    /**
     * @brief 检查错误处理器是否激活
     * 
     * @return 是否激活
     */
    virtual bool isActive() const = 0;

    /**
     * @brief 设置错误处理器的最小处理级别
     * 
     * @param level 最小处理级别
     */
    virtual void setMinLevel(ErrorLevel level) = 0;

    /**
     * @brief 获取错误处理器的最小处理级别
     * 
     * @return 最小处理级别
     */
    virtual ErrorLevel getMinLevel() const = 0;
};

using IErrorHandlerPtr = std::shared_ptr<IErrorHandler>;

} // namespace ErrorHandling
} // namespace Infrastructure

#endif // IERRORHANDLER_H