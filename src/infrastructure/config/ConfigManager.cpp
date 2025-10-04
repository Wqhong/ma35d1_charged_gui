#include "ConfigManager.h"
#include <QSettings>
#include <QFile>
#include <QDir>
#include <QString>
#include <QVector>
#include <iostream>
#include <stdexcept>

/**
 * @brief 获取配置管理器单例实例
 * @return 配置管理器实例
 */
ConfigManager& ConfigManager::getInstance() {
    static ConfigManager instance;
    return instance;
}

/**
 * @brief 构造函数
 */
ConfigManager::ConfigManager() 
    : m_isInitialized(false),
      m_nextListenerId(1) {
}

/**
 * @brief 析构函数
 */
ConfigManager::~ConfigManager() {
    shutdown();
}

/**
 * @brief 初始化配置管理器
 * @param configFile 配置文件路径
 * @return 是否初始化成功
 */
bool ConfigManager::initialize(const std::string& configFile) {
    if (m_isInitialized) {
        return true;
    }

    try {
        // 保存配置文件路径
        m_configFilePath = configFile;
        
        // 确保配置文件所在的目录存在
        QFileInfo fileInfo(QString::fromStdString(configFile));
        QDir dir = fileInfo.absoluteDir();
        if (!dir.exists() && !dir.mkpath(".")) {
            std::cerr << "Failed to create directory for config file: " << configFile << std::endl;
            return false;
        }
        
        // 创建配置文件（如果不存在）
        if (!QFile::exists(QString::fromStdString(configFile))) {
            QFile file(QString::fromStdString(configFile));
            if (!file.open(QIODevice::WriteOnly)) {
                std::cerr << "Failed to create config file: " << configFile << std::endl;
                return false;
            }
            file.close();
        }
        
        // 加载配置文件
        if (!loadConfig()) {
            std::cerr << "Failed to load config file: " << configFile << std::endl;
            return false;
        }
        
        m_isInitialized = true;
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during ConfigManager initialization: " << e.what() << std::endl;
        m_isInitialized = false;
        return false;
    }
}

/**
 * @brief 关闭配置管理器
 */
void ConfigManager::shutdown() {
    if (!m_isInitialized) {
        return;
    }
    
    // 保存配置
    saveConfig();
    
    // 清空数据
    { 
        std::lock_guard<std::mutex> lock(m_mutex);
        m_configData.clear();
    }
    
    // 清空监听器
    { 
        std::lock_guard<std::mutex> lock(m_listenersMutex);
        m_changeListeners.clear();
    }
    
    m_isInitialized = false;
}

/**
 * @brief 检查配置管理器是否已初始化
 * @return 是否已初始化
 */
bool ConfigManager::isInitialized() const {
    return m_isInitialized;
}

/**
 * @brief 获取配置文件路径
 * @return 配置文件路径
 */
std::string ConfigManager::getConfigFilePath() const {
    return m_configFilePath;
}

/**
 * @brief 从配置文件加载配置
 * @return 是否加载成功
 */
