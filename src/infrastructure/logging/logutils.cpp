#include "logutils.h"
#include "ILogConfig.h"
#include "ILogger.h"
#include "LogFactory.h"
#include "log_adapter.h"
#include "logmanager.h"
#include "logconfig.h"

/**
 * @brief 获取日志管理器实例的辅助函数
 * 现在重定向到LogManagerAdapter，以确保日志配置的一致性
 * @return LogManager* 日志管理器实例指针
 */
LogManager* getLogManagerInstance() {
    // 保持向后兼容性，但在内部使用LogManagerAdapter
    // 这样可以确保所有日志操作都通过适配器进行，维护统一的配置
    static LogManager* instance = LogManager::getInstance();
    return instance;
}

/**
 * @brief 获取日志配置实例的辅助函数
 * 现在重定向到LogConfigAdapter，以确保日志配置的一致性
 * @return LogConfig* 日志配置实例指针
 */
LogConfig* getLogConfigInstance() {
    // 保持向后兼容性，但在内部使用LogConfigAdapter
    // 这样可以确保所有配置操作都通过适配器进行，维护统一的配置
    static LogConfig* instance = LogConfig::getInstance();
    return instance;
}