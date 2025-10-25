#include "configmanager.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>
#include <vector>

// 构造函数实现 - 使用延迟初始化策略
ConfigManager::ConfigManager() : m_initialized(false), m_nextListenerId(1) {
}

// 析构函数实现
ConfigManager::~ConfigManager() {
    // 清理资源
    std::lock_guard<std::mutex> lock(m_mutex);
    m_configValues.clear();
    m_listeners.clear();
}

// 获取单例实例实现 - 使用C++11局部静态变量的线程安全单例模式
ConfigManager* ConfigManager::getInstance() {
    // C++11标准保证局部静态变量的初始化是线程安全的
    static ConfigManager instance;
    return &instance;
}

// 确保配置已初始化
void ConfigManager::ensureInitialized() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!m_initialized) {
        initializeDefaultConfig();
        m_initialized = true;
    }
}

// 初始化默认配置实现
void ConfigManager::initializeDefaultConfig() {
    // 清空现有配置
    m_configValues.clear();
    
    // 设置默认配置值
    m_configValues["application.name"] = std::string("ChargerGUI");
    m_configValues["application.version"] = std::string("1.0.0");
    m_configValues["application.debug_mode"] = false;
    m_configValues["ipc.socket_path"] = std::string("/tmp/charger_gui.sock");
    m_configValues["ipc.timeout_ms"] = 5000;
    m_configValues["ipc.max_retries"] = 3;
    m_configValues["charging.max_current"] = 32.0;
    m_configValues["charging.max_voltage"] = 750.0;
    m_configValues["charging.max_power"] = 22.0;
    m_configValues["ui.fullscreen"] = true;
    m_configValues["ui.refresh_rate"] = 10;
    m_configValues["ui.theme"] = std::string("default");
    m_configValues["communication.timeout"] = 5000; // 5秒超时
    m_configValues["communication.retries"] = 3;
    m_configValues["simulation.enabled"] = false;
    m_configValues["performance.tracking"] = false;
}

// 从配置文件加载配置实现
bool ConfigManager::loadFromFile(const std::string& configFilePath) {
    ensureInitialized();
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::ifstream configFile(configFilePath);
    if (!configFile.is_open()) {
        std::cerr << "Failed to open config file: " << configFilePath << std::endl;
        return false;
    }
    
    std::string line;
    while (std::getline(configFile, line)) {
        // 跳过空行和注释
        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }
        
        // 查找等号位置
        size_t equalsPos = line.find('=');
        if (equalsPos == std::string::npos) {
            continue;
        }
        
        // 提取键和值
        std::string key = line.substr(0, equalsPos);
        std::string value = line.substr(equalsPos + 1);
        
        // 去除键和值的前后空白
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);
        
        // 根据值的类型进行转换并存储
        // 尝试解析为整数
        try {
            if (value.find_first_not_of("0123456789-+") == std::string::npos) {
                int intValue = std::stoi(value);
                m_configValues[key] = Any(intValue);
                continue;
            }
        } catch (...) {
            // 不是整数，继续尝试其他类型
        }
        
        // 尝试解析为浮点数
        try {
            double doubleValue = std::stod(value);
            m_configValues[key] = Any(doubleValue);
            continue;
        } catch (...) {
            // 不是浮点数，继续尝试其他类型
        }
        
        // 尝试解析为布尔值
        if (value == "true" || value == "1" || value == "yes" || value == "on") {
            m_configValues[key] = Any(true);
            continue;
        } else if (value == "false" || value == "0" || value == "no" || value == "off") {
            m_configValues[key] = Any(false);
            continue;
        }
        
        // 默认作为字符串处理
        m_configValues[key] = Any(value);
    }
    
    configFile.close();
    return true;
}

// 保存配置到文件实现
bool ConfigManager::saveToFile(const std::string& configFilePath) {
    ensureInitialized();
    
    // 在锁内创建配置数据的副本并获取所有需要的字符串表示
    std::vector<std::pair<std::string, std::string>> configValuesStrings;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        for (const auto& configPair : m_configValues) {
            const auto& key = configPair.first;
            const auto& value = configPair.second;
            std::string valueStr;
            
            if (value.type() == typeid(std::string)) {
                valueStr = value.cast<std::string>();
            } else if (value.type() == typeid(int)) {
                valueStr = std::to_string(value.cast<int>());
            } else if (value.type() == typeid(double)) {
                valueStr = std::to_string(value.cast<double>());
            } else if (value.type() == typeid(bool)) {
                valueStr = value.cast<bool>() ? "true" : "false";
            } else {
                valueStr = "<unknown_type>";
            }
            
            configValuesStrings.push_back({key, valueStr});
        }
    }
    
    // 在锁外执行文件操作
    std::ofstream configFile(configFilePath);
    if (!configFile.is_open()) {
        std::cerr << "Failed to open config file for writing: " << configFilePath << std::endl;
        return false;
    }

    // 写入配置到文件
    for (const auto& configPair : configValuesStrings) {
        const auto& key = configPair.first;
        const auto& value = configPair.second;
        configFile << key << "=" << value << "\n";
    }
    
    configFile.close();
    return true;
}

