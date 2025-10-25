#include "ConfigManager.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

// 单例模式实现
ConfigManager& ConfigManager::getInstance() {
    static ConfigManager instance;
    return instance;
}

// 构造函数
ConfigManager::ConfigManager() : 
    m_isInitialized(false),
    m_nextListenerId(1) {
}

// 析构函数
ConfigManager::~ConfigManager() {
    shutdown();
}

// 初始化配置管理器
bool ConfigManager::initialize(const std::string& configFile) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_isInitialized) {
        return true;
    }
    
    m_configFilePath = configFile;
    
    // 尝试加载配置文件
    bool loadResult = loadConfig();
    
    // 如果加载失败，尝试创建默认配置文件
    if (!loadResult) {
        std::cout << "Warning: Failed to load config file, creating default configuration" << std::endl;
        // 初始化默认配置
        initializeDefaultConfig();
    }
    
    m_isInitialized = true;
    return true;
}

// 初始化默认配置
void ConfigManager::initializeDefaultConfig() {
    setString("server.host", "localhost");
    setInt("server.port", 8080);
    setBool("server.debug", false);
    setString("log.level", "INFO");
    setString("log.file", "/tmp/charger_gui.log");
    setInt("charging.max_power", 7000);
    setDouble("charging.min_current", 6.0);
    setDouble("charging.max_current", 32.0);
    setInt("charging.timeout", 300);
}

// 关闭配置管理器
void ConfigManager::shutdown() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!m_isInitialized) {
        return;
    }
    
    // 保存配置
    saveConfig();
    
    // 清除所有监听器
    std::lock_guard<std::mutex> listenersLock(m_listenersMutex);
    m_changeListeners.clear();
    
    // 清除配置数据
    m_configData.clear();
    
    m_isInitialized = false;
}

// 检查是否已初始化
bool ConfigManager::isInitialized() const {
    return m_isInitialized.load();
}

// 获取配置文件路径
std::string ConfigManager::getConfigFilePath() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_configFilePath;
}

// 从配置文件加载配置
bool ConfigManager::loadConfig() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_configFilePath.empty()) {
        return false;
    }
    
    try {
        // 添加最大读取行数限制，防止大文件导致超时
        const size_t MAX_LINES = 10000;
        size_t lineCount = 0;
        
        std::ifstream file(m_configFilePath);
        if (!file.is_open()) {
            std::cerr << "Error: Failed to open config file for reading: " << m_configFilePath << std::endl;
            return false;
        }
        
        std::string line;
        while (std::getline(file, line)) {
            // 检查行数限制
            if (lineCount++ > MAX_LINES) {
                std::cerr << "Warning: Config file exceeds maximum line limit of " << MAX_LINES << ", truncating read" << std::endl;
                break;
            }
            
            // 跳过注释行和空行
            line.erase(0, line.find_first_not_of(" \t\r\n"));
            if (line.empty() || line[0] == '#') {
                continue;
            }
            
            size_t delimiterPos = line.find('=');
            if (delimiterPos != std::string::npos) {
                std::string key = line.substr(0, delimiterPos);
                std::string value = line.substr(delimiterPos + 1);
                
                // 去除前后空白字符
                key.erase(0, key.find_first_not_of(" \t\r\n"));
                key.erase(key.find_last_not_of(" \t\r\n") + 1);
                value.erase(0, value.find_first_not_of(" \t\r\n"));
                value.erase(value.find_last_not_of(" \t\r\n") + 1);
                
                // 处理字符串值（移除引号）
                if ((value.front() == '"' && value.back() == '"') || 
                    (value.front() == '\'' && value.back() == '\'')) {
                    value = value.substr(1, value.size() - 2);
                }
                
                // 暂时保存为字符串类型
                m_configData[key] = value;
            }
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading config file: " << e.what() << std::endl;
        return false;
    } catch (...) {
        std::cerr << "Unknown error loading config file" << std::endl;
        return false;
    }
}

