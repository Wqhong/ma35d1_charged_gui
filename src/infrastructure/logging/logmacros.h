#ifndef LOGMACROS_H
#define LOGMACROS_H

// 前向声明，避免包含整个头文件导致的宏冲突
class LogManager;
class LogConfig;

#include <string>
#include <cstring>

// 包含新的日志系统头文件
#include "ILogger.h"
#include "LogFactory.h"
#include "logconfig.h"

/**
 * @brief 日志宏定义 - 基于新的日志系统适配器
 *
 * 这些宏定义保持了向后兼容性，但内部使用新重构的ILogger接口实现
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

// 为了保持向后兼容性，提供兼容函数
inline LogManager* getLogManagerInstance() {
    // 实际使用LogFactory的单例模式
    // 这里返回nullptr，因为我们不再直接使用LogManager
    return nullptr;
}

inline LogConfig* getLogConfigInstance() {
    // 实际使用LogFactory的配置
    // 这里返回nullptr，因为我们不再直接使用LogConfig
    return nullptr;
}

// 调试日志宏，自动包含函数名和行号
#define LOG_DEBUG(moduleName, format, ...) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled(moduleName, LogLevel::DEBUG)) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            logger->debug(moduleName, buffer); \
        } \
    } while(0)

// 信息日志宏，自动包含函数名和行号
#define LOG_INFO(moduleName, format, ...) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled(moduleName, LogLevel::INFO)) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            logger->info(moduleName, buffer); \
        } \
    } while(0)

// 警告日志宏，自动包含函数名和行号
#define LOG_WARNING(moduleName, format, ...) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled(moduleName, LogLevel::WARNING)) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            logger->warning(moduleName, buffer); \
        } \
    } while(0)

// 错误日志宏，自动包含函数名和行号
#define LOG_ERROR(moduleName, format, ...) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled(moduleName, LogLevel::ERROR)) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            logger->error(moduleName, buffer); \
        } \
    } while(0)

// 致命错误日志宏，自动包含函数名和行号
#define LOG_FATAL(moduleName, format, ...) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled(moduleName, LogLevel::FATAL)) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            logger->fatal(moduleName, buffer); \
        } \
    } while(0)

// 简化版日志宏，使用默认模块名 - 恢复原始签名但使用更安全的实现
#define LOG_D(format, ...) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled("default", LogLevel::DEBUG)) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            logger->debug("default", buffer); \
        } \
    } while(0)

#define LOG_I(format, ...) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled("default", LogLevel::INFO)) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            logger->info("default", buffer); \
        } \
    } while(0)

#define LOG_W(format, ...) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled("default", LogLevel::WARNING)) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            logger->warning("default", buffer); \
        } \
    } while(0)

#define LOG_E(format, ...) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled("default", LogLevel::ERROR)) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            logger->error("default", buffer); \
        } \
    } while(0)

#define LOG_F(format, ...) \
    do { \
        auto logger = LogFactory::getInstance().getLogger(); \
        if (logger && logger->isLevelEnabled("default", LogLevel::FATAL)) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            logger->fatal("default", buffer); \
        } \
    } while(0)

// Qt环境下的日志宏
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

// 简化版Qt日志宏，使用默认模块名
#define QT_LOG_D(message) QT_LOG_DEBUG("default", message)
#define QT_LOG_I(message) QT_LOG_INFO("default", message)
#define QT_LOG_W(message) QT_LOG_WARNING("default", message)
#define QT_LOG_E(message) QT_LOG_ERROR("default", message)
#define QT_LOG_F(message) QT_LOG_FATAL("default", message)

#endif // LOGMACROS_H