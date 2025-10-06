#ifndef NEW_LOGMACROS_H
#define NEW_LOGMACROS_H

#include <QString>
#include <string>
#include <cstring>
#include <chrono>
#include "ILogger.h"
#include "LogFactory.h"

/**
 * @brief 日志宏定义 - 基于新的日志系统适配器
 *
 * 这些宏定义基于新重构的ILogger接口实现，
 * 提供了丰富的日志功能支持
 */

// 日志宏的辅助函数，用于获取函数名
inline std::string getFunctionName(const char* func) {
    const char* begin = strrchr(func, ':');
    if (begin == nullptr) {
        begin = func;
    } else {
        begin += 2; // 跳过 "::"
    }
    return std::string(begin);
}

// 使用内联函数替代宏定义 - 通过新的ILogger接口实现
inline void logDebugModule(const std::string& module_name, const std::string& message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(module_name, LogLevel::DEBUG)) {
        logger->log(LogLevel::DEBUG, module_name, message, __FILE__, __LINE__);
    }
}

// C风格字符串重载
inline void logDebugModule(const char* module_name, const char* message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(module_name, LogLevel::DEBUG)) {
        logger->log(LogLevel::DEBUG, module_name, message, __FILE__, __LINE__);
    }
}

inline void logInfoModule(const std::string& module_name, const std::string& message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(module_name, LogLevel::INFO)) {
        logger->log(LogLevel::INFO, module_name, message, __FILE__, __LINE__);
    }
}

// C风格字符串重载
inline void logInfoModule(const char* module_name, const char* message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(module_name, LogLevel::INFO)) {
        logger->log(LogLevel::INFO, module_name, message, __FILE__, __LINE__);
    }
}

inline void logWarningModule(const std::string& module_name, const std::string& message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(module_name, LogLevel::WARNING)) {
        logger->log(LogLevel::WARNING, module_name, message, __FILE__, __LINE__);
    }
}

// C风格字符串重载
inline void logWarningModule(const char* module_name, const char* message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(module_name, LogLevel::WARNING)) {
        logger->log(LogLevel::WARNING, module_name, message, __FILE__, __LINE__);
    }
}

inline void logErrorModule(const std::string& module_name, const std::string& message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(module_name, LogLevel::ERROR)) {
        logger->log(LogLevel::ERROR, module_name, message, __FILE__, __LINE__);
    }
}

// C风格字符串重载
inline void logErrorModule(const char* module_name, const char* message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(module_name, LogLevel::ERROR)) {
        logger->log(LogLevel::ERROR, module_name, message, __FILE__, __LINE__);
    }
}

inline void logFatalModule(const std::string& module_name, const std::string& message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(module_name, LogLevel::FATAL)) {
        logger->log(LogLevel::FATAL, module_name, message, __FILE__, __LINE__);
    }
}

// C风格字符串重载
inline void logFatalModule(const char* module_name, const char* message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(module_name, LogLevel::FATAL)) {
        logger->log(LogLevel::FATAL, module_name, message, __FILE__, __LINE__);
    }
}

// 简化版日志函数（使用默认模块）
inline void logDebug(const std::string& message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::DEBUG)) {
        logger->log(LogLevel::DEBUG, "", message, __FILE__, __LINE__);
    }
}

inline void logInfo(const std::string& message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::INFO)) {
        logger->log(LogLevel::INFO, "", message, __FILE__, __LINE__);
    }
}

inline void logWarning(const std::string& message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::WARNING)) {
        logger->log(LogLevel::WARNING, "", message, __FILE__, __LINE__);
    }
}

inline void logError(const std::string& message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::ERROR)) {
        logger->log(LogLevel::ERROR, "", message, __FILE__, __LINE__);
    }
}

inline void logFatal(const std::string& message) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::FATAL)) {
        logger->log(LogLevel::FATAL, "", message, __FILE__, __LINE__);
    }
}

// Qt版本日志函数
inline void qtLogDebug(const QString& message, const char* file, int line, const char* func) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::DEBUG)) {
        logger->log(LogLevel::DEBUG, "default", message.toStdString(), file, line);
    }
}

inline void qtLogInfo(const QString& message, const char* file, int line, const char* func) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::INFO)) {
        logger->log(LogLevel::INFO, "default", message.toStdString(), file, line);
    }
}

inline void qtLogWarning(const QString& message, const char* file, int line, const char* func) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::WARNING)) {
        logger->log(LogLevel::WARNING, "default", message.toStdString(), file, line);
    }
}

