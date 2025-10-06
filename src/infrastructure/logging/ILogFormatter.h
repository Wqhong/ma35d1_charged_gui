#ifndef ILOGFORMATTER_H
#define ILOGFORMATTER_H

#include <string>
#include <memory>
#include "ILogger.h"

/**
 * @brief 日志格式化器接口类
 * 
 * 定义日志格式化系统的抽象接口，负责将日志事件转换为格式化的字符串
 */
class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;

    /**
     * @brief 初始化日志格式化器
     * @return 是否初始化成功
     */
    virtual bool initialize() = 0;

    /**
     * @brief 格式化日志事件
     * @param event 日志事件
     * @return 格式化后的日志字符串
     */
    virtual std::string format(const LogEvent& event) = 0;

    /**
     * @brief 设置日志格式字符串
     * @param format 格式字符串
     */
    virtual void setLogFormat(const std::string& format) = 0;

    /**
     * @brief 获取当前日志格式字符串
     * @return 格式字符串
     */
    virtual std::string getLogFormat() const = 0;

    /**
     * @brief 设置是否包含日期时间
     * @param include 是否包含
     */
    virtual void setIncludeDateTime(bool include) = 0;

    /**
     * @brief 获取是否在日志中包含日期时间
     * @return 是否启用
     */
    virtual bool isIncludeDateTimeEnabled() const = 0;

    /**
     * @brief 设置是否包含线程ID
     * @param include 是否包含
     */
    virtual void setIncludeThreadId(bool include) = 0;

    /**
     * @brief 获取是否在日志中包含线程ID
     * @return 是否启用
     */
    virtual bool isIncludeThreadIdEnabled() const = 0;

    /**
     * @brief 设置是否包含文件信息
     * @param include 是否包含
     */
    virtual void setIncludeFileInfo(bool include) = 0;

    /**
     * @brief 获取是否在日志中包含文件信息
     * @return 是否启用
     */
    virtual bool isIncludeFileInfoEnabled() const = 0;
    
    /**
     * @brief 设置日期时间格式
     * @param format 日期时间格式字符串
     */
    virtual void setDateTimeFormat(const std::string& format) = 0;
    
    /**
     * @brief 获取日期时间格式
     * @return 日期时间格式字符串
     */
    virtual std::string getDateTimeFormat() const = 0;
};

#endif // ILOGFORMATTER_H