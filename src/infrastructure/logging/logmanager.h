#ifndef LOGMANAGER_H
#define LOGMANAGER_H

#include <string>
#include <mutex>
#include <cstdarg>
#include <memory>
#include <fstream>
#include <atomic>
#include <unordered_map>

// 前向声明LogConfig类
class LogConfig;

// 日志级别枚举
enum class LogLevel {
    DEBUG = 0,   // 调试信息，仅在开发环境使用
    INFO = 1,    // 普通信息，记录正常运行状态
    WARNING = 2, // 警告信息，不影响程序运行但需要关注
    ERROR = 3,   // 错误信息，发生了错误但程序仍能继续运行
    FATAL = 4    // 致命错误，程序无法继续运行
};

// 检查是否定义了QT宏，判断是否在Qt环境下
#ifdef QT_CORE_LIB
    #include <QString>
    #include <QDateTime>
    #include <QDebug>
#endif

/**
 * @brief 日志管理器类 - 轻量级日志系统，适合MA35D1芯片
 * 
 * 该日志系统具有以下特性：
 * - 支持不同日志级别
 * - 线程安全
 * - 支持控制台输出
 * - 支持文件输出（可选）
 * - 轻量级设计，适合资源受限的嵌入式系统
 * - 兼容Qt和非Qt环境
 */
class LogManager {
public:
    /**
     * @brief 获取日志管理器单例实例
     * @return LogManager* 日志管理器指针
     */
    static LogManager* getInstance();

    /**
     * @brief 初始化日志系统
     * @param config 日志配置对象指针，为空则使用默认配置
     * @return 是否初始化成功
     */
    bool initialize(LogConfig* config = nullptr);

    /**
     * @brief 使用默认配置初始化日志系统
     * @param level 默认日志级别
     * @param logFilePath 日志文件路径，为空则只输出到控制台
     * @param maxFileSize 日志文件最大大小（字节），超过后会滚动
     * @return 是否初始化成功
     */
    bool initialize(LogLevel level = LogLevel::INFO, 
                   const std::string& logFilePath = "/tmp/charger_gui.log", 
                   size_t maxFileSize = 1024 * 1024); // 默认1MB

    /**
     * @brief 设置日志级别
     * @param level 日志级别
     */
    void setLogLevel(LogLevel level);

    /**
     * @brief 获取当前日志级别
     * @return 当前日志级别
     */
    LogLevel getLogLevel() const;

    /**
     * @brief 设置是否启用控制台输出
     * @param enable 是否启用控制台输出
     */
    void setConsoleOutputEnabled(bool enable);

    /**
     * @brief 获取控制台输出是否启用
     * @return 控制台输出是否启用
     */
    bool isConsoleOutputEnabled() const;

    /**
     * @brief 关闭日志系统
     */
    void shutdown();

    /**
     * @brief 输出调试日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void debug(const char* format, ...);

    /**
     * @brief 输出信息日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void info(const char* format, ...);

    /**
     * @brief 输出警告日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void warning(const char* format, ...);

    /**
     * @brief 输出错误日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void error(const char* format, ...);

    /**
     * @brief 输出致命错误日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void fatal(const char* format, ...);

    /**
     * @brief 检查是否启用了指定级别的日志
     * @param level 日志级别
     * @return 是否启用
     */
    bool isLevelEnabled(LogLevel level) const;
    
    // 检查是否启用了指定模块和级别的日志
    bool isLevelEnabled(const std::string& moduleName, LogLevel level) const;
    
    // 获取当前线程ID的字符串表示
    std::string getThreadIdString() const;

#ifdef QT_CORE_LIB
    /**
     * @brief Qt环境下的重载方法 - 输出调试日志
     * @param message 日志消息
     */
    void debug(const QString& message);

    /**
     * @brief Qt环境下的重载方法 - 输出信息日志
     * @param message 日志消息
     */
    void info(const QString& message);

    /**
     * @brief Qt环境下的重载方法 - 输出警告日志
     * @param message 日志消息
     */
    void warning(const QString& message);

    /**
     * @brief Qt环境下的重载方法 - 输出错误日志
     * @param message 日志消息
     */
    void error(const QString& message);

    /**
     * @brief Qt环境下的重载方法 - 输出致命错误日志
     * @param message 日志消息
     */
    void fatal(const QString& message);
#endif

private:
    /**
     * @brief 私有构造函数
     */
    LogManager();

    /**
     * @brief 私有析构函数
     */
    ~LogManager();

    /**
     * @brief 记录日志的核心方法
     * @param level 日志级别
     * @param format 格式化字符串
     * @param args 可变参数列表
     */
    void log(LogLevel level, const char* format, va_list args);

#ifdef QT_CORE_LIB
    /**
     * @brief Qt环境下记录日志的方法
     * @param level 日志级别
     * @param message 日志消息
     */
    void log(LogLevel level, const QString& message);
#endif

    /**
     * @brief 获取日志级别对应的字符串
     * @param level 日志级别
     * @return 日志级别字符串
     */
    const char* getLevelString(LogLevel level) const;

    /**
     * @brief 检查并滚动日志文件
     */
    void checkAndRollLogFile();

    /**
     * @brief 获取当前时间的字符串表示
     * @return 时间字符串
     */
    std::string getCurrentTimeString() const;

    // 成员变量
    std::atomic<LogLevel> m_logLevel;      // 当前日志级别
    std::mutex m_mutex;                    // 用于线程同步的互斥锁
    std::ofstream m_logFile;               // 日志文件流
    std::string m_logFilePath;             // 日志文件路径
    size_t m_maxFileSize;                  // 日志文件最大大小
    bool m_isInitialized;                  // 是否已初始化
    std::atomic<bool> m_enableConsoleOutput; // 是否启用控制台输出
    LogConfig* m_config;                   // 日志配置对象指针
};

// 方便使用的宏定义
#define LOG_DEBUG(format, ...) LogManager::getInstance()->debug("[%s:%d] " format, __func__, __LINE__, ##__VA_ARGS__)
#define LOG_INFO(format, ...) LogManager::getInstance()->info("[%s:%d] " format, __func__, __LINE__, ##__VA_ARGS__)
#define LOG_WARNING(format, ...) LogManager::getInstance()->warning("[%s:%d] " format, __func__, __LINE__, ##__VA_ARGS__)
#define LOG_ERROR(format, ...) LogManager::getInstance()->error("[%s:%d] " format, __func__, __LINE__, ##__VA_ARGS__)
#define LOG_FATAL(format, ...) LogManager::getInstance()->fatal("[%s:%d] " format, __func__, __LINE__, ##__VA_ARGS__)

#ifdef QT_CORE_LIB
#define LOG_QDEBUG(message) LogManager::getInstance()->debug(QString("[%1:%2] %3").arg(__func__).arg(__LINE__).arg(message))
#define LOG_QINFO(message) LogManager::getInstance()->info(QString("[%1:%2] %3").arg(__func__).arg(__LINE__).arg(message))
#define LOG_QWARNING(message) LogManager::getInstance()->warning(QString("[%1:%2] %3").arg(__func__).arg(__LINE__).arg(message))
#define LOG_QERROR(message) LogManager::getInstance()->error(QString("[%1:%2] %3").arg(__func__).arg(__LINE__).arg(message))
#define LOG_QFATAL(message) LogManager::getInstance()->fatal(QString("[%1:%2] %3").arg(__func__).arg(__LINE__).arg(message))
#endif

#endif // LOGMANAGER_H