inline void qtLogError(const QString& message, const char* file, int line, const char* func) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::ERROR)) {
        logger->log(LogLevel::ERROR, "default", message.toStdString(), file, line);
    }
}

inline void qtLogFatal(const QString& message, const char* file, int line, const char* func) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::FATAL)) {
        logger->log(LogLevel::FATAL, "default", message.toStdString(), file, line);
    }
}

// 日志级别控制函数 - 使用新的ILogger接口实现
inline bool isLogLevelEnabled(const std::string& module_name, LogLevel level) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger) {
        return logger->isLevelEnabled(module_name, level);
    }
    return false;
}

// 带模块名的日志级别检查函数
inline bool isLogDebugEnabled(const std::string& module_name) {
    return isLogLevelEnabled(module_name, LogLevel::DEBUG);
}

inline bool isLogInfoEnabled(const std::string& module_name) {
    return isLogLevelEnabled(module_name, LogLevel::INFO);
}

inline bool isLogWarningEnabled(const std::string& module_name) {
    return isLogLevelEnabled(module_name, LogLevel::WARNING);
}

inline bool isLogErrorEnabled(const std::string& module_name) {
    return isLogLevelEnabled(module_name, LogLevel::ERROR);
}

inline bool isLogFatalEnabled(const std::string& module_name) {
    return isLogLevelEnabled(module_name, LogLevel::FATAL);
}

// 简化版日志级别检查函数（使用默认模块）
inline bool isDebugEnabled() {
    return isLogDebugEnabled("default");
}

inline bool isInfoEnabled() {
    return isLogInfoEnabled("default");
}

inline bool isWarningEnabled() {
    return isLogWarningEnabled("default");
}

inline bool isErrorEnabled() {
    return isLogErrorEnabled("default");
}

inline bool isFatalEnabled() {
    return isLogFatalEnabled("default");
}

// 为了保持向后兼容性，提供宏定义
#define IS_LOG_LEVEL_ENABLED(module_name, level) isLogLevelEnabled(module_name, level)
#define IS_LOG_DEBUG_ENABLED(module_name) isLogDebugEnabled(module_name)
#define IS_LOG_INFO_ENABLED(module_name) isLogInfoEnabled(module_name)
#define IS_LOG_WARNING_ENABLED(module_name) isLogWarningEnabled(module_name)
#define IS_LOG_ERROR_ENABLED(module_name) isLogErrorEnabled(module_name)
#define IS_LOG_FATAL_ENABLED(module_name) isLogFatalEnabled(module_name)
#define IS_DEBUG_ENABLED isDebugEnabled()
#define IS_INFO_ENABLED isInfoEnabled()
#define IS_WARNING_ENABLED isWarningEnabled()
#define IS_ERROR_ENABLED isErrorEnabled()
#define IS_FATAL_ENABLED isFatalEnabled()

// 使用内联函数实现的日志宏系统
// 三参数版本的日志函数
inline void logDebug(const char* moduleName, const char* format, ...) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(moduleName, LogLevel::DEBUG)) {
        va_list args;
        va_start(args, format);
        // 格式化消息
        char buffer[4096];
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        logger->log(LogLevel::DEBUG, moduleName, buffer, __FILE__, __LINE__);
    }
}

inline void logInfo(const char* moduleName, const char* format, ...) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(moduleName, LogLevel::INFO)) {
        va_list args;
        va_start(args, format);
        // 格式化消息
        char buffer[4096];
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        logger->log(LogLevel::INFO, moduleName, buffer, __FILE__, __LINE__);
    }
}

inline void logWarning(const char* moduleName, const char* format, ...) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(moduleName, LogLevel::WARNING)) {
        va_list args;
        va_start(args, format);
        // 格式化消息
        char buffer[4096];
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        logger->log(LogLevel::WARNING, moduleName, buffer, __FILE__, __LINE__);
    }
}

inline void logError(const char* moduleName, const char* format, ...) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(moduleName, LogLevel::ERROR)) {
        va_list args;
        va_start(args, format);
        // 格式化消息
        char buffer[4096];
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        logger->log(LogLevel::ERROR, moduleName, buffer, __FILE__, __LINE__);
    }
}

inline void logFatal(const char* moduleName, const char* format, ...) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(moduleName, LogLevel::FATAL)) {
        va_list args;
        va_start(args, format);
        // 格式化消息
        char buffer[4096];
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        logger->log(LogLevel::FATAL, moduleName, buffer, __FILE__, __LINE__);
    }
}

// 两参数版本的日志函数（使用默认模块名）
inline void logDebug(const char* format, ...) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::DEBUG)) {
        va_list args;
        va_start(args, format);
        // 格式化消息
        char buffer[4096];
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        logger->log(LogLevel::DEBUG, "", buffer, __FILE__, __LINE__);
    }
}

