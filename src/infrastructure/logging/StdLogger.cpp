#include "StdLogger.h"
#include <iostream>
#include <cstring>
#include <ctime>
#include <cstdio>
#include <sstream>
#include <filesystem>
#include <algorithm>
#include "StdLogConfig.h"
#include "StdLogFormatter.h"

// 初始化线程本地存储
thread_local std::string StdLogger::m_threadLocalBuffer;

/**
 * @brief 构造函数
 * @param config 日志配置对象
 * @param formatter 日志格式化器
 * @param moduleName 模块名称
 */
StdLogger::StdLogger(std::shared_ptr<ILogConfig> config, 
                     std::shared_ptr<ILogFormatter> formatter,
                     const std::string& moduleName)
    : m_config(config),
      m_formatter(formatter),
      m_moduleName(moduleName),
      m_currentLogFileSize(0),
      m_isInitialized(false) {
}

/**
 * @brief 析构函数
 */
StdLogger::~StdLogger() {
    shutdown();
}

/**
 * @brief 初始化日志系统
 * @return 是否初始化成功
 */
bool StdLogger::initialize() {
    std::unique_lock<decltype(m_mutex)> lock(m_mutex);
    
    if (m_isInitialized) {
        return true;
    }
    
    if (!m_config) {
        m_config = std::make_shared<StdLogConfig>();
        m_config->initialize();
    }
    
    // 初始化日志格式化器（如果未提供）
    if (!m_formatter) {
        m_formatter = std::make_shared<StdLogFormatter>();
        m_formatter->initialize();
    }
    
    // 清空旧的输出器 - 使用无锁版本避免死锁
    clearAppendersImpl();
    
    // 创建并添加控制台输出器（如果启用）
    if (m_config->isConsoleOutputEnabled()) {
        m_consoleAppender = std::make_shared<ConsoleAppender>();
        m_consoleAppender->setFormatter(m_formatter);
        m_consoleAppender->setLogLevel(m_config->getGlobalLogLevel());
        m_consoleAppender->setColorOutputEnabled(true);
        
        // 释放锁，在锁外初始化appender
        lock.unlock();
        
        // 初始化appender
        bool consoleInitialized = m_consoleAppender->initialize();
        
        // 重新获取锁
        lock.lock();
        
        // 如果初始化成功，添加appender
        if (consoleInitialized) {
            addAppenderImpl(m_consoleAppender);
        }
    }
    
    // 创建并添加文件输出器（如果启用）
    if (m_config->isFileOutputEnabled()) {
        m_fileAppender = std::make_shared<FileAppender>();
        m_fileAppender->setFormatter(m_formatter);
        m_fileAppender->setLogLevel(m_config->getGlobalLogLevel());
        m_fileAppender->setLogFilePath(m_config->getLogFilePath());
        m_fileAppender->setLogFileMaxSize(m_config->getMaxLogFileSize());
        m_fileAppender->setLogFileMaxBackupCount(m_config->getLogFileBackupCount());
        
        // 释放锁，在锁外初始化appender
        lock.unlock();
        
        // 初始化appender
        bool fileInitialized = m_fileAppender->initialize();
        
        // 重新获取锁
        lock.lock();
        
        // 如果初始化成功，添加appender
        if (fileInitialized) {
            addAppenderImpl(m_fileAppender);
        }
    }
    
    m_isInitialized = true;
    return true;
}

/**
 * @brief 设置日志级别
 * @param level 日志级别
 */
void StdLogger::setLogLevel(LogLevel level) {
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    
    if (m_config) {
        if (m_moduleName.empty()) {
            m_config->setGlobalLogLevel(level);
        } else {
            m_config->setModuleLogLevel(m_moduleName, level);
        }
    }
    
    // 同步更新所有appender的日志级别
    for (const auto& appender : m_appenders) {
        if (appender) {
            appender->setLogLevel(level);
        }
    }
}

/**
 * @brief 获取当前日志级别
 * @return 当前日志级别
 */
