#include "StdLogConfig.h"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <cctype>
#include <iostream>

/**
 * @brief 构造函数
 */
StdLogConfig::StdLogConfig()
    : m_globalLogLevel(LogLevel::INFO),
      m_consoleOutputEnabled(true),
      m_fileOutputEnabled(true),
      m_logFilePath("/tmp/charger_gui.log"),
      m_maxLogFileSize(1024 * 1024), // 默认1MB
      m_logFileBackupCount(3),       // 默认3个备份
      m_logFormat("%datetime% [%level%] %message%"),
      m_includeDateTime(true),
      m_includeThreadId(true),
      m_includeFileInfo(false),
      m_asyncLoggingEnabled(false),  // 默认禁用异步日志
      m_asyncQueueSize(1024),        // 默认队列大小
      m_isInitialized(false) {
}

/**
 * @brief 析构函数
 */
StdLogConfig::~StdLogConfig() {
    // 析构函数中不需要特别处理
}

/**
 * @brief 初始化日志配置
 * @return 是否初始化成功
 */
bool StdLogConfig::initialize() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_isInitialized) {
        return true;
    }
    
    // 初始化默认配置（已经在构造函数中设置）
    
    // 确保日志文件目录存在
    std::filesystem::path logDir = std::filesystem::path(m_logFilePath).parent_path();
    if (m_fileOutputEnabled && !std::filesystem::exists(logDir)) {
        std::error_code ec;
        if (!std::filesystem::create_directories(logDir, ec)) {
            return false;
        }
    }
    
    m_isInitialized = true;
    return true;
}

/**
 * @brief 从配置文件加载配置
 * @param configFilePath 配置文件路径
 * @return 是否加载成功
 */
bool StdLogConfig::loadFromFile(const std::string& configFilePath) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 检查文件是否存在
    if (!std::filesystem::exists(configFilePath)) {
        return false;
    }
    
    std::ifstream configFile(configFilePath);
    if (!configFile.is_open()) {
        return false;
    }
    
    std::string line;
    while (std::getline(configFile, line)) {
        // 跳过空行和注释行
        if (line.empty() || line[0] == '#') {
            continue;
        }
        
        // 解析配置项
        size_t separatorPos = line.find('=');
        if (separatorPos == std::string::npos) {
            continue; // 格式错误，跳过
        }
        
        std::string key = line.substr(0, separatorPos);
        std::string value = line.substr(separatorPos + 1);
        
        // 去除key和value的前后空格
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);
        
        // 调试：打印解析的键值对
        std::cout << "解析键: '" << key << "', 值: '" << value << "'" << std::endl;
        
        // 根据key设置对应的配置项
        if (key == "global_log_level") {
            m_globalLogLevel = stringToLogLevel(value, m_globalLogLevel);
        } else if (key == "console_output_enabled") {
            m_consoleOutputEnabled = (value == "true" || value == "1");
        } else if (key == "file_output_enabled") {
            m_fileOutputEnabled = (value == "true" || value == "1");
        } else if (key == "log_file_path") {
            m_logFilePath = value;
        } else if (key == "max_log_file_size") {
            try {
                m_maxLogFileSize = std::stoull(value);
            } catch (...) {
                // 解析失败，保持原来的值
            }
        } else if (key == "log_file_backup_count") {
            try {
                m_logFileBackupCount = std::stoull(value);
            } catch (...) {
                // 解析失败，保持原来的值
            }
        } else if (key == "log_format") {
            m_logFormat = value;
        } else if (key == "include_date_time") {
            m_includeDateTime = (value == "true" || value == "1");
        } else if (key == "include_thread_id") {
            m_includeThreadId = (value == "true" || value == "1");
        } else if (key == "include_file_info") {
            m_includeFileInfo = (value == "true" || value == "1");
        } else if (key.find("module_log_level_") == 0) {
            // 解析模块日志级别
            const std::string prefix = "module_log_level_";
            std::string moduleName = key.substr(prefix.length());
            std::cout << "检测到模块配置: 键='" << key << "', 模块名='" << moduleName << "', 值='" << value << "'" << std::endl;
            if (!moduleName.empty()) {
                // 先临时保存模块配置，等待全局配置加载完成后再处理
                m_tempModuleConfigs[moduleName] = value;
                std::cout << "添加到临时配置: 模块名='" << moduleName << "', 值='" << value << "'" << std::endl;
            } else {
                std::cout << "模块名为空，跳过" << std::endl;
            }
        } else {
            std::cout << "未识别的配置项: '" << key << "'" << std::endl;
        }
    }
    
    configFile.close();
    
    // 处理临时保存的模块配置
    std::cout << "处理临时模块配置: " << m_tempModuleConfigs.size() << " 个模块" << std::endl;
    for (const auto& pair : m_tempModuleConfigs) {
        std::cout << "模块: " << pair.first << ", 日志级别字符串: " << pair.second << "\n";
        LogLevel level = stringToLogLevel(pair.second, m_globalLogLevel);
        std::cout << "转换后的日志级别: " << static_cast<int>(level) << " (" << logLevelToString(level) << ")\n";
        m_moduleLogLevels[pair.first] = level;
    }
    m_tempModuleConfigs.clear();
    
    return true;
}