// 设置字符串类型配置项实现
void ConfigManager::setValue(const std::string& key, const std::string& value) {
    // 调用ensureInitialized确保配置已初始化
    ensureInitialized();
    
    // 创建Any对象保存新值
    Any newValue(value);
    
    // 获取要通知的监听器列表的副本（避免在通知过程中持有锁）
    std::vector<ConfigChangeListener> listenersToNotify;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        // 直接设置值
        m_configValues[key] = newValue;
        
        // 复制相关监听器，准备通知
        for (const auto& listenerPair : m_listeners) {
            if (listenerPair.second.key == key || listenerPair.second.key == "*") {
                listenersToNotify.push_back(listenerPair.second.callback);
            }
        }
    }
    
    // 在锁外通知监听器，防止死锁
    for (const auto& listener : listenersToNotify) {
        try {
            listener(key, newValue);
        } catch (...) {
            // 捕获异常，防止一个监听器的错误影响其他监听器
        }
    }
}

// 设置整数类型配置项实现
void ConfigManager::setIntValue(const std::string& key, int value) {
    // 调用ensureInitialized确保配置已初始化
    ensureInitialized();
    
    // 创建Any对象保存新值
    Any newValue(value);
    
    // 获取要通知的监听器列表的副本（避免在通知过程中持有锁）
    std::vector<ConfigChangeListener> listenersToNotify;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        // 直接设置值
        m_configValues[key] = newValue;
        
        // 复制相关监听器，准备通知
        for (const auto& listenerPair : m_listeners) {
            if (listenerPair.second.key == key || listenerPair.second.key == "*") {
                listenersToNotify.push_back(listenerPair.second.callback);
            }
        }
    }
    
    // 在锁外通知监听器，防止死锁
    for (const auto& listener : listenersToNotify) {
        try {
            listener(key, newValue);
        } catch (...) {
            // 捕获异常，防止一个监听器的错误影响其他监听器
        }
    }
}

// 设置浮点数类型配置项实现
void ConfigManager::setDoubleValue(const std::string& key, double value) {
    // 调用ensureInitialized确保配置已初始化
    ensureInitialized();
    
    // 创建Any对象保存新值
    Any newValue(value);
    
    // 获取要通知的监听器列表的副本（避免在通知过程中持有锁）
    std::vector<ConfigChangeListener> listenersToNotify;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        // 直接设置值
        m_configValues[key] = newValue;
        
        // 复制相关监听器，准备通知
        for (const auto& listenerPair : m_listeners) {
            if (listenerPair.second.key == key || listenerPair.second.key == "*") {
                listenersToNotify.push_back(listenerPair.second.callback);
            }
        }
    }
    
    // 在锁外通知监听器，防止死锁
    for (const auto& listener : listenersToNotify) {
        try {
            listener(key, newValue);
        } catch (...) {
            // 捕获异常，防止一个监听器的错误影响其他监听器
        }
    }
}

// 设置布尔类型配置项实现
void ConfigManager::setBoolValue(const std::string& key, bool value) {
    // 调用ensureInitialized确保配置已初始化
    ensureInitialized();
    
    // 创建Any对象保存新值
    Any newValue(value);
    
    // 获取要通知的监听器列表的副本（避免在通知过程中持有锁）
    std::vector<ConfigChangeListener> listenersToNotify;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        // 直接设置值
        m_configValues[key] = newValue;
        
        // 复制相关监听器，准备通知
        for (const auto& listenerPair : m_listeners) {
            if (listenerPair.second.key == key || listenerPair.second.key == "*") {
                listenersToNotify.push_back(listenerPair.second.callback);
            }
        }
    }
    
    // 在锁外通知监听器，防止死锁
    for (const auto& listener : listenersToNotify) {
        try {
            listener(key, newValue);
        } catch (...) {
            // 捕获异常，防止一个监听器的错误影响其他监听器
        }
    }
}

// 安全的ensureInitialized版本，适用于const方法
void ConfigManager::ensureInitializedSafe() const {
    // 创建一个临时的非const指针并调用ensureInitialized
    // 这是安全的，因为我们知道初始化只会在第一次调用时发生一次
    if (!m_initialized) {
        const_cast<ConfigManager*>(this)->ensureInitialized();
    }
}

