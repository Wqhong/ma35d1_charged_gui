#ifndef NEW_LOGMACROS_H
#define NEW_LOGMACROS_H

#include <QString>
#include <string>
#include <cstring>
#include "log_adapter.h"
#include "logutils.h"
#include "logmanager.h"
#include "logconfig.h"

/**
 * @brief 日志宏定义 - 基于新的日志系统适配器
 * 
 * 这些宏定义与旧的logmacros.h保持一致，
 * 但内部实现使用LogManagerAdapter来调用新的日志系统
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

// 字符串化辅助宏
#define STRINGIFY(x) #x

#define STRINGIFY_VALUE(x) STRINGIFY(x)

// 字符串化函数名宏
#define STRINGIFY_FUNC(func) STRINGIFY(func)
#define STRINGIFY_FUNC_VALUE(func) STRINGIFY_FUNC(func)

// 注意：getLogManagerInstance()和getLogConfigInstance()函数的声明在logutils.h中定义
// 这里不再重复定义，以避免函数重载歧义

// 使用内联函数替代宏定义
inline void logDebugModule(const std::string& module_name, const std::string& message) {
    auto _log_manager = getLogManagerInstance();
    if (_log_manager && _log_manager->isLevelEnabled(module_name, LogLevel::DEBUG)) {
        QString logMessage = QString("[%1] %2").arg(QString::fromStdString(module_name)).arg(QString::fromStdString(message));
        _log_manager->debug(logMessage);
    }
}

inline void logInfoModule(const std::string& module_name, const std::string& message) {
    auto _log_manager = getLogManagerInstance();
    if (_log_manager && _log_manager->isLevelEnabled(module_name, LogLevel::INFO)) {
        QString logMessage = QString("[%1] %2").arg(QString::fromStdString(module_name)).arg(QString::fromStdString(message));
        _log_manager->info(logMessage);
    }
}

inline void logWarningModule(const std::string& module_name, const std::string& message) {
    auto _log_manager = getLogManagerInstance();
    if (_log_manager && _log_manager->isLevelEnabled(module_name, LogLevel::WARNING)) {
        QString logMessage = QString("[%1] %2").arg(QString::fromStdString(module_name)).arg(QString::fromStdString(message));
        _log_manager->warning(logMessage);
    }
}

inline void logErrorModule(const std::string& module_name, const std::string& message) {
    auto _log_manager = getLogManagerInstance();
    if (_log_manager && _log_manager->isLevelEnabled(module_name, LogLevel::ERROR)) {
        QString logMessage = QString("[%1] %2").arg(QString::fromStdString(module_name)).arg(QString::fromStdString(message));
        _log_manager->error(logMessage);
    }
}

inline void logFatalModule(const std::string& module_name, const std::string& message) {
    auto _log_manager = getLogManagerInstance();
    if (_log_manager && _log_manager->isLevelEnabled(module_name, LogLevel::FATAL)) {
        QString logMessage = QString("[%1] %2").arg(QString::fromStdString(module_name)).arg(QString::fromStdString(message));
        _log_manager->fatal(logMessage);
    }
}

// 简化版日志函数（使用默认模块）
inline void logDebug(const std::string& message) {
    logDebugModule("default", message);
}

inline void logInfo(const std::string& message) {
    logInfoModule("default", message);
}

inline void logWarning(const std::string& message) {
    logWarningModule("default", message);
}

inline void logError(const std::string& message) {
    logErrorModule("default", message);
}

inline void logFatal(const std::string& message) {
    logFatalModule("default", message);
}

// Qt版本日志函数
inline void qtLogDebug(const QString& message, const char* file, int line, const char* func) {
    auto _log_manager = getLogManagerInstance();
    if (_log_manager && _log_manager->isLevelEnabled("default", LogLevel::DEBUG)) {
        QString logMessage = QString("[default] [DEBUG] [%1:%2] [%3] %4").arg(file).arg(line).arg(func).arg(message);
        _log_manager->debug(logMessage);
    }
}

inline void qtLogInfo(const QString& message, const char* file, int line, const char* func) {
    auto _log_manager = getLogManagerInstance();
    if (_log_manager && _log_manager->isLevelEnabled("default", LogLevel::INFO)) {
        QString logMessage = QString("[default] [INFO] [%1:%2] [%3] %4").arg(file).arg(line).arg(func).arg(message);
        _log_manager->info(logMessage);
    }
}

inline void qtLogWarning(const QString& message, const char* file, int line, const char* func) {
    auto _log_manager = getLogManagerInstance();
    if (_log_manager && _log_manager->isLevelEnabled("default", LogLevel::WARNING)) {
        QString logMessage = QString("[default] [WARNING] [%1:%2] [%3] %4").arg(file).arg(line).arg(func).arg(message);
        _log_manager->warning(logMessage);
    }
}

inline void qtLogError(const QString& message, const char* file, int line, const char* func) {
    auto _log_manager = getLogManagerInstance();
    if (_log_manager && _log_manager->isLevelEnabled("default", LogLevel::ERROR)) {
        QString logMessage = QString("[default] [ERROR] [%1:%2] [%3] %4").arg(file).arg(line).arg(func).arg(message);
        _log_manager->error(logMessage);
    }
}

inline void qtLogFatal(const QString& message, const char* file, int line, const char* func) {
    auto _log_manager = getLogManagerInstance();
    if (_log_manager && _log_manager->isLevelEnabled("default", LogLevel::FATAL)) {
        QString logMessage = QString("[default] [FATAL] [%1:%2] [%3] %4").arg(file).arg(line).arg(func).arg(message);
        _log_manager->fatal(logMessage);
    }
}

// 日志级别控制函数
inline bool isLogLevelEnabled(const std::string& module_name, LogLevel level) {
    auto _log_manager = getLogManagerInstance();
    return _log_manager && _log_manager->isLevelEnabled(module_name, level);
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
    va_list args;
    va_start(args, format);
    getLogManagerInstance()->debug(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(QString::vasprintf(format, args)));
    va_end(args);
}

inline void logInfo(const char* moduleName, const char* format, ...) {
    va_list args;
    va_start(args, format);
    getLogManagerInstance()->info(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(QString::vasprintf(format, args)));
    va_end(args);
}

inline void logWarning(const char* moduleName, const char* format, ...) {
    va_list args;
    va_start(args, format);
    getLogManagerInstance()->warning(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(QString::vasprintf(format, args)));
    va_end(args);
}

inline void logError(const char* moduleName, const char* format, ...) {
    va_list args;
    va_start(args, format);
    getLogManagerInstance()->error(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(QString::vasprintf(format, args)));
    va_end(args);
}

inline void logFatal(const char* moduleName, const char* format, ...) {
    va_list args;
    va_start(args, format);
    getLogManagerInstance()->fatal(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(QString::vasprintf(format, args)));
    va_end(args);
}

// 两参数版本的日志函数（使用默认模块名）
inline void logDebug(const char* format, ...) {
    va_list args;
    va_start(args, format);
    getLogManagerInstance()->debug(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(QString::vasprintf(format, args)));
    va_end(args);
}

inline void logInfo(const char* format, ...) {
    va_list args;
    va_start(args, format);
    getLogManagerInstance()->info(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(QString::vasprintf(format, args)));
    va_end(args);
}

inline void logWarning(const char* format, ...) {
    va_list args;
    va_start(args, format);
    getLogManagerInstance()->warning(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(QString::vasprintf(format, args)));
    va_end(args);
}

inline void logError(const char* format, ...) {
    va_list args;
    va_start(args, format);
    getLogManagerInstance()->error(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(QString::vasprintf(format, args)));
    va_end(args);
}

inline void logFatal(const char* format, ...) {
    va_list args;
    va_start(args, format);
    getLogManagerInstance()->fatal(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(QString::vasprintf(format, args)));
    va_end(args);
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
// Qt版本日志宏
#define QT_LOG_DEBUG(moduleName, message) \
    do { \
        auto logMgr = getLogManagerInstance(); \
        auto logConfig = getLogConfigInstance(); \
        if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG) && logConfig && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \
            logMgr->debug(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG) && logConfig && logConfig->isFunctionNameEnabled()) { \
            logMgr->debug(QString("[%1] %2: %3").arg(__FILE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG) && logConfig && logConfig->isLineNumberEnabled()) { \
            logMgr->debug(QString("[%1:%2] %3").arg(__FILE__).arg(__LINE__).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG)) { \
            logMgr->debug(message); \
        } \
    } while(0)

#define QT_LOG_INFO(moduleName, message) \
    do { \
        auto logMgr = getLogManagerInstance(); \
        auto logConfig = getLogConfigInstance(); \
        if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::INFO) && logConfig && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \
            logMgr->info(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::INFO) && logConfig && logConfig->isFunctionNameEnabled()) { \
            logMgr->info(QString("[%1] %2: %3").arg(__FILE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::INFO) && logConfig && logConfig->isLineNumberEnabled()) { \
            logMgr->info(QString("[%1:%2] %3").arg(__FILE__).arg(__LINE__).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::INFO)) { \
            logMgr->info(message); \
        } \
    } while(0)

#define QT_LOG_WARNING(moduleName, message) \
    do { \
        auto logMgr = getLogManagerInstance(); \
        auto logConfig = getLogConfigInstance(); \
        if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::WARNING) && logConfig && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \
            logMgr->warning(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::WARNING) && logConfig && logConfig->isFunctionNameEnabled()) { \
            logMgr->warning(QString("[%1] %2: %3").arg(__FILE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::WARNING) && logConfig && logConfig->isLineNumberEnabled()) { \
            logMgr->warning(QString("[%1:%2] %3").arg(__FILE__).arg(__LINE__).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::WARNING)) { \
            logMgr->warning(message); \
        } \
    } while(0)

#define QT_LOG_ERROR(moduleName, message) \
    do { \
        auto logMgr = getLogManagerInstance(); \
        auto logConfig = getLogConfigInstance(); \
        if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::ERROR) && logConfig && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \
            logMgr->error(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::ERROR) && logConfig && logConfig->isFunctionNameEnabled()) { \
            logMgr->error(QString("[%1] %2: %3").arg(__FILE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::ERROR) && logConfig && logConfig->isLineNumberEnabled()) { \
            logMgr->error(QString("[%1:%2] %3").arg(__FILE__).arg(__LINE__).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::ERROR)) { \
            logMgr->error(message); \
        } \
    } while(0)

#define QT_LOG_FATAL(moduleName, message) \
    do { \
        auto logMgr = getLogManagerInstance(); \
        auto logConfig = getLogConfigInstance(); \
        if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::FATAL) && logConfig && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \
            logMgr->fatal(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::FATAL) && logConfig && logConfig->isFunctionNameEnabled()) { \
            logMgr->fatal(QString("[%1] %2: %3").arg(__FILE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::FATAL) && logConfig && logConfig->isLineNumberEnabled()) { \
            logMgr->fatal(QString("[%1:%2] %3").arg(__FILE__).arg(__LINE__).arg(message)); \
        } else if (logMgr && logMgr->isLevelEnabled(moduleName, LogLevel::FATAL)) { \
            logMgr->fatal(message); \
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