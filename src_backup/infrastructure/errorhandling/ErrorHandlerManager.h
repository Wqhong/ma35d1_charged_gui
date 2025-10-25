#ifndef ERRORHANDLERMANAGER_H
#define ERRORHANDLERMANAGER_H

#include "IErrorHandler.h"
#include <vector>
#include <mutex>
#include <memory>

namespace Infrastructure {
namespace ErrorHandling {

/**
 * @brief 错误处理器管理器
 * 
 * 负责管理多个错误处理器，并提供统一的错误处理接口。
 */
class ErrorHandlerManager {
public:
    /**
     * @brief 获取单例实例
     * 
     * @return ErrorHandlerManager& 单例引用
     */
    static ErrorHandlerManager& getInstance();

    ~ErrorHandlerManager() = default;

    // 禁止复制和移动
    ErrorHandlerManager(const ErrorHandlerManager&) = delete;
    ErrorHandlerManager& operator=(const ErrorHandlerManager&) = delete;
    ErrorHandlerManager(ErrorHandlerManager&&) = delete;
    ErrorHandlerManager& operator=(ErrorHandlerManager&&) = delete;

    /**
     * @brief 添加错误处理器
     * 
     * @param handler 错误处理器指针
     * @return 是否添加成功
     */
    bool addErrorHandler(const IErrorHandlerPtr& handler);

    /**
     * @brief 移除错误处理器
     * 
     * @param handler 错误处理器指针
     * @return 是否移除成功
     */
    bool removeErrorHandler(const IErrorHandlerPtr& handler);

    /**
     * @brief 处理错误
     * 
     * @param errorCode 错误代码
     * @param errorMessage 错误消息
     * @param errorLevel 错误级别
     * @param moduleName 模块名称
     * @return 是否至少有一个处理器成功处理了错误
     */
    bool handleError(int errorCode, 
                    const std::string& errorMessage, 
                    ErrorLevel errorLevel = ErrorLevel::ERROR, 
                    const std::string& moduleName = "Unknown");

    /**
     * @brief 处理异常
     * 
     * @param exception 异常对象
     * @param errorLevel 错误级别
     * @param moduleName 模块名称
     * @return 是否至少有一个处理器成功处理了异常
     */
    bool handleException(const std::exception& exception, 
                        ErrorLevel errorLevel = ErrorLevel::ERROR, 
                        const std::string& moduleName = "Unknown");

    /**
     * @brief 设置所有错误处理器的激活状态
     * 
     * @param active 是否激活
     */
    void setAllHandlersActive(bool active);

    /**
     * @brief 设置所有错误处理器的最小处理级别
     * 
     * @param level 最小处理级别
     */
    void setAllHandlersMinLevel(ErrorLevel level);

    /**
     * @brief 获取错误处理器数量
     * 
     * @return 错误处理器数量
     */
    size_t getHandlerCount() const;

    /**
     * @brief 清空所有错误处理器
     */
    void clearHandlers();

private:
    ErrorHandlerManager();

    std::vector<IErrorHandlerPtr> m_handlers;
    mutable std::mutex m_mutex;
};

} // namespace ErrorHandling
} // namespace Infrastructure

// 便捷宏定义
#define ERROR_HANDLER (Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance())

#endif // ERRORHANDLERMANAGER_H