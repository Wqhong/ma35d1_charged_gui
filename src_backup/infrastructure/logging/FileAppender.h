#ifndef __FILEAPPENDER_H__
#define __FILEAPPENDER_H__

#include "ILogAppender.h"
#include <fstream>
#include <mutex>

/**
 * @brief 文件日志输出器
 * 
 * 实现将日志输出到文件的功能，支持文件滚动、大小限制等
 */
class FileAppender : public ILogAppender {
public:
    FileAppender();
    virtual ~FileAppender();
    
    /**
     * @brief 初始化文件输出器
     * @return 是否初始化成功
     */
    bool initialize() override;
    
    /**
     * @brief 输出日志到文件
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
     * @brief 刷新文件输出缓冲区
     */
    void flush() override;
    
    /**
     * @brief 关闭文件输出器
     */
    void close() override;
    
    /**
     * @brief 设置日志文件路径
     * @param filePath 日志文件路径
     */
    void setLogFilePath(const std::string& filePath);
    
    /**
     * @brief 获取日志文件路径
     * @return 日志文件路径
     */
    std::string getLogFilePath() const;
    
    /**
     * @brief 设置日志文件最大大小（MB）
     * @param maxSizeMB 最大大小（MB）
     */
    void setLogFileMaxSize(int maxSizeMB);
    
    /**
     * @brief 获取日志文件最大大小（MB）
     * @return 最大大小（MB）
     */
    int getLogFileMaxSize() const;
    
    /**
     * @brief 设置日志文件最大备份数量
     * @param maxBackupCount 最大备份数量
     */
    void setLogFileMaxBackupCount(int maxBackupCount);
    
private:
    /**
     * @brief 打开日志文件
     * @return 是否打开成功
     */
    bool openLogFile();
    
    /**
     * @brief 关闭日志文件
     */
    void closeLogFile();
    
    /**
     * @brief 获取日志文件当前大小
     * @return 文件大小（字节）
     */
    size_t getCurrentFileSize();
    
    /**
     * @brief 执行日志文件滚动
     * @return 是否滚动成功
     */
    bool rollLogFile();
    
    /**
     * @brief 获取日志文件最大备份数量
     * @return 最大备份数量
     */
    int getLogFileMaxBackupCount() const;
    
    /**
     * @brief 设置是否启用文件滚动
     * @param enabled 是否启用文件滚动
     */
    void setRollingEnabled(bool enabled);
    
    /**
     * @brief 获取是否启用文件滚动
     * @return 是否启用文件滚动
     */
    bool isRollingEnabled() const;
    
private:
    std::shared_ptr<ILogFormatter> m_formatter;  ///< 日志格式化器
    LogLevel m_logLevel;                         ///< 日志输出级别阈值
    std::string m_filePath;                      ///< 日志文件路径
    int m_maxFileSizeMB;                         ///< 日志文件最大大小（MB）
    int m_maxBackupCount;                        ///< 日志文件最大备份数量
    bool m_isRollingEnabled;                     ///< 是否启用文件滚动
    bool m_isInitialized;                        ///< 是否已初始化
    std::ofstream m_fileStream;                  ///< 文件输出流
    mutable std::mutex m_mutex;                  ///< 互斥锁，用于线程安全
    
    /**
     * @brief 检查并执行日志文件滚动
     */
    void checkAndRollFile();
    
    /**
     * @brief 刷新文件输出缓冲区（不带锁版本，供内部调用）
     * 注意：调用此方法前必须确保已经持有m_mutex锁
     */
    void flushImpl();
    
    /**
     * @brief 执行日志文件滚动
     */
    void rollFile();
    
    /**
     * @brief 获取备份日志文件名
     * @param index 备份文件索引
     * @return 备份文件名
     */
    std::string getBackupFileName(int index) const;
};

#endif // __FILEAPPENDER_H__