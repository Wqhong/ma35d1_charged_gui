#ifndef ILOGCONFIG_H
#define ILOGCONFIG_H

#include <string>
#include <memory>
#include "ILogger.h"

/**
 * @brief 日志配置接口类
 * 
 * 定义日志配置系统的抽象接口，使配置系统可以有多种实现
 * 支持全局/模块日志级别、控制台/文件输出、日志格式等配置
 */
class ILogConfig {
public:
    virtual ~ILogConfig() = default;

    /**
     * @brief 初始化日志配置
     * @return 是否初始化成功
     */
    virtual bool initialize() = 0;

    /**
     * @brief 从配置文件加载配置
     * @param configFilePath 配置文件路径
     * @return 是否加载成功
     */
    virtual bool loadFromFile(const std::string& configFilePath) = 0;

    /**
     * @brief 保存配置到文件
     * @param configFilePath 配置文件路径
     * @return 是否保存成功
     */
    virtual bool saveToFile(const std::string& configFilePath) = 0;

    /**
     * @brief 设置全局日志级别
     * @param level 全局日志级别
     */
    virtual void setGlobalLogLevel(LogLevel level) = 0;

    /**
     * @brief 获取全局日志级别
     * @return 全局日志级别
     */
    virtual LogLevel getGlobalLogLevel() const = 0;

    /**
     * @brief 设置特定模块的日志级别
     * @param moduleName 模块名称
     * @param level 日志级别
     */
    virtual void setModuleLogLevel(const std::string& moduleName, LogLevel level) = 0;

    /**
     * @brief 获取特定模块的日志级别
     * @param moduleName 模块名称
     * @return 日志级别（如果没有特定配置，则返回全局级别）
     */
    virtual LogLevel getModuleLogLevel(const std::string& moduleName) const = 0;

    /**
     * @brief 设置是否启用控制台输出
     * @param enabled 是否启用
     */
    virtual void setConsoleOutputEnabled(bool enabled) = 0;

    /**
     * @brief 获取控制台输出是否启用
     * @return 控制台输出是否启用
     */
    virtual bool isConsoleOutputEnabled() const = 0;

    /**
     * @brief 设置是否启用文件输出
     * @param enabled 是否启用
     */
    virtual void setFileOutputEnabled(bool enabled) = 0;

    /**
     * @brief 获取文件输出是否启用
     * @return 文件输出是否启用
     */
    virtual bool isFileOutputEnabled() const = 0;

    /**
     * @brief 设置日志文件路径
     * @param filePath 日志文件路径
     */
    virtual void setLogFilePath(const std::string& filePath) = 0;

    /**
     * @brief 获取日志文件路径
     * @return 日志文件路径
     */
    virtual std::string getLogFilePath() const = 0;

    /**
     * @brief 设置日志文件最大大小（字节）
     * @param maxSize 最大大小
     */
    virtual void setMaxLogFileSize(size_t maxSize) = 0;

    /**
     * @brief 获取日志文件最大大小（字节）
     * @return 最大大小
     */
    virtual size_t getMaxLogFileSize() const = 0;

    /**
     * @brief 设置日志文件备份数量
     * @param count 备份数量
     */
    virtual void setLogFileBackupCount(size_t count) = 0;

    /**
     * @brief 获取日志文件备份数量
     * @return 备份数量
     */
    virtual size_t getLogFileBackupCount() const = 0;

    /**
     * @brief 设置日志格式
     * @param format 日志格式
     */
    virtual void setLogFormat(const std::string& format) = 0;

    /**
     * @brief 获取日志格式
     * @return 日志格式
     */
    virtual std::string getLogFormat() const = 0;

    /**
     * @brief 设置日志是否包含日期时间
     * @param include 是否包含
     */
    virtual void setIncludeDateTime(bool include) = 0;

    /**
     * @brief 获取日志是否包含日期时间
     * @return 是否包含
     */
    virtual bool isIncludeDateTime() const = 0;

    /**
     * @brief 设置日志是否包含线程ID
     * @param include 是否包含
     */
    virtual void setIncludeThreadId(bool include) = 0;

    /**
     * @brief 获取日志是否包含线程ID
     * @return 是否包含
     */
    virtual bool isIncludeThreadId() const = 0;

    /**
     * @brief 设置日志是否包含文件信息
     * @param include 是否包含
     */
    virtual void setIncludeFileInfo(bool include) = 0;

    /**
     * @brief 获取日志是否包含文件信息
     * @return 是否包含
     */
    virtual bool isIncludeFileInfo() const = 0;
    
    /**
     * @brief 设置是否启用异步日志
     * @param enabled 是否启用
     */
    virtual void setAsyncLoggingEnabled(bool enabled) = 0;
    
    /**
     * @brief 获取是否启用异步日志
     * @return 是否启用
     */
    virtual bool isAsyncLoggingEnabled() const = 0;
    
    /**
     * @brief 设置异步日志队列大小
     * @param queueSize 队列大小
     */
    virtual void setAsyncQueueSize(int queueSize) = 0;
    
    /**
     * @brief 获取异步日志队列大小
     * @return 队列大小
     */
    virtual int getAsyncQueueSize() const = 0;
};

#endif // ILOGCONFIG_H