bool ConfigManager::loadConfig() {
    if (!m_isInitialized && !m_configFilePath.empty()) {
        // 如果未初始化但提供了配置文件路径，则先初始化
        initialize(m_configFilePath);
        return m_isInitialized;
    }

    try {
        // 创建QSettings对象
        QSettings settings(QString::fromStdString(m_configFilePath), QSettings::IniFormat);
        
        // 读取所有配置项
        QStringList allKeys = settings.allKeys();
        
        // 清空现有配置
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            m_configData.clear();
        }
        
        // 遍历所有键
        for (const QString& key : allKeys) {
            QVariant value = settings.value(key);
            
            // 根据值的类型转换为std::any
            std::any anyValue;
            
            if (value.type() == QVariant::String) {
                anyValue = value.toString().toStdString();
            } else if (value.type() == QVariant::Int) {
                anyValue = value.toInt();
            } else if (value.type() == QVariant::LongLong) {
                anyValue = value.toLongLong();
            } else if (value.type() == QVariant::Double) {
                anyValue = value.toDouble();
            } else if (value.type() == QVariant::Bool) {
                anyValue = value.toBool();
            } else if (value.type() == QVariant::StringList) {
                QStringList stringList = value.toStringList();
                std::vector<std::string> stdStringList;
                for (const QString& str : stringList) {
                    stdStringList.push_back(str.toStdString());
                }
                anyValue = stdStringList;
            } else {
                // 默认为字符串
                anyValue = value.toString().toStdString();
            }
            
            // 保存到配置数据中
            { 
                std::lock_guard<std::mutex> lock(m_mutex);
                m_configData[key.toStdString()] = anyValue;
            }
        }
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during config loading: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 保存配置到配置文件
 * @return 是否保存成功
 */
bool ConfigManager::saveConfig() {
    if (!m_isInitialized || m_configFilePath.empty()) {
        return false;
    }

    try {
        // 创建QSettings对象
        QSettings settings(QString::fromStdString(m_configFilePath), QSettings::IniFormat);
        
        // 清空现有配置
        settings.clear();
        
        // 遍历所有配置项
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            for (const auto& pair : m_configData) {
                const std::string& key = pair.first;
                const std::any& value = pair.second;
                
                // 根据值的类型转换为QVariant
                if (value.type() == typeid(std::string)) {
                    settings.setValue(QString::fromStdString(key), 
                                     QString::fromStdString(std::any_cast<std::string>(value)));
                } else if (value.type() == typeid(int)) {
                    settings.setValue(QString::fromStdString(key), std::any_cast<int>(value));
                } else if (value.type() == typeid(long long)) {
                    settings.setValue(QString::fromStdString(key), std::any_cast<long long>(value));
                } else if (value.type() == typeid(double)) {
                    settings.setValue(QString::fromStdString(key), std::any_cast<double>(value));
                } else if (value.type() == typeid(bool)) {
                    settings.setValue(QString::fromStdString(key), std::any_cast<bool>(value));
                } else if (value.type() == typeid(std::vector<std::string>)) {
                    const std::vector<std::string>& stringList = std::any_cast<std::vector<std::string>>(value);
                    QStringList qStringList;
                    for (const std::string& str : stringList) {
                        qStringList.append(QString::fromStdString(str));
                    }
                    settings.setValue(QString::fromStdString(key), qStringList);
                } else {
                    // 默认为字符串
                    settings.setValue(QString::fromStdString(key), 
                                     QString::fromStdString(std::to_string(std::any_cast<int>(value))));
                }
            }
        }
        
        // 同步到文件
        settings.sync();
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during config saving: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 检查是否存在指定的配置项
 * @param key 配置项键名
 * @return 是否存在
 */
bool ConfigManager::hasKey(const std::string& key) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_configData.find(key) != m_configData.end();
}

/**
 * @brief 获取字符串类型的配置项
 * @param key 配置项键名
 * @param defaultValue 默认值（如果配置项不存在时返回）
 * @return 配置项的值
 */
std::string ConfigManager::getString(const std::string& key, const std::string& defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_configData.find(key);
    if (it != m_configData.end() && it->second.type() == typeid(std::string)) {
        return std::any_cast<std::string>(it->second);
    }
    return defaultValue;
}

/**
 * @brief 获取整数类型的配置项
 * @param key 配置项键名
 * @param defaultValue 默认值（如果配置项不存在时返回）
 * @return 配置项的值
 */
int ConfigManager::getInt(const std::string& key, int defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        if (it->second.type() == typeid(int)) {
            return std::any_cast<int>(it->second);
        } else if (it->second.type() == typeid(std::string)) {
            try {
                return std::stoi(std::any_cast<std::string>(it->second));
            } catch (...) {
                // 转换失败，返回默认值
            }
        }
    }
    return defaultValue;
}

/**
 * @brief 获取长整型的配置项
 * @param key 配置项键名
 * @param defaultValue 默认值（如果配置项不存在时返回）
 * @return 配置项的值
 */
long long ConfigManager::getLongLong(const std::string& key, long long defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        if (it->second.type() == typeid(long long)) {
            return std::any_cast<long long>(it->second);
        } else if (it->second.type() == typeid(int)) {
            return static_cast<long long>(std::any_cast<int>(it->second));
        } else if (it->second.type() == typeid(std::string)) {
            try {
                return std::stoll(std::any_cast<std::string>(it->second));
            } catch (...) {
                // 转换失败，返回默认值
            }
        }
    }
    return defaultValue;
}

/**
 * @brief 获取浮点数类型的配置项
 * @param key 配置项键名
 * @param defaultValue 默认值（如果配置项不存在时返回）
 * @return 配置项的值
 */
double ConfigManager::getDouble(const std::string& key, double defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        if (it->second.type() == typeid(double)) {
            return std::any_cast<double>(it->second);
        } else if (it->second.type() == typeid(int)) {
            return static_cast<double>(std::any_cast<int>(it->second));
        } else if (it->second.type() == typeid(long long)) {
            return static_cast<double>(std::any_cast<long long>(it->second));
        } else if (it->second.type() == typeid(std::string)) {
            try {
                return std::stod(std::any_cast<std::string>(it->second));
            } catch (...) {
                // 转换失败，返回默认值
            }
        }
    }
    return defaultValue;
}

