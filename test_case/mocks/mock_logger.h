#ifndef MOCK_LOGGER_H
#define MOCK_LOGGER_H

#include <iostream>
#include <string>
#include <sstream>

/**
 * @brief 模拟日志宏，不依赖Qt库
 */
#define LOG_DEBUG(msg) std::cout << "[DEBUG] " << msg << std::endl
#define LOG_INFO(msg) std::cout << "[INFO] " << msg << std::endl
#define LOG_WARNING(msg) std::cout << "[WARNING] " << msg << std::endl
#define LOG_ERROR(msg) std::cout << "[ERROR] " << msg << std::endl
#define LOG_FATAL(msg) std::cout << "[FATAL] " << msg << std::endl

// 支持流式日志的辅助宏
#define LOG_DEBUG_STREAM() std::cout << "[DEBUG] "
#define LOG_INFO_STREAM() std::cout << "[INFO] "
#define LOG_WARNING_STREAM() std::cout << "[WARNING] "
#define LOG_ERROR_STREAM() std::cout << "[ERROR] "
#define LOG_FATAL_STREAM() std::cout << "[FATAL] "

/**
 * @brief 模拟字符串转换工具，用于替代QString
 */
class MockString {
public:
    static std::string number(int value) {
        std::stringstream ss;
        ss << value;
        return ss.str();
    }
    
    static std::string number(double value) {
        std::stringstream ss;
        ss << value;
        return ss.str();
    }
};

#endif // MOCK_LOGGER_H