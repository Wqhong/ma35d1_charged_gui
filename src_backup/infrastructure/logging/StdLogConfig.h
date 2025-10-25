#ifndef STDLOGCONFIG_H
#define STDLOGCONFIG_H

#include <string>
#include <unordered_map>
#include <mutex>
#include "ILogConfig.h"

/**
 * @brief 标准日志配置实现类
 * 
 * 实现ILogConfig接口的标准配置类，支持全局/模块日志级别、控制台/文件输出、日志格式等配置
 */
class StdLogConfig : public ILogConfig {
public:
    /**
     * @brief 构造函数
     */
    StdLogConfig();
    
    /**
     * @brief 析构函数
     */
    ~StdLogConfig() override;

    /**
     * @brief 初始化日志配置
     * @return 是否初始化成功
     */
    bool initialize() override;

    /**
     * @brief 从配置文件加载配置
     * @param configFilePath 配置文件路径
     * @return 是否加载成功
     */
    bool loadFromFile(const std::string& configFilePath) override;

    /**
     * @brief 保存配置到文件
     * @param configFilePath 配置文件路径
     * @return 是否保存成功
     */
    bool saveToFile(const std::string& configFilePath) override;

    /**
     * @brief 设置全局日志级别
     * @param level 全局日志级别
     */
    void setGlobalLogLevel(LogLevel level) override;

    /**
     * @brief 获取全局日志级别
     * @return 全局日志级别
     */
    LogLevel getGlobalLogLevel() const override;

    /**
     * @brief 设置特定模块的日志级别
     * @param moduleName 模块名称
     * @param level 日志级别
     */
    void setModuleLogLevel(const std::string& moduleName, LogLevel level) override;

    /**
     * @brief 获取特定模块的日志级别
     * @param moduleName 模块名称
     * @return 日志级别（如果没有特定配置，则返回全局级别）
     */
    LogLevel getModuleLogLevel(const std::string& moduleName) const override;

    /**
     * @brief 设置是否启用控制台输出
     * @param enabled 是否启用
     */
    void setConsoleOutputEnabled(bool enabled) override;

    /**
     * @brief 获取控制台输出是否启用
     * @return 控制台输出是否启用
     */
    bool isConsoleOutputEnabled() const override;

    /**
     * @brief 设置是否启用文件输出
     * @param enabled 是否启用
     */
    void setFileOutputEnabled(bool enabled) override;

    /**
     * @brief 获取文件输出是否启用
     * @return 文件输出是否启用
     */
    bool isFileOutputEnabled() const override;

    /**
     * @brief 设置日志文件路径
     * @param filePath 日志文件路径
     */
    void setLogFilePath(const std::string& filePath) override;

    /**
     * @brief 获取日志文件路径
     * @return 日志文件路径
     */
    std::string getLogFilePath() const override;

    /**
     * @brief 设置日志文件最大大小（字节）
     * @param maxSize 最大大小
     */
    void setMaxLogFileSize(size_t maxSize) override;

    /**
     * @brief 获取日志文件最大大小（字节）
     * @return 最大大小
     */
    size_t getMaxLogFileSize() const override;

    /**
     * @brief 设置日志文件备份数量
     * @param count 备份数量
     */
    void setLogFileBackupCount(size_t count) override;

    /**
     * @brief 获取日志文件备份数量
     * @return 备份数量
     */
    size_t getLogFileBackupCount() const override;

    /**
     * @brief 设置日志格式
     * @param format 日志格式
     */
    void setLogFormat(const std::string& format) override;

    /**
     * @brief 获取日志格式
     * @return 日志格式
     */
    std::string getLogFormat() const override;

    /**
     * @brief 设置日志是否包含日期时间
     * @param include 是否包含
     */
    void setIncludeDateTime(bool include) override;

    /**
     * @brief 获取日志是否包含日期时间
     * @return 是否包含
     */
    bool isIncludeDateTime() const override;

    /**
     * @brief 设置日志是否包含线程ID
     * @param include 是否包含
     */
    void setIncludeThreadId(bool include) override;

    /**
     * @brief 获取日志是否包含线程ID
     * @return 是否包含
     */
    bool isIncludeThreadId() const override;

    /**
     * @brief 设置日志是否包含文件信息
     * @param include 是否包含
     */
    void setIncludeFileInfo(bool include) override;

    /**
     * @brief 获取日志是否包含文件信息
     * @return 是否包含
     */
    bool isIncludeFileInfo() const override;

    /**
     * @brief 设置是否启用异步日志
     * @param enabled 是否启用
     */
    void setAsyncLoggingEnabled(bool enabled) override;

    /**
     * @brief 获取是否启用异步日志
     * @return 是否启用
     */
    bool isAsyncLoggingEnabled() const override;

    /**
     * @brief 设置异步日志队列大小
     * @param queueSize 队列大小
     */
    void setAsyncQueueSize(int queueSize) override;

    /**
     * @brief 获取异步日志队列大小
     * @return 队列大小
     */
    int getAsyncQueueSize() const override;

    /**
     * @brief 清除所有模块配置
     */
    void clearModuleConfigs();

    /**
     * @brief 将日志级别转换为字符串
     * @param level 日志级别
     * @return 日志级别的字符串表示
     */
    static std::string logLevelToString(LogLevel level);

    /**
     * @brief 将字符串转换为日志级别
     * @param levelStr 日志级别的字符串表示
     * @param defaultLevel 默认日志级别（转换失败时使用）
     * @return 日志级别
     */
    static LogLevel stringToLogLevel(const std::string& levelStr, LogLevel defaultLevel = LogLevel::INFO);

private:
    // 全局日志级别
    LogLevel m_globalLogLevel;
    // 模块日志级别映射
    std::unordered_map<std::string, LogLevel> m_moduleLogLevels;
    // 临时模块配置存储（用于配置文件加载过程）
    std::unordered_map<std::string, std::string> m_tempModuleConfigs;
    // 是否启用控制台输出
    bool m_consoleOutputEnabled;
    // 是否启用文件输出
    bool m_fileOutputEnabled;
    // 日志文件路径
    std::string m_logFilePath;
    // 日志文件最大大小（字节）
    size_t m_maxLogFileSize;
    // 日志文件备份数量
    size_t m_logFileBackupCount;
    // 日志格式
    std::string m_logFormat;
    // 是否包含日期时间
    bool m_includeDateTime;
    // 是否包含线程ID
    bool m_includeThreadId;
    // 是否包含文件信息
    bool m_includeFileInfo;
    // 是否启用异步日志
    bool m_asyncLoggingEnabled;
    // 异步日志队列大小
    int m_asyncQueueSize;
    // 互斥锁，保证线程安全
    mutable std::mutex m_mutex;
    // 初始化标志
    bool m_isInitialized;
};

#endif // STDLOGCONFIG_H