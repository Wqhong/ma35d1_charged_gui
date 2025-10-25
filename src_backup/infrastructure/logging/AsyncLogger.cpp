#include "AsyncLogger.h"
#include <iostream>
#include <chrono>

AsyncLogger::AsyncLogger(std::shared_ptr<ILogAppender> targetAppender, size_t queueSize)
    : m_targetAppender(std::move(targetAppender)),
      m_maxQueueSize(queueSize)
{
    if (!m_targetAppender) {
        throw std::invalid_argument("Target appender cannot be null");
    }
}

AsyncLogger::~AsyncLogger()
{
    close();
}

bool AsyncLogger::initialize()
{
    if (m_running) {
        return true; // 已经初始化
    }
    
    // 初始化目标appender
    if (!m_targetAppender->initialize()) {
        std::cerr << "Failed to initialize target appender" << std::endl;
        return false;
    }
    
    // 启动工作线程
    m_running = true;
    try {
        m_workerThread = std::thread(&AsyncLogger::workerThread, this);
    } catch (const std::exception& e) {
        m_running = false;
        std::cerr << "Failed to start worker thread: " << e.what() << std::endl;
        return false;
    }
    
    return true;
}

bool AsyncLogger::append(const LogEvent& event)
{
    if (!m_running || !isLevelEnabled(event.getLevel())) {
        return false;
    }
    
    std::unique_lock<std::mutex> lock(m_queueMutex);
    
    // 检查队列是否已满
    if (m_logQueue.size() >= m_maxQueueSize) {
        // 队列已满，尝试等待一小段时间或丢弃日志
        bool success = m_condition.wait_for(lock, std::chrono::milliseconds(5),
            [this] { return m_logQueue.size() < m_maxQueueSize; });
            
        if (!success) {
            // 队列仍然满，记录错误并返回失败
            std::cerr << "AsyncLogger queue is full, log event dropped" << std::endl;
            return false;
        }
    }
    
    // 将日志事件加入队列
    m_logQueue.push(event);
    lock.unlock();
    
    // 通知工作线程有新的日志
    m_condition.notify_one();
    
    return true;
}

void AsyncLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter)
{
    std::lock_guard<std::mutex> lock(m_queueMutex);
    m_formatter = std::move(formatter);
    m_targetAppender->setFormatter(m_formatter);
}

std::shared_ptr<ILogFormatter> AsyncLogger::getFormatter() const
{
    std::lock_guard<std::mutex> lock(m_queueMutex);
    return m_formatter;
}

void AsyncLogger::setLogLevel(LogLevel level)
{
    std::lock_guard<std::mutex> lock(m_queueMutex);
    m_logLevel = level;
    m_targetAppender->setLogLevel(level);
}

LogLevel AsyncLogger::getLogLevel() const
{
    std::lock_guard<std::mutex> lock(m_queueMutex);
    return m_logLevel;
}

bool AsyncLogger::isLevelEnabled(LogLevel level) const
{
    std::lock_guard<std::mutex> lock(m_queueMutex);
    return level >= m_logLevel;
}

void AsyncLogger::flush()
{
    // 等待队列中所有日志处理完成
    std::unique_lock<std::mutex> lock(m_queueMutex);
    m_condition.notify_one(); // 确保工作线程被唤醒
    
    lock.unlock();
    
    // 短暂睡眠，给工作线程一些时间处理队列中的日志
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    
    // 刷新目标appender
    m_targetAppender->flush();
}

void AsyncLogger::close()
{
    if (!m_running) {
        return;
    }
    
    shutdown();
    
    // 等待工作线程结束
    if (m_workerThread.joinable()) {
        m_workerThread.join();
    }
    
    // 关闭目标appender
    m_targetAppender->close();
}

size_t AsyncLogger::getQueueSize() const
{
    std::lock_guard<std::mutex> lock(m_queueMutex);
    return m_logQueue.size();
}

void AsyncLogger::setBatchSize(size_t batchSize)
{
    std::lock_guard<std::mutex> lock(m_queueMutex);
    m_batchSize = batchSize > 0 ? batchSize : 1;
}

size_t AsyncLogger::getBatchSize() const
{
    std::lock_guard<std::mutex> lock(m_queueMutex);
    return m_batchSize;
}

void AsyncLogger::workerThread()
{
    std::vector<LogEvent> batch;
    batch.reserve(m_batchSize);
    
    while (m_running) {
        std::unique_lock<std::mutex> lock(m_queueMutex);
        
        // 等待有日志事件或者需要退出
        m_condition.wait(lock, [this] { return !m_running || !m_logQueue.empty(); });
        
        if (!m_running && m_logQueue.empty()) {
            break; // 退出线程
        }
        
        // 收集一批日志事件
        batch.clear();
        while (!m_logQueue.empty() && batch.size() < m_batchSize) {
            batch.push_back(m_logQueue.front());
            m_logQueue.pop();
        }
        
        lock.unlock();
        
        // 处理这一批日志事件
        if (!batch.empty()) {
            processBatch(batch);
        }
    }
    
    // 处理剩余的日志事件
    if (m_running) {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        while (!m_logQueue.empty()) {
            m_targetAppender->append(m_logQueue.front());
            m_logQueue.pop();
        }
    }
}

void AsyncLogger::processBatch(const std::vector<LogEvent>& batch)
{
    try {
        for (const auto& event : batch) {
            m_targetAppender->append(event);
        }
        
        // 每处理完一批日志，刷新一次缓冲区
        m_targetAppender->flush();
    } catch (const std::exception& e) {
        std::cerr << "Error processing log batch: " << e.what() << std::endl;
    }
}

void AsyncLogger::shutdown()
{
    m_running = false;
    m_condition.notify_one();
}