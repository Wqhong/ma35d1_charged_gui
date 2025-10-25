#include "ConsoleAppender.h"
#include <iostream>
#include <mutex>
#include <sstream>

/**
 * @brief 构造函数
 */
ConsoleAppender::ConsoleAppender()
    : m_formatter(nullptr),
      m_logLevel(LogLevel::DEBUG),
      m_colorEnabled(true),
      m_isInitialized(false) {
}

/**
 * @brief 析构函数
 */
ConsoleAppender::~ConsoleAppender() {
    close();
}

/**
 * @brief 初始化控制台输出器
 * @return 是否初始化成功
 */
bool ConsoleAppender::initialize() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_isInitialized) {
        return true;
    }
    
    m_isInitialized = true;
    return true;
}

/**
 * @brief 输出日志到控制台
 * @param event 日志事件
 * @return 是否输出成功
 */
bool ConsoleAppender::append(const LogEvent& event) {
    if (!m_isInitialized || !isLevelEnabled(event.getLevel())) {
        return false;
    }
    
    std::lock_guard<std::mutex> lock(m_mutex);
    
    try {
        std::string formattedMessage;
        
        // 如果有格式化器，使用格式化器格式化日志
        if (m_formatter) {
            formattedMessage = m_formatter->format(event);
        } else {
            // 否则使用简单的格式化
            formattedMessage = event.getMessage();
        }
        
        // 根据日志级别和是否启用彩色输出决定输出到标准输出还是标准错误
        if (event.getLevel() >= LogLevel::ERROR) {
            if (m_colorEnabled) {
                std::cerr << getColorCode(event.getLevel()) << formattedMessage << getResetColorCode() << std::endl;
            } else {
                std::cerr << formattedMessage << std::endl;
            }
        } else {
            if (m_colorEnabled) {
                std::cout << getColorCode(event.getLevel()) << formattedMessage << getResetColorCode() << std::endl;
            } else {
                std::cout << formattedMessage << std::endl;
            }
        }
        
        flush();
        return true;
    } catch (const std::exception& e) {
        // 异常处理，避免日志系统崩溃
        std::cerr << "Error in ConsoleAppender::append: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 设置日志格式化器
 * @param formatter 日志格式化器
 */
void ConsoleAppender::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_formatter = formatter;
}

/**
 * @brief 获取日志格式化器
 * @return 日志格式化器
 */
std::shared_ptr<ILogFormatter> ConsoleAppender::getFormatter() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_formatter;
}

/**
 * @brief 设置日志输出级别阈值
 * @param level 日志级别阈值
 */
void ConsoleAppender::setLogLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_logLevel = level;
}

/**
 * @brief 获取日志输出级别阈值
 * @return 日志级别阈值
 */
LogLevel ConsoleAppender::getLogLevel() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_logLevel;
}

/**
 * @brief 检查指定级别的日志是否可以输出
 * @param level 日志级别
 * @return 是否可以输出
 */
bool ConsoleAppender::isLevelEnabled(LogLevel level) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return level >= m_logLevel;
}

/**
 * @brief 刷新控制台输出缓冲区
 */
void ConsoleAppender::flush() {
    std::cout.flush();
    std::cerr.flush();
}

/**
 * @brief 关闭控制台输出器
 */
void ConsoleAppender::close() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_isInitialized) {
        flush();
        m_isInitialized = false;
    }
}

/**
 * @brief 设置是否启用彩色输出
 * @param enabled 是否启用彩色输出
 */
void ConsoleAppender::setColorOutputEnabled(bool enabled) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_colorEnabled = enabled;
}

/**
 * @brief 获取是否启用彩色输出
 * @return 是否启用彩色输出
 */
bool ConsoleAppender::isColorOutputEnabled() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_colorEnabled;
}

/**
 * @brief 根据日志级别获取控制台颜色代码
 * @param level 日志级别
 * @return 颜色代码
 */
std::string ConsoleAppender::getColorCode(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG:
            return "\033[36m";
        case LogLevel::INFO:
            return "\033[32m";
        case LogLevel::WARNING:
            return "\033[33m";
        case LogLevel::ERROR:
            return "\033[31m";
        case LogLevel::FATAL:
            return "\033[35m";
        default:
            return "";
    }
}

/**
 * @brief 获取重置控制台颜色的代码
 * @return 重置颜色代码
 */
std::string ConsoleAppender::getResetColorCode() const {
    return "\033[0m";
}