LogLevel StdLogger::getLogLevel() const {
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    
    if (m_config) {
        if (m_moduleName.empty()) {
            return m_config->getGlobalLogLevel();
        } else {
            return m_config->getModuleLogLevel(m_moduleName);
        }
    }
    
    // 默认返回INFO级别
    return LogLevel::INFO;
}

/**
 * @brief 设置是否启用控制台输出
 * @param enable 是否启用控制台输出
 */
void StdLogger::setConsoleOutputEnabled(bool enable) {
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    
    if (m_config) {
        m_config->setConsoleOutputEnabled(enable);
    }
}

/**
 * @brief 获取控制台输出是否启用
 * @return 控制台输出是否启用
 */
bool StdLogger::isConsoleOutputEnabled() const {
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    
    if (m_config) {
        return m_config->isConsoleOutputEnabled();
    }
    
    // 默认启用控制台输出
    return true;
}

/**
 * @brief 关闭日志系统
 */
void StdLogger::shutdown() {
    std::vector<std::shared_ptr<ILogAppender>> appendersCopy;
    bool wasInitialized = false;
    
    {
        std::lock_guard<decltype(m_mutex)> lock(m_mutex);
        
        if (m_isInitialized) {
            // 先复制appenders列表
            appendersCopy = m_appenders;
            m_appenders.clear();
            m_isInitialized = false;
            wasInitialized = true;
        }
    }
    
    // 在锁外关闭所有appenders
    if (wasInitialized) {
        for (const auto& appender : appendersCopy) {
            if (appender) {
                appender->close();
            }
        }
    }
}

/**
 * @brief 输出调试日志
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void StdLogger::debugFormat(const char* format, ...) {
    if (!isLevelEnabled(LogLevel::DEBUG)) {
        return;
    }
    
    va_list args;
    va_start(args, format);
    std::string message = formatLogMessage(LogLevel::DEBUG, format, args);
    va_end(args);
    
    writeLog(LogLevel::DEBUG, message);
}

/**
 * @brief 输出信息日志
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void StdLogger::infoFormat(const char* format, ...) {
    if (!isLevelEnabled(LogLevel::INFO)) {
        return;
    }

    va_list args;
    va_start(args, format);
    std::string message = formatLogMessage(LogLevel::INFO, format, args);
    va_end(args);
    
    writeLog(LogLevel::INFO, message);
}

/**
 * @brief 输出警告日志
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void StdLogger::warningFormat(const char* format, ...) {
    if (!isLevelEnabled(LogLevel::WARNING)) {
        return;
    }

    va_list args;
    va_start(args, format);
    std::string message = formatLogMessage(LogLevel::WARNING, format, args);
    va_end(args);
    
    writeLog(LogLevel::WARNING, message);
}

/**
 * @brief 输出错误日志
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void StdLogger::errorFormat(const char* format, ...) {
    if (!isLevelEnabled(LogLevel::ERROR)) {
        return;
    }
    
    va_list args;
    va_start(args, format);
    std::string message = formatLogMessage(LogLevel::ERROR, format, args);
    va_end(args);
    
    writeLog(LogLevel::ERROR, message);
}

/**
 * @brief 输出致命错误日志
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void StdLogger::fatalFormat(const char* format, ...) {
    if (!isLevelEnabled(LogLevel::FATAL)) {
        return;
    }
    
    va_list args;
    va_start(args, format);
    std::string message = formatLogMessage(LogLevel::FATAL, format, args);
    va_end(args);
    
    writeLog(LogLevel::FATAL, message);
}

/**
 * @brief 检查是否启用了指定级别的日志
 * @param level 日志级别
 * @return 是否启用
 */
bool StdLogger::isLevelEnabled(LogLevel level) const {
    return isLevelEnabled(m_moduleName, level);
}

/**
 * @brief 检查是否启用了指定模块和级别的日志
 * @param moduleName 模块名称
 * @param level 日志级别
 * @return 是否启用
 */
