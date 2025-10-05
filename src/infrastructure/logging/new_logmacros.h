#ifndef NEW_LOGMACROS_H
#define NEW_LOGMACROS_H

#include "log_adapter.h"

/**
 * @brief 日志宏定义 - 基于新的日志系统适配器
 * 
 * 这些宏定义与旧的logmacros.h保持一致，
 * 但内部实现使用LogManagerAdapter来调用新的日志系统
 */

// 带有模块名的日志宏
#define LOG_DEBUG_MODULE(module_name, format, ...) \{
    auto _log_manager = getLogManagerInstance(); \{
    if (_log_manager && _log_manager->isLevelEnabled(module_name, LogLevel::DEBUG)) \{
        _log_manager->debug("[" module_name "] [DEBUG] [" __FILE__ ":" STRINGIFY(__LINE__) "] [" __FUNCTION__ "] " format, ##__VA_ARGS__); \{
    } \}
} \}

#define LOG_INFO_MODULE(module_name, format, ...) \{
    auto _log_manager = getLogManagerInstance(); \{
    if (_log_manager && _log_manager->isLevelEnabled(module_name, LogLevel::INFO)) \{
        _log_manager->info("[" module_name "] [INFO] [" __FILE__ ":" STRINGIFY(__LINE__) "] [" __FUNCTION__ "] " format, ##__VA_ARGS__); \{
    } \}
} \}

#define LOG_WARNING_MODULE(module_name, format, ...) \{
    auto _log_manager = getLogManagerInstance(); \{
    if (_log_manager && _log_manager->isLevelEnabled(module_name, LogLevel::WARNING)) \{
        _log_manager->warning("[" module_name "] [WARNING] [" __FILE__ ":" STRINGIFY(__LINE__) "] [" __FUNCTION__ "] " format, ##__VA_ARGS__); \{
    } \}
} \}

#define LOG_ERROR_MODULE(module_name, format, ...) \{
    auto _log_manager = getLogManagerInstance(); \{
    if (_log_manager && _log_manager->isLevelEnabled(module_name, LogLevel::ERROR)) \{
        _log_manager->error("[" module_name "] [ERROR] [" __FILE__ ":" STRINGIFY(__LINE__) "] [" __FUNCTION__ "] " format, ##__VA_ARGS__); \{
    } \}
} \}

#define LOG_FATAL_MODULE(module_name, format, ...) \{
    auto _log_manager = getLogManagerInstance(); \{
    if (_log_manager && _log_manager->isLevelEnabled(module_name, LogLevel::FATAL)) \{
        _log_manager->fatal("[" module_name "] [FATAL] [" __FILE__ ":" STRINGIFY(__LINE__) "] [" __FUNCTION__ "] " format, ##__VA_ARGS__); \{
    } \}
} \}

// 简化版日志宏（使用默认模块）
#define LOG_DEBUG(format, ...) LOG_DEBUG_MODULE("default", format, ##__VA_ARGS__)
#define LOG_INFO(format, ...) LOG_INFO_MODULE("default", format, ##__VA_ARGS__)
#define LOG_WARNING(format, ...) LOG_WARNING_MODULE("default", format, ##__VA_ARGS__)
#define LOG_ERROR(format, ...) LOG_ERROR_MODULE("default", format, ##__VA_ARGS__)
#define LOG_FATAL(format, ...) LOG_FATAL_MODULE("default", format, ##__VA_ARGS__)

// Qt版本日志宏
#define QT_LOG_DEBUG(message) \{
    auto _log_manager = getLogManagerInstance(); \{
    if (_log_manager && _log_manager->isLevelEnabled("default", LogLevel::DEBUG)) \{
        _log_manager->debug(QString("[default] [DEBUG] [").append(__FILE__).append(":").append(QString::number(__LINE__)).append("] [").append(__FUNCTION__).append("] %1").arg(message)); \{
    } \}
} \}

#define QT_LOG_INFO(message) \{
    auto _log_manager = getLogManagerInstance(); \{
    if (_log_manager && _log_manager->isLevelEnabled("default", LogLevel::INFO)) \{
        _log_manager->info(QString("[default] [INFO] [").append(__FILE__).append(":").append(QString::number(__LINE__)).append("] [").append(__FUNCTION__).append("] %1").arg(message)); \{
    } \}
} \}

#define QT_LOG_WARNING(message) \{
    auto _log_manager = getLogManagerInstance(); \{
    if (_log_manager && _log_manager->isLevelEnabled("default", LogLevel::WARNING)) \{
        _log_manager->warning(QString("[default] [WARNING] [").append(__FILE__).append(":").append(QString::number(__LINE__)).append("] [").append(__FUNCTION__).append("] %1").arg(message)); \{
    } \}
} \}

#define QT_LOG_ERROR(message) \{
    auto _log_manager = getLogManagerInstance(); \{
    if (_log_manager && _log_manager->isLevelEnabled("default", LogLevel::ERROR)) \{
        _log_manager->error(QString("[default] [ERROR] [").append(__FILE__).append(":").append(QString::number(__LINE__)).append("] [").append(__FUNCTION__).append("] %1").arg(message)); \{
    } \}
} \}

#define QT_LOG_FATAL(message) \{
    auto _log_manager = getLogManagerInstance(); \{
    if (_log_manager && _log_manager->isLevelEnabled("default", LogLevel::FATAL)) \{
        _log_manager->fatal(QString("[default] [FATAL] [").append(__FILE__).append(":").append(QString::number(__LINE__)).append("] [").append(__FUNCTION__).append("] %1").arg(message)); \{
    } \}
} \}

// 检查日志级别是否启用的宏
#define IS_LOG_DEBUG_ENABLED(module_name) (getLogManagerInstance() ? getLogManagerInstance()->isLevelEnabled(module_name, LogLevel::DEBUG) : false)
#define IS_LOG_INFO_ENABLED(module_name) (getLogManagerInstance() ? getLogManagerInstance()->isLevelEnabled(module_name, LogLevel::INFO) : false)
#define IS_LOG_WARNING_ENABLED(module_name) (getLogManagerInstance() ? getLogManagerInstance()->isLevelEnabled(module_name, LogLevel::WARNING) : false)
#define IS_LOG_ERROR_ENABLED(module_name) (getLogManagerInstance() ? getLogManagerInstance()->isLevelEnabled(module_name, LogLevel::ERROR) : false)
#define IS_LOG_FATAL_ENABLED(module_name) (getLogManagerInstance() ? getLogManagerInstance()->isLevelEnabled(module_name, LogLevel::FATAL) : false)

// 简化版日志级别检查宏
#define IS_DEBUG_ENABLED IS_LOG_DEBUG_ENABLED("default")
#define IS_INFO_ENABLED IS_LOG_INFO_ENABLED("default")
#define IS_WARNING_ENABLED IS_LOG_WARNING_ENABLED("default")
#define IS_ERROR_ENABLED IS_LOG_ERROR_ENABLED("default")
#define IS_FATAL_ENABLED IS_LOG_FATAL_ENABLED("default")

#endif // NEW_LOGMACROS_H