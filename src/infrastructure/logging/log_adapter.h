#ifndef LOG_ADAPTER_H
#define LOG_ADAPTER_H

#include <memory>
#include <string>
#include "ILogger.h"
#include "ILogConfig.h"
#include "LogFactory.h"
#include "StdLogConfig.h"

// 条件编译，只有在Qt环境下才包含Qt相关的头文件
#ifdef QT_CORE_LIB
#include <QString>
#endif

// 包含实际的头文件
#include "logmanager.h"
#include "logconfig.h"

/**
 * @brief 日志系统适配器类
 * 
 * 适配器模式，用于将旧的LogManager接口适配到新的日志系统
 * 这样现有代码不需要修改，就可以无缝使用新的日志系统
 */
class LogManagerAdapter {
public:
    /**
     * @brief 获取适配器实例
     * @return 适配器实例
     */
    static LogManagerAdapter* getInstance() {
        static LogManagerAdapter instance;
        return &instance;
    }

    /**
     * @brief 初始化日志系统
     * @param level 日志级别
     * @param logFilePath 日志文件路径
     * @param maxFileSize 最大文件大小
     * @return 是否初始化成功
     */
    bool initialize(LogLevel level = LogLevel::INFO, 
                   const std::string& logFilePath = "/tmp/charger_gui.log",
                   size_t maxFileSize = 1024 * 1024) {
        // 创建日志配置
        auto config = std::make_shared<StdLogConfig>();
        config->setGlobalLogLevel(level);
        config->setConsoleOutputEnabled(false);
        config->setFileOutputEnabled(true);
        config->setLogFilePath(logFilePath);
        config->setMaxLogFileSize(maxFileSize);
        config->setLogFileBackupCount(3);
        config->setIncludeDateTime(true);
        config->setIncludeThreadId(false);
        config->setIncludeFileInfo(true);
        
        // 初始化日志工厂
        auto& factory = LogFactory::getInstance();
        return factory.initialize(config);
    }

    /**
     * @brief 输出调试日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void debug(const char* format, ...) {
        va_list args;
        va_start(args, format);
        logInternal(LogLevel::DEBUG, "default", format, args);
        va_end(args);
    }

    /**
     * @brief 输出信息日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void info(const char* format, ...) {
        va_list args;
        va_start(args, format);
        logInternal(LogLevel::INFO, "default", format, args);
        va_end(args);
    }

    /**
     * @brief 输出警告日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void warning(const char* format, ...) {
        va_list args;
        va_start(args, format);
        logInternal(LogLevel::WARNING, "default", format, args);
        va_end(args);
    }

    /**
     * @brief 输出错误日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void error(const char* format, ...) {
        va_list args;
        va_start(args, format);
        logInternal(LogLevel::ERROR, "default", format, args);
        va_end(args);
    }

    /**
     * @brief 输出致命错误日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void fatal(const char* format, ...) {
        va_list args;
        va_start(args, format);
        logInternal(LogLevel::FATAL, "default", format, args);
        va_end(args);
    }

    // Qt版本的日志函数 - 仅在Qt环境下可用
#ifdef QT_CORE_LIB
    /**
     * @brief Qt版本的debug日志
     */
    void debug(const QString& message) {
        auto logger = LogFactory::getInstance().getLogger("default");
        if (logger) {
            logger->debug("%s", message.toStdString().c_str());
        }
    }

    /**
     * @brief Qt版本的info日志
     */
    void info(const QString& message) {
        auto logger = LogFactory::getInstance().getLogger("default");
        if (logger) {
            logger->info("%s", message.toStdString().c_str());
        }
    }

    /**
     * @brief Qt版本的warning日志
     */
    void warning(const QString& message) {
        auto logger = LogFactory::getInstance().getLogger("default");
        if (logger) {
            logger->warning("%s", message.toStdString().c_str());
        }
    }

    /**
     * @brief Qt版本的error日志
     */
    void error(const QString& message) {
        auto logger = LogFactory::getInstance().getLogger("default");
        if (logger) {
            logger->error("%s", message.toStdString().c_str());
        }
    }

    /**
     * @brief Qt版本的fatal日志
     */
    void fatal(const QString& message) {
        auto logger = LogFactory::getInstance().getLogger("default");
        if (logger) {
            logger->fatal("%s", message.toStdString().c_str());
        }
    }
#endif

    /**
     * @brief 检查日志级别是否启用
     * @param level 日志级别
     * @return 是否启用
     */
    bool isLevelEnabled(LogLevel level) const {
        auto logger = LogFactory::getInstance().getLogger("default");
        if (logger) {
            return logger->isLevelEnabled(level);
        }
        return false;
    }

    /**
     * @brief 检查日志级别是否启用
     * @param moduleName 模块名称
     * @param level 日志级别
     * @return 是否启用
     */
    bool isLevelEnabled(const std::string& moduleName, LogLevel level) const {
        auto logger = LogFactory::getInstance().getLogger(moduleName);
        if (logger) {
            return logger->isLevelEnabled(level);
        }
        return false;
    }

    /**
     * @brief 设置全局日志级别
     * @param level 日志级别
     */
    void setLogLevel(LogLevel level) {
        // 更新新日志系统的配置
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            config->setGlobalLogLevel(level);
        }
        
        // 同时更新旧日志系统的配置，确保兼容性
        auto legacyLogManager = LogManager::getInstance();
        if (legacyLogManager) {
            legacyLogManager->setLogLevel(level);
        }
        
