#ifndef STDLOGGER_H
#define STDLOGGER_H

#include "ILogger.h"
#include "ILogConfig.h"
#include "ILogFormatter.h"
#include "ILogAppender.h"
#include "ConsoleAppender.h"
#include "FileAppender.h"
#include <mutex>
#include <fstream>
#include <string>
#include <memory>
#include <thread>
#include <chrono>
#include <vector>

/**
 * @brief 标准日志实现类
 * 
 * 实现ILogger接口的标准日志类，支持控制台输出和文件输出，保证线程安全
 */
class StdLogger : public ILogger {
public:
    /**
 * @brief 构造函数
 * @param config 日志配置对象
 * @param formatter 日志格式化器（可选，为空则使用默认格式化器）
 * @param moduleName 模块名称（可选）
 */
explicit StdLogger(std::shared_ptr<ILogConfig> config, 
                   std::shared_ptr<ILogFormatter> formatter = nullptr,
                   const std::string& moduleName = "");
    
    /**
     * @brief 析构函数
     */
    ~StdLogger() override;

    /**
     * @brief 初始化日志系统
     * @return 是否初始化成功
     */
    bool initialize() override;

    /**
     * @brief 设置日志级别
     * @param level 日志级别
     */
    void setLogLevel(LogLevel level) override;

    /**
     * @brief 获取当前日志级别
     * @return 当前日志级别
     */
    LogLevel getLogLevel() const override;

    /**
     * @brief 设置是否启用控制台输出
     * @param enable 是否启用控制台输出
     */
    void setConsoleOutputEnabled(bool enable) override;

    /**
     * @brief 获取控制台输出是否启用
     * @return 控制台输出是否启用
     */
    bool isConsoleOutputEnabled() const override;

    /**
     * @brief 关闭日志系统
     */
    void shutdown() override;

    /**
     * @brief 输出调试日志（直接接受字符串）
     * @param message 日志消息
     */
    void debug(const std::string& message) override;

    /**
     * @brief 输出格式化调试日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void debugFormat(const char* format, ...) override;

    /**
     * @brief 输出信息日志（直接接受字符串）
     * @param message 日志消息
     */
    void info(const std::string& message) override;

    /**
     * @brief 输出格式化信息日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void infoFormat(const char* format, ...) override;

    /**
     * @brief 输出警告日志（直接接受字符串）
     * @param message 日志消息
     */
    void warning(const std::string& message) override;

    /**
     * @brief 输出格式化警告日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void warningFormat(const char* format, ...) override;

    /**
     * @brief 输出错误日志（直接接受字符串）
     * @param message 日志消息
     */
    void error(const std::string& message) override;

    /**
     * @brief 输出格式化错误日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void errorFormat(const char* format, ...) override;

    /**
     * @brief 输出致命错误日志（直接接受字符串）
     * @param message 日志消息
     */
    void fatal(const std::string& message) override;

    /**
     * @brief 输出格式化致命错误日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void fatalFormat(const char* format, ...) override;

    /**
     * @brief 检查是否启用了指定级别的日志
     * @param level 日志级别
     * @return 是否启用
     */
    bool isLevelEnabled(LogLevel level) const override;

    /**
     * @brief 检查是否启用了指定模块和级别的日志
     * @param moduleName 模块名称
     * @param level 日志级别
     * @return 是否启用
     */
    bool isLevelEnabled(const std::string& moduleName, LogLevel level) const override;
    
    /**
     * @brief 检查是否启用了指定模块和级别的日志（内部不带锁版本）
     * @param moduleName 模块名称
     * @param level 日志级别
     * @return 是否启用
     */
    bool isLevelEnabledImpl(const std::string& moduleName, LogLevel level) const;

    /**
     * @brief 设置日志格式化器
     * @param formatter 日志格式化器
     */
    void setFormatter(std::shared_ptr<ILogFormatter> formatter);

    /**
     * @brief 获取当前日志格式化器
     * @return 日志格式化器
     */
    std::shared_ptr<ILogFormatter> getFormatter() const;



    /**
     * @brief 输出调试日志（重载版本，带模块名）
     * @param moduleName 模块名称
     * @param message 日志消息
     */
    void debug(const std::string& moduleName, const std::string& message) override;

    /**
     * @brief 输出信息日志（重载版本，带模块名）
     * @param moduleName 模块名称
     * @param message 日志消息
     */
    void info(const std::string& moduleName, const std::string& message) override;

    /**
     * @brief 输出警告日志（重载版本，带模块名）
     * @param moduleName 模块名称
     * @param message 日志消息
     */
    void warning(const std::string& moduleName, const std::string& message) override;

    /**
     * @brief 输出错误日志（重载版本，带模块名）
     * @param moduleName 模块名称
     * @param message 日志消息
     */
    void error(const std::string& moduleName, const std::string& message) override;