/**
 * @brief 保存配置到文件
 * @param configFilePath 配置文件路径
 * @return 是否保存成功
 */
bool StdLogConfig::saveToFile(const std::string& configFilePath) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 确保配置文件目录存在
    std::filesystem::path configDir = std::filesystem::path(configFilePath).parent_path();
    if (!std::filesystem::exists(configDir)) {
        std::error_code ec;
        if (!std::filesystem::create_directories(configDir, ec)) {
            return false;
        }
    }
    
    std::ofstream configFile(configFilePath);
    if (!configFile.is_open()) {
        return false;
    }
    
    // 写入配置文件头部注释
    configFile << "# 日志系统配置文件\n";
    configFile << "# 全局日志级别: DEBUG, INFO, WARNING, ERROR, FATAL\n";
    configFile << "\n";
    
    // 写入全局配置项
    configFile << "global_log_level=" << logLevelToString(m_globalLogLevel) << "\n";
    configFile << "console_output_enabled=" << (m_consoleOutputEnabled ? "true" : "false") << "\n";
    configFile << "file_output_enabled=" << (m_fileOutputEnabled ? "true" : "false") << "\n";
    configFile << "log_file_path=" << m_logFilePath << "\n";
    configFile << "max_log_file_size=" << m_maxLogFileSize << "\n";
    configFile << "log_file_backup_count=" << m_logFileBackupCount << "\n";
    configFile << "log_format=" << m_logFormat << "\n";
    configFile << "include_date_time=" << (m_includeDateTime ? "true" : "false") << "\n";
    configFile << "include_thread_id=" << (m_includeThreadId ? "true" : "false") << "\n";
    configFile << "include_file_info=" << (m_includeFileInfo ? "true" : "false") << "\n";
    configFile << "\n";
    
    // 写入模块配置项
    configFile << "# 模块日志级别配置\n";
    configFile << "# 格式: module_log_level_模块名称=日志级别\n";
    for (const auto& pair : m_moduleLogLevels) {
        configFile << "module_log_level_" << pair.first << "=" << logLevelToString(pair.second) << "\n";
    }
    
    configFile.close();
    return true;
}

/**
 * @brief 设置全局日志级别
 * @param level 全局日志级别
 */
void StdLogConfig::setGlobalLogLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_globalLogLevel = level;
}

/**
 * @brief 获取全局日志级别
 * @return 全局日志级别
 */
LogLevel StdLogConfig::getGlobalLogLevel() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_globalLogLevel;
}

/**
 * @brief 设置特定模块的日志级别
 * @param moduleName 模块名称
 * @param level 日志级别
 */
void StdLogConfig::setModuleLogLevel(const std::string& moduleName, LogLevel level) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!moduleName.empty()) {
        m_moduleLogLevels[moduleName] = level;
    }
}

/**
 * @brief 获取特定模块的日志级别
 * @param moduleName 模块名称
 * @return 日志级别（如果没有特定配置，则返回全局级别）
 */
LogLevel StdLogConfig::getModuleLogLevel(const std::string& moduleName) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!moduleName.empty()) {
        auto it = m_moduleLogLevels.find(moduleName);
        if (it != m_moduleLogLevels.end()) {
            return it->second;
        }
    }
    return m_globalLogLevel;
}

/**
 * @brief 设置是否启用控制台输出
 * @param enabled 是否启用
 */
void StdLogConfig::setConsoleOutputEnabled(bool enabled) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_consoleOutputEnabled = enabled;
}

/**
 * @brief 获取控制台输出是否启用
 * @return 控制台输出是否启用
 */
bool StdLogConfig::isConsoleOutputEnabled() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_consoleOutputEnabled;
}

/**
 * @brief 设置是否启用文件输出
 * @param enabled 是否启用
 */
void StdLogConfig::setFileOutputEnabled(bool enabled) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_fileOutputEnabled = enabled;
}

/**
 * @brief 获取文件输出是否启用
 * @return 文件输出是否启用
 */
bool StdLogConfig::isFileOutputEnabled() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_fileOutputEnabled;
}

/**
 * @brief 设置日志文件路径
 * @param filePath 日志文件路径
 */
void StdLogConfig::setLogFilePath(const std::string& filePath) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_logFilePath = filePath;
}

