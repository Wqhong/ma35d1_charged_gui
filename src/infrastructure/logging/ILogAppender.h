#ifndef __ILOGAPPENDER_H__
#define __ILOGAPPENDER_H__

#include <string>
#include <memory>
#include "ILogger.h"
#include "ILogFormatter.h"

/**
 * @brief 日志输出器接口类
 * 
 * 定义日志输出的抽象接口，负责将格式化后的日志输出到不同目标
 */
class ILogAppender {
public:
    virtual ~ILogAppender() = default;
    
    /**
     * @brief 初始化日志输出器
     * @return 是否初始化成功
     */
    virtual bool initialize() = 0;
    
    /**
     * @brief 输出日志
     * @param event 日志事件
     * @return 是否输出成功
     */
    virtual bool append(const LogEvent& event) = 0;
    
    /**
     * @brief 设置日志格式化器
     * @param formatter 日志格式化器
     */
    virtual void setFormatter(std::shared_ptr<ILogFormatter> formatter) = 0;
    
    /**
     * @brief 获取日志格式化器
     * @return 日志格式化器
     */
    virtual std::shared_ptr<ILogFormatter> getFormatter() const = 0;
    
    /**
     * @brief 设置日志输出级别阈值
     * @param level 日志级别阈值
     */
    virtual void setLogLevel(LogLevel level) = 0;
    
    /**
     * @brief 获取日志输出级别阈值
     * @return 日志级别阈值
     */
    virtual LogLevel getLogLevel() const = 0;
    
    /**
     * @brief 检查指定级别的日志是否可以输出
     * @param level 日志级别
     * @return 是否可以输出
     */
    virtual bool isLevelEnabled(LogLevel level) const = 0;
    
    /**
     * @brief 刷新输出缓冲区
     */
    virtual void flush() = 0;
    
    /**
     * @brief 关闭日志输出器
     */
    virtual void close() = 0;
};

#endif // __ILOGAPPENDER_H__