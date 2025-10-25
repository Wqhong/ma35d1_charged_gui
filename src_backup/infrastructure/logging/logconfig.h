#ifndef LOGCONFIG_H
#define LOGCONFIG_H

#include <string>
#include <unordered_map>
#include <mutex>

// 前向声明LogLevel枚举
enum class LogLevel;


/**
 * @brief 日志配置类
 * 
 * 集中管理日志系统的配置选项，提供灵活的日志配置能力
 */
class LogConfig {
public:
    /**
     * @brief 获取日志配置单例实例
     * @return LogConfig* 日志配置指针
     */
    static LogConfig* getInstance();

    /**
     * @brief 初始化默认配置
     */
    void initializeDefaultConfig();

    /**
     * @brief 从配置文件加载配置
     * @param configFilePath 配置文件路径
     * @return 是否加载成功
     */
    bool loadFromFile(const std::string& configFilePath);

    /**
     * @brief 保存配置到文件
     * @param configFilePath 配置文件路径
     * @return 是否保存成功
     */
    bool saveToFile(const std::string& configFilePath);

    // 配置项访问器
    LogLevel getGlobalLogLevel() const { return m_globalLogLevel; }
    void setGlobalLogLevel(LogLevel level) { m_globalLogLevel = level; }

    bool isConsoleOutputEnabled() const { return m_enableConsoleOutput; }
    void setConsoleOutputEnabled(bool enable) { m_enableConsoleOutput = enable; }

    bool isFileOutputEnabled() const { return m_enableFileOutput; }
    void setFileOutputEnabled(bool enable) { m_enableFileOutput = enable; }

    const std::string& getLogFilePath() const { return m_logFilePath; }
    void setLogFilePath(const std::string& path) { m_logFilePath = path; }

    size_t getMaxFileSize() const { return m_maxFileSize; }
    void setMaxFileSize(size_t size) { m_maxFileSize = size; }

    int getMaxBackupFiles() const { return m_maxBackupFiles; }
    void setMaxBackupFiles(int count) { m_maxBackupFiles = count; }

    bool isFunctionNameEnabled() const { return m_enableFunctionName; }
    void setFunctionNameEnabled(bool enable) { m_enableFunctionName = enable; }

    bool isLineNumberEnabled() const { return m_enableLineNumber; }
    void setLineNumberEnabled(bool enable) { m_enableLineNumber = enable; }

    bool isThreadIdEnabled() const { return m_enableThreadId; }
    void setThreadIdEnabled(bool enable) { m_enableThreadId = enable; }

    // 获取特定模块的日志级别
    LogLevel getModuleLogLevel(const std::string& moduleName) const;
    
    // 设置特定模块的日志级别
    void setModuleLogLevel(const std::string& moduleName, LogLevel level);

private:
    // 私有构造函数
    LogConfig();

    // 全局日志级别
    LogLevel m_globalLogLevel;

    // 控制台输出配置
    bool m_enableConsoleOutput;

    // 文件输出配置
    bool m_enableFileOutput;
    std::string m_logFilePath;
    size_t m_maxFileSize;
    int m_maxBackupFiles;

    // 日志格式配置
    bool m_enableFunctionName;
    bool m_enableLineNumber;
    bool m_enableThreadId;

    // 模块级别的日志配置
    std::unordered_map<std::string, LogLevel> m_moduleLogLevels;

    // 互斥锁，保护共享配置数据
    mutable std::mutex m_mutex;

    // 单例实例
    static LogConfig* m_instance;
};

#endif // LOGCONFIG_H