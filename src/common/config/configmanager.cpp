#include "configmanager.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

// 定义配置管理器的单例实例
static ConfigManager* g_instance = nullptr;
static std::mutex g_instanceMutex;

// 构造函数实现
ConfigManager::ConfigManager() {
    initializeDefaultConfig();
}

// 析构函数实现
ConfigManager::~ConfigManager() {
    // 清理资源
    m_configValues.clear();
    m_listeners.clear();
}

// 获取单例实例实现
ConfigManager* ConfigManager::getInstance() {
    // 双重检查锁定模式，提高并发性能
    if (g_instance == nullptr) {
        std::lock_guard<std::mutex> lock(g_instanceMutex);
        if (g_instance == nullptr) {
            g_instance = new ConfigManager();
        }
    }
    return g_instance;
}

// 初始化默认配置实现
void ConfigManager::initializeDefaultConfig() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 清空现有配置
    m_configValues.clear();
    
    // 设置一些通用默认配置
    setValue("application.name", "ChargerGUI");
    setValue("application.version", "1.0.0");
    setValue("application.author", "MA35D1 Team");
    setBoolValue("application.debug_mode", false);
    
    // IPC通信配置
    setValue("ipc.socket_path", "/tmp/charger_gui.sock");
    setIntValue("ipc.timeout_ms", 5000);
    setIntValue("ipc.max_retries", 3);
    
    // 充电相关配置
    setDoubleValue("charging.max_current", 32.0);
    setDoubleValue("charging.max_voltage", 750.0);
    setDoubleValue("charging.max_power", 22.0);
    
    // UI配置
    setBoolValue("ui.fullscreen", true);
    setIntValue("ui.refresh_rate", 10);
    setValue("ui.theme", "default");
}

// 从配置文件加载配置实现
bool ConfigManager::loadFromFile(const std::string& configFilePath) {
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
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::ofstream configFile(configFilePath);
    if (!configFile.is_open()) {
        std::cerr << "Failed to open config file for writing: " << configFilePath << std::endl;
        return false;
    }

    // 简化实现，不使用复杂的分类和排序
    for (const auto& configPair : m_configValues) {
        const auto& key = configPair.first;
        const auto& value = configPair.second;
        configFile << key << "=";
        
        // 直接使用ConfigManager的公共方法获取值，避免直接使用Any类的模板方法
        if (value.type() == typeid(std::string)) {
            configFile << getValue(key, "");
        } else if (value.type() == typeid(int)) {
            configFile << getIntValue(key, 0);
        } else if (value.type() == typeid(double)) {
            configFile << getDoubleValue(key, 0.0);
        } else if (value.type() == typeid(bool)) {
            configFile << (getBoolValue(key, false) ? "true" : "false");
        } else {
            configFile << "<unknown_type>";
        }
        
        configFile << "\n";
    }
    
    configFile.close();
    return true;
}

// 设置字符串类型配置项实现
void ConfigManager::setValue(const std::string& key, const std::string& value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    bool exists = hasKey(key);
    Any oldValue;
    
    if (exists) {
        oldValue = m_configValues[key];
    }
    
    m_configValues[key] = Any(value);
    
    // 如果是新值或者值发生了变化，通知监听器
    if (!exists || !(m_configValues[key] == oldValue)) {
        notifyConfigChanged(key, m_configValues[key]);
    }
}

// 设置整数类型配置项实现
void ConfigManager::setIntValue(const std::string& key, int value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    bool exists = hasKey(key);
    Any oldValue;
    
    if (exists) {
        oldValue = m_configValues[key];
    }
    
    m_configValues[key] = Any(value);
    
    // 如果是新值或者值发生了变化，通知监听器
    if (!exists || !(m_configValues[key] == oldValue)) {
        notifyConfigChanged(key, m_configValues[key]);
    }
}

// 设置浮点数类型配置项实现
void ConfigManager::setDoubleValue(const std::string& key, double value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    bool exists = hasKey(key);
    Any oldValue;
    
    if (exists) {
        oldValue = m_configValues[key];
    }
    
    m_configValues[key] = Any(value);
    
    // 如果是新值或者值发生了变化，通知监听器
    if (!exists || !(m_configValues[key] == oldValue)) {
        notifyConfigChanged(key, m_configValues[key]);
    }
}

// 设置布尔类型配置项实现
void ConfigManager::setBoolValue(const std::string& key, bool value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    bool exists = hasKey(key);
    Any oldValue;
    
    if (exists) {
        oldValue = m_configValues[key];
    }
    
    m_configValues[key] = Any(value);
    
    // 如果是新值或者值发生了变化，通知监听器
    if (!exists || !(m_configValues[key] == oldValue)) {
        notifyConfigChanged(key, m_configValues[key]);
    }
}

// 获取字符串类型配置项实现
std::string ConfigManager::getValue(const std::string& key, const std::string& defaultValue) const {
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
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_configValues.find(key) != m_configValues.end();
}

// 删除配置项实现
bool ConfigManager::removeKey(const std::string& key) {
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
    std::lock_guard<std::mutex> lock(m_mutex);
    m_configValues.clear();
}

// 注册配置变更监听器实现
int ConfigManager::registerConfigChangeListener(const std::string& key, 
                                              ConfigChangeListener listener) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    int listenerId = m_nextListenerId++;
    m_listeners[listenerId] = {key, listener};
    
    return listenerId;
}

// 注销配置变更监听器实现
bool ConfigManager::unregisterConfigChangeListener(int listenerId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_listeners.find(listenerId);
    if (it != m_listeners.end()) {
        m_listeners.erase(it);
        return true;
    }
    return false;
}

// 通知配置变更实现
void ConfigManager::notifyConfigChanged(const std::string& key, const Any& value) {
    // 复制监听器列表以避免在回调中修改监听器导致的问题
    std::unordered_map<int, Listener> listenersCopy = m_listeners;
    
    // 释放锁，以便回调中可以再次访问配置管理器
    m_mutex.unlock();
    
    // 通知所有监听此键的监听器
    for (const auto& listenerPair : listenersCopy) {
        const auto& id = listenerPair.first;
        const auto& listener = listenerPair.second;
        if (listener.key == key) {
            try {
                listener.callback(key, value);
            } catch (const std::exception& e) {
                std::cerr << "Exception in config change listener: " << e.what() << std::endl;
            }
        }
    }
    
    // 重新获取锁
    m_mutex.lock();
}