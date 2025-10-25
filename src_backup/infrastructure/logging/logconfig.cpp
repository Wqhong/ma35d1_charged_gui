#include "logconfig.h"
#include "logmanager.h"
#include <fstream>
#include <sstream>
#include <mutex>
#include <algorithm>

// 定义日志配置的单例实例
static LogConfig* g_instance = nullptr;
static std::mutex g_instanceMutex;

// 构造函数实现
LogConfig::LogConfig() {
    initializeDefaultConfig();
}

// 获取单例实例实现
LogConfig* LogConfig::getInstance() {
    // 双重检查锁定模式，提高并发性能
    if (g_instance == nullptr) {
        std::lock_guard<std::mutex> lock(g_instanceMutex);
        if (g_instance == nullptr) {
            g_instance = new LogConfig();
        }
    }
    return g_instance;
}

// 初始化默认配置实现
void LogConfig::initializeDefaultConfig() {
    // 设置默认日志级别为INFO
    m_globalLogLevel = LogLevel::INFO;
    
    // 默认关闭控制台输出
    m_enableConsoleOutput = false;
    
    // 默认启用文件输出
    m_enableFileOutput = true;
    m_logFilePath = "/tmp/charger_gui.log";
    m_maxFileSize = 1024 * 1024; // 1MB
    m_maxBackupFiles = 3;
    
    // 默认启用函数名、行号，但不启用线程ID
    m_enableFunctionName = true;
    m_enableLineNumber = true;
    m_enableThreadId = false;
    
    // 清空模块日志级别配置
    m_moduleLogLevels.clear();
}

// 从配置文件加载配置实现
bool LogConfig::loadFromFile(const std::string& configFilePath) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::ifstream configFile(configFilePath);
    if (!configFile.is_open()) {
        return false;
    }
    
    std::string line;
    while (std::getline(configFile, line)) {
        // 跳过注释和空行
        if (line.empty() || line[0] == '#') {
            continue;
        }
        
        std::istringstream iss(line);
        std::string key, value;
        
        if (std::getline(iss, key, '=') && std::getline(iss, value)) {
            // 去除首尾空格
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);
            
            // 处理全局配置项
            if (key == "global_log_level") {
                if (value == "DEBUG") m_globalLogLevel = LogLevel::DEBUG;
                else if (value == "INFO") m_globalLogLevel = LogLevel::INFO;
                else if (value == "WARNING") m_globalLogLevel = LogLevel::WARNING;
                else if (value == "ERROR") m_globalLogLevel = LogLevel::ERROR;
                else if (value == "FATAL") m_globalLogLevel = LogLevel::FATAL;
            }
            else if (key == "enable_console_output") {
                m_enableConsoleOutput = (value == "true" || value == "1");
            }
            else if (key == "enable_file_output") {
                m_enableFileOutput = (value == "true" || value == "1");
            }
            else if (key == "log_file_path") {
                m_logFilePath = value;
            }
            else if (key == "max_file_size") {
                m_maxFileSize = std::stoul(value);
            }
            else if (key == "max_backup_files") {
                m_maxBackupFiles = std::stoi(value);
            }
            else if (key == "enable_function_name") {
                m_enableFunctionName = (value == "true" || value == "1");
            }
            else if (key == "enable_line_number") {
                m_enableLineNumber = (value == "true" || value == "1");
            }
            else if (key == "enable_thread_id") {
                m_enableThreadId = (value == "true" || value == "1");
            }
            // 处理模块级配置项
            else if (key.compare(0, 11, "module_level_") == 0) {
                std::string moduleName = key.substr(11);
                LogLevel level = LogLevel::INFO; // 默认级别
                if (value == "DEBUG") level = LogLevel::DEBUG;
                else if (value == "INFO") level = LogLevel::INFO;
                else if (value == "WARNING") level = LogLevel::WARNING;
                else if (value == "ERROR") level = LogLevel::ERROR;
                else if (value == "FATAL") level = LogLevel::FATAL;
                
                m_moduleLogLevels[moduleName] = level;
            }
        }
    }
    
    configFile.close();
    return true;
}

// 保存配置到文件实现
bool LogConfig::saveToFile(const std::string& configFilePath) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::ofstream configFile(configFilePath);
    if (!configFile.is_open()) {
        return false;
    }
    
    // 写入配置文件头
    configFile << "# 日志系统配置文件\n";
    configFile << "# 全局日志级别: DEBUG, INFO, WARNING, ERROR, FATAL\n";
    
    // 写入全局配置项
    configFile << "global_log_level=";
    switch (m_globalLogLevel) {
        case LogLevel::DEBUG: configFile << "DEBUG";
break;
        case LogLevel::INFO: configFile << "INFO";
break;
        case LogLevel::WARNING: configFile << "WARNING";
break;
        case LogLevel::ERROR: configFile << "ERROR";
break;
        case LogLevel::FATAL: configFile << "FATAL";
break;
        default: configFile << "INFO";
break;
    }
    configFile << "\n";
    
    configFile << "enable_console_output=" << (m_enableConsoleOutput ? "true" : "false") << "\n";
    configFile << "enable_file_output=" << (m_enableFileOutput ? "true" : "false") << "\n";
    configFile << "log_file_path=" << m_logFilePath << "\n";
    configFile << "max_file_size=" << m_maxFileSize << "\n";
    configFile << "max_backup_files=" << m_maxBackupFiles << "\n";
    
    // 写入日志格式配置
    configFile << "# 日志格式配置\n";
    configFile << "enable_function_name=" << (m_enableFunctionName ? "true" : "false") << "\n";
    configFile << "enable_line_number=" << (m_enableLineNumber ? "true" : "false") << "\n";
    configFile << "enable_thread_id=" << (m_enableThreadId ? "true" : "false") << "\n";
    
    // 写入模块级配置项
    if (!m_moduleLogLevels.empty()) {
        configFile << "\n# 模块级别日志配置\n";
        for (const auto& moduleLevel : m_moduleLogLevels) {
            configFile << "module_level_" << moduleLevel.first << "=";
            switch (moduleLevel.second) {
                case LogLevel::DEBUG: configFile << "DEBUG";
break;
                case LogLevel::INFO: configFile << "INFO";
break;
                case LogLevel::WARNING: configFile << "WARNING";
break;
                case LogLevel::ERROR: configFile << "ERROR";
break;
                case LogLevel::FATAL: configFile << "FATAL";
break;
                default: configFile << "INFO";
break;
            }
            configFile << "\n";
        }
    }
    
    configFile.close();
    return true;
}

// 获取特定模块的日志级别实现
LogLevel LogConfig::getModuleLogLevel(const std::string& moduleName) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_moduleLogLevels.find(moduleName);
    if (it != m_moduleLogLevels.end()) {
        return it->second;
    }
    
    // 如果模块没有特定配置，返回全局日志级别
    return m_globalLogLevel;
}

// 设置特定模块的日志级别实现
void LogConfig::setModuleLogLevel(const std::string& moduleName, LogLevel level) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_moduleLogLevels[moduleName] = level;
}