/**
 * @brief 获取布尔类型的配置项
 * @param key 配置项键名
 * @param defaultValue 默认值（如果配置项不存在时返回）
 * @return 配置项的值
 */
bool ConfigManager::getBool(const std::string& key, bool defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        if (it->second.type() == typeid(bool)) {
            return std::any_cast<bool>(it->second);
        } else if (it->second.type() == typeid(std::string)) {
            std::string value = std::any_cast<std::string>(it->second);
            // 处理常见的布尔值字符串表示
            if (value == "true" || value == "yes" || value == "1" || value == "on") {
                return true;
            } else if (value == "false" || value == "no" || value == "0" || value == "off") {
                return false;
            }
        } else if (it->second.type() == typeid(int)) {
            return std::any_cast<int>(it->second) != 0;
        }
    }
    return defaultValue;
}

/**
 * @brief 获取字符串列表类型的配置项
 * @param key 配置项键名
 * @param defaultValue 默认值（如果配置项不存在时返回）
 * @return 配置项的值
 */
std::vector<std::string> ConfigManager::getStringList(const std::string& key, const std::vector<std::string>& defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_configData.find(key);
    if (it != m_configData.end() && it->second.type() == typeid(std::vector<std::string>)) {
        return std::any_cast<std::vector<std::string>>(it->second);
    }
    return defaultValue;
}

/**
 * @brief 获取配置项的原始值
 * @param key 配置项键名
 * @param defaultValue 默认值（如果配置项不存在时返回）
 * @return 配置项的值
 */
std::any ConfigManager::getValue(const std::string& key, const std::any& defaultValue) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_configData.find(key);
    if (it != m_configData.end()) {
        return it->second;
    }
    return defaultValue;
}

/**
 * @brief 设置字符串类型的配置项
 * @param key 配置项键名
 * @param value 配置项的值
 * @return 是否设置成功
 */
