#ifndef STDLOGFORMATTER_H
#define STDLOGFORMATTER_H

#include <string>
#include <mutex>
#include "ILogFormatter.h"

/**
 * @brief 标准日志格式化器实现类
 * 
 * 实现ILogFormatter接口的标准格式化器，负责将日志事件转换为格式化的字符串
 */
class StdLogFormatter : public ILogFormatter {
public:
    /**
     * @brief 构造函数
     */
    StdLogFormatter();

    /**
     * @brief 析构函数
     */
    ~StdLogFormatter() override;

    /**
     * @brief 初始化日志格式化器
     * @return 是否初始化成功
     */
    bool initialize() override;

    /**
     * @brief 格式化日志消息
     * @param level 日志级别
     * @param moduleName 模块名称
     * @param message 原始日志消息
     * @return 格式化后的日志消息
     */
    std::string format(LogLevel level, const std::string& moduleName, const std::string& message) override;

    /**
     * @brief 设置日志格式字符串
     * @param format 格式字符串
     */
    void setLogFormat(const std::string& format) override;

    /**
     * @brief 获取当前日志格式字符串
     * @return 格式字符串
     */
    std::string getLogFormat() const override;

    /**
     * @brief 设置是否包含日期时间
     * @param include 是否包含
     */
    void setIncludeDateTime(bool include) override;

    /**
     * @brief 获取是否包含日期时间
     * @return 是否包含
     */
    bool isIncludeDateTime() const override;

    /**
     * @brief 设置是否包含线程ID
     * @param include 是否包含
     */
    void setIncludeThreadId(bool include) override;

    /**
     * @brief 获取是否包含线程ID
     * @return 是否包含
     */
    bool isIncludeThreadId() const override;

    /**
     * @brief 设置是否包含文件信息
     * @param include 是否包含
     */
    void setIncludeFileInfo(bool include) override;

    /**
     * @brief 获取是否包含文件信息
     * @return 是否包含
     */
    bool isIncludeFileInfo() const override;

private:
    /**
     * @brief 获取当前时间的格式化字符串
     * @return 格式化的时间字符串
     */
    std::string getCurrentDateTime() const;

    /**
     * @brief 获取日志级别的字符串表示
     * @param level 日志级别
     * @return 日志级别的字符串表示
     */
    std::string getLogLevelString(LogLevel level) const;

    /**
     * @brief 获取当前线程ID的字符串表示
     * @return 线程ID的字符串表示
     */
    std::string getThreadIdString() const;

private:
    std::string m_logFormat;          // 日志格式字符串
    bool m_includeDateTime;           // 是否包含日期时间
    bool m_includeThreadId;           // 是否包含线程ID
    bool m_includeFileInfo;           // 是否包含文件信息
    mutable std::mutex m_mutex;       // 互斥锁，保证线程安全
};

#endif // STDLOGFORMATTER_H