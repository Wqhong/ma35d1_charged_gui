#include "LogFactory.h"
#include "StdLogger.h"
#include <iostream>

/**
 * @brief 构造函数
 */
LogFactory::LogFactory() : m_isInitialized(false), m_formatter(nullptr) {
    // 初始化默认日志配置（如果需要）
}

/**
 * @brief 获取日志工厂实例
 * @return 日志工厂实例
 */
LogFactory& LogFactory::getInstance() {
    // C++11保证局部静态变量的线程安全性
    static LogFactory instance;
    return instance;
}

/**
 * @brief 初始化日志工厂
 * @param config 日志配置对象
 * @return 是否初始化成功
 */
bool LogFactory::initialize(std::shared_ptr<ILogConfig> config) {
    std::cout << "[DEBUG] LogFactory::initialize - 开始" << std::endl;
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_isInitialized) {
        std::cout << "[DEBUG] LogFactory::initialize - 已初始化，关闭所有实例" << std::endl;
        // 已经初始化过，先关闭所有日志实例
        // 由于已经持有锁，直接调用无锁版本的关闭方法
        shutdownImpl();
        clearAllLoggersImpl();
    }
    
    m_config = config;
    
    if (m_config) {
        std::cout << "[DEBUG] LogFactory::initialize - 初始化配置" << std::endl;
        // 初始化配置
        if (!m_config->initialize()) {
            std::cout << "[DEBUG] LogFactory::initialize - 配置初始化失败" << std::endl;
            return false;
        }
        
        std::cout << "[DEBUG] LogFactory::initialize - 创建默认日志实例" << std::endl;
        // 创建默认日志实例
    m_defaultLogger = std::make_shared<StdLogger>(m_config, m_formatter);
        if (m_defaultLogger) {
            std::cout << "[DEBUG] LogFactory::initialize - 初始化默认日志实例" << std::endl;
            if (!m_defaultLogger->initialize()) {
                std::cout << "[DEBUG] LogFactory::initialize - 默认日志实例初始化失败" << std::endl;
                return false;
            }
        }
        std::cout << "[DEBUG] LogFactory::initialize - 默认日志实例创建成功" << std::endl;
    }
    
    m_isInitialized = true;
    std::cout << "[DEBUG] LogFactory::initialize - 完成" << std::endl;
    return true;
}

/**
 * @brief 获取默认日志实例
 * @return 默认日志实例
 */
std::shared_ptr<ILogger> LogFactory::getLogger() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_defaultLogger) {
        // 如果默认日志实例未创建，创建它
        if (m_config) {
            m_defaultLogger = std::make_shared<StdLogger>(m_config, m_formatter);
            if (m_defaultLogger) {
                m_defaultLogger->initialize();
            }
        }
    }
    
    return m_defaultLogger;
}

/**
 * @brief 获取指定模块的日志实例
 * @param moduleName 模块名称
 * @return 指定模块的日志实例
 */
std::shared_ptr<ILogger> LogFactory::getLogger(const std::string& moduleName) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (moduleName.empty()) {
        return getLogger();
    }
    
    auto it = m_moduleLoggers.find(moduleName);
    if (it != m_moduleLoggers.end()) {
        return it->second;
    }
    
    // 创建新的模块日志实例
    std::shared_ptr<ILogger> logger;
    if (m_config) {
        logger = std::make_shared<StdLogger>(m_config, m_formatter, moduleName);
        if (logger) {
            logger->initialize();
        }
    }
    
    if (logger) {
        m_moduleLoggers[moduleName] = logger;
    }
    
    return logger;
}

/**
 * @brief 获取日志配置
 * @return 日志配置对象
 */
std::shared_ptr<ILogConfig> LogFactory::getLogConfig() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_config;
}

/**
 * @brief 设置日志配置
 * @param config 日志配置对象
 */
void LogFactory::setLogConfig(std::shared_ptr<ILogConfig> config) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_config != config) {
        // 关闭所有日志实例
        shutdown();
        clearAllLoggers();
        
        m_config = config;
        
        if (m_config) {
            // 初始化新配置
            m_config->initialize();
        }
        
        m_isInitialized = (m_config != nullptr);
    }
}

/**
 * @brief 获取日志格式化器
 * @return 日志格式化器对象
 */
std::shared_ptr<ILogFormatter> LogFactory::getLogFormatter() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_formatter;
}

/**
 * @brief 设置日志格式化器
 * @param formatter 日志格式化器对象
 */
void LogFactory::setLogFormatter(std::shared_ptr<ILogFormatter> formatter) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_formatter != formatter) {
        // 关闭所有日志实例 - 使用无锁版本避免死锁
        shutdownImpl();
        clearAllLoggersImpl();
        
        m_formatter = formatter;
        
        m_isInitialized = (m_config != nullptr);
    }
}

/**
 * @brief 关闭所有日志实例
 */
/**
 * @brief 无锁版本的关闭方法
 */
void LogFactory::shutdownImpl() {
    // 关闭默认日志实例
    if (m_defaultLogger) {
        m_defaultLogger->shutdown();
    }
    
    // 关闭所有模块日志实例
    for (auto& pair : m_moduleLoggers) {
        if (pair.second) {
            pair.second->shutdown();
        }
    }
}

/**
 * @brief 关闭所有日志实例
 */
void LogFactory::shutdown() {
    std::lock_guard<std::mutex> lock(m_mutex);
    shutdownImpl();
}

/**
 * @brief 清除指定模块的日志实例
 * @param moduleName 模块名称
 */
void LogFactory::removeLogger(const std::string& moduleName) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (moduleName.empty()) {
        // 清除默认日志实例
        if (m_defaultLogger) {
            m_defaultLogger->shutdown();
            m_defaultLogger.reset();
        }
    } else {
        // 清除指定模块的日志实例
        auto it = m_moduleLoggers.find(moduleName);
        if (it != m_moduleLoggers.end()) {
            if (it->second) {
                it->second->shutdown();
            }
            m_moduleLoggers.erase(it);
        }
    }
}

/**
 * @brief 清除所有日志实例
 */
/**
 * @brief 无锁版本的清除方法
 */
void LogFactory::clearAllLoggersImpl() {
    // 清除默认日志实例
    if (m_defaultLogger) {
        m_defaultLogger.reset();
    }
    
    // 清除所有模块日志实例
    m_moduleLoggers.clear();
}

/**
 * @brief 清除所有日志实例
 */
void LogFactory::clearAllLoggers() {
    std::lock_guard<std::mutex> lock(m_mutex);
    clearAllLoggersImpl();
}