// 保存配置到配置文件
bool ConfigManager::saveConfig() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_configFilePath.empty()) {
        return false;
    }
    
    try {
        // 使用临时文件保存，确保文件完整性
        std::string tempFilePath = m_configFilePath + ".tmp";
        std::ofstream file(tempFilePath);
        if (!file.is_open()) {
            std::cerr << "Error: Failed to open temporary config file for writing: " << tempFilePath << std::endl;
            return false;
        }
        
        // 添加最大配置项限制
        const size_t MAX_CONFIG_ITEMS = 1000;
        if (m_configData.size() > MAX_CONFIG_ITEMS) {
            std::cerr << "Warning: Configuration exceeds maximum item limit of " << MAX_CONFIG_ITEMS << std::endl;
        }
        
        // 写入配置文件头部注释
        file << "# Configuration file for ARM GUI Demo" << std::endl;
        file << "# Auto-generated by ConfigManager" << std::endl;
        file << "" << std::endl;
        
        // 写入每个配置项
        size_t writtenItems = 0;
        for (const auto& [key, value] : m_configData) {
            if (writtenItems++ >= MAX_CONFIG_ITEMS) {
                break;
            }
            
            try {
                if (value.type() == typeid(std::string)) {
                    std::string strValue = std::any_cast<std::string>(value);
                    // 如果字符串包含特殊字符，添加引号
                    if (strValue.find_first_of(" \t\r\n=,") != std::string::npos) {
                        // 转义内部的引号
                        size_t pos = 0;
                        while (pos = strValue.find('"', pos), pos != std::string::npos) {
                            strValue.insert(pos, "\\");
                            pos += 2;
                        }
                        file << key << "=\"" << strValue << "\"" << std::endl;
                    } else {
                        file << key << "=" << strValue << std::endl;
                    }
                } else if (value.type() == typeid(int)) {
                    file << key << "=" << std::any_cast<int>(value) << std::endl;
                } else if (value.type() == typeid(double)) {
                    file << key << "=" << std::any_cast<double>(value) << std::endl;
                } else if (value.type() == typeid(bool)) {
                    file << key << "=" << (std::any_cast<bool>(value) ? "true" : "false") << std::endl;
                } else {
                    // 默认尝试转换为字符串
                    file << key << "=" << "[unknown_type]" << std::endl;
                }
            } catch (const std::bad_any_cast& e) {
                std::cerr << "Error: Failed to cast config value for key '" << key << "': " << e.what() << std::endl;
            }
        }
        
        file.close();
        
        // 原子性地替换原文件
        std::rename(tempFilePath.c_str(), m_configFilePath.c_str());
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error saving config file: " << e.what() << std::endl;
        return false;
    } catch (...) {
        std::cerr << "Unknown error saving config file" << std::endl;
        return false;
    }
}

// 设置配置项（字符串类型）
bool ConfigManager::setString(const std::string& key, const std::string& value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::any oldValue = std::any();
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        oldValue = it->second;
    }
    
    m_configData[key] = value;
    
    // 通知监听器
    notifyChangeListeners(key, oldValue, value);
    return true;
}

// 设置配置项（整数类型）
bool ConfigManager::setInt(const std::string& key, int value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::any oldValue = std::any();
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        oldValue = it->second;
    }
    
    m_configData[key] = value;
    
    // 通知监听器
    notifyChangeListeners(key, oldValue, value);
    return true;
}

// 设置配置项（双精度浮点数类型）
bool ConfigManager::setDouble(const std::string& key, double value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::any oldValue = std::any();
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        oldValue = it->second;
    }
    
    m_configData[key] = value;
    
    // 通知监听器
    notifyChangeListeners(key, oldValue, value);
    return true;
}

// 设置配置项（布尔类型）
bool ConfigManager::setBool(const std::string& key, bool value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::any oldValue = std::any();
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        oldValue = it->second;
    }
    
    m_configData[key] = value;
    
    // 通知监听器
    notifyChangeListeners(key, oldValue, value);
    return true;
}

// 获取配置项（字符串类型）
std::string ConfigManager::getString(const std::string& key, const std::string& defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        try {
            if (it->second.type() == typeid(std::string)) {
                return std::any_cast<std::string>(it->second);
            } else {
                // 尝试其他类型转换为字符串
                std::ostringstream oss;
                if (it->second.type() == typeid(int)) {
                    oss << std::any_cast<int>(it->second);
                } else if (it->second.type() == typeid(double)) {
                    oss << std::any_cast<double>(it->second);
                } else if (it->second.type() == typeid(bool)) {
                    oss << (std::any_cast<bool>(it->second) ? "true" : "false");
                }
                return oss.str();
            }
        } catch (const std::bad_any_cast&) {
            std::cerr << "Warning: Failed to cast config value for key '" << key << "' to string" << std::endl;
        }
    }
    
    return defaultValue;
}

// 获取配置项（整数类型）
int ConfigManager::getInt(const std::string& key, int defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        try {
            if (it->second.type() == typeid(int)) {
                return std::any_cast<int>(it->second);
            } else if (it->second.type() == typeid(double)) {
                return static_cast<int>(std::any_cast<double>(it->second));
            } else if (it->second.type() == typeid(std::string)) {
                return std::stoi(std::any_cast<std::string>(it->second));
            } else if (it->second.type() == typeid(bool)) {
                return std::any_cast<bool>(it->second) ? 1 : 0;
            }
        } catch (const std::bad_any_cast&) {
            std::cerr << "Warning: Failed to cast config value for key '" << key << "' to int" << std::endl;
        } catch (const std::invalid_argument&) {
            std::cerr << "Warning: Invalid argument when converting config value for key '" << key << "' to int" << std::endl;
        } catch (const std::out_of_range&) {
            std::cerr << "Warning: Out of range when converting config value for key '" << key << "' to int" << std::endl;
        }
    }
    
    return defaultValue;
}

