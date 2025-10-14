#ifndef LOGFACTORY_H
#define LOGFACTORY_H

#include <string>
#include <memory>
#include <unordered_map>
#include <mutex>
#include "ILogger.h"
#include "ILogConfig.h"
#include "ILogFormatter.h"
#include "AsyncLogger.h"

/**
 * @brief 日志工厂类
 * 
 * 单例模式的日志工厂，用于创建和管理日志实例
 * 提供全局访问点，支持模块级别的日志实例创建
 */
class LogFactory {
public:
    /**
     * @brief 获取日志工厂实例
     * @return 日志工厂实例
     */
    static LogFactory& getInstance();

    /**
     * @brief 初始化日志工厂
     * @param config 日志配置对象
     * @return 是否初始化成功
     */
    bool initialize(std::shared_ptr<ILogConfig> config);

    /**
     * @brief 获取默认日志实例
     * @return 默认日志实例
     */
    std::shared_ptr<ILogger> getLogger();

    /**
     * @brief 获取指定模块的日志实例
     * @param moduleName 模块名称
     * @return 指定模块的日志实例
     */
    std::shared_ptr<ILogger> getLogger(const std::string& moduleName);

    /**
     * @brief 获取日志配置
     * @return 日志配置对象
     */
    std::shared_ptr<ILogConfig> getLogConfig() const;

    /**
     * @brief 设置日志配置
     * @param config 日志配置对象
     */
    void setLogConfig(std::shared_ptr<ILogConfig> config);
    
    /**
     * @brief 设置日志格式化器
     * @param formatter 日志格式化器
     */
    void setLogFormatter(std::shared_ptr<ILogFormatter> formatter);
    
    /**
     * @brief 获取日志格式化器
     * @return 日志格式化器
     */
    std::shared_ptr<ILogFormatter> getLogFormatter() const;

    /**
     * @brief 关闭所有日志实例
     */
    void shutdown();

    /**
     * @brief 无锁版本的关闭方法
     */
    void shutdownImpl();

    /**
     * @brief 清除指定模块的日志实例
     * @param moduleName 模块名称
     */
    void removeLogger(const std::string& moduleName);

    /**
     * @brief 清除所有日志实例
     */
    void clearAllLoggers();

    /**
     * @brief 无锁版本的清除方法
     */
    void clearAllLoggersImpl();

private:
    // 私有构造函数
    LogFactory();
    // 禁止拷贝构造
    LogFactory(const LogFactory&) = delete;
    // 禁止拷贝赋值
    LogFactory& operator=(const LogFactory&) = delete;

    // 日志配置对象
    std::shared_ptr<ILogConfig> m_config;
    // 默认日志实例
    std::shared_ptr<ILogger> m_defaultLogger;
    // 模块日志实例映射
    std::unordered_map<std::string, std::shared_ptr<ILogger>> m_moduleLoggers;
    // 互斥锁，保证线程安全
    mutable std::mutex m_mutex;
    // 初始化标志
    bool m_isInitialized;
    // 日志格式化器
    std::shared_ptr<ILogFormatter> m_formatter;
    
    // 异步日志启用标志
    bool m_asyncLoggingEnabled{false};
    
    // 异步日志队列大小
    size_t m_asyncQueueSize{1024};
    
    /**
     * @brief 创建默认日志实例
     * @return 默认日志实例
     */
    std::shared_ptr<ILogger> createDefaultLogger();
    
    /**
     * @brief 创建指定模块的日志实例
     * @param moduleName 模块名称
     * @return 指定模块的日志实例
     */
    std::shared_ptr<ILogger> createModuleLogger(const std::string& moduleName);
    
    /**
     * @brief 创建异步日志包装器
     * @param appender 要包装的日志输出器
     * @return 异步日志包装器
     */
    std::shared_ptr<ILogAppender> createAsyncWrapper(std::shared_ptr<ILogAppender> appender);
public:
    /**
     * @brief 启用异步日志功能
     * @param queueSize 异步日志队列大小
     */
    void enableAsyncLogging(size_t queueSize = 1024);
    
    /**
     * @brief 禁用异步日志功能
     */
    void disableAsyncLogging();
    
    /**
     * @brief 检查异步日志是否启用
     * @return 异步日志是否启用
     */
    bool isAsyncLoggingEnabled() const;
    
    /**
     * @brief 设置异步日志队列大小
     * @param queueSize 队列大小
     */
    void setAsyncQueueSize(size_t queueSize);
};

// 全局便捷方法

/**
 * @brief 获取默认日志实例的便捷方法
 * @return 默认日志实例
 */
std::shared_ptr<ILogger> getLogger();

/**
 * @brief 获取指定模块日志实例的便捷方法
 * @param moduleName 模块名称
 * @return 指定模块的日志实例
 */
std::shared_ptr<ILogger> getLogger(const std::string& moduleName);

/**
 * @brief 全局设置日志级别的便捷方法
 * @param level 日志级别
 */
void setGlobalLogLevel(LogLevel level);

/**
 * @brief 全局设置模块日志级别的便捷方法
 * @param moduleName 模块名称
 * @param level 日志级别
 */
void setModuleLogLevel(const std::string& moduleName, LogLevel level);

/**
 * @brief 全局设置控制台输出的便捷方法
 * @param enabled 是否启用
 */
void setConsoleOutputEnabled(bool enabled);

/**
 * @brief 全局设置文件输出的便捷方法
 * @param enabled 是否启用
 */
void setFileOutputEnabled(bool enabled);

/**
 * @brief 全局关闭日志系统的便捷方法
 */
void shutdownLogging();

#endif // LOGFACTORY_H