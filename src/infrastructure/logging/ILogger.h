#ifndef ILOGGER_H
#define ILOGGER_H

#include <string>
#include <cstdarg>

// 日志级别枚举
enum class LogLevel {
    DEBUG = 0,   // 调试信息，仅在开发环境使用
    INFO = 1,    // 普通信息，记录正常运行状态
    WARNING = 2, // 警告信息，不影响程序运行但需要关注
    ERROR = 3,   // 错误信息，发生了错误但程序仍能继续运行
    FATAL = 4    // 致命错误，程序无法继续运行
};

/**
 * @brief 日志接口类
 * 
 * 定义日志系统的抽象接口，使日志系统可以有多种实现
 * 支持不同日志级别、线程安全、控制台和文件输出
 */
class ILogger {
public:
    virtual ~ILogger() = default;

    /**
     * @brief 初始化日志系统
     * @return 是否初始化成功
     */
    virtual bool initialize() = 0;

    /**
     * @brief 设置日志级别
     * @param level 日志级别
     */
    virtual void setLogLevel(LogLevel level) = 0;

    /**
     * @brief 获取当前日志级别
     * @return 当前日志级别
     */
    virtual LogLevel getLogLevel() const = 0;

    /**
     * @brief 设置是否启用控制台输出
     * @param enable 是否启用控制台输出
     */
    virtual void setConsoleOutputEnabled(bool enable) = 0;

    /**
     * @brief 获取控制台输出是否启用
     * @return 控制台输出是否启用
     */
    virtual bool isConsoleOutputEnabled() const = 0;

    /**
     * @brief 关闭日志系统
     */
    virtual void shutdown() = 0;

    /**
     * @brief 输出调试日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void debug(const char* format, ...) = 0;

    /**
     * @brief 输出信息日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void info(const char* format, ...) = 0;

    /**
     * @brief 输出警告日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void warning(const char* format, ...) = 0;

    /**
     * @brief 输出错误日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void error(const char* format, ...) = 0;

    /**
     * @brief 输出致命错误日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void fatal(const char* format, ...) = 0;

    /**
     * @brief 检查是否启用了指定级别的日志
     * @param level 日志级别
     * @return 是否启用
     */
    virtual bool isLevelEnabled(LogLevel level) const = 0;

    /**
     * @brief 检查是否启用了指定模块和级别的日志
     * @param moduleName 模块名称
     * @param level 日志级别
     * @return 是否启用
     */
    virtual bool isLevelEnabled(const std::string& moduleName, LogLevel level) const = 0;
};

#endif // ILOGGER_H