// 获取配置项（双精度浮点数类型）
double ConfigManager::getDouble(const std::string& key, double defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        try {
            if (it->second.type() == typeid(double)) {
                return std::any_cast<double>(it->second);
            } else if (it->second.type() == typeid(int)) {
                return static_cast<double>(std::any_cast<int>(it->second));
            } else if (it->second.type() == typeid(std::string)) {
                return std::stod(std::any_cast<std::string>(it->second));
            } else if (it->second.type() == typeid(bool)) {
                return std::any_cast<bool>(it->second) ? 1.0 : 0.0;
            }
        } catch (const std::bad_any_cast&) {
            std::cerr << "Warning: Failed to cast config value for key '" << key << "' to double" << std::endl;
        } catch (const std::invalid_argument&) {
            std::cerr << "Warning: Invalid argument when converting config value for key '" << key << "' to double" << std::endl;
        } catch (const std::out_of_range&) {
            std::cerr << "Warning: Out of range when converting config value for key '" << key << "' to double" << std::endl;
        }
    }
    
    return defaultValue;
}

// 获取配置项（布尔类型）
bool ConfigManager::getBool(const std::string& key, bool defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        try {
            if (it->second.type() == typeid(bool)) {
                return std::any_cast<bool>(it->second);
            } else if (it->second.type() == typeid(int)) {
                return std::any_cast<int>(it->second) != 0;
            } else if (it->second.type() == typeid(double)) {
                return std::any_cast<double>(it->second) != 0.0;
            } else if (it->second.type() == typeid(std::string)) {
                std::string strValue = std::any_cast<std::string>(it->second);
                std::transform(strValue.begin(), strValue.end(), strValue.begin(), ::tolower);
                if (strValue == "true" || strValue == "1" || strValue == "yes" || strValue == "y") {
                    return true;
                } else if (strValue == "false" || strValue == "0" || strValue == "no" || strValue == "n") {
                    return false;
                }
            }
        } catch (const std::bad_any_cast&) {
            std::cerr << "Warning: Failed to cast config value for key '" << key << "' to bool" << std::endl;
        }
    }
    
    return defaultValue;
}

// 检查配置项是否存在
bool ConfigManager::hasKey(const std::string& key) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_configData.find(key) != m_configData.end();
}

// 设置长整型的配置项
bool ConfigManager::setLongLong(const std::string& key, long long value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::any oldValue = std::any();
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        oldValue = it->second;
    }
    
    m_configData[key] = value;
    
    // 通知监听器
    notifyChangeListeners(key, oldValue, value);
    return true;
}

// 设置字符串列表类型的配置项
bool ConfigManager::setStringList(const std::string& key, const std::vector<std::string>& value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::any oldValue = std::any();
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        oldValue = it->second;
    }
    
    m_configData[key] = value;
    
    // 通知监听器
    notifyChangeListeners(key, oldValue, value);
    return true;
}

// 设置配置项的原始值
bool ConfigManager::setValue(const std::string& key, const std::any& value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::any oldValue = std::any();
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        oldValue = it->second;
    }
    
    m_configData[key] = value;
    
    // 通知监听器
    notifyChangeListeners(key, oldValue, value);
    return true;
}

// 清除所有配置项
bool ConfigManager::clearAll() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::map<std::string, std::any> oldData = m_configData;
    m_configData.clear();
    
    // 通知监听器所有配置已清除
    for (const auto& [key, value] : oldData) {
        notifyChangeListeners(key, value, std::any());
    }
    
    return true;
}

// 获取配置项的原始值
std::any ConfigManager::getValue(const std::string& key, const std::any& defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        return it->second;
    }
    return defaultValue;
}

// 获取字符串列表类型的配置项
std::vector<std::string> ConfigManager::getStringList(const std::string& key, const std::vector<std::string>& defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        try {
            if (it->second.type() == typeid(std::vector<std::string>)) {
                return std::any_cast<std::vector<std::string>>(it->second);
            } else if (it->second.type() == typeid(std::string)) {
                std::vector<std::string> result;
                std::string value = std::any_cast<std::string>(it->second);
                std::stringstream ss(value);
                std::string item;
                while (std::getline(ss, item, ',')) {
                    // 去除前后空白字符
                    item.erase(0, item.find_first_not_of(" \t\r\n"));
                    item.erase(item.find_last_not_of(" \t\r\n") + 1);
                    if (!item.empty()) {
                        result.push_back(item);
                    }
                }
                return result;
            }
        } catch (const std::bad_any_cast&) {
            std::cerr << "Warning: Failed to cast config value for key '" << key << "' to string list" << std::endl;
        }
    }
    return defaultValue;
}

