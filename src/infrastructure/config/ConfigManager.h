#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include "IConfigManager.h"
#include "ConfigSource.h"
#include "ConfigValidator.h"
#include <mutex>
#include <atomic>
#include <map>
#include <vector>
#include <string>
#include <memory>
#include <any>
#include <functional>

// 临时本地类型别名，使用与IConfigManager::ConfigChangeListener相同的底层类型
typedef std::function<void(const std::string& key, const std::any& oldValue, const std::any& newValue)> ConfigChangeListener;

/**
 * @brief 配置管理器实现类
 * 
 * 实现IConfigManager接口的配置管理类，提供配置文件的读写、监听等功能
 */
class ConfigManager : public IConfigManager {
public:
    /**
     * @brief 获取配置管理器单例实例
     * @return 配置管理器实例
     */
    static ConfigManager& getInstance();

    /**
     * @brief 构造函数
     */
    ConfigManager();
    
    /**
     * @brief 析构函数
     */
    ~ConfigManager() override;

    /**
     * @brief 初始化配置管理器
     * @param configFile 配置文件路径
     * @return 是否初始化成功
     */
    bool initialize(const std::string& configFile) override;

    /**
     * @brief 关闭配置管理器
     */
    void shutdown() override;

    /**
     * @brief 检查配置管理器是否已初始化
     * @return 是否已初始化
     */
    bool isInitialized() const override;

    /**
     * @brief 获取配置文件路径
     * @return 配置文件路径
     */
    std::string getConfigFilePath() const override;

    /**
     * @brief 从配置文件加载配置
     * @return 是否加载成功
     */
    bool loadConfig() override;

    /**
     * @brief 保存配置到配置文件
     * @return 是否保存成功
     */
    bool saveConfig() override;

    /**
     * @brief 检查是否存在指定的配置项
     * @param key 配置项键名
     * @return 是否存在
     */
    bool hasKey(const std::string& key) const override;

    /**
     * @brief 获取字符串类型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    std::string getString(const std::string& key, const std::string& defaultValue = "") const override;

    /**
     * @brief 获取整数类型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    int getInt(const std::string& key, int defaultValue = 0) const override;

    /**
     * @brief 获取长整型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    long long getLongLong(const std::string& key, long long defaultValue = 0) const override;

    /**
     * @brief 获取浮点数类型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    double getDouble(const std::string& key, double defaultValue = 0.0) const override;

    /**
     * @brief 获取布尔类型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    bool getBool(const std::string& key, bool defaultValue = false) const override;

    /**
     * @brief 获取字符串列表类型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    std::vector<std::string> getStringList(const std::string& key, const std::vector<std::string>& defaultValue = {}) const override;

    /**
     * @brief 获取配置项的原始值
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    std::any getValue(const std::string& key, const std::any& defaultValue = std::any()) const override;

    /**
     * @brief 设置字符串类型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    bool setString(const std::string& key, const std::string& value) override;

    /**
     * @brief 设置整数类型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    bool setInt(const std::string& key, int value) override;

    /**
     * @brief 设置长整型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    bool setLongLong(const std::string& key, long long value) override;

    /**
     * @brief 设置浮点数类型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    bool setDouble(const std::string& key, double value) override;

    /**
     * @brief 设置布尔类型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    bool setBool(const std::string& key, bool value) override;

    /**
     * @brief 设置字符串列表类型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    bool setStringList(const std::string& key, const std::vector<std::string>& value) override;

    /**
     * @brief 设置配置项的原始值
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    bool setValue(const std::string& key, const std::any& value) override;

    /**
     * @brief 移除指定的配置项
     * @param key 配置项键名
     * @return 是否移除成功
     */
    bool removeKey(const std::string& key) override;

    /**
     * @brief 清除所有配置项
     * @return 是否清除成功
     */
    bool clearAll() override;

    /**
     * @brief 获取所有配置项的键名
     * @return 配置项键名列表
     */
    std::vector<std::string> getAllKeys() const override;

    /**
     * @brief 添加配置变更监听器
     * @param key 配置项键名（空字符串表示监听所有配置项）
     * @param listener 监听器函数
     * @return 监听器ID
     */
    int addChangeListener(const std::string& key, ConfigChangeListener listener);

    /**
     * @brief 移除配置变更监听器
     * @param listenerId 监听器ID
     * @return 是否移除成功
     */
    bool removeChangeListener(int listenerId) override;

    /**
     * @brief 重载配置文件
     * @return 是否重载成功
     */
    bool reloadConfig() override;
    
    /**
     * @brief 添加配置源
     * @param source 配置源对象
     * @return 是否添加成功
     */
    bool addConfigSource(std::shared_ptr<ConfigSource> source);
    
    /**
     * @brief 添加配置验证器
     * @param validator 配置验证器对象
     * @return 是否添加成功
     */
    bool addConfigValidator(std::shared_ptr<ConfigValidator> validator);
    
    /**
     * @brief 验证配置项
     * @param key 配置项键名
     * @param value 配置项值
     * @return 是否验证通过
     */
    bool validateConfig(const std::string& key, const std::string& value);

private:
    /**
     * @brief 通知配置变更监听器
     * @param key 配置项键名
     * @param oldValue 旧值
     * @param newValue 新值
     */
    void notifyChangeListeners(const std::string& key, const std::any& oldValue, const std::any& newValue);
    
    /**
     * @brief 初始化默认配置
     */
    void initializeDefaultConfig();

    // 配置文件路径
    std::string m_configFilePath;
    // 配置数据
    std::map<std::string, std::any> m_configData;
    // 配置源列表
    std::vector<std::shared_ptr<ConfigSource>> m_configSources;
    // 配置验证器列表
    std::vector<std::shared_ptr<ConfigValidator>> m_configValidators;
    // 互斥锁，保证线程安全
    mutable std::mutex m_mutex;
    // 是否初始化
    std::atomic<bool> m_isInitialized;
    // 下一个监听器ID
    std::atomic<int> m_nextListenerId;
    // 配置变更监听器
    std::map<int, std::pair<std::string, ConfigChangeListener>> m_changeListeners;
    // 监听器互斥锁
    mutable std::mutex m_listenersMutex;
};

#endif // CONFIGMANAGER_H