bool StdLogger::isLevelEnabled(const std::string& moduleName, LogLevel level) const {
    // 先在锁内获取必要的配置信息
    std::shared_ptr<ILogConfig> config;
    std::string currentModuleName;
    {
        std::lock_guard<decltype(m_mutex)> lock(m_mutex);
        config = m_config;
        currentModuleName = m_moduleName;
    }
    
    // 在锁外进行判断，避免在持有锁期间调用外部方法
    if (!config) {
        // 默认只有INFO及以上级别启用
        return level >= LogLevel::INFO;
    }
    
    LogLevel configLevel;
    if (moduleName.empty() && !currentModuleName.empty()) {
        configLevel = config->getModuleLogLevel(currentModuleName);
    } else if (!moduleName.empty()) {
        configLevel = config->getModuleLogLevel(moduleName);
    } else {
        configLevel = config->getGlobalLogLevel();
    }
    
    return level >= configLevel;
}

/**
 * @brief 检查是否启用了指定模块和级别的日志（内部不带锁版本）
 * @param moduleName 模块名称
 * @param level 日志级别
 * @return 是否启用
 */
bool StdLogger::isLevelEnabledImpl(const std::string& moduleName, LogLevel level) const {
    if (!m_config) {
        // 默认只有INFO及以上级别启用
        return level >= LogLevel::INFO;
    }
    
    LogLevel configLevel;
    if (moduleName.empty()) {
        configLevel = m_config->getGlobalLogLevel();
    } else {
        configLevel = m_config->getModuleLogLevel(moduleName);
    }
    
    return level >= configLevel;
}

/**
 * @brief 格式化日志消息
 * @param level 日志级别
 * @param format 格式化字符串
 * @param args 可变参数列表
 * @return 格式化后的日志消息
 */
std::string StdLogger::formatLogMessage(LogLevel level, const char* format, va_list args) {
    // 格式化实际的日志消息内容
    char buffer[1024]; // 临时缓冲区
    vsnprintf(buffer, sizeof(buffer), format, args);
    std::string content(buffer);
    
    // 使用日志格式化器格式化完整的日志消息
    if (m_formatter) {
        LogEvent event;
        event.level = level;
        event.moduleName = m_moduleName;
        event.message = content;
        event.timestamp = getCurrentDateTime();
        // 直接获取线程ID
        std::stringstream threadIdStream;
        threadIdStream << std::this_thread::get_id();
        event.threadId = threadIdStream.str();
        // fileName和lineNumber这里无法获取，设为空和0
        event.fileName = "";
        event.lineNumber = 0;
        return m_formatter->format(event);
    }
    
    // 如果没有格式化器，使用简单的格式化（降级方案）
    m_threadLocalBuffer.clear();
    m_threadLocalBuffer += getCurrentDateTime();
    m_threadLocalBuffer += " ";
    m_threadLocalBuffer += getLogLevelString(level);
    m_threadLocalBuffer += " ";
    if (!m_moduleName.empty()) {
        m_threadLocalBuffer += "[";
        m_threadLocalBuffer += m_moduleName;
        m_threadLocalBuffer += "] ";
    }
    m_threadLocalBuffer += content;
    m_threadLocalBuffer += '\n';
    
    return m_threadLocalBuffer;
}

/**
 * @brief 写入日志消息
 * @param level 日志级别
 * @param message 日志消息
 */
