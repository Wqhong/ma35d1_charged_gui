#ifndef LOGMACROS_H
#define LOGMACROS_H

#include <string>
#include <cstring>

// 前向声明
class LogManager;
class LogConfig;
enum class LogLevel;


// 声明函数，避免循环依赖
LogManager* getLogManagerInstance();
LogConfig* getLogConfigInstance();

// 日志宏的辅助函数，用于获取函数名和行号
inline std::string getFunctionName(const char* func) {
    const char* begin = strrchr(func, ':');
    if (begin == nullptr) {
        begin = func;
    } else {
        begin += 2; // 跳过 "::"
    }
    return std::string(begin);
}

// 调试日志宏，自动包含函数名和行号
#define LOG_DEBUG(moduleName, format, ...) \    do { \        LogManager* logMgr = getLogManagerInstance(); \        LogConfig* logConfig = getLogConfigInstance(); \        if (logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG) && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \            logMgr->debug("[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG) && logConfig->isFunctionNameEnabled()) { \            logMgr->debug("[%s] %s: " format, __FILE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG) && logConfig->isLineNumberEnabled()) { \            logMgr->debug("[%s:%d] " format, __FILE__, __LINE__, ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG)) { \            logMgr->debug(format, ##__VA_ARGS__); \        } \    } while(0)

// 信息日志宏，自动包含函数名和行号
#define LOG_INFO(moduleName, format, ...) \    do { \        LogManager* logMgr = getLogManagerInstance(); \        LogConfig* logConfig = getLogConfigInstance(); \        if (logMgr->isLevelEnabled(moduleName, LogLevel::INFO) && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \            logMgr->info("[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::INFO) && logConfig->isFunctionNameEnabled()) { \            logMgr->info("[%s] %s: " format, __FILE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::INFO) && logConfig->isLineNumberEnabled()) { \            logMgr->info("[%s:%d] " format, __FILE__, __LINE__, ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::INFO)) { \            logMgr->info(format, ##__VA_ARGS__); \        } \    } while(0)

// 警告日志宏，自动包含函数名和行号
#define LOG_WARNING(moduleName, format, ...) \    do { \        LogManager* logMgr = getLogManagerInstance(); \        LogConfig* logConfig = getLogConfigInstance(); \        if (logMgr->isLevelEnabled(moduleName, LogLevel::WARNING) && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \            logMgr->warning("[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::WARNING) && logConfig->isFunctionNameEnabled()) { \            logMgr->warning("[%s] %s: " format, __FILE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::WARNING) && logConfig->isLineNumberEnabled()) { \            logMgr->warning("[%s:%d] " format, __FILE__, __LINE__, ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::WARNING)) { \            logMgr->warning(format, ##__VA_ARGS__); \        } \    } while(0)

// 错误日志宏，自动包含函数名和行号
#define LOG_ERROR(moduleName, format, ...) \    do { \        LogManager* logMgr = getLogManagerInstance(); \        LogConfig* logConfig = getLogConfigInstance(); \        if (logMgr->isLevelEnabled(moduleName, LogLevel::ERROR) && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \            logMgr->error("[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::ERROR) && logConfig->isFunctionNameEnabled()) { \            logMgr->error("[%s] %s: " format, __FILE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::ERROR) && logConfig->isLineNumberEnabled()) { \            logMgr->error("[%s:%d] " format, __FILE__, __LINE__, ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::ERROR)) { \            logMgr->error(format, ##__VA_ARGS__); \        } \    } while(0)

// 致命错误日志宏，自动包含函数名和行号
#define LOG_FATAL(moduleName, format, ...) \    do { \        LogManager* logMgr = getLogManagerInstance(); \        LogConfig* logConfig = getLogConfigInstance(); \        if (logMgr->isLevelEnabled(moduleName, LogLevel::FATAL) && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \            logMgr->fatal("[%s:%d] %s: " format, __FILE__, __LINE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::FATAL) && logConfig->isFunctionNameEnabled()) { \            logMgr->fatal("[%s] %s: " format, __FILE__, getFunctionName(__FUNCTION__).c_str(), ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::FATAL) && logConfig->isLineNumberEnabled()) { \            logMgr->fatal("[%s:%d] " format, __FILE__, __LINE__, ##__VA_ARGS__); \        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::FATAL)) { \            logMgr->fatal(format, ##__VA_ARGS__); \        } \    } while(0)

