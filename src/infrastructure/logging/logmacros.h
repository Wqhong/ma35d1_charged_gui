#ifndef LOGMACROS_H
#define LOGMACROS_H

// 包含所需的头文件
#include "logmanager.h"
#include "logconfig.h"
#include <string>
#include <cstring>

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
#define LOG_MODULE_DEBUG(moduleName, format, ...) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s] [%s:%d] %s: " format, moduleName, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            manager->log(LogLevel::DEBUG, buffer); \
        } \
    } while(0)

// 信息日志宏，自动包含函数名和行号
#define LOG_MODULE_INFO(moduleName, format, ...) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s] [%s:%d] %s: " format, moduleName, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            manager->log(LogLevel::INFO, buffer); \
        } \
    } while(0)

// 警告日志宏，自动包含函数名和行号
#define LOG_MODULE_WARNING(moduleName, format, ...) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s] [%s:%d] %s: " format, moduleName, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            manager->log(LogLevel::WARNING, buffer); \
        } \
    } while(0)

// 错误日志宏，自动包含函数名和行号
#define LOG_MODULE_ERROR(moduleName, format, ...) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s] [%s:%d] %s: " format, moduleName, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            manager->log(LogLevel::ERROR, buffer); \
        } \
    } while(0)

// 致命错误日志宏，自动包含函数名和行号
#define LOG_MODULE_FATAL(moduleName, format, ...) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[%s] [%s:%d] %s: " format, moduleName, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            manager->log(LogLevel::FATAL, buffer); \
        } \
    } while(0)

// 简化版日志宏，使用默认模块名 - 恢复原始签名但使用更安全的实现
#define LOG_D(format, ...) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[default] [%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            manager->log(LogLevel::DEBUG, buffer); \
        } \
    } while(0)

#define LOG_I(format, ...) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[default] [%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            manager->log(LogLevel::INFO, buffer); \
        } \
    } while(0)

#define LOG_W(format, ...) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[default] [%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            manager->log(LogLevel::WARNING, buffer); \
        } \
    } while(0)

#define LOG_E(format, ...) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[default] [%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            manager->log(LogLevel::ERROR, buffer); \
        } \
    } while(0)

#define LOG_F(format, ...) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            char buffer[4096]; \
            snprintf(buffer, sizeof(buffer), "[default] [%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \
            manager->log(LogLevel::FATAL, buffer); \
        } \
    } while(0)

// Qt环境下的日志宏
#define QT_LOG_DEBUG(moduleName, message) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            std::string fullMessage = "[" + std::string(moduleName) + "] " + message.toStdString(); \
            manager->log(LogLevel::DEBUG, fullMessage.c_str()); \
        } \
    } while(0)

#define QT_LOG_INFO(moduleName, message) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            std::string fullMessage = "[" + std::string(moduleName) + "] " + message.toStdString(); \
            manager->log(LogLevel::INFO, fullMessage.c_str()); \
        } \
    } while(0)

#define QT_LOG_WARNING(moduleName, message) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            std::string fullMessage = "[" + std::string(moduleName) + "] " + message.toStdString(); \
            manager->log(LogLevel::WARNING, fullMessage.c_str()); \
        } \
    } while(0)

#define QT_LOG_ERROR(moduleName, message) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            std::string fullMessage = "[" + std::string(moduleName) + "] " + message.toStdString(); \
            manager->log(LogLevel::ERROR, fullMessage.c_str()); \
        } \
    } while(0)

#define QT_LOG_FATAL(moduleName, message) \
    do { \
        LogManager* manager = LogManager::getInstance(); \
        if (manager) { \
            std::string fullMessage = "[" + std::string(moduleName) + "] " + message.toStdString(); \
            manager->log(LogLevel::FATAL, fullMessage.c_str()); \
        } \
    } while(0)

// 简化版Qt日志宏，使用默认模块名
#define QT_LOG_D(message) QT_LOG_DEBUG("default", message)
#define QT_LOG_I(message) QT_LOG_INFO("default", message)
#define QT_LOG_W(message) QT_LOG_WARNING("default", message)
#define QT_LOG_E(message) QT_LOG_ERROR("default", message)
#define QT_LOG_F(message) QT_LOG_FATAL("default", message)

#endif // LOGMACROS_H