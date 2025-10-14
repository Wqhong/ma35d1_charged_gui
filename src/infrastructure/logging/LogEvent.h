#ifndef LOGEVENT_H
#define LOGEVENT_H

#include <string>
#include <chrono>
#include <thread>

// 直接在这里定义LogLevel枚举，避免循环包含
enum class LogLevel {
    DEBUG = 0,   // 调试信息，仅在开发环境使用
    INFO = 1,    // 普通信息，记录正常运行状态
    WARNING = 2, // 警告信息，不影响程序运行但需要关注
    ERROR = 3,   // 错误信息，发生了错误但程序仍能继续运行
    FATAL = 4    // 致命错误，程序无法继续运行
};

/**
 * @brief 日志事件类
 * 
 * 表示一条日志记录的所有相关信息，包括日志级别、消息、时间戳等
 * 用于在日志系统内部传递日志信息
 */
class LogEvent {
public:
    /**
     * @brief 构造函数
     * @param level 日志级别
     * @param module 模块名称
     * @param message 日志消息
     * @param file 源文件名称
     * @param line 行号
     * @param function 函数名称
     */
    LogEvent(LogLevel level, 
             const std::string& module, 
             const std::string& message, 
             const std::string& file = "", 
             int line = 0, 
             const std::string& function = "")
        : m_level(level),
          m_module(module),
          m_message(message),
          m_file(file),
          m_line(line),
          m_function(function),
          m_timestamp(std::chrono::system_clock::now()),
          m_threadId(std::this_thread::get_id()) {
    }

    /**
     * @brief 获取日志级别
     * @return 日志级别
     */
    LogLevel getLevel() const {
        return m_level;
    }

    /**
     * @brief 获取模块名称
     * @return 模块名称
     */
    const std::string& getModule() const {
        return m_module;
    }

    /**
     * @brief 获取日志消息
     * @return 日志消息
     */
    const std::string& getMessage() const {
        return m_message;
    }

    /**
     * @brief 获取源文件名称
     * @return 源文件名称
     */
    const std::string& getFile() const {
        return m_file;
    }

    /**
     * @brief 获取行号
     * @return 行号
     */
    int getLine() const {
        return m_line;
    }

    /**
     * @brief 获取函数名称
     * @return 函数名称
     */
    const std::string& getFunction() const {
        return m_function;
    }

    /**
     * @brief 获取时间戳
     * @return 时间戳
     */
    const std::chrono::system_clock::time_point& getTimestamp() const {
        return m_timestamp;
    }

    /**
     * @brief 获取线程ID
     * @return 线程ID
     */
    const std::thread::id& getThreadId() const {
        return m_threadId;
    }

private:
    LogLevel m_level;                       // 日志级别
    std::string m_module;                   // 模块名称
    std::string m_message;                  // 日志消息
    std::string m_file;                     // 源文件名称
    int m_line;                             // 行号
    std::string m_function;                 // 函数名称
    std::chrono::system_clock::time_point m_timestamp;  // 时间戳
    std::thread::id m_threadId;             // 线程ID
};

#endif // LOGEVENT_H