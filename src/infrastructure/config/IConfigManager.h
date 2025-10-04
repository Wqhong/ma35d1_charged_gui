#ifndef ICONFIGMANAGER_H
#define ICONFIGMANAGER_H

#include <string>
#include <vector>
#include <map>
#include <any>
#include <memory>
#include <functional>

/**
 * @brief 配置管理接口类
 * 
 * 定义配置管理的抽象接口，提供配置的读取、写入、监控等功能
 */
class IConfigManager {
public:
    /**
     * @brief 虚析构函数
     */
    virtual ~IConfigManager() = default;

    /**
     * @brief 初始化配置管理器
     * @param configFile 配置文件路径
     * @return 是否初始化成功
     */
    virtual bool initialize(const std::string& configFile) = 0;

    /**
     * @brief 关闭配置管理器
     */
    virtual void shutdown() = 0;

    /**
     * @brief 检查配置管理器是否已初始化
     * @return 是否已初始化
     */
    virtual bool isInitialized() const = 0;

    /**
     * @brief 获取配置文件路径
     * @return 配置文件路径
     */
    virtual std::string getConfigFilePath() const = 0;

    /**
     * @brief 从配置文件加载配置
     * @return 是否加载成功
     */
    virtual bool loadConfig() = 0;

    /**
     * @brief 保存配置到配置文件
     * @return 是否保存成功
     */
    virtual bool saveConfig() = 0;

    /**
     * @brief 检查是否存在指定的配置项
     * @param key 配置项键名
     * @return 是否存在
     */
    virtual bool hasKey(const std::string& key) const = 0;

    /**
     * @brief 获取字符串类型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    virtual std::string getString(const std::string& key, const std::string& defaultValue = "") const = 0;

    /**
     * @brief 获取整数类型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    virtual int getInt(const std::string& key, int defaultValue = 0) const = 0;

    /**
     * @brief 获取长整型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    virtual long long getLongLong(const std::string& key, long long defaultValue = 0) const = 0;

    /**
     * @brief 获取浮点数类型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    virtual double getDouble(const std::string& key, double defaultValue = 0.0) const = 0;

    /**
     * @brief 获取布尔类型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    virtual bool getBool(const std::string& key, bool defaultValue = false) const = 0;

    /**
     * @brief 获取字符串列表类型的配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    virtual std::vector<std::string> getStringList(const std::string& key, const std::vector<std::string>& defaultValue = {}) const = 0;

    /**
     * @brief 获取配置项的原始值
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在时返回）
     * @return 配置项的值
     */
    virtual std::any getValue(const std::string& key, const std::any& defaultValue = std::any()) const = 0;

    /**
     * @brief 设置字符串类型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    virtual bool setString(const std::string& key, const std::string& value) = 0;

    /**
     * @brief 设置整数类型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    virtual bool setInt(const std::string& key, int value) = 0;

    /**
     * @brief 设置长整型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    virtual bool setLongLong(const std::string& key, long long value) = 0;

    /**
     * @brief 设置浮点数类型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    virtual bool setDouble(const std::string& key, double value) = 0;

    /**
     * @brief 设置布尔类型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    virtual bool setBool(const std::string& key, bool value) = 0;

    /**
     * @brief 设置字符串列表类型的配置项
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    virtual bool setStringList(const std::string& key, const std::vector<std::string>& value) = 0;

    /**
     * @brief 设置配置项的原始值
     * @param key 配置项键名
     * @param value 配置项的值
     * @return 是否设置成功
     */
    virtual bool setValue(const std::string& key, const std::any& value) = 0;

    /**
     * @brief 移除指定的配置项
     * @param key 配置项键名
     * @return 是否移除成功
     */
    virtual bool removeKey(const std::string& key) = 0;

    /**
     * @brief 清除所有配置项
     * @return 是否清除成功
     */
    virtual bool clearAll() = 0;

    /**
     * @brief 获取所有配置项的键名
     * @return 配置项键名列表
     */
    virtual std::vector<std::string> getAllKeys() const = 0;

    /**
     * @brief 配置变更监听器函数类型
     */
    using ConfigChangeListener = std::function<void(const std::string& key, const std::any& oldValue, const std::any& newValue)>;

    /**
     * @brief 添加配置变更监听器
     * @param key 配置项键名（空字符串表示监听所有配置项）
     * @param listener 监听器函数
     * @return 监听器ID
     */
    virtual int addChangeListener(const std::string& key, ConfigChangeListener listener) = 0;

    /**
     * @brief 移除配置变更监听器
     * @param listenerId 监听器ID
     * @return 是否移除成功
     */
    virtual bool removeChangeListener(int listenerId) = 0;

    /**
     * @brief 重载配置文件
     * @return 是否重载成功
     */
    virtual bool reloadConfig() = 0;
};

#endif // ICONFIGMANAGER_H