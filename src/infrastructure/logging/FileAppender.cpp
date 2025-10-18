#include "FileAppender.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <chrono>
#include <iomanip>
// 使用条件编译处理filesystem库
#if __cplusplus >= 201703L
#include <filesystem>
namespace fs = std::filesystem;
#else
// C++17之前版本的替代实现
namespace fs {
    class path {
    public:
        path(const std::string& p) : m_path(p) {}
        path parent_path() const {
            size_t pos = m_path.find_last_of("/\\");
            return pos != std::string::npos ? m_path.substr(0, pos) : ".";
        }
        operator std::string() const { return m_path; }
    private:
        std::string m_path;
    };
    
    bool exists(const path& p) {
        FILE* file = fopen(std::string(p).c_str(), "r");
        if (file) {
            fclose(file);
            return true;
        }
        return false;
    }
    
    class error_code {};
    
    bool create_directories(const path& p, error_code&) {
        std::string cmd = "mkdir -p " + std::string(p);
        return system(cmd.c_str()) == 0;
    }
}
#endif // __cplusplus >= 201703L

/**
 * @brief 构造函数
 */
FileAppender::FileAppender()
    : m_formatter(nullptr),
      m_logLevel(LogLevel::DEBUG),
      m_filePath("/tmp/charger_gui.log"),
      m_maxFileSizeMB(1), // 默认1MB
      m_maxBackupCount(3),
      m_isRollingEnabled(true),
      m_isInitialized(false) {
}

/**
 * @brief 析构函数
 */
FileAppender::~FileAppender() {
    close();
}

/**
 * @brief 初始化文件输出器
 * @return 是否初始化成功
 */
bool FileAppender::initialize() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_isInitialized) {
        return true;
    }
    
    // 确保日志文件目录存在
    std::filesystem::path logDir = std::filesystem::path(m_filePath).parent_path();
    if (!std::filesystem::exists(logDir)) {
        std::error_code ec;
        if (!std::filesystem::create_directories(logDir, ec)) {
            return false;
        }
    }
    
    // 打开日志文件
    if (!openLogFile()) {
        return false;
    }
    
    m_isInitialized = true;
    return true;
}

/**
 * @brief 输出日志到文件
 * @param event 日志事件
 * @return 是否输出成功
 */
bool FileAppender::append(const LogEvent& event) {
    if (!m_isInitialized || !isLevelEnabled(event.getLevel()) || !m_fileStream.is_open()) {
        return false;
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    try {
        std::string formattedMessage;

        // 如果有格式化器，使用格式化器格式化日志
        if (m_formatter) {
            formattedMessage = m_formatter->format(event);
        } else {
            // 否则使用简单的格式化
            formattedMessage = event.getMessage();
        }

        // 写入日志到文件
        m_fileStream << formattedMessage << std::endl;

        // 检查是否需要滚动日志文件
        checkAndRollFile();

        // 刷新缓冲区（已持有锁，直接调用不带锁版本）
        flushImpl();

        return true;
    } catch (const std::exception& e) {
        // 异常处理，避免日志系统崩溃
        std::cerr << "Error in FileAppender::append: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 设置日志格式化器
 * @param formatter 日志格式化器
 */
void FileAppender::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_formatter = formatter;
}

/**
 * @brief 获取日志格式化器
 * @return 日志格式化器
 */
std::shared_ptr<ILogFormatter> FileAppender::getFormatter() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_formatter;
}

/**
 * @brief 设置日志输出级别阈值
 * @param level 日志级别阈值
 */
void FileAppender::setLogLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_logLevel = level;
}

/**
 * @brief 获取日志输出级别阈值
 * @return 日志级别阈值
 */
LogLevel FileAppender::getLogLevel() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_logLevel;
}

/**
 * @brief 检查指定级别的日志是否可以输出
 * @param level 日志级别
 * @return 是否可以输出
 */
bool FileAppender::isLevelEnabled(LogLevel level) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return level >= m_logLevel;
}

/**
 * @brief 刷新文件输出缓冲区（不带锁版本，供内部调用）
 * 注意：调用此方法前必须确保已经持有m_mutex锁
 */
void FileAppender::flushImpl() {
    if (m_fileStream.is_open()) {
        m_fileStream.flush();
    }
}