void StdLogger::writeLog(LogLevel level, const std::string& message) {
    // 检查初始化状态
    bool isInitialized;
    {
        std::lock_guard<decltype(m_mutex)> lock(m_mutex);
        isInitialized = m_isInitialized;
    }
    
    if (!isInitialized) {
        return;
    }
    
    // 创建日志事件（在锁外）
    LogEvent event;
    event.level = level;
    event.message = message;
    event.timestamp = getCurrentDateTime();
    
    // 获取线程ID
    std::stringstream threadIdStream;
    threadIdStream << std::this_thread::get_id();
    event.threadId = threadIdStream.str();
    
    // 设置其他事件属性
    event.fileName = "";
    event.lineNumber = 0;
    
    // 获取模块名称和appenders列表
    std::string moduleName;
    std::vector<std::shared_ptr<ILogAppender>> appendersCopy;
    {
        std::lock_guard<decltype(m_mutex)> lock(m_mutex);
        moduleName = m_moduleName;
        appendersCopy.reserve(m_appenders.size());
        for (const auto& appender : m_appenders) {
            if (appender) {
                appendersCopy.push_back(appender);
            }
        }
    }
    
    // 设置模块名称
    event.moduleName = moduleName;
    
    // 在锁外使用所有已注册的Appender输出日志
    for (const auto& appender : appendersCopy) {
        if (appender) {
            if (appender->isLevelEnabled(level)) {
                appender->append(event);
            }
        }
    }
}

/**
 * @brief 检查并可能滚动日志文件
 * 注意：此方法已弃用，日志滚动功能现在由FileAppender负责
 */
void StdLogger::checkAndRollLogFile() {
    // 不再使用直接文件操作进行日志滚动，日志滚动功能现在由FileAppender负责
    // 保留此方法以保持向后兼容性
}

/**
 * @brief 获取当前时间的格式化字符串
 * @return 格式化的时间字符串
 */
std::string StdLogger::getCurrentDateTime() const {
    auto now = std::chrono::system_clock::now();
    auto now_c = std::chrono::system_clock::to_time_t(now);
    
    char buffer[64];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now_c));
    
    // 添加毫秒部分
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
    
    std::stringstream ss;
    ss << buffer << "." << std::setw(3) << std::setfill('0') << ms.count();
    
    return ss.str();
}

/**
 * @brief 获取日志级别的字符串表示
 * @param level 日志级别
 * @return 日志级别的字符串表示
 */
std::string StdLogger::getLogLevelString(LogLevel level) const {
    switch (level) {
    case LogLevel::DEBUG:
        return "[DEBUG]";
    case LogLevel::INFO:
        return "[INFO]";
    case LogLevel::WARNING:
        return "[WARN]";
    case LogLevel::ERROR:
        return "[ERROR]";
    case LogLevel::FATAL:
        return "[FATAL]";
    default:
        return "[UNKN]";
    }
}

bool StdLogger::openLogFile() {
    if (!m_config) {
        return false;
    }
    
    m_logFilePath = m_config->getLogFilePath();
    if (m_logFilePath.empty()) {
        // 如果没有指定日志文件路径，使用默认路径
        m_logFilePath = "/tmp/charger_gui.log";
    }
    
    // 确保日志文件目录存在
    std::filesystem::path logDir = std::filesystem::path(m_logFilePath).parent_path();
    if (!std::filesystem::exists(logDir)) {
        try {
            std::filesystem::create_directories(logDir);
        } catch (const std::exception& e) {
            return false;
        }
    }
    
    // 以追加模式打开日志文件
    m_logFile.open(m_logFilePath, std::ios::out | std::ios::app);
    if (!m_logFile.is_open()) {
        return false;
    }
    
    // 获取当前日志文件大小
    m_logFile.seekp(0, std::ios::end);
    m_currentLogFileSize = m_logFile.tellp();
    
    return true;
}

/**
 * @brief 关闭日志文件
 */
void StdLogger::closeLogFile() {
    if (m_logFile.is_open()) {
        m_logFile.flush();
        m_logFile.close();
        m_currentLogFileSize = 0;
    }
}

/**
 * @brief 设置日志格式化器
 * @param formatter 日志格式化器
 */
void StdLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    m_formatter = formatter;
}

/**
 * @brief 获取当前日志格式化器
 * @return 日志格式化器
 */
std::shared_ptr<ILogFormatter> StdLogger::getFormatter() const {
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    return m_formatter;
}

/**
 * @brief 输出调试日志（重载版本，直接接受字符串）
 * @param message 日志消息
 */
