#include "StdErrorHandler.h"
#include <iostream>
#include <sstream>
#include <chrono>
#include <iomanip>

namespace Infrastructure {
namespace ErrorHandling {

StdErrorHandler::StdErrorHandler()
    : m_active(true),
      m_minLevel(ErrorLevel::INFO) {
}

bool StdErrorHandler::handleError(int errorCode, 
                                 const std::string& errorMessage, 
                                 ErrorLevel errorLevel, 
                                 const std::string& moduleName) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 检查是否激活以及错误级别是否满足要求
    if (!m_active || errorLevel < m_minLevel) {
        return false;
    }

    try {
        // 获取当前时间
        auto now = std::chrono::system_clock::now();
        auto now_time = std::chrono::system_clock::to_time_t(now);
        auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;
        
        std::tm tm_now;
        #if defined(_WIN32)
            localtime_s(&tm_now, &now_time);
        #else
            localtime_r(&now_time, &tm_now);
        #endif
        
        // 格式化时间
        std::stringstream timeStream;
        timeStream << std::put_time(&tm_now, "%Y-%m-%d %H:%M:%S") 
                   << "." << std::setfill('0') << std::setw(3) << now_ms.count();
        
        // 构建错误消息
        std::stringstream errorStream;
        errorStream << "[" << timeStream.str() << "] [" 
                   << errorLevelToString(errorLevel) << "] [" 
                   << moduleName << "] Error " << errorCode << ": " 
                   << errorMessage;
        
        // 根据错误级别输出到不同的流
        if (errorLevel >= ErrorLevel::ERROR) {
            std::cerr << errorStream.str() << std::endl;
        } else {
            std::cout << errorStream.str() << std::endl;
        }
        
        return true;
    } catch (const std::exception& e) {
        // 处理错误处理过程中发生的异常
        std::cerr << "Error in error handler: " << e.what() << std::endl;
        return false;
    }
}

bool StdErrorHandler::handleException(const std::exception& exception, 
                                     ErrorLevel errorLevel, 
                                     const std::string& moduleName) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 检查是否激活以及错误级别是否满足要求
    if (!m_active || errorLevel < m_minLevel) {
        return false;
    }

    try {
        // 获取当前时间
        auto now = std::chrono::system_clock::now();
        auto now_time = std::chrono::system_clock::to_time_t(now);
        auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;
        
        std::tm tm_now;
        #if defined(_WIN32)
            localtime_s(&tm_now, &now_time);
        #else
            localtime_r(&now_time, &tm_now);
        #endif
        
        // 格式化时间
        std::stringstream timeStream;
        timeStream << std::put_time(&tm_now, "%Y-%m-%d %H:%M:%S") 
                   << "." << std::setfill('0') << std::setw(3) << now_ms.count();
        
        // 构建异常消息
        std::stringstream exceptionStream;
        exceptionStream << "[" << timeStream.str() << "] [" 
                        << errorLevelToString(errorLevel) << "] [" 
                        << moduleName << "] Exception: " 
                        << exception.what();
        
        // 输出异常信息
        std::cerr << exceptionStream.str() << std::endl;
        
        return true;
    } catch (const std::exception& e) {
        // 处理异常处理过程中发生的异常
        std::cerr << "Error in exception handler: " << e.what() << std::endl;
        return false;
    }
}

void StdErrorHandler::setActive(bool active) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_active = active;
}

bool StdErrorHandler::isActive() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_active;
}

void StdErrorHandler::setMinLevel(ErrorLevel level) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_minLevel = level;
}

ErrorLevel StdErrorHandler::getMinLevel() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_minLevel;
}

std::string StdErrorHandler::errorLevelToString(ErrorLevel level) {
    switch (level) {
        case ErrorLevel::DEBUG:
            return "DEBUG";
        case ErrorLevel::INFO:
            return "INFO";
        case ErrorLevel::WARNING:
            return "WARNING";
        case ErrorLevel::ERROR:
            return "ERROR";
        case ErrorLevel::CRITICAL:
            return "CRITICAL";
        default:
            return "UNKNOWN";
    }
}

} // namespace ErrorHandling
} // namespace Infrastructure