// 获取字符串类型配置项实现
std::string ConfigManager::getValue(const std::string& key, const std::string& defaultValue) const {
    ensureInitializedSafe();
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_configValues.find(key);
    if (it != m_configValues.end()) {
        if (it->second.type() == typeid(std::string)) {
            return it->second.cast<std::string>();
        } else if (it->second.type() == typeid(int)) {
            return std::to_string(it->second.cast<int>());
        } else if (it->second.type() == typeid(double)) {
            return std::to_string(it->second.cast<double>());
        } else if (it->second.type() == typeid(bool)) {
            return it->second.cast<bool>() ? "true" : "false";
        }
    }
    
    return defaultValue;
}

// 获取整数类型配置项实现
int ConfigManager::getIntValue(const std::string& key, int defaultValue) const {
    ensureInitializedSafe();
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_configValues.find(key);
    if (it != m_configValues.end()) {
        if (it->second.type() == typeid(int)) {
            return it->second.cast<int>();
        } else if (it->second.type() == typeid(double)) {
            return static_cast<int>(it->second.cast<double>());
        } else if (it->second.type() == typeid(bool)) {
            return it->second.cast<bool>() ? 1 : 0;
        } else if (it->second.type() == typeid(std::string)) {
            try {
                return std::stoi(it->second.cast<std::string>());
            } catch (...) {
                // 转换失败，返回默认值
            }
        }
    }
    
    return defaultValue;
}

// 获取浮点数类型配置项实现
double ConfigManager::getDoubleValue(const std::string& key, double defaultValue) const {
    ensureInitializedSafe();
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_configValues.find(key);
    if (it != m_configValues.end()) {
        if (it->second.type() == typeid(double)) {
            return it->second.cast<double>();
        } else if (it->second.type() == typeid(int)) {
            return static_cast<double>(it->second.cast<int>());
        } else if (it->second.type() == typeid(std::string)) {
            try {
                return std::stod(it->second.cast<std::string>());
            } catch (...) {
                // 转换失败，返回默认值
            }
        }
    }
    
    return defaultValue;
}

// 获取布尔类型配置项实现
bool ConfigManager::getBoolValue(const std::string& key, bool defaultValue) const {
    ensureInitializedSafe();
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_configValues.find(key);
    if (it != m_configValues.end()) {
        if (it->second.type() == typeid(bool)) {
            return it->second.cast<bool>();
        } else if (it->second.type() == typeid(int)) {
            return it->second.cast<int>() != 0;
        } else if (it->second.type() == typeid(double)) {
            return it->second.cast<double>() != 0.0;
        } else if (it->second.type() == typeid(std::string)) {
            std::string value = it->second.cast<std::string>();
            std::transform(value.begin(), value.end(), value.begin(), ::tolower);
            return (value == "true" || value == "1" || value == "yes" || value == "on");
        }
    }
    
    return defaultValue;
}

// 检查配置项是否存在实现
bool ConfigManager::hasKey(const std::string& key) const {
    ensureInitializedSafe();
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_configValues.find(key) != m_configValues.end();
}

// 删除配置项实现
bool ConfigManager::removeKey(const std::string& key) {
    ensureInitialized();
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_configValues.find(key);
    if (it != m_configValues.end()) {
        m_configValues.erase(it);
        return true;
    }
    return false;
}

// 清空所有配置项实现
void ConfigManager::clearAll() {
    ensureInitialized();
    std::lock_guard<std::mutex> lock(m_mutex);
    m_configValues.clear();
}

// 注册配置变更监听器实现
int ConfigManager::registerConfigChangeListener(const std::string& key, 
                                              ConfigChangeListener listener) {
    ensureInitialized();
    std::lock_guard<std::mutex> lock(m_mutex);
    
    int listenerId = m_nextListenerId++;
    m_listeners[listenerId] = {key, listener};
    
    return listenerId;
}

// 注销配置变更监听器实现
bool ConfigManager::unregisterConfigChangeListener(int listenerId) {
    ensureInitialized();
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_listeners.find(listenerId);
    if (it != m_listeners.end()) {
        m_listeners.erase(it);
        return true;
    }
    return false;
}

// 通知配置变更实现 - 简化版本，避免在回调后重新获取锁
void ConfigManager::notifyConfigChanged(const std::string& key, const Any& value) {
    // 复制监听器列表以避免在回调中修改监听器导致的问题
    std::vector<std::function<void(const std::string&, const Any&)>> callbacks;
    
    {
        // 只在收集回调函数时短暂持有锁
        std::lock_guard<std::mutex> lock(m_mutex);
        for (const auto& listenerPair : m_listeners) {
            const auto& listener = listenerPair.second;
            if (listener.key == key) {
                callbacks.push_back(listener.callback);
            }
        }
    } // 锁在此处自动释放
    
    // 在不持有锁的情况下执行所有回调
    for (const auto& callback : callbacks) {
        try {
            callback(key, value);
        } catch (const std::exception& e) {
            std::cerr << "Exception in config change listener: " << e.what() << std::endl;
        }
    }
}