    /**
     * @brief 输出致命错误日志（重载版本，带模块名）
     * @param moduleName 模块名称
     * @param message 日志消息
     */
    void fatal(const std::string& moduleName, const std::string& message) override;

    /**
     * @brief 获取所有日志输出器（非接口方法，内部使用）
     * @return 日志输出器列表
     */
    std::vector<std::shared_ptr<ILogAppender>> getAppenders() const;

    /**
     * @brief 输出格式化调试日志（重载版本，带模块名和格式化参数）
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void debugFormat(const std::string& moduleName, const char* format, ...) override;

    /**
     * @brief 输出格式化信息日志（重载版本，带模块名和格式化参数）
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void infoFormat(const std::string& moduleName, const char* format, ...) override;

    /**
     * @brief 输出格式化警告日志（重载版本，带模块名和格式化参数）
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void warningFormat(const std::string& moduleName, const char* format, ...) override;

    /**
     * @brief 输出格式化错误日志（重载版本，带模块名和格式化参数）
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void errorFormat(const std::string& moduleName, const char* format, ...) override;

    /**
     * @brief 输出格式化致命错误日志（重载版本，带模块名和格式化参数）
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void fatalFormat(const std::string& moduleName, const char* format, ...) override;

    /**
     * @brief 输出带代码位置信息的日志
     * @param level 日志级别
     * @param moduleName 模块名称
     * @param message 日志消息
     * @param fileName 文件名
     * @param lineNumber 行号
     */
    void log(LogLevel level, const std::string& moduleName, const std::string& message,
             const char* fileName, int lineNumber) override;

    /**
     * @brief 输出带代码位置信息的格式化日志
     * @param level 日志级别
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param fileName 文件名
     * @param lineNumber 行号
     * @param ... 可变参数
     */
    void log(LogLevel level, const std::string& moduleName, const char* format,
             const char* fileName, int lineNumber, ...) override;

    /**
     * @brief 设置日志配置
     * @param config 日志配置对象
     */
    void setConfig(std::shared_ptr<ILogConfig> config) override;

    /**
     * @brief 获取日志配置
     * @return 日志配置对象
     */
    std::shared_ptr<ILogConfig> getConfig() const override;

    /**
     * @brief 添加日志输出器
     * @param appender 日志输出器
     */
    void addAppender(std::shared_ptr<ILogAppender> appender) override;

    /**
     * @brief 移除日志输出器
     * @param appender 日志输出器
     */
    void removeAppender(std::shared_ptr<ILogAppender> appender) override;

    /**
     * @brief 清除所有日志输出器
     */
    void clearAppenders();
    
private:
    /**
     * @brief 清除所有日志输出器（内部不带锁版本）
     */
    void clearAppendersImpl();

private:
    /**
     * @brief 添加日志输出器（内部不带锁版本）
     * @param appender 日志输出器
     */
    void addAppenderImpl(std::shared_ptr<ILogAppender> appender);
    
    /**
     * @brief 格式化日志消息
     * @param level 日志级别
     * @param format 格式化字符串
     * @param args 可变参数列表
     * @return 格式化后的日志消息
     */
    std::string formatLogMessage(LogLevel level, const char* format, va_list args);

    /**
     * @brief 写入日志消息
     * @param level 日志级别
     * @param message 日志消息
     */
    void writeLog(LogLevel level, const std::string& message);

    /**
     * @brief 检查并可能滚动日志文件
     */
    void checkAndRollLogFile();

    /**
     * @brief 获取当前时间的格式化字符串
     * @return 格式化的时间字符串
     */
    std::string getCurrentDateTime() const;

    /**
     * @brief 获取日志级别的字符串表示
     * @param level 日志级别
     * @return 日志级别的字符串表示
     */
    std::string getLogLevelString(LogLevel level) const;

    /**
     * @brief 打开日志文件
     * @return 是否成功打开
     */
    bool openLogFile();

    /**
     * @brief 关闭日志文件
     */
    void closeLogFile();

    // 日志配置对象
    std::shared_ptr<ILogConfig> m_config;
    // 日志格式化器
    std::shared_ptr<ILogFormatter> m_formatter;
    // 模块名称
    std::string m_moduleName;
    // 递归互斥锁，避免递归获取同一把锁导致死锁
    mutable std::recursive_mutex m_mutex;
    // 日志文件流
    std::ofstream m_logFile;
    // 日志文件路径
    std::string m_logFilePath;
    // 当前日志文件大小
    size_t m_currentLogFileSize;
    // 初始化标志
    bool m_isInitialized;
    // 线程本地存储，用于优化性能
    static thread_local std::string m_threadLocalBuffer;
    // 日志输出器列表
    std::vector<std::shared_ptr<ILogAppender>> m_appenders;
    // 控制台输出器
    std::shared_ptr<ConsoleAppender> m_consoleAppender;
    // 文件输出器
    std::shared_ptr<FileAppender> m_fileAppender;
};

#endif // STDLOGGER_H