#ifndef __CONSOLEAPPENDER_H__
#define __CONSOLEAPPENDER_H__

#include "ILogAppender.h"
#include <mutex>

/**
 * @brief 控制台日志输出器
 * 
 * 实现将日志输出到控制台的功能，支持彩色输出
 */
class ConsoleAppender : public ILogAppender {
public:
    ConsoleAppender();
    virtual ~ConsoleAppender();
    
    /**
     * @brief 初始化控制台输出器
     * @return 是否初始化成功
     */
    bool initialize() override;
    
    /**
     * @brief 输出日志到控制台
     * @param event 日志事件
     * @return 是否输出成功
     */
    bool append(const LogEvent& event) override;
    
    /**
     * @brief 设置日志格式化器
     * @param formatter 日志格式化器
     */
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
    
    /**
     * @brief 获取日志格式化器
     * @return 日志格式化器
     */
    std::shared_ptr<ILogFormatter> getFormatter() const override;
    
    /**
     * @brief 设置日志输出级别阈值
     * @param level 日志级别阈值
     */
    void setLogLevel(LogLevel level) override;
    
    /**
     * @brief 获取日志输出级别阈值
     * @return 日志级别阈值
     */
    LogLevel getLogLevel() const override;
    
    /**
     * @brief 检查指定级别的日志是否可以输出
     * @param level 日志级别
     * @return 是否可以输出
     */
    bool isLevelEnabled(LogLevel level) const override;
    
    /**
     * @brief 刷新控制台输出缓冲区
     */
    void flush() override;
    
    /**
     * @brief 关闭控制台输出器
     */
    void close() override;
    
    /**
     * @brief 设置是否启用彩色输出
     * @param enabled 是否启用彩色输出
     */
    void setColorOutputEnabled(bool enabled);
    
    /**
     * @brief 获取是否启用彩色输出
     * @return 是否启用彩色输出
     */
    bool isColorOutputEnabled() const;
    
private:
    std::shared_ptr<ILogFormatter> m_formatter; ///< 日志格式化器
    LogLevel m_logLevel;                        ///< 日志输出级别阈值
    bool m_colorEnabled;                        ///< 是否启用彩色输出
    bool m_isInitialized;                       ///< 是否已初始化
    mutable std::mutex m_mutex;                 ///< 互斥锁，用于线程安全
    
    /**
     * @brief 根据日志级别获取控制台颜色代码
     * @param level 日志级别
     * @return 颜色代码
     */
    std::string getColorCode(LogLevel level) const;
    
    /**
     * @brief 获取重置控制台颜色的代码
     * @return 重置颜色代码
     */
    std::string getResetColorCode() const;
};

#endif // __CONSOLEAPPENDER_H__