#ifndef ILOGGER_H
#define ILOGGER_H

#include <string>
#include <cstdarg>
#include <memory>

// 日志级别枚举
enum class LogLevel {
    DEBUG = 0,   // 调试信息，仅在开发环境使用
    INFO = 1,    // 普通信息，记录正常运行状态
    WARNING = 2, // 警告信息，不影响程序运行但需要关注
    ERROR = 3,   // 错误信息，发生了错误但程序仍能继续运行
    FATAL = 4    // 致命错误，程序无法继续运行
};

// 日志事件结构体
struct LogEvent {
    LogLevel level;
    std::string moduleName;
    std::string message;
    std::string timestamp;
    std::string threadId;
    std::string fileName;
    int lineNumber;
};

// 前向声明
class ILogConfig;
class ILogFormatter;
class ILogAppender;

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
    
    /**
     * @brief 输出字符串调试日志
     * @param message 日志消息
     */
    virtual void debug(const std::string& message) = 0;
    
    /**
     * @brief 输出格式化调试日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void debugFormat(const char* format, ...) = 0;

    /**
     * @brief 输出字符串信息日志
     * @param message 日志消息
     */
    virtual void info(const std::string& message) = 0;

    /**
     * @brief 输出格式化信息日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void infoFormat(const char* format, ...) = 0;

    /**
     * @brief 输出字符串警告日志
     * @param message 日志消息
     */
    virtual void warning(const std::string& message) = 0;

    /**
     * @brief 输出格式化警告日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void warningFormat(const char* format, ...) = 0;

    /**
     * @brief 输出字符串错误日志
     * @param message 日志消息
     */
    virtual void error(const std::string& message) = 0;

    /**
     * @brief 输出格式化错误日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void errorFormat(const char* format, ...) = 0;

    /**
     * @brief 输出字符串致命错误日志
     * @param message 日志消息
     */
    virtual void fatal(const std::string& message) = 0;

    /**
     * @brief 输出格式化致命错误日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void fatalFormat(const char* format, ...) = 0;
    
    /**
     * @brief 输出带模块名的字符串调试日志
     * @param moduleName 模块名称
     * @param message 日志消息
     */
    virtual void debug(const std::string& moduleName, const std::string& message) = 0;
    
    /**
     * @brief 输出带模块名的格式化调试日志
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void debugFormat(const std::string& moduleName, const char* format, ...) = 0;
    
    /**
     * @brief 输出带模块名的字符串信息日志
     * @param moduleName 模块名称
     * @param message 日志消息
     */
    virtual void info(const std::string& moduleName, const std::string& message) = 0;
    
    /**
     * @brief 输出带模块名的格式化信息日志
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void infoFormat(const std::string& moduleName, const char* format, ...) = 0;
    
    /**
     * @brief 输出带模块名的字符串警告日志
     * @param moduleName 模块名称
     * @param message 日志消息
     */
    virtual void warning(const std::string& moduleName, const std::string& message) = 0;
    
    /**
     * @brief 输出带模块名的格式化警告日志
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void warningFormat(const std::string& moduleName, const char* format, ...) = 0;
    
    /**
     * @brief 输出带模块名的字符串错误日志
     * @param moduleName 模块名称
     * @param message 日志消息
     */
    virtual void error(const std::string& moduleName, const std::string& message) = 0;
    
    /**
     * @brief 输出带模块名的格式化错误日志
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void errorFormat(const std::string& moduleName, const char* format, ...) = 0;
    
    /**
     * @brief 输出带模块名的字符串致命错误日志
     * @param moduleName 模块名称
     * @param message 日志消息
     */
    virtual void fatal(const std::string& moduleName, const std::string& message) = 0;
    
    /**
     * @brief 输出带模块名的格式化致命错误日志
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    virtual void fatalFormat(const std::string& moduleName, const char* format, ...) = 0;
    
    /**
     * @brief 输出带代码位置信息的日志
     * @param level 日志级别
     * @param moduleName 模块名称
     * @param message 日志消息
     * @param fileName 文件名
     * @param lineNumber 行号
     */
    virtual void log(LogLevel level, const std::string& moduleName, const std::string& message,
                     const char* fileName, int lineNumber) = 0;
    
    /**
     * @brief 输出带代码位置信息的格式化日志
     * @param level 日志级别
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param fileName 文件名
     * @param lineNumber 行号
     * @param ... 可变参数
     */
    virtual void log(LogLevel level, const std::string& moduleName, const char* format, 
                     const char* fileName, int lineNumber, ...) = 0;
    
    /**
     * @brief 设置日志配置
     * @param config 日志配置对象
     */
    virtual void setConfig(std::shared_ptr<ILogConfig> config) = 0;
    
    /**
     * @brief 获取日志配置
     * @return 日志配置对象
     */
    virtual std::shared_ptr<ILogConfig> getConfig() const = 0;
    
    /**
     * @brief 添加日志输出器
     * @param appender 日志输出器
     */
    virtual void addAppender(std::shared_ptr<ILogAppender> appender) = 0;
    
    /**
     * @brief 移除日志输出器
     * @param appender 日志输出器
     */
    virtual void removeAppender(std::shared_ptr<ILogAppender> appender) = 0;
    
    /**
     * @brief 清空所有日志输出器
     */
    virtual void clearAppenders() = 0;
};

#endif // ILOGGER_H