// 获取长整型的配置项
long long ConfigManager::getLongLong(const std::string& key, long long defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        try {
            if (it->second.type() == typeid(long long)) {
                return std::any_cast<long long>(it->second);
            } else if (it->second.type() == typeid(int)) {
                return static_cast<long long>(std::any_cast<int>(it->second));
            } else if (it->second.type() == typeid(std::string)) {
                return std::stoll(std::any_cast<std::string>(it->second));
            } else if (it->second.type() == typeid(double)) {
                return static_cast<long long>(std::any_cast<double>(it->second));
            }
        } catch (const std::bad_any_cast&) {
            std::cerr << "Warning: Failed to cast config value for key '" << key << "' to long long" << std::endl;
        } catch (const std::invalid_argument&) {
            std::cerr << "Warning: Invalid argument when converting config value for key '" << key << "' to long long" << std::endl;
        } catch (const std::out_of_range&) {
            std::cerr << "Warning: Out of range when converting config value for key '" << key << "' to long long" << std::endl;
        }
    }
    return defaultValue;
}

// 移除配置项
bool ConfigManager::removeKey(const std::string& key) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        std::any oldValue = it->second;
        m_configData.erase(it);
        
        // 通知监听器
        notifyChangeListeners(key, oldValue, std::any());
        return true;
    }
    
    return false;
}

// 获取所有配置键
std::vector<std::string> ConfigManager::getAllKeys() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<std::string> keys;
    keys.reserve(m_configData.size());
    for (const auto& [key, _] : m_configData) {
        keys.push_back(key);
    }
    return keys;
}

// 添加配置变更监听器
int ConfigManager::addChangeListener(const std::string& key, ConfigChangeListener listener) {
    if (!listener) {
        return -1;
    }
    
    int listenerId = m_nextListenerId.fetch_add(1);
    
    std::lock_guard<std::mutex> lock(m_listenersMutex);
    m_changeListeners[listenerId] = {key, std::move(listener)};
    
    return listenerId;
}

// 移除配置变更监听器
bool ConfigManager::removeChangeListener(int listenerId) {
    std::lock_guard<std::mutex> lock(m_listenersMutex);
    auto it = m_changeListeners.find(listenerId);
    if (it != m_changeListeners.end()) {
        m_changeListeners.erase(it);
        return true;
    }
    return false;
}

// 重载配置文件 - 简化版本，不进行std::any比较
bool ConfigManager::reloadConfig() {
    std::map<std::string, std::any> oldData;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        oldData = m_configData;
    }
    
    bool loadResult = loadConfig();
    
    if (loadResult) {
        // 检查并通知配置变更
        std::lock_guard<std::mutex> lock(m_mutex);
        
        // 检查新增的配置（只处理新增配置，不比较现有配置的值变化）
        for (const auto& [key, newValue] : m_configData) {
            auto it = oldData.find(key);
            if (it == oldData.end()) {
                // 只通知新增的配置
                notifyChangeListeners(key, std::any(), newValue);
            }
        }
        
        // 检查被删除的配置
        for (const auto& [key, oldValue] : oldData) {
            if (m_configData.find(key) == m_configData.end()) {
                notifyChangeListeners(key, oldValue, std::any());
            }
        }
    }
    
    return loadResult;
}

// 通知配置变更监听器
void ConfigManager::notifyChangeListeners(const std::string& key, const std::any& oldValue, const std::any& newValue) {
    std::vector<ConfigChangeListener> listenersToNotify;
    
    // 收集需要通知的监听器
    {
        std::lock_guard<std::mutex> lock(m_listenersMutex);
        for (const auto& [_, pair] : m_changeListeners) {
            const auto& [listenKey, listener] = pair;
            // 如果监听器监听所有配置或者监听特定的键
            if (listenKey.empty() || listenKey == key) {
                listenersToNotify.push_back(listener);
            }
        }
    }
    
    // 通知监听器（在锁外执行以避免死锁）
    for (const auto& listener : listenersToNotify) {
        try {
            listener(key, oldValue, newValue);
        } catch (const std::exception& e) {
            std::cerr << "Error in config change listener for key " << key << ": " << e.what() << std::endl;
        }
    }
}