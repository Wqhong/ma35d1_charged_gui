#ifndef LOG_MACROS_H
#define LOG_MACROS_H

#include "ILogger.h"
#include "LogFactory.h"

/**
 * @brief 日志宏定义
 * 
 * 提供一组便捷的日志记录宏，简化日志调用语法
 * 支持不同级别的日志记录，以及带模块名称的日志记录
 */

// 基本日志宏定义
#define LOG_DEBUG(format, ...) \
{ \
    auto logger = LogFactory::getInstance().getLogger("default"); \
    if (logger && logger->isLevelEnabled(std::string("default"), LogLevel::DEBUG)) { \
        logger->debugFormat(std::string("default"), format, ##__VA_ARGS__); \
    } \
}

#define LOG_INFO(format, ...) \
{ \
    auto logger = LogFactory::getInstance().getLogger("default"); \
    if (logger && logger->isLevelEnabled(std::string("default"), LogLevel::INFO)) { \
        logger->infoFormat(std::string("default"), format, ##__VA_ARGS__); \
    } \
}

#define LOG_WARNING(format, ...) \
{ \
    auto logger = LogFactory::getInstance().getLogger("default"); \
    if (logger && logger->isLevelEnabled(std::string("default"), LogLevel::WARNING)) { \
        logger->warningFormat(std::string("default"), format, ##__VA_ARGS__); \
    } \
}

#define LOG_ERROR(format, ...) \
{ \
    auto logger = LogFactory::getInstance().getLogger("default"); \
    if (logger && logger->isLevelEnabled(std::string("default"), LogLevel::ERROR)) { \
        logger->errorFormat(std::string("default"), format, ##__VA_ARGS__); \
    } \
}

#define LOG_FATAL(format, ...) \
{ \
    auto logger = LogFactory::getInstance().getLogger("default"); \
    if (logger && logger->isLevelEnabled(std::string("default"), LogLevel::FATAL)) { \
        logger->fatalFormat(std::string("default"), format, ##__VA_ARGS__); \
    } \
}

// 带模块名的日志宏定义
#define LOG_DEBUG_MODULE(module, format, ...) \
{ \
    auto logger = LogFactory::getInstance().getLogger(module); \
    if (logger && logger->isLevelEnabled(std::string(module), LogLevel::DEBUG)) { \
        logger->debugFormat(std::string(module), format, ##__VA_ARGS__); \
    } \
}

#define LOG_INFO_MODULE(module, format, ...) \
{ \
    auto logger = LogFactory::getInstance().getLogger(module); \
    if (logger && logger->isLevelEnabled(std::string(module), LogLevel::INFO)) { \
        logger->infoFormat(std::string(module), format, ##__VA_ARGS__); \
    } \
}

#define LOG_WARNING_MODULE(module, format, ...) \
{ \
    auto logger = LogFactory::getInstance().getLogger(module); \
    if (logger && logger->isLevelEnabled(std::string(module), LogLevel::WARNING)) { \
        logger->warningFormat(std::string(module), format, ##__VA_ARGS__); \
    } \
}

#define LOG_ERROR_MODULE(module, format, ...) \
{ \
    auto logger = LogFactory::getInstance().getLogger(module); \
    if (logger && logger->isLevelEnabled(std::string(module), LogLevel::ERROR)) { \
        logger->errorFormat(std::string(module), format, ##__VA_ARGS__); \
    } \
}

#define LOG_FATAL_MODULE(module, format, ...) \
{ \
    auto logger = LogFactory::getInstance().getLogger(module); \
    if (logger && logger->isLevelEnabled(std::string(module), LogLevel::FATAL)) { \
        logger->fatalFormat(std::string(module), format, ##__VA_ARGS__); \
    } \
}

// 日志级别检查宏
#define IS_LOG_DEBUG_ENABLED(module) \
    (LogFactory::getInstance().getLogger(module) && \
     LogFactory::getInstance().getLogger(module)->isLevelEnabled(LogLevel::DEBUG))

#define IS_LOG_INFO_ENABLED(module) \
    (LogFactory::getInstance().getLogger(module) && \
     LogFactory::getInstance().getLogger(module)->isLevelEnabled(LogLevel::INFO))

#define IS_LOG_WARNING_ENABLED(module) \
    (LogFactory::getInstance().getLogger(module) && \
     LogFactory::getInstance().getLogger(module)->isLevelEnabled(LogLevel::WARNING))

#define IS_LOG_ERROR_ENABLED(module) \
    (LogFactory::getInstance().getLogger(module) && \
     LogFactory::getInstance().getLogger(module)->isLevelEnabled(LogLevel::ERROR))

#define IS_LOG_FATAL_ENABLED(module) \
    (LogFactory::getInstance().getLogger(module) && \
     LogFactory::getInstance().getLogger(module)->isLevelEnabled(LogLevel::FATAL))

// 默认模块的日志级别检查宏
#define IS_DEBUG_ENABLED IS_LOG_DEBUG_ENABLED("default")
#define IS_INFO_ENABLED IS_LOG_INFO_ENABLED("default")
#define IS_WARNING_ENABLED IS_LOG_WARNING_ENABLED("default")
#define IS_ERROR_ENABLED IS_LOG_ERROR_ENABLED("default")
#define IS_FATAL_ENABLED IS_LOG_FATAL_ENABLED("default")

#endif // LOG_MACROS_H