/**
 * @brief 获取日志文件路径
 * @return 日志文件路径
 */
std::string StdLogConfig::getLogFilePath() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_logFilePath;
}

/**
 * @brief 设置日志文件最大大小（字节）
 * @param maxSize 最大大小
 */
void StdLogConfig::setMaxLogFileSize(size_t maxSize) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_maxLogFileSize = maxSize;
}

/**
 * @brief 获取日志文件最大大小（字节）
 * @return 最大大小
 */
size_t StdLogConfig::getMaxLogFileSize() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_maxLogFileSize;
}

/**
 * @brief 设置日志文件备份数量
 * @param count 备份数量
 */
void StdLogConfig::setLogFileBackupCount(size_t count) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_logFileBackupCount = count;
}

/**
 * @brief 获取日志文件备份数量
 * @return 备份数量
 */
size_t StdLogConfig::getLogFileBackupCount() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_logFileBackupCount;
}

/**
 * @brief 设置日志格式
 * @param format 日志格式
 */
void StdLogConfig::setLogFormat(const std::string& format) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_logFormat = format;
}

/**
 * @brief 获取日志格式
 * @return 日志格式
 */
std::string StdLogConfig::getLogFormat() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_logFormat;
}

/**
 * @brief 设置日志是否包含日期时间
 * @param include 是否包含
 */
void StdLogConfig::setIncludeDateTime(bool include) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_includeDateTime = include;
}

/**
 * @brief 获取日志是否包含日期时间
 * @return 是否包含
 */
bool StdLogConfig::isIncludeDateTime() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_includeDateTime;
}

/**
 * @brief 设置日志是否包含线程ID
 * @param include 是否包含
 */
void StdLogConfig::setIncludeThreadId(bool include) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_includeThreadId = include;
}

/**
 * @brief 获取日志是否包含线程ID
 * @return 是否包含
 */
bool StdLogConfig::isIncludeThreadId() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_includeThreadId;
}

/**
 * @brief 设置日志是否包含文件信息
 * @param include 是否包含
 */
void StdLogConfig::setIncludeFileInfo(bool include) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_includeFileInfo = include;
}

/**
 * @brief 获取日志是否包含文件信息
 * @return 是否包含
 */
bool StdLogConfig::isIncludeFileInfo() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_includeFileInfo;
}

/**
 * @brief 清除所有模块配置
 */
void StdLogConfig::clearModuleConfigs() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_moduleLogLevels.clear();
}

/**
 * @brief 将日志级别转换为字符串
 * @param level 日志级别
 * @return 日志级别的字符串表示
 */
std::string StdLogConfig::logLevelToString(LogLevel level) {
    switch (level) {
    case LogLevel::DEBUG:
        return "DEBUG";
    case LogLevel::INFO:
        return "INFO";
    case LogLevel::WARNING:
        return "WARNING";
    case LogLevel::ERROR:
        return "ERROR";
    case LogLevel::FATAL:
        return "FATAL";
    default:
        return "INFO";
    }
}

/**
 * @brief 将字符串转换为日志级别
 * @param levelStr 日志级别的字符串表示
 * @param defaultLevel 默认日志级别（转换失败时使用）
 * @return 日志级别
 */
LogLevel StdLogConfig::stringToLogLevel(const std::string& levelStr, LogLevel defaultLevel) {
    // 转换为大写以便比较
    std::string upperLevelStr = levelStr;
    for (char& c : upperLevelStr) {
        c = std::toupper(c);
    }
    
    if (upperLevelStr == "DEBUG") {
        return LogLevel::DEBUG;
    } else if (upperLevelStr == "INFO") {
        return LogLevel::INFO;
    } else if (upperLevelStr == "WARNING") {
        return LogLevel::WARNING;
    } else if (upperLevelStr == "ERROR") {
        return LogLevel::ERROR;
    } else if (upperLevelStr == "FATAL") {
        return LogLevel::FATAL;
    } else {
        return defaultLevel;
    }
}

/**
 * @brief 设置是否启用异步日志
 * @param enabled 是否启用
 */
void StdLogConfig::setAsyncLoggingEnabled(bool enabled) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_asyncLoggingEnabled = enabled;
}

/**
 * @brief 获取是否启用异步日志
 * @return 是否启用
 */
bool StdLogConfig::isAsyncLoggingEnabled() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_asyncLoggingEnabled;
}

/**
 * @brief 设置异步日志队列大小
 * @param queueSize 队列大小
 */
void StdLogConfig::setAsyncQueueSize(int queueSize) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (queueSize > 0) {
        m_asyncQueueSize = queueSize;
    }
}

/**
 * @brief 获取异步日志队列大小
 * @return 队列大小
 */
int StdLogConfig::getAsyncQueueSize() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_asyncQueueSize;
}