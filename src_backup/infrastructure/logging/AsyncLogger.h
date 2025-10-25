#ifndef ASYNCLOGGER_H
#define ASYNCLOGGER_H

#include "ILogAppender.h"
#include "ILogFormatter.h"
#include <memory>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>
#include <vector>
#include "LogEvent.h"

/**
 * @brief 异步日志记录器
 * 
 * 该类实现了ILogAppender接口，提供异步日志记录功能
 * 通过工作线程异步处理日志队列，避免在主业务线程中进行I/O操作
 * 支持批量写入和不同的日志目标（控制台、文件等）
 */
class AsyncLogger : public ILogAppender {
public:
    /**
     * @brief 构造函数
     * @param targetAppender 实际处理日志写入的目标appender
     * @param queueSize 异步日志队列的最大大小
     */
    explicit AsyncLogger(std::shared_ptr<ILogAppender> targetAppender, size_t queueSize = 1024);
    
    /**
     * @brief 析构函数
     */
    ~AsyncLogger() override;
    
    /**
     * @brief 初始化异步日志器
     * @return 是否初始化成功
     */
    bool initialize() override;
    
    /**
     * @brief 追加日志事件到异步队列
     * @param event 日志事件
     * @return 是否追加成功
     */
    bool append(const LogEvent& event) override;
    
    /**
     * @brief 设置日志格式化器
     * @param formatter 格式化器
     */
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
    
    /**
     * @brief 获取日志格式化器
     * @return 格式化器
     */
    std::shared_ptr<ILogFormatter> getFormatter() const override;
    
    /**
     * @brief 设置日志级别
     * @param level 日志级别
     */
    void setLogLevel(LogLevel level) override;
    
    /**
     * @brief 获取日志级别
     * @return 日志级别
     */
    LogLevel getLogLevel() const override;
    
    /**
     * @brief 检查指定级别是否启用
     * @param level 日志级别
     * @return 是否启用
     */
    bool isLevelEnabled(LogLevel level) const override;
    
    /**
     * @brief 刷新日志缓冲区
     */
    void flush() override;
    
    /**
     * @brief 关闭异步日志器
     */
    void close() override;
    
    /**
     * @brief 获取当前队列中的日志条目数
     * @return 队列大小
     */
    size_t getQueueSize() const;
    
    /**
     * @brief 设置批处理的最大日志数量
     * @param batchSize 批处理大小
     */
    void setBatchSize(size_t batchSize);
    
    /**
     * @brief 获取批处理的最大日志数量
     * @return 批处理大小
     */
    size_t getBatchSize() const;
    
private:
    /**
     * @brief 工作线程函数，处理异步日志队列
     */
    void workerThread();
    
    /**
     * @brief 批量处理日志事件
     * @param batch 日志事件批次
     */
    void processBatch(const std::vector<LogEvent>& batch);
    
    /**
     * @brief 停止工作线程并清空队列
     */
    void shutdown();
    
    // 目标日志appender，负责实际的日志写入
    std::shared_ptr<ILogAppender> m_targetAppender;
    
    // 异步日志队列
    std::queue<LogEvent> m_logQueue;
    
    // 队列互斥锁
    mutable std::mutex m_queueMutex;
    
    // 条件变量，用于通知工作线程有新的日志
    std::condition_variable m_condition;
    
    // 工作线程
    std::thread m_workerThread;
    
    // 运行标志
    std::atomic<bool> m_running{false};
    
    // 队列最大大小
    size_t m_maxQueueSize;
    
    // 批处理最大日志数量
    size_t m_batchSize{100};
    
    // 日志级别
    LogLevel m_logLevel{LogLevel::DEBUG};
    
    // 日志格式化器
    std::shared_ptr<ILogFormatter> m_formatter;
};

#endif // ASYNCLOGGER_H