// 简化版日志宏，使用默认模块名
#define LOG_D(format, ...) LOG_DEBUG("default", format, ##__VA_ARGS__)
#define LOG_I(format, ...) LOG_INFO("default", format, ##__VA_ARGS__)
#define LOG_W(format, ...) LOG_WARNING("default", format, ##__VA_ARGS__)
#define LOG_E(format, ...) LOG_ERROR("default", format, ##__VA_ARGS__)
#define LOG_F(format, ...) LOG_FATAL("default", format, ##__VA_ARGS__)

// Qt环境下的日志宏
#define QT_LOG_DEBUG(moduleName, message) \
    do { \
        LogManager* logMgr = getLogManagerInstance(); \
        LogConfig* logConfig = getLogConfigInstance(); \
        if (logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG) && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \
            logMgr->debug(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG) && logConfig->isFunctionNameEnabled()) { \
            logMgr->debug(QString("[%1] %2: %3").arg(__FILE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG) && logConfig->isLineNumberEnabled()) { \
            logMgr->debug(QString("[%1:%2] %3").arg(__FILE__).arg(__LINE__).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::DEBUG)) { \
            logMgr->debug(message); \
        } \
    } while(0)

#define QT_LOG_INFO(moduleName, message) \
    do { \
        LogManager* logMgr = getLogManagerInstance(); \
        LogConfig* logConfig = getLogConfigInstance(); \
        if (logMgr->isLevelEnabled(moduleName, LogLevel::INFO) && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \
            logMgr->info(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::INFO) && logConfig->isFunctionNameEnabled()) { \
            logMgr->info(QString("[%1] %2: %3").arg(__FILE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::INFO) && logConfig->isLineNumberEnabled()) { \
            logMgr->info(QString("[%1:%2] %3").arg(__FILE__).arg(__LINE__).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::INFO)) { \
            logMgr->info(message); \
        } \
    } while(0)

#define QT_LOG_WARNING(moduleName, message) \
    do { \
        LogManager* logMgr = getLogManagerInstance(); \
        LogConfig* logConfig = getLogConfigInstance(); \
        if (logMgr->isLevelEnabled(moduleName, LogLevel::WARNING) && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \
            logMgr->warning(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::WARNING) && logConfig->isFunctionNameEnabled()) { \
            logMgr->warning(QString("[%1] %2: %3").arg(__FILE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::WARNING) && logConfig->isLineNumberEnabled()) { \
            logMgr->warning(QString("[%1:%2] %3").arg(__FILE__).arg(__LINE__).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::WARNING)) { \
            logMgr->warning(message); \
        } \
    } while(0)

#define QT_LOG_ERROR(moduleName, message) \
    do { \
        LogManager* logMgr = getLogManagerInstance(); \
        LogConfig* logConfig = getLogConfigInstance(); \
        if (logMgr->isLevelEnabled(moduleName, LogLevel::ERROR) && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \
            logMgr->error(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::ERROR) && logConfig->isFunctionNameEnabled()) { \
            logMgr->error(QString("[%1] %2: %3").arg(__FILE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::ERROR) && logConfig->isLineNumberEnabled()) { \
            logMgr->error(QString("[%1:%2] %3").arg(__FILE__).arg(__LINE__).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::ERROR)) { \
            logMgr->error(message); \
        } \
    } while(0)

#define QT_LOG_FATAL(moduleName, message) \
    do { \
        LogManager* logMgr = getLogManagerInstance(); \
        LogConfig* logConfig = getLogConfigInstance(); \
        if (logMgr->isLevelEnabled(moduleName, LogLevel::FATAL) && logConfig->isFunctionNameEnabled() && logConfig->isLineNumberEnabled()) { \
            logMgr->fatal(QString("[%1:%2] %3: %4").arg(__FILE__).arg(__LINE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::FATAL) && logConfig->isFunctionNameEnabled()) { \
            logMgr->fatal(QString("[%1] %2: %3").arg(__FILE__).arg(QString::fromStdString(getFunctionName(__FUNCTION__))).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::FATAL) && logConfig->isLineNumberEnabled()) { \
            logMgr->fatal(QString("[%1:%2] %3").arg(__FILE__).arg(__LINE__).arg(message)); \
        } else if (logMgr->isLevelEnabled(moduleName, LogLevel::FATAL)) { \
            logMgr->fatal(message); \
        } \
    } while(0)

// 简化版Qt日志宏，使用默认模块名
#define QT_LOG_D(message) QT_LOG_DEBUG("default", message)
#define QT_LOG_I(message) QT_LOG_INFO("default", message)
#define QT_LOG_W(message) QT_LOG_WARNING("default", message)
#define QT_LOG_E(message) QT_LOG_ERROR("default", message)
#define QT_LOG_F(message) QT_LOG_FATAL("default", message)

#endif // LOGMACROS_H