bool ConfigManager::setString(const std::string& key, const std::string& value) {
    try {
        std::any oldValue;
        
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            auto it = m_configData.find(key);
            if (it != m_configData.end()) {
                oldValue = it->second;
            }
            m_configData[key] = value;
        }
        
        // 通知监听器
        notifyChangeListeners(key, oldValue, value);
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during setting string config: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 设置整数类型的配置项
 * @param key 配置项键名
 * @param value 配置项的值
 * @return 是否设置成功
 */
bool ConfigManager::setInt(const std::string& key, int value) {
    try {
        std::any oldValue;
        
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            auto it = m_configData.find(key);
            if (it != m_configData.end()) {
                oldValue = it->second;
            }
            m_configData[key] = value;
        }
        
        // 通知监听器
        notifyChangeListeners(key, oldValue, value);
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during setting int config: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 设置长整型的配置项
 * @param key 配置项键名
 * @param value 配置项的值
 * @return 是否设置成功
 */
bool ConfigManager::setLongLong(const std::string& key, long long value) {
    try {
        std::any oldValue;
        
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            auto it = m_configData.find(key);
            if (it != m_configData.end()) {
                oldValue = it->second;
            }
            m_configData[key] = value;
        }
        
        // 通知监听器
        notifyChangeListeners(key, oldValue, value);
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during setting long long config: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 设置浮点数类型的配置项
 * @param key 配置项键名
 * @param value 配置项的值
 * @return 是否设置成功
 */
bool ConfigManager::setDouble(const std::string& key, double value) {
    try {
        std::any oldValue;
        
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            auto it = m_configData.find(key);
            if (it != m_configData.end()) {
                oldValue = it->second;
            }
            m_configData[key] = value;
        }
        
        // 通知监听器
        notifyChangeListeners(key, oldValue, value);
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during setting double config: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 设置布尔类型的配置项
 * @param key 配置项键名
 * @param value 配置项的值
 * @return 是否设置成功
 */
bool ConfigManager::setBool(const std::string& key, bool value) {
    try {
        std::any oldValue;
        
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            auto it = m_configData.find(key);
            if (it != m_configData.end()) {
                oldValue = it->second;
            }
            m_configData[key] = value;
        }
        
        // 通知监听器
        notifyChangeListeners(key, oldValue, value);
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during setting bool config: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 设置字符串列表类型的配置项
 * @param key 配置项键名
 * @param value 配置项的值
 * @return 是否设置成功
 */
bool ConfigManager::setStringList(const std::string& key, const std::vector<std::string>& value) {
    try {
        std::any oldValue;
        
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            auto it = m_configData.find(key);
            if (it != m_configData.end()) {
                oldValue = it->second;
            }
            m_configData[key] = value;
        }
        
        // 通知监听器
        notifyChangeListeners(key, oldValue, value);
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during setting string list config: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 设置配置项的原始值
 * @param key 配置项键名
 * @param value 配置项的值
 * @return 是否设置成功
 */
bool ConfigManager::setValue(const std::string& key, const std::any& value) {
    try {
        std::any oldValue;
        
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            auto it = m_configData.find(key);
            if (it != m_configData.end()) {
                oldValue = it->second;
            }
            m_configData[key] = value;
        }
        
        // 通知监听器
        notifyChangeListeners(key, oldValue, value);
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during setting config value: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 移除指定的配置项
 * @param key 配置项键名
 * @return 是否移除成功
 */
bool ConfigManager::removeKey(const std::string& key) {
    try {
        std::any oldValue;
        
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            auto it = m_configData.find(key);
            if (it != m_configData.end()) {
                oldValue = it->second;
                m_configData.erase(it);
            } else {
                // 键不存在
                return true;
            }
        }
        
        // 通知监听器
        notifyChangeListeners(key, oldValue, std::any());
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during removing config key: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 清除所有配置项
 * @return 是否清除成功
 */
bool ConfigManager::clearAll() {
    try {
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            m_configData.clear();
        }
        
        // 通知所有监听器
        { 
            std::lock_guard<std::mutex> lock(m_listenersMutex);
            for (const auto& pair : m_changeListeners) {
                const std::string& key = pair.second.first;
                if (key.empty()) { // 只通知监听所有配置的监听器
                    try {
                        pair.second.second("", std::any(), std::any());
                    } catch (...) {
                        // 忽略监听器中的异常
                    }
                }
            }
        }
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception during clearing all config: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 获取所有配置项的键名
 * @return 配置项键名列表
 */
std::vector<std::string> ConfigManager::getAllKeys() const {
    std::vector<std::string> keys;
    
    std::lock_guard<std::mutex> lock(m_mutex);
    for (const auto& pair : m_configData) {
        keys.push_back(pair.first);
    }
    
    return keys;
}

/**
 * @brief 添加配置变更监听器
 * @param key 配置项键名（空字符串表示监听所有配置项）
 * @param listener 监听器函数
 * @return 监听器ID
 */
int ConfigManager::addChangeListener(const std::string& key, ConfigChangeListener listener) {
    int id = m_nextListenerId++;
    
    { 
        std::lock_guard<std::mutex> lock(m_listenersMutex);
        m_changeListeners[id] = std::make_pair(key, listener);
    }
    
    return id;
}

/**
 * @brief 移除配置变更监听器
 * @param listenerId 监听器ID
 * @return 是否移除成功
 */
bool ConfigManager::removeChangeListener(int listenerId) {
    std::lock_guard<std::mutex> lock(m_listenersMutex);
    auto it = m_changeListeners.find(listenerId);
    if (it != m_changeListeners.end()) {
        m_changeListeners.erase(it);
        return true;
    }
    return false;
}

/**
 * @brief 重载配置文件
 * @return 是否重载成功
 */
bool ConfigManager::reloadConfig() {
    if (!m_isInitialized) {
        return false;
    }
    
    // 保存当前的监听器
    std::map<int, std::pair<std::string, ConfigChangeListener>> currentListeners;
    { 
        std::lock_guard<std::mutex> lock(m_listenersMutex);
        currentListeners = m_changeListeners;
    }
    
    // 清空配置数据
    { 
        std::lock_guard<std::mutex> lock(m_mutex);
        m_configData.clear();
    }
    
    // 重新加载配置
    bool success = loadConfig();
    
    if (success) {
        // 通知所有监听所有配置的监听器
        { 
            std::lock_guard<std::mutex> lock(m_listenersMutex);
            for (const auto& pair : currentListeners) {
                const std::string& key = pair.second.first;
                if (key.empty()) { // 只通知监听所有配置的监听器
                    try {
                        pair.second.second("", std::any(), std::any());
                    } catch (...) {
                        // 忽略监听器中的异常
                    }
                }
            }
        }
    }
    
    return success;
}

/**
 * @brief 通知配置变更监听器
 * @param key 配置项键名
 * @param oldValue 旧值
 * @param newValue 新值
 */
void ConfigManager::notifyChangeListeners(const std::string& key, const std::any& oldValue, const std::any& newValue) {
    std::lock_guard<std::mutex> lock(m_listenersMutex);
    for (const auto& pair : m_changeListeners) {
        const std::string& listenerKey = pair.second.first;
        // 如果监听器监听的是指定键或者所有键
        if (listenerKey.empty() || listenerKey == key) {
            try {
                pair.second.second(key, oldValue, newValue);
            } catch (...) {
                // 忽略监听器中的异常
                std::cerr << "Exception in config change listener" << std::endl;
            }
        }
    }
}