void StdLogger::debug(const std::string& message) {
    if (!isLevelEnabled(LogLevel::DEBUG)) {
        return;
    }
    writeLog(LogLevel::DEBUG, message + '\n');
}

/**
 * @brief 输出信息日志（重载版本，直接接受字符串）
 * @param message 日志消息
 */
void StdLogger::info(const std::string& message) {
    if (!isLevelEnabled(LogLevel::INFO)) {
        return;
    }
    writeLog(LogLevel::INFO, message + '\n');
}

/**
 * @brief 输出警告日志（重载版本，直接接受字符串）
 * @param message 日志消息
 */
void StdLogger::warning(const std::string& message) {
    if (!isLevelEnabled(LogLevel::WARNING)) {
        return;
    }
    writeLog(LogLevel::WARNING, message + '\n');
}

/**
 * @brief 输出错误日志（重载版本，直接接受字符串）
 * @param message 日志消息
 */
void StdLogger::error(const std::string& message) {
    if (!isLevelEnabled(LogLevel::ERROR)) {
        return;
    }
    writeLog(LogLevel::ERROR, message + '\n');
}

/**
 * @brief 输出致命错误日志（重载版本，直接接受字符串）
 * @param message 日志消息
 */
void StdLogger::fatal(const std::string& message) {
    if (!isLevelEnabled(LogLevel::FATAL)) {
        return;
    }
    writeLog(LogLevel::FATAL, message + '\n');
}

/**
 * @brief 输出调试日志（重载版本，带模块名）
 * @param moduleName 模块名称
 * @param message 日志消息
 */
void StdLogger::debug(const std::string& moduleName, const std::string& message) {
    if (!isLevelEnabled(moduleName, LogLevel::DEBUG)) {
        return;
    }
    // 构建带模块名的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(LogLevel::DEBUG) << " [" << moduleName << "] " << message << '\n';
    writeLog(LogLevel::DEBUG, ss.str());
}

/**
 * @brief 输出信息日志（重载版本，带模块名）
 * @param moduleName 模块名称
 * @param message 日志消息
 */
void StdLogger::info(const std::string& moduleName, const std::string& message) {
    if (!isLevelEnabled(moduleName, LogLevel::INFO)) {
        return;
    }
    // 构建带模块名的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(LogLevel::INFO) << " [" << moduleName << "] " << message << '\n';
    writeLog(LogLevel::INFO, ss.str());
}

/**
 * @brief 输出警告日志（重载版本，带模块名）
 * @param moduleName 模块名称
 * @param message 日志消息
 */
void StdLogger::warning(const std::string& moduleName, const std::string& message) {
    if (!isLevelEnabled(moduleName, LogLevel::WARNING)) {
        return;
    }
    // 构建带模块名的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(LogLevel::WARNING) << " [" << moduleName << "] " << message << '\n';
    writeLog(LogLevel::WARNING, ss.str());
}

/**
 * @brief 输出错误日志（重载版本，带模块名）
 * @param moduleName 模块名称
 * @param message 日志消息
 */
void StdLogger::error(const std::string& moduleName, const std::string& message) {
    if (!isLevelEnabled(moduleName, LogLevel::ERROR)) {
        return;
    }
    // 构建带模块名的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(LogLevel::ERROR) << " [" << moduleName << "] " << message << '\n';
    writeLog(LogLevel::ERROR, ss.str());
}

/**
 * @brief 输出致命错误日志（重载版本，带模块名）
 * @param moduleName 模块名称
 * @param message 日志消息
 */
void StdLogger::fatal(const std::string& moduleName, const std::string& message) {
    if (!isLevelEnabled(moduleName, LogLevel::FATAL)) {
        return;
    }
    // 构建带模块名的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(LogLevel::FATAL) << " [" << moduleName << "] " << message << '\n';
    writeLog(LogLevel::FATAL, ss.str());
}

