#include "StdLogFormatter.h"
#include <chrono>
#include <sstream>
#include <iomanip>
#include <thread>

/**
 * @brief 构造函数
 */
StdLogFormatter::StdLogFormatter()// 成员变量初始化
    : m_logFormat("%datetime% [%level%] %message%"),
      m_includeDateTime(true),
      m_includeThreadId(true),
      m_includeFileInfo(false),
      m_dateTimeFormat("%Y-%m-%d %H:%M:%S") {
}

/**
 * @brief 析构函数
 */
StdLogFormatter::~StdLogFormatter() {
    // 析构函数中不需要特别处理
}

/**
 * @brief 初始化日志格式化器
 * @return 是否初始化成功
 */
bool StdLogFormatter::initialize() {
    std::lock_guard<std::mutex> lock(m_mutex);
    // 初始化成功，不需要特别操作
    return true;
}

/**
 * @brief 格式化日志事件
 * @param event 日志事件
 * @return 格式化后的日志字符串
 */
std::string StdLogFormatter::format(const LogEvent& event) {
    std::lock_guard<std::mutex> lock(m_mutex);
    std::string formattedMessage;

    // 使用格式化模板进行格式化
    std::string formatTemplate = m_logFormat;
    size_t pos = 0;
    
    // 检查是否包含日期时间
    if (m_includeDateTime) {
        pos = formatTemplate.find("%datetime%");
        if (pos != std::string::npos) {
            formatTemplate.replace(pos, 10, formatTimestamp(event.getTimestamp()));
        }
    }
    
    // 添加日志级别
    pos = formatTemplate.find("%level%");
    if (pos != std::string::npos) {
        formatTemplate.replace(pos, 7, getLogLevelString(event.getLevel()));
    }
    
    // 如果有模块名称，添加模块名称
    if (!event.getModule().empty()) {
        pos = formatTemplate.find("%module%");
        if (pos != std::string::npos) {
            formatTemplate.replace(pos, 8, "[" + event.getModule() + "]");
        }
    }
    
    // 如果配置了包含线程ID，添加线程ID
    if (m_includeThreadId) {
        pos = formatTemplate.find("%threadid%");
        if (pos != std::string::npos) {
            formatTemplate.replace(pos, 10, "(T:" + getThreadIdString(event.getThreadId()) + ")");
        }
    }
    
    // 如果配置了包含文件信息，添加文件信息
    if (m_includeFileInfo && !event.getFile().empty()) {
        pos = formatTemplate.find("%fileinfo%");
        if (pos != std::string::npos) {
            std::string fileInfo = event.getFile() + ":" + std::to_string(event.getLine());
            formatTemplate.replace(pos, 11, "(" + fileInfo + ")");
        }
    }
    
    // 替换实际的日志消息
    pos = formatTemplate.find("%message%");
    if (pos != std::string::npos) {
        formatTemplate.replace(pos, 9, event.getMessage());
    }
    
    // 如果没有使用模板，使用默认格式
    if (formatTemplate == m_logFormat) {
        // 重置格式化消息
        formattedMessage.clear();
        
        // 如果配置了包含日期时间，添加日期时间
        if (m_includeDateTime) {
            formattedMessage += formatTimestamp(event.getTimestamp());
            formattedMessage += " ";
        }
        
        // 添加日志级别
        formattedMessage += getLogLevelString(event.getLevel());
        formattedMessage += " ";
        
        // 如果有模块名称，添加模块名称
        if (!event.getModule().empty()) {
            formattedMessage += "[";
            formattedMessage += event.getModule();
            formattedMessage += "] ";
        }
        
        // 如果配置了包含线程ID，添加线程ID
        if (m_includeThreadId) {
            formattedMessage += "(T:";
            formattedMessage += getThreadIdString(event.getThreadId());
            formattedMessage += ") ";
        }
        
        // 如果配置了包含文件信息，添加文件信息
        if (m_includeFileInfo && !event.getFile().empty()) {
            formattedMessage += "(";
            formattedMessage += event.getFile();
            formattedMessage += ":";
            formattedMessage += std::to_string(event.getLine());
            formattedMessage += ") ";
        }
        
        // 添加实际的日志消息
        formattedMessage += event.getMessage();
    } else {
        formattedMessage = formatTemplate;
    }
    
    return formattedMessage;
}

/**
 * @brief 设置日志格式字符串
 * @param format 格式字符串
 */
void StdLogFormatter::setLogFormat(const std::string& format) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_logFormat = format;
}

/**
 * @brief 获取当前日志格式字符串
 * @return 格式字符串
 */
std::string StdLogFormatter::getLogFormat() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_logFormat;
}

/**
 * @brief 设置是否包含日期时间
 * @param include 是否包含
 */
void StdLogFormatter::setIncludeDateTime(bool include) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_includeDateTime = include;
}

/**
 * @brief 获取是否在日志中包含日期时间
 * @return 是否启用
 */
bool StdLogFormatter::isIncludeDateTimeEnabled() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_includeDateTime;
}

/**
 * @brief 设置是否包含线程ID
 * @param include 是否包含
 */
void StdLogFormatter::setIncludeThreadId(bool include) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_includeThreadId = include;
}

/**
 * @brief 获取是否在日志中包含线程ID
 * @return 是否启用
 */
bool StdLogFormatter::isIncludeThreadIdEnabled() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_includeThreadId;
}

/**
 * @brief 设置是否包含文件信息
 * @param include 是否包含
 */
void StdLogFormatter::setIncludeFileInfo(bool include) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_includeFileInfo = include;
}

/**
 * @brief 获取是否在日志中包含文件信息
 * @return 是否启用
 */
bool StdLogFormatter::isIncludeFileInfoEnabled() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_includeFileInfo;
}

/**
 * @brief 设置日期时间格式
 * @param format 日期时间格式字符串
 */
void StdLogFormatter::setDateTimeFormat(const std::string& format) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_dateTimeFormat = format;
}

/**
 * @brief 获取日期时间格式
 * @return 日期时间格式字符串
 */
std::string StdLogFormatter::getDateTimeFormat() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_dateTimeFormat;
}

/**
 * @brief 获取当前时间的格式化字符串
 * @return 格式化的时间字符串
 */
std::string StdLogFormatter::getCurrentDateTime() const {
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
std::string StdLogFormatter::getLogLevelString(LogLevel level) const {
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
 * @brief 获取当前线程ID的字符串表示
 * @return 线程ID的字符串表示
 */
std::string StdLogFormatter::getThreadIdString() const {
    std::stringstream threadIdStream;
    threadIdStream << std::this_thread::get_id();
    return threadIdStream.str();
}

/**
 * @brief 获取指定线程ID的字符串表示
 * @param threadId 线程ID
 * @return 线程ID的字符串表示
 */
std::string StdLogFormatter::getThreadIdString(const std::thread::id& threadId) const {
    std::stringstream threadIdStream;
    threadIdStream << threadId;
    return threadIdStream.str();
}

/**
 * @brief 格式化时间戳
 * @param timestamp 时间戳
 * @return 格式化后的时间字符串
 */
std::string StdLogFormatter::formatTimestamp(const std::chrono::system_clock::time_point& timestamp) const {
    auto now_c = std::chrono::system_clock::to_time_t(timestamp);
    
    char buffer[64];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now_c));
    
    // 添加毫秒部分
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(timestamp.time_since_epoch()) % 1000;
    
    std::stringstream ss;
    ss << buffer << "." << std::setw(3) << std::setfill('0') << ms.count();
    
    return ss.str();
}