        auto legacyLogConfig = LogConfig::getInstance();
        if (legacyLogConfig) {
            legacyLogConfig->setGlobalLogLevel(level);
        }
    }

    /**
     * @brief 关闭日志系统
     */
    void shutdown() {
        LogFactory::getInstance().shutdown();
    }

private:
    /**
     * @brief 私有构造函数
     */
    LogManagerAdapter() = default;

    /**
     * @brief 内部日志记录函数
     * @param level 日志级别
     * @param moduleName 模块名称
     * @param format 格式化字符串
     * @param args 可变参数列表
     */
    void logInternal(LogLevel level, const std::string& moduleName, const char* format, va_list args) {
        auto logger = LogFactory::getInstance().getLogger(moduleName);
        if (!logger) {
            return;
        }

        // 格式化消息
        char buffer[4096];
        vsnprintf(buffer, sizeof(buffer), format, args);
        
        // 根据日志级别输出
        switch (level) {
        case LogLevel::DEBUG:
            logger->debug("%s", buffer);
            break;
        case LogLevel::INFO:
            logger->info("%s", buffer);
            break;
        case LogLevel::WARNING:
            logger->warning("%s", buffer);
            break;
        case LogLevel::ERROR:
            logger->error("%s", buffer);
            break;
        case LogLevel::FATAL:
            logger->fatal("%s", buffer);
            break;
        default:
            break;
        }
    }
};

/**
 * @brief 日志配置适配器类
 * 
 * 适配器模式，用于将旧的LogConfig接口适配到新的日志系统
 */
class LogConfigAdapter {
public:
    /**
     * @brief 获取适配器实例
     * @return 适配器实例
     */
    static LogConfigAdapter* getInstance() {
        static LogConfigAdapter instance;
        return &instance;
    }

    /**
     * @brief 获取全局日志级别
     * @return 日志级别
     */
    LogLevel getGlobalLogLevel() const {
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            return config->getGlobalLogLevel();
        }
        return LogLevel::INFO;
    }

    /**
     * @brief 设置全局日志级别
     * @param level 日志级别
     */
    void setGlobalLogLevel(LogLevel level) {
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            config->setGlobalLogLevel(level);
        }
    }

    /**
     * @brief 检查控制台输出是否启用
     * @return 是否启用
     */
    bool isConsoleOutputEnabled() const {
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            return config->isConsoleOutputEnabled();
        }
        return false;
    }

    /**
     * @brief 设置控制台输出是否启用
     * @param enable 是否启用
     */
    void setConsoleOutputEnabled(bool enable) {
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            config->setConsoleOutputEnabled(enable);
        }
    }

    /**
     * @brief 检查文件输出是否启用
     * @return 是否启用
     */
    bool isFileOutputEnabled() const {
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            return config->isFileOutputEnabled();
        }
        return false;
    }

    /**
     * @brief 设置文件输出是否启用
     * @param enable 是否启用
     */
    void setFileOutputEnabled(bool enable) {
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            config->setFileOutputEnabled(enable);
        }
    }

    /**
     * @brief 获取日志文件路径
     * @return 文件路径
     */
    std::string getLogFilePath() const {
        std::string defaultPath = "/tmp/charger_gui.log";
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            return config->getLogFilePath();
        }
        return defaultPath;
    }

    /**
     * @brief 设置日志文件路径
     * @param path 文件路径
     */
    void setLogFilePath(const std::string& path) {
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            config->setLogFilePath(path);
        }
    }

    /**
     * @brief 获取最大文件大小
     * @return 大小（字节）
     */
    size_t getMaxFileSize() const {
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            return config->getMaxLogFileSize();
        }
        return 1024 * 1024; // 默认1MB
    }

    /**
     * @brief 设置最大文件大小
     * @param size 大小（字节）
     */
    void setMaxFileSize(size_t size) {
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            config->setMaxLogFileSize(size);
        }
    }

    /**
     * @brief 检查函数名是否启用
     * @return 是否启用
     */
    bool isFunctionNameEnabled() const {
        // 为了兼容旧系统，默认返回true
        return true;
    }

    /**
     * @brief 检查行号是否启用
     * @return 是否启用
     */
    bool isLineNumberEnabled() const {
        // 为了兼容旧系统，默认返回true
        return true;
    }

    /**
     * @brief 检查线程ID是否启用
     * @return 是否启用
     */
    bool isThreadIdEnabled() const {
        // 为了兼容旧系统，默认返回false
        return false;
    }

    /**
     * @brief 从配置文件加载配置
     * @param configFilePath 配置文件路径
     * @return 是否加载成功
     */
    bool loadFromFile(const std::string& configFilePath) {
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            return config->loadFromFile(configFilePath);
        }
        return false;
    }

    /**
     * @brief 保存配置到文件
     * @param configFilePath 配置文件路径
     * @return 是否保存成功
     */
    bool saveToFile(const std::string& configFilePath) {
        auto config = LogFactory::getInstance().getLogConfig();
        if (config) {
            return config->saveToFile(configFilePath);
        }
        return false;
    }

private:
    /**
     * @brief 私有构造函数
     */
    LogConfigAdapter() = default;
};

// 辅助函数声明
LogManagerAdapter* getLogManagerAdapterInstance();
LogConfigAdapter* getLogConfigAdapterInstance();
bool initializeLogging(LogLevel level, const std::string& logFilePath, size_t maxFileSize);
void shutdownLogging();

#endif // LOG_ADAPTER_H