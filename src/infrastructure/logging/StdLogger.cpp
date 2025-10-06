#include "StdLogger.h"
#include <iostream>
#include <cstring>
#include <ctime>
#include <cstdio>
#include <sstream>
#include <filesystem>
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
    std::cout << "[DEBUG] StdLogger::initialize - 开始 (模块: " << m_moduleName << ")" << std::endl;
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_isInitialized) {
        std::cout << "[DEBUG] StdLogger::initialize - 已经初始化，直接返回" << std::endl;
        return true;
    }
    
    if (!m_config) {
        std::cout << "[DEBUG] StdLogger::initialize - 没有配置对象，创建默认配置" << std::endl;
        m_config = std::make_shared<StdLogConfig>();
        m_config->initialize();
    }
    
    // 初始化日志格式化器（如果未提供）
    if (!m_formatter) {
        m_formatter = std::make_shared<StdLogFormatter>();
        m_formatter->initialize();
    }
    
    // 如果启用了文件输出，打开日志文件
    if (m_config->isFileOutputEnabled()) {
        std::cout << "[DEBUG] StdLogger::initialize - 启用了文件输出，尝试打开日志文件" << std::endl;
        if (!openLogFile()) {
            std::cout << "[DEBUG] StdLogger::initialize - 打开日志文件失败" << std::endl;
            return false;
        }
        std::cout << "[DEBUG] StdLogger::initialize - 打开日志文件成功" << std::endl;
    }
    
    m_isInitialized = true;
    std::cout << "[DEBUG] StdLogger::initialize - 完成" << std::endl;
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
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized) {
        return;
    }
    
    // 简化版本的日志记录 - 仅在控制台输出启用时输出（避免不必要的flush操作）
    if (m_config && m_config->isConsoleOutputEnabled()) {
        // 不使用颜色，避免可能的终端兼容性问题
        if (level == LogLevel::ERROR || level == LogLevel::FATAL) {
            std::cerr << message;
            std::cerr.flush();
        } else {
            std::cout << message;
            std::cout.flush();
        }
    }
    
    // 文件输出
    if (m_config && m_config->isFileOutputEnabled() && m_logFile.is_open()) {
        // 写入消息
        m_logFile << message;
        // 刷新到磁盘以确保日志被写入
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
    std::cout << "[DEBUG] StdLogger::openLogFile - 开始" << std::endl;
    if (!m_config) {
        std::cout << "[DEBUG] StdLogger::openLogFile - 没有配置对象" << std::endl;
        return false;
    }
    
    m_logFilePath = m_config->getLogFilePath();
    if (m_logFilePath.empty()) {
        // 如果没有指定日志文件路径，使用默认路径
        m_logFilePath = "/tmp/charger_gui.log";
        std::cout << "[DEBUG] StdLogger::openLogFile - 使用默认日志文件路径: " << m_logFilePath << std::endl;
    } else {
        std::cout << "[DEBUG] StdLogger::openLogFile - 使用配置的日志文件路径: " << m_logFilePath << std::endl;
    }
    
    // 确保日志文件目录存在
    std::cout << "[DEBUG] StdLogger::openLogFile - 检查日志文件目录" << std::endl;
    std::filesystem::path logDir = std::filesystem::path(m_logFilePath).parent_path();
    if (!std::filesystem::exists(logDir)) {
        std::cout << "[DEBUG] StdLogger::openLogFile - 日志文件目录不存在，尝试创建: " << logDir << std::endl;
        try {
            std::filesystem::create_directories(logDir);
            std::cout << "[DEBUG] StdLogger::openLogFile - 日志文件目录创建成功" << std::endl;
        } catch (const std::exception& e) {
            std::cout << "[DEBUG] StdLogger::openLogFile - 创建日志文件目录失败: " << e.what() << std::endl;
            return false;
        }
    } else {
        std::cout << "[DEBUG] StdLogger::openLogFile - 日志文件目录已存在" << std::endl;
    }
    
    // 以追加模式打开日志文件
    std::cout << "[DEBUG] StdLogger::openLogFile - 尝试打开日志文件" << std::endl;
    m_logFile.open(m_logFilePath, std::ios::out | std::ios::app);
    if (!m_logFile.is_open()) {
        std::cout << "[DEBUG] StdLogger::openLogFile - 打开日志文件失败" << std::endl;
        return false;
    }
    
    std::cout << "[DEBUG] StdLogger::openLogFile - 打开日志文件成功" << std::endl;
    
    // 获取当前日志文件大小
    std::cout << "[DEBUG] StdLogger::openLogFile - 获取日志文件大小" << std::endl;
    m_logFile.seekp(0, std::ios::end);
    m_currentLogFileSize = m_logFile.tellp();
    std::cout << "[DEBUG] StdLogger::openLogFile - 日志文件大小: " << m_currentLogFileSize << " 字节" << std::endl;
    
    std::cout << "[DEBUG] StdLogger::openLogFile - 完成" << std::endl;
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
    std::lock_guard<std::mutex> lock(m_mutex);
    m_formatter = formatter;
}

/**
 * @brief 获取当前日志格式化器
 * @return 日志格式化器
 */
std::shared_ptr<ILogFormatter> StdLogger::getFormatter() const {
    std::lock_guard<std::mutex> lock(m_mutex);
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
    std::lock_guard<std::mutex> lock(m_mutex);
    m_config = config;
}

/**
 * @brief 获取日志配置
 * @return 日志配置对象
 */
std::shared_ptr<ILogConfig> StdLogger::getConfig() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_config;
}

/**
 * @brief 添加日志输出器
 * @param appender 日志输出器
 */
void StdLogger::addAppender(std::shared_ptr<ILogAppender> appender) {
    // 目前StdLogger不支持多个输出器，这里只是空实现
    (void)appender; // 避免未使用参数的警告
}

/**
 * @brief 移除日志输出器
 * @param appender 日志输出器
 */
void StdLogger::removeAppender(std::shared_ptr<ILogAppender> appender) {
    // 目前StdLogger不支持多个输出器，这里只是空实现
    (void)appender; // 避免未使用参数的警告
}

/**
 * @brief 清除所有日志输出器
 */
void StdLogger::clearAppenders() {
    // 目前StdLogger不支持多个输出器，这里只是空实现
}