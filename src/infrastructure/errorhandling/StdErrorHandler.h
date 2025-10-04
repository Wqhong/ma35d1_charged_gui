#ifndef STDERRORHANDLER_H
#define STDERRORHANDLER_H

#include "IErrorHandler.h"
#include <mutex>

namespace Infrastructure {
namespace ErrorHandling {

/**
 * @brief 标准错误处理器
 * 
 * 实现IErrorHandler接口的标准错误处理器，提供基本的错误处理功能。
 */
class StdErrorHandler : public IErrorHandler {
public:
    StdErrorHandler();
    ~StdErrorHandler() override = default;

    /**
     * @brief 处理错误
     * 
     * @param errorCode 错误代码
     * @param errorMessage 错误消息
     * @param errorLevel 错误级别
     * @param moduleName 模块名称
     * @return 是否成功处理错误
     */
    bool handleError(int errorCode, 
                    const std::string& errorMessage, 
                    ErrorLevel errorLevel, 
                    const std::string& moduleName) override;

    /**
     * @brief 处理异常
     * 
     * @param exception 异常对象
     * @param errorLevel 错误级别
     * @param moduleName 模块名称
     * @return 是否成功处理异常
     */
    bool handleException(const std::exception& exception, 
                        ErrorLevel errorLevel, 
                        const std::string& moduleName) override;

    /**
     * @brief 设置错误处理器的激活状态
     * 
     * @param active 是否激活
     */
    void setActive(bool active) override;

    /**
     * @brief 检查错误处理器是否激活
     * 
     * @return 是否激活
     */
    bool isActive() const override;

    /**
     * @brief 设置错误处理器的最小处理级别
     * 
     * @param level 最小处理级别
     */
    void setMinLevel(ErrorLevel level) override;

    /**
     * @brief 获取错误处理器的最小处理级别
     * 
     * @return 最小处理级别
     */
    ErrorLevel getMinLevel() const override;

    /**
     * @brief 将错误级别转换为字符串
     * 
     * @param level 错误级别
     * @return 错误级别的字符串表示
     */
    static std::string errorLevelToString(ErrorLevel level);

private:
    bool m_active;                  // 是否激活
    ErrorLevel m_minLevel;          // 最小处理级别
    mutable std::mutex m_mutex;     // 互斥锁，保证线程安全
};

using StdErrorHandlerPtr = std::shared_ptr<StdErrorHandler>;

} // namespace ErrorHandling
} // namespace Infrastructure

#endif // STDERRORHANDLER_H