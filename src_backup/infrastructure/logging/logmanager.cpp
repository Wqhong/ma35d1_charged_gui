#include "logmanager.h"
#include "logconfig.h"
#include <cstring>
#include <cstdio>
#include <ctime>
#include <sstream>

// 定义日志管理器的单例实例
static LogManager* g_instance = nullptr;
static std::mutex g_instanceMutex;

// 构造函数实现
LogManager::LogManager()
    : m_logLevel(LogLevel::INFO),
      m_maxFileSize(1024 * 1024),
      m_isInitialized(false),
      m_enableConsoleOutput(false),
      m_config(nullptr) {
}

// 析构函数实现
LogManager::~LogManager() {
    shutdown();
}

// 获取单例实例实现
LogManager* LogManager::getInstance() {
    // 双重检查锁定模式，提高并发性能
    if (g_instance == nullptr) {
        std::lock_guard<std::mutex> lock(g_instanceMutex);
        if (g_instance == nullptr) {
            g_instance = new LogManager();
        }
    }
    return g_instance;
}

// 初始化日志系统实现（使用LogConfig）
bool LogManager::initialize(LogConfig* config) {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (m_isInitialized) {
        // 已经初始化，先关闭
        shutdown();
    }

    // 如果没有提供配置，使用默认配置
    if (config == nullptr) {
        config = LogConfig::getInstance();
    }
    
    m_config = config;
    
    // 设置日志级别
    m_logLevel = config->getGlobalLogLevel();
    
    // 设置控制台输出
    m_enableConsoleOutput = config->isConsoleOutputEnabled();
    
    // 设置日志文件路径和最大大小
    if (config->isFileOutputEnabled()) {
        m_logFilePath = config->getLogFilePath();
        m_maxFileSize = config->getMaxFileSize();
        
        // 打开日志文件
        m_logFile.open(m_logFilePath, std::ios::out | std::ios::app);
        if (!m_logFile.is_open()) {
            // 文件打开失败，只输出到控制台
            fprintf(stderr, "Failed to open log file: %s\n", m_logFilePath.c_str());
        }
    }

    m_isInitialized = true;
    return true;
}

// 初始化日志系统实现（兼容旧接口）
bool LogManager::initialize(LogLevel level, const std::string& logFilePath, size_t maxFileSize) {
    // 使用单例获取配置实例
    LogConfig* config = LogConfig::getInstance();
    config->initializeDefaultConfig();
    config->setGlobalLogLevel(level);
    
    if (!logFilePath.empty()) {
        config->setFileOutputEnabled(true);
        config->setLogFilePath(logFilePath);
        config->setMaxFileSize(maxFileSize);
    } else {
        config->setFileOutputEnabled(false);
    }
    
    // 调用新的初始化方法
    return initialize(config);
}

// 设置日志级别实现
void LogManager::setLogLevel(LogLevel level) {
    m_logLevel = level;
}



// 设置是否启用控制台输出实现
void LogManager::setConsoleOutputEnabled(bool enable) {
    m_enableConsoleOutput = enable;
}

// 获取控制台输出是否启用实现
bool LogManager::isConsoleOutputEnabled() const {
    return m_enableConsoleOutput;
}

// 关闭日志系统实现
void LogManager::shutdown() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_logFile.is_open()) {
        m_logFile.close();
    }
    
    m_isInitialized = false;
}

// 检查是否启用了指定级别的日志实现
bool LogManager::isLevelEnabled(LogLevel level) const {
    return level >= m_logLevel;
}

// 检查是否启用了指定模块和级别的日志实现
bool LogManager::isLevelEnabled(const std::string& moduleName, LogLevel level) const {
    if (m_config == nullptr) {
        return isLevelEnabled(level);
    }
    
    LogLevel moduleLevel = m_config->getModuleLogLevel(moduleName);
    return level >= moduleLevel;
}

// 确保getLogLevel方法也考虑LogConfig的全局日志级别
LogLevel LogManager::getLogLevel() const {
    if (m_config != nullptr) {
        return m_config->getGlobalLogLevel();
    }
    return m_logLevel;
}

