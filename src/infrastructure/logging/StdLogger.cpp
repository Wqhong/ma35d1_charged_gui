#include "StdLogger.h"
#include <cstring>
#include <ctime>
#include <cstdio>
#include <sstream>
#include <filesystem>

// 初始化线程本地存储
thread_local std::string StdLogger::m_threadLocalBuffer;

/**
 * @brief 构造函数
 * @param config 日志配置对象
 * @param moduleName 模块名称
 */
StdLogger::StdLogger(std::shared_ptr<ILogConfig> config, const std::string& moduleName)
    : m_config(config),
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
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_isInitialized) {
        return true;
    }
    
    if (!m_config) {
        // 如果没有配置对象，创建默认配置（可选）
        // m_config = std::make_shared<DefaultLogConfig>();
        // m_config->initialize();
    }
    
    // 如果启用了文件输出，打开日志文件
    if (m_config && m_config->isFileOutputEnabled()) {
        if (!openLogFile()) {
            return false;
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
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_config) {
        if (m_moduleName.empty()) {
            m_config->setGlobalLogLevel(level);
        } else {
            m_config->setModuleLogLevel(m_moduleName, level);
        }
    }
}

/**
 * @brief 获取当前日志级别
 * @return 当前日志级别
 */
LogLevel StdLogger::getLogLevel() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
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
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_config) {
        m_config->setConsoleOutputEnabled(enable);
    }
}

/**
 * @brief 获取控制台输出是否启用
 * @return 控制台输出是否启用
 */
bool StdLogger::isConsoleOutputEnabled() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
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
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_isInitialized) {
        closeLogFile();
        m_isInitialized = false;
    }
}

/**
 * @brief 输出调试日志
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void StdLogger::debug(const char* format, ...) {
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
void StdLogger::info(const char* format, ...) {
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
void StdLogger::warning(const char* format, ...) {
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
void StdLogger::error(const char* format, ...) {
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
void StdLogger::fatal(const char* format, ...) {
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
    std::lock_guard<std::mutex> lock(m_mutex);
    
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
    // 重置线程本地缓冲区
    m_threadLocalBuffer.clear();
    
    // 如果配置了包含日期时间，添加日期时间
    if (m_config && m_config->isIncludeDateTime()) {
        m_threadLocalBuffer += getCurrentDateTime();
        m_threadLocalBuffer += " ";
    }
    
    // 添加日志级别
    m_threadLocalBuffer += getLogLevelString(level);
    m_threadLocalBuffer += " ";
    
    // 如果有模块名称，添加模块名称
    if (!m_moduleName.empty()) {
        m_threadLocalBuffer += "[";
        m_threadLocalBuffer += m_moduleName;
        m_threadLocalBuffer += "] ";
    }
    
    // 如果配置了包含线程ID，添加线程ID
    if (m_config && m_config->isIncludeThreadId()) {
        m_threadLocalBuffer += "(T:";
        std::stringstream threadIdStream;
        threadIdStream << std::this_thread::get_id();
        m_threadLocalBuffer += threadIdStream.str();
        m_threadLocalBuffer += ") ";
    }
    
    // 格式化实际的日志消息
    char buffer[1024]; // 临时缓冲区
    vsnprintf(buffer, sizeof(buffer), format, args);
    m_threadLocalBuffer += buffer;
    
    // 添加换行符
    m_threadLocalBuffer += '\n';
    
    return m_threadLocalBuffer;
}

/**
 * @brief 写入日志消息
 * @param level 日志级别
 * @param message 日志消息
 */
void StdLogger::writeLog(LogLevel level, const std::string& message) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized) {
        return;
    }
    
    // 输出到控制台
    if (m_config && m_config->isConsoleOutputEnabled()) {
        // 根据日志级别设置控制台颜色（可选）
        switch (level) {
        case LogLevel::DEBUG:
            std::cout << "\033[36m" << message << "\033[0m";
            break;
        case LogLevel::INFO:
            std::cout << "\033[32m" << message << "\033[0m";
            break;
        case LogLevel::WARNING:
            std::cout << "\033[33m" << message << "\033[0m";
            break;
        case LogLevel::ERROR:
        case LogLevel::FATAL:
            std::cerr << "\033[31m" << message << "\033[0m";
            break;
        default:
            std::cout << message;
            break;
        }
        std::cout.flush();
        std::cerr.flush();
    }
    
    // 输出到文件
    if (m_config && m_config->isFileOutputEnabled() && m_logFile.is_open()) {
        // 检查是否需要滚动日志文件
        checkAndRollLogFile();
        
        // 写入日志消息到文件
        m_logFile << message;
        m_logFile.flush();
        
        // 更新当前日志文件大小
        m_currentLogFileSize += message.size();
    }
}

/**
 * @brief 检查并可能滚动日志文件
 */
void StdLogger::checkAndRollLogFile() {
    if (!m_config || !m_logFile.is_open() || m_logFilePath.empty()) {
        return;
    }
    
    size_t maxSize = m_config->getMaxLogFileSize();
    if (maxSize > 0 && m_currentLogFileSize >= maxSize) {
        // 需要滚动日志文件
        closeLogFile();
        
        // 备份旧的日志文件
        size_t backupCount = m_config->getLogFileBackupCount();
        if (backupCount > 0) {
            // 先删除最老的备份文件
            std::string lastBackupPath = m_logFilePath + "." + std::to_string(backupCount);
            if (std::filesystem::exists(lastBackupPath)) {
                std::filesystem::remove(lastBackupPath);
            }
            
            // 重命名现有的备份文件
            for (size_t i = backupCount; i > 1; --i) {
                std::string oldBackupPath = m_logFilePath + "." + std::to_string(i - 1);
                std::string newBackupPath = m_logFilePath + "." + std::to_string(i);
                if (std::filesystem::exists(oldBackupPath)) {
                    std::filesystem::rename(oldBackupPath, newBackupPath);
                }
            }
            
            // 重命名当前日志文件为第一个备份
            if (std::filesystem::exists(m_logFilePath)) {
                std::string firstBackupPath = m_logFilePath + ".1";
                std::filesystem::rename(m_logFilePath, firstBackupPath);
            }
        }
        
        // 打开新的日志文件
        openLogFile();
    }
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

/**
 * @brief 打开日志文件
 * @return 是否成功打开
 */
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
        std::filesystem::create_directories(logDir);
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