/**
 * @brief 刷新文件输出缓冲区（公开版本，带锁保护）
 */
void FileAppender::flush() {
    std::lock_guard<std::mutex> lock(m_mutex);
    flushImpl();
}

/**
 * @brief 关闭文件输出器
 */
void FileAppender::close() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_isInitialized) {
        closeLogFile();
        m_isInitialized = false;
    }
}

/**
 * @brief 设置日志文件路径
 * @param filePath 日志文件路径
 */
void FileAppender::setLogFilePath(const std::string& filePath) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_filePath != filePath) {
        bool wasInitialized = m_isInitialized;
        if (wasInitialized) {
            closeLogFile();
        }
        m_filePath = filePath;
        if (wasInitialized) {
            openLogFile();
        }
    }
}

/**
 * @brief 获取日志文件路径
 * @return 日志文件路径
 */
std::string FileAppender::getLogFilePath() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_filePath;
}

/**
 * @brief 设置日志文件最大大小（MB）
 * @param maxSizeMB 最大大小（MB）
 */
void FileAppender::setLogFileMaxSize(int maxSizeMB) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_maxFileSizeMB = maxSizeMB;
}

/**
 * @brief 获取日志文件最大大小（MB）
 * @return 最大大小（MB）
 */
int FileAppender::getLogFileMaxSize() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_maxFileSizeMB;
}

/**
 * @brief 设置日志文件最大备份数量
 * @param maxBackupCount 最大备份数量
 */
void FileAppender::setLogFileMaxBackupCount(int maxBackupCount) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_maxBackupCount = maxBackupCount;
}

/**
 * @brief 获取日志文件最大备份数量
 * @return 最大备份数量
 */
int FileAppender::getLogFileMaxBackupCount() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_maxBackupCount;
}

/**
 * @brief 手动执行日志文件滚动
 */
bool FileAppender::rollLogFile() {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (!m_fileStream.is_open()) {
        return false;
    }

    // 关闭当前日志文件
    closeLogFile();

    // 重命名现有备份文件
    for (int i = m_maxBackupCount; i > 0; --i) {
        std::string oldName = m_filePath + "." + std::to_string(i);
        std::string newName = m_filePath + "." + std::to_string(i + 1);

        if (std::filesystem::exists(oldName)) {
            std::filesystem::rename(oldName, newName);
        }
    }

    // 将当前日志文件重命名为第一个备份文件
    if (std::filesystem::exists(m_filePath)) {
        std::filesystem::rename(m_filePath, m_filePath + ".1");
    }

    // 重新打开日志文件
    return openLogFile();
}

/**
 * @brief 检查并执行日志文件滚动
 * 注意：此方法假设调用方已经持有m_mutex锁，避免递归获取锁导致死锁
 */
void FileAppender::checkAndRollFile() {
    // 直接访问成员变量，不调用需要额外加锁的方法
    if (m_isRollingEnabled) {
        // 获取当前文件大小（不使用getCurrentFileSize方法以避免额外加锁）
        std::streampos currentPos = m_fileStream.tellp();
        if (currentPos >= 0 && 
            static_cast<size_t>(currentPos) >= static_cast<size_t>(m_maxFileSizeMB) * 1024 * 1024) {
            rollLogFile();
        }
    }
}

/**
 * @brief 打开日志文件
 * @return 是否打开成功
 */
bool FileAppender::openLogFile() {
    // 以追加模式打开日志文件
    m_fileStream.open(m_filePath, std::ios::out | std::ios::app);
    return m_fileStream.is_open();
}

/**
 * @brief 获取是否启用文件滚动
 * @return 是否启用文件滚动
 */
bool FileAppender::isRollingEnabled() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_isRollingEnabled;
}

/**
 * @brief 关闭日志文件
 */
void FileAppender::closeLogFile() {
    if (m_fileStream.is_open()) {
        m_fileStream.flush();
        m_fileStream.close();
    }
}

/**
 * @brief 获取日志文件当前大小
 * @return 文件大小（字节）
 */
size_t FileAppender::getCurrentFileSize() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_fileStream.is_open()) {
        return 0;
    }

    // 获取当前文件大小
    std::streampos currentPos = m_fileStream.tellp();
    if (currentPos < 0) {
        return 0;
    }

    return static_cast<size_t>(currentPos);
}