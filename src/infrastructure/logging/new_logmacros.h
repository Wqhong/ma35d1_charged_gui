#ifndef NEW_LOGMACROS_H
#define NEW_LOGMACROS_H

#include <QString>
#include <string>
#include "log_adapter.h"

/**
 * @brief 日志宏定义 - 基于新的日志系统适配器
 * 
 * 这些宏定义与旧的logmacros.h保持一致，
 * 但内部实现使用LogManagerAdapter来调用新的日志系统
 */

// 字符串化辅助宏
#define STRINGIFY(x) #x

#define STRINGIFY_VALUE(x) STRINGIFY(x)

// 字符串化函数名宏
#define STRINGIFY_FUNC(func) STRINGIFY(func)
#define STRINGIFY_FUNC_VALUE(func) STRINGIFY_FUNC(func)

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

// 为了保持向后兼容性，提供简化的调用宏
#define QT_LOG_DEBUG(message) qtLogDebug(message, __FILE__, __LINE__, __FUNCTION__)
#define QT_LOG_INFO(message) qtLogInfo(message, __FILE__, __LINE__, __FUNCTION__)
#define QT_LOG_WARNING(message) qtLogWarning(message, __FILE__, __LINE__, __FUNCTION__)
#define QT_LOG_ERROR(message) qtLogError(message, __FILE__, __LINE__, __FUNCTION__)
#define QT_LOG_FATAL(message) qtLogFatal(message, __FILE__, __LINE__, __FUNCTION__)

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

#endif // NEW_LOGMACROS_H