// 获取当前线程ID的字符串表示实现
std::string LogManager::getThreadIdString() const {
    #ifdef _WIN32
    DWORD threadId = GetCurrentThreadId();
    #else
    pthread_t threadId = pthread_self();
    #endif
    
    std::stringstream ss;
    ss << threadId;
    return ss.str();
}

// 调试日志实现
void LogManager::debug(const char* format, ...) {
    if (isLevelEnabled(LogLevel::DEBUG)) {
        va_list args;
        va_start(args, format);
        log(LogLevel::DEBUG, format, args);
        va_end(args);
    }
}

// 信息日志实现
void LogManager::info(const char* format, ...) {
    if (isLevelEnabled(LogLevel::INFO)) {
        va_list args;
        va_start(args, format);
        log(LogLevel::INFO, format, args);
        va_end(args);
    }
}

// 警告日志实现
void LogManager::warning(const char* format, ...) {
    if (isLevelEnabled(LogLevel::WARNING)) {
        va_list args;
        va_start(args, format);
        log(LogLevel::WARNING, format, args);
        va_end(args);
    }
}

// 错误日志实现
void LogManager::error(const char* format, ...) {
    if (isLevelEnabled(LogLevel::ERROR)) {
        va_list args;
        va_start(args, format);
        log(LogLevel::ERROR, format, args);
        va_end(args);
    }
}

// 致命错误日志实现
void LogManager::fatal(const char* format, ...) {
    if (isLevelEnabled(LogLevel::FATAL)) {
        va_list args;
        va_start(args, format);
        log(LogLevel::FATAL, format, args);
        va_end(args);
    }
}

// 记录日志的核心方法实现
void LogManager::log(LogLevel level, const char* format, va_list args) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 确保已初始化
    if (!m_isInitialized) {
        return;
    }

    // 格式化日志消息
    const size_t bufferSize = 2048;
    char buffer[bufferSize];
    
    // 先格式化用户提供的消息
    vsnprintf(buffer, bufferSize, format, args);
    
    // 获取当前时间
    std::string timeStr = getCurrentTimeString();
    
    // 获取日志级别字符串
    const char* levelStr = getLevelString(level);
    
    // 构建完整的日志消息
    char logBuffer[bufferSize + 256]; // 额外空间用于时间戳、日志级别、函数名、行号和线程ID
    
    // 开始构建日志消息
    std::string messagePrefix = "[" + timeStr + "] [" + levelStr + "]";
    
    // 如果启用了线程ID显示，添加线程ID
    if (m_config != nullptr && m_config->isThreadIdEnabled()) {
        messagePrefix += " [tid:" + getThreadIdString() + "]";
    }
    
    // 添加消息内容
    messagePrefix += " ";
    
    // 组合完整的日志消息
    snprintf(logBuffer, sizeof(logBuffer), "%s%s\n", 
             messagePrefix.c_str(), buffer);
    
    // 输出到控制台（如果启用控制台输出或日志级别为FATAL）
    if (m_enableConsoleOutput || level == LogLevel::FATAL) {
        if (level >= LogLevel::ERROR) {
            fputs(logBuffer, stderr);
        } else {
            fputs(logBuffer, stdout);
        }
        fflush(stdout);
        fflush(stderr);
    }
    
    // 输出到文件（如果文件已打开）
    if (m_logFile.is_open()) {
        m_logFile << logBuffer;
        m_logFile.flush();
        
        // 检查并滚动日志文件
        checkAndRollLogFile();
    }
}

// 获取日志级别对应的字符串实现
const char* LogManager::getLevelString(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG:
            return "DEBUG";
        case LogLevel::INFO:
            return "INFO";
        case LogLevel::WARNING:
            return "WARNING";
        case LogLevel::ERROR:
            return "ERROR";
        case LogLevel::FATAL:
            return "FATAL";
        default:
            return "UNKNOWN";
    }
}