/**
 * @brief 输出调试日志（重载版本，带模块名和格式化参数）
 * @param moduleName 模块名称
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void StdLogger::debugFormat(const std::string& moduleName, const char* format, ...) {
    if (!isLevelEnabled(moduleName, LogLevel::DEBUG)) {
        return;
    }
    
    va_list args;
    va_start(args, format);
    
    // 格式化实际的日志消息内容
    char buffer[1024]; // 临时缓冲区
    vsnprintf(buffer, sizeof(buffer), format, args);
    std::string content(buffer);
    
    va_end(args);
    
    // 构建带模块名的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(LogLevel::DEBUG) << " [" << moduleName << "] " << content << '\n';
    writeLog(LogLevel::DEBUG, ss.str());
}

/**
 * @brief 输出信息日志（重载版本，带模块名和格式化参数）
 * @param moduleName 模块名称
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void StdLogger::infoFormat(const std::string& moduleName, const char* format, ...) {
    if (!isLevelEnabled(moduleName, LogLevel::INFO)) {
        return;
    }
    
    va_list args;
    va_start(args, format);
    
    // 格式化实际的日志消息内容
    char buffer[1024]; // 临时缓冲区
    vsnprintf(buffer, sizeof(buffer), format, args);
    std::string content(buffer);
    
    va_end(args);
    
    // 构建带模块名的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(LogLevel::INFO) << " [" << moduleName << "] " << content << '\n';
    writeLog(LogLevel::INFO, ss.str());
}

/**
 * @brief 输出警告日志（重载版本，带模块名和格式化参数）
 * @param moduleName 模块名称
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void StdLogger::warningFormat(const std::string& moduleName, const char* format, ...) {
    if (!isLevelEnabled(moduleName, LogLevel::WARNING)) {
        return;
    }
    
    va_list args;
    va_start(args, format);
    
    // 格式化实际的日志消息内容
    char buffer[1024]; // 临时缓冲区
    vsnprintf(buffer, sizeof(buffer), format, args);
    std::string content(buffer);
    
    va_end(args);
    
    // 构建带模块名的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(LogLevel::WARNING) << " [" << moduleName << "] " << content << '\n';
    writeLog(LogLevel::WARNING, ss.str());
}

/**
 * @brief 输出错误日志（重载版本，带模块名和格式化参数）
 * @param moduleName 模块名称
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void StdLogger::errorFormat(const std::string& moduleName, const char* format, ...) {
    if (!isLevelEnabled(moduleName, LogLevel::ERROR)) {
        return;
    }
    
    va_list args;
    va_start(args, format);
    
    // 格式化实际的日志消息内容
    char buffer[1024]; // 临时缓冲区
    vsnprintf(buffer, sizeof(buffer), format, args);
    std::string content(buffer);
    
    va_end(args);
    
    // 构建带模块名的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(LogLevel::ERROR) << " [" << moduleName << "] " << content << '\n';
    writeLog(LogLevel::ERROR, ss.str());
}

/**
 * @brief 输出致命错误日志（重载版本，带模块名和格式化参数）
 * @param moduleName 模块名称
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void StdLogger::fatalFormat(const std::string& moduleName, const char* format, ...) {
    if (!isLevelEnabled(moduleName, LogLevel::FATAL)) {
        return;
    }
    
    va_list args;
    va_start(args, format);
    
    // 格式化实际的日志消息内容
    char buffer[1024]; // 临时缓冲区
    vsnprintf(buffer, sizeof(buffer), format, args);
    std::string content(buffer);
    
    va_end(args);
    
    // 构建带模块名的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(LogLevel::FATAL) << " [" << moduleName << "] " << content << '\n';
    writeLog(LogLevel::FATAL, ss.str());
}

/**
 * @brief 输出带代码位置信息的日志
 * @param level 日志级别
 * @param moduleName 模块名称
 * @param message 日志消息
 * @param fileName 文件名
 * @param lineNumber 行号
 */