inline void logInfo(const char* format, ...) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::INFO)) {
        va_list args;
        va_start(args, format);
        // 格式化消息
        char buffer[4096];
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        logger->log(LogLevel::INFO, "", buffer, __FILE__, __LINE__);
    }
}

inline void logWarning(const char* format, ...) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::WARNING)) {
        va_list args;
        va_start(args, format);
        // 格式化消息
        char buffer[4096];
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        logger->log(LogLevel::WARNING, "", buffer, __FILE__, __LINE__);
    }
}

inline void logError(const char* format, ...) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::ERROR)) {
        va_list args;
        va_start(args, format);
        // 格式化消息
        char buffer[4096];
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        logger->log(LogLevel::ERROR, "", buffer, __FILE__, __LINE__);
    }
}

inline void logFatal(const char* format, ...) {
    auto logger = LogFactory::getInstance().getLogger();
    if (logger && logger->isLevelEnabled(LogLevel::FATAL)) {
        va_list args;
        va_start(args, format);
        // 格式化消息
        char buffer[4096];
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        logger->log(LogLevel::FATAL, "", buffer, __FILE__, __LINE__);
    }
}

// 日志宏定义
#ifndef LOG_DEBUG
#define LOG_DEBUG(moduleName, format, ...) logDebug(moduleName, format, ##__VA_ARGS__)
#endif
#ifndef LOG_INFO
#define LOG_INFO(moduleName, format, ...) logInfo(moduleName, format, ##__VA_ARGS__)
#endif
#ifndef LOG_WARNING
#define LOG_WARNING(moduleName, format, ...) logWarning(moduleName, format, ##__VA_ARGS__)
#endif
#ifndef LOG_ERROR
#define LOG_ERROR(moduleName, format, ...) logError(moduleName, format, ##__VA_ARGS__)
#endif
#ifndef LOG_FATAL
#define LOG_FATAL(moduleName, format, ...) logFatal(moduleName, format, ##__VA_ARGS__)
#endif

// 简化版日志宏（使用默认模块名）

#ifdef QT_CORE_LIB
// Qt版本日志宏 - 通过ILogger接口统一访问
#define QT_LOG_DEBUG(moduleName, message) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled(LogLevel::DEBUG)) { \
            logger->log(LogLevel::DEBUG, moduleName, "%s", __FILE__, __LINE__, message.toStdString().c_str()); \
        } \
    } while(0)

#define QT_LOG_INFO(moduleName, message) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled(LogLevel::INFO)) { \
            logger->log(LogLevel::INFO, moduleName, "%s", __FILE__, __LINE__, message.toStdString().c_str()); \
        } \
    } while(0)

#define QT_LOG_WARNING(moduleName, message) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled(LogLevel::WARNING)) { \
            logger->log(LogLevel::WARNING, moduleName, "%s", __FILE__, __LINE__, message.toStdString().c_str()); \
        } \
    } while(0)

#define QT_LOG_ERROR(moduleName, message) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled(LogLevel::ERROR)) { \
            logger->log(LogLevel::ERROR, moduleName, "%s", __FILE__, __LINE__, message.toStdString().c_str()); \
        } \
    } while(0)

#define QT_LOG_FATAL(moduleName, message) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled(LogLevel::FATAL)) { \
            logger->log(LogLevel::FATAL, moduleName, "%s", __FILE__, __LINE__, message.toStdString().c_str()); \
        } \
    } while(0)

// Qt简化版日志宏
#define QT_LOG_D(message) QT_LOG_DEBUG("default", message)
#define QT_LOG_I(message) QT_LOG_INFO("default", message)
#define QT_LOG_W(message) QT_LOG_WARNING("default", message)
#define QT_LOG_E(message) QT_LOG_ERROR("default", message)
#define QT_LOG_F(message) QT_LOG_FATAL("default", message)
#endif // QT_CORE_LIB

// 简化版日志宏，使用默认模块名
#define LOG_D(format, ...) LOG_DEBUG("default", format, ##__VA_ARGS__)
#define LOG_I(format, ...) LOG_INFO("default", format, ##__VA_ARGS__)
#define LOG_W(format, ...) LOG_WARNING("default", format, ##__VA_ARGS__)
#define LOG_E(format, ...) LOG_ERROR("default", format, ##__VA_ARGS__)
#define LOG_F(format, ...) LOG_FATAL("default", format, ##__VA_ARGS__)

#endif // NEW_LOGMACROS_H