// 检查并滚动日志文件实现
void LogManager::checkAndRollLogFile() {
    if (!m_logFile.is_open() || m_logFilePath.empty()) {
        return;
    }
    
    // 获取当前文件大小
    m_logFile.seekp(0, std::ios::end);
    size_t currentSize = m_logFile.tellp();
    
    // 如果超过最大大小，滚动日志文件
    if (currentSize >= m_maxFileSize) {
        m_logFile.close();
        
        // 备份当前日志文件
        std::string backupFilePath = m_logFilePath + ".bak";
        
        // 删除已存在的备份文件
        remove(backupFilePath.c_str());
        
        // 重命名当前日志文件为备份文件
        rename(m_logFilePath.c_str(), backupFilePath.c_str());
        
        // 创建新的日志文件
        m_logFile.open(m_logFilePath, std::ios::out | std::ios::trunc);
    }
}

// 获取当前时间的字符串表示实现
std::string LogManager::getCurrentTimeString() const {
    time_t now = time(nullptr);
    struct tm timeInfo;
    
#ifdef _WIN32
    localtime_s(&timeInfo, &now);
#else
    localtime_r(&now, &timeInfo);
#endif
    
    char buffer[64];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeInfo);
    
    return std::string(buffer);
}

#ifdef QT_CORE_LIB
// Qt环境下的调试日志实现
void LogManager::debug(const QString& message) {
    if (isLevelEnabled(LogLevel::DEBUG)) {
        log(LogLevel::DEBUG, message);
    }
}

// Qt环境下的信息日志实现
void LogManager::info(const QString& message) {
    if (isLevelEnabled(LogLevel::INFO)) {
        log(LogLevel::INFO, message);
    }
}

// Qt环境下的警告日志实现
void LogManager::warning(const QString& message) {
    if (isLevelEnabled(LogLevel::WARNING)) {
        log(LogLevel::WARNING, message);
    }
}

// Qt环境下的错误日志实现
void LogManager::error(const QString& message) {
    if (isLevelEnabled(LogLevel::ERROR)) {
        log(LogLevel::ERROR, message);
    }
}

// Qt环境下的致命错误日志实现
void LogManager::fatal(const QString& message) {
    if (isLevelEnabled(LogLevel::FATAL)) {
        log(LogLevel::FATAL, message);
    }
}

// Qt环境下记录日志的方法实现
void LogManager::log(LogLevel level, const QString& message) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 确保已初始化
    if (!m_isInitialized) {
        return;
    }

    // 获取当前时间
    QDateTime now = QDateTime::currentDateTime();
    QString timeStr = now.toString("yyyy-MM-dd HH:mm:ss");
    
    // 获取日志级别字符串
    const char* levelStr = getLevelString(level);
    
    // 构建完整的日志消息
    QString logMessage;
    logMessage = QString("[%1] [%2]").arg(timeStr).arg(levelStr);
    
    // 如果启用了线程ID显示，添加线程ID
    if (m_config != nullptr && m_config->isThreadIdEnabled()) {
        logMessage += " [tid:" + QString::fromStdString(getThreadIdString()) + "]";
    }
    
    // 添加消息内容
    logMessage += " " + message + "\n";
    
    // 输出到控制台和Qt调试控制台（如果启用控制台输出或日志级别为FATAL）
    if (m_enableConsoleOutput || level == LogLevel::FATAL) {
        QByteArray byteArray = logMessage.toLocal8Bit();
        if (level >= LogLevel::ERROR) {
            fputs(byteArray.constData(), stderr);
        } else {
            fputs(byteArray.constData(), stdout);
        }
        fflush(stdout);
        fflush(stderr);
        
        // 输出到Qt调试控制台
        switch (level) {
            case LogLevel::DEBUG:
                qDebug().noquote() << logMessage.trimmed();
                break;
            case LogLevel::INFO:
                qInfo().noquote() << logMessage.trimmed();
                break;
            case LogLevel::WARNING:
                qWarning().noquote() << logMessage.trimmed();
                break;
            case LogLevel::ERROR:
            case LogLevel::FATAL:
                qCritical().noquote() << logMessage.trimmed();
                break;
            default:
                break;
        }
    }
    
    // 输出到文件（如果文件已打开）
    if (m_logFile.is_open()) {
        QByteArray fileByteArray = logMessage.toLocal8Bit();
        m_logFile << fileByteArray.constData();
        m_logFile.flush();
        
        // 检查并滚动日志文件
        checkAndRollLogFile();
    }
}
#endif // QT_CORE_LIB