void StdLogger::log(LogLevel level, const std::string& moduleName, const std::string& message,
                   const char* fileName, int lineNumber) {
    if (!isLevelEnabled(moduleName, level)) {
        return;
    }
    
    // 构建带位置信息的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(level) << " [" << moduleName << "] " << message;
    
    // 添加文件位置信息
    if (fileName && strlen(fileName) > 0) {
        ss << " (" << fileName;
        if (lineNumber > 0) {
            ss << ":" << lineNumber;
        }
        ss << ")";
    }
    
    ss << '\n';
    writeLog(level, ss.str());
}

/**
 * @brief 输出带代码位置信息的格式化日志
 * @param level 日志级别
 * @param moduleName 模块名称
 * @param format 格式化字符串
 * @param fileName 文件名
 * @param lineNumber 行号
 * @param ... 可变参数
 */
void StdLogger::log(LogLevel level, const std::string& moduleName, const char* format,
                   const char* fileName, int lineNumber, ...) {
    if (!isLevelEnabled(moduleName, level)) {
        return;
    }
    
    va_list args;
    va_start(args, lineNumber);
    
    // 格式化实际的日志消息内容
    char buffer[1024]; // 临时缓冲区
    vsnprintf(buffer, sizeof(buffer), format, args);
    std::string content(buffer);
    
    va_end(args);
    
    // 构建带位置信息的日志消息
    std::stringstream ss;
    ss << getCurrentDateTime() << " " << getLogLevelString(level) << " [" << moduleName << "] " << content;
    
    // 添加文件位置信息
    if (fileName && strlen(fileName) > 0) {
        ss << " (" << fileName;
        if (lineNumber > 0) {
            ss << ":" << lineNumber;
        }
        ss << ")";
    }
    
    ss << '\n';
    writeLog(level, ss.str());
}

/**
 * @brief 设置日志配置
 * @param config 日志配置对象
 */
void StdLogger::setConfig(std::shared_ptr<ILogConfig> config) {
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    m_config = config;
}

/**
 * @brief 获取日志配置
 * @return 日志配置对象
 */
std::shared_ptr<ILogConfig> StdLogger::getConfig() const {
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    return m_config;
}

/**
 * @brief 添加日志输出器（内部不带锁版本）
 * @param appender 日志输出器
 */
void StdLogger::addAppenderImpl(std::shared_ptr<ILogAppender> appender) {
    // 注意：这个方法假设已经在锁的保护下调用，
    // 但initialize是在锁外进行的，避免锁顺序问题
    if (appender) {
        // 检查是否已存在该输出器
        auto it = std::find(m_appenders.begin(), m_appenders.end(), appender);
        if (it == m_appenders.end()) {
            m_appenders.push_back(appender);
        }
    }
}

/**
 * @brief 添加日志输出器
 * @param appender 日志输出器
 */
void StdLogger::addAppender(std::shared_ptr<ILogAppender> appender) {
    if (!appender) {
        return;
    }
    
    // 在锁外初始化appender，避免锁顺序问题
    if (!appender->initialize()) {
        return;
    }
    
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    addAppenderImpl(appender);
}

/**
 * @brief 移除日志输出器
 * @param appender 日志输出器
 */
void StdLogger::removeAppender(std::shared_ptr<ILogAppender> appender) {
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    
    if (appender) {
        auto it = std::find(m_appenders.begin(), m_appenders.end(), appender);
        if (it != m_appenders.end()) {
            (*it)->close();
            m_appenders.erase(it);
        }
    }
}

/**
 * @brief 清除所有日志输出器（内部不带锁版本）
 */
void StdLogger::clearAppendersImpl() {
    for (const auto& appender : m_appenders) {
        if (appender) {
            appender->close();
        }
    }
    m_appenders.clear();
}

/**
 * @brief 清除所有日志输出器
 */
void StdLogger::clearAppenders() {
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    clearAppendersImpl();
}

/**
 * @brief 获取所有日志输出器
 * @return 日志输出器列表
 */
std::vector<std::shared_ptr<ILogAppender>> StdLogger::getAppenders() const {
    std::lock_guard<decltype(m_mutex)> lock(m_mutex);
    return m_appenders;
}