#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <string>
#include <unordered_map>
#include <mutex>
#include <functional>
#include <memory>

// 自定义的Any类型，兼容C++14
class Any {
public:
    Any() : m_content(nullptr) {}
    
    template<typename T>
    Any(const T& value) : m_content(new Holder<T>(value)) {}
    
    Any(const Any& other) : m_content(other.m_content ? other.m_content->clone() : nullptr) {}
    
    Any(Any&& other) noexcept : m_content(other.m_content) {
        other.m_content = nullptr;
    }
    
    ~Any() { delete m_content; }
    
    Any& operator=(const Any& other) {
        if (this != &other) {
            delete m_content;
            m_content = other.m_content ? other.m_content->clone() : nullptr;
        }
        return *this;
    }
    
    Any& operator=(Any&& other) noexcept {
        if (this != &other) {
            delete m_content;
            m_content = other.m_content;
            other.m_content = nullptr;
        }
        return *this;
    }
    
    bool empty() const { return m_content == nullptr; }
    
    template<typename T>
    T cast() const {
        if (!m_content || typeid(T) != m_content->type()) {
            throw std::bad_cast();
        }
        return static_cast<Holder<T>*>(m_content)->value;
    }
    
    const std::type_info& type() const {
        return m_content ? m_content->type() : typeid(void);
    }
    
    bool operator==(const Any& other) const {
        if (!m_content || !other.m_content) {
            return m_content == other.m_content;
        }
        if (type() != other.type()) {
            return false;
        }
        return m_content->equals(*other.m_content);
    }
    
private:
    struct Content {
        virtual ~Content() = default;
        virtual Content* clone() const = 0;
        virtual const std::type_info& type() const = 0;
        virtual bool equals(const Content& other) const = 0;
    };
    
    template<typename T>
    struct Holder : Content {
        Holder(const T& v) : value(v) {}
        
        Content* clone() const override {
            return new Holder(value);
        }
        
        const std::type_info& type() const override {
            return typeid(T);
        }
        
        bool equals(const Content& other) const override {
            if (type() != other.type()) {
                return false;
            }
            return value == static_cast<const Holder&>(other).value;
        }
        
        T value;
    };
    
    Content* m_content;
};

// 用于配置变更监听器的类型别名
typedef std::function<void(const std::string&, const Any&)> ConfigChangeListener;

/**
 * @brief 通用配置管理器类
 * 
 * 集中管理应用程序的所有配置项，提供灵活的配置管理能力
 */
class ConfigManager {
public:
    /**
     * @brief 获取配置管理器单例实例
     * @return ConfigManager* 配置管理器指针
     */
    static ConfigManager* getInstance();

    /**
     * @brief 初始化默认配置
     */
    void initializeDefaultConfig();

    /**
     * @brief 从配置文件加载配置
     * @param configFilePath 配置文件路径
     * @return 是否加载成功
     */
    bool loadFromFile(const std::string& configFilePath);

    /**
     * @brief 保存配置到文件
     * @param configFilePath 配置文件路径
     * @return 是否保存成功
     */
    bool saveToFile(const std::string& configFilePath);

    /**
     * @brief 设置字符串类型配置项
     * @param key 配置项键名
     * @param value 配置项值
     */
    void setValue(const std::string& key, const std::string& value);

    /**
     * @brief 设置整数类型配置项
     * @param key 配置项键名
     * @param value 配置项值
     */
    void setIntValue(const std::string& key, int value);

    /**
     * @brief 设置浮点数类型配置项
     * @param key 配置项键名
     * @param value 配置项值
     */
    void setDoubleValue(const std::string& key, double value);

    /**
     * @brief 设置布尔类型配置项
     * @param key 配置项键名
     * @param value 配置项值
     */
    void setBoolValue(const std::string& key, bool value);

    /**
     * @brief 获取字符串类型配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在）
     * @return 配置项值或默认值
     */
    std::string getValue(const std::string& key, const std::string& defaultValue = "") const;

    /**
     * @brief 获取整数类型配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在）
     * @return 配置项值或默认值
     */
    int getIntValue(const std::string& key, int defaultValue = 0) const;

    /**
     * @brief 获取浮点数类型配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在）
     * @return 配置项值或默认值
     */
    double getDoubleValue(const std::string& key, double defaultValue = 0.0) const;

    /**
     * @brief 获取布尔类型配置项
     * @param key 配置项键名
     * @param defaultValue 默认值（如果配置项不存在）
     * @return 配置项值或默认值
     */
    bool getBoolValue(const std::string& key, bool defaultValue = false) const;

    /**
     * @brief 检查配置项是否存在
     * @param key 配置项键名
     * @return 配置项是否存在
     */
    bool hasKey(const std::string& key) const;

    /**
     * @brief 删除配置项
     * @param key 配置项键名
     * @return 是否删除成功
     */
    bool removeKey(const std::string& key);

    /**
     * @brief 清空所有配置项
     */
    void clearAll();

    /**
     * @brief 注册配置变更监听器
     * @param key 配置项键名
     * @param listener 监听器函数
     * @return 监听器ID
     */
    int registerConfigChangeListener(const std::string& key, ConfigChangeListener listener);

    /**
     * @brief 注销配置变更监听器
     * @param listenerId 监听器ID
     * @return 是否注销成功
     */
    bool unregisterConfigChangeListener(int listenerId);

private:
    // 私有构造函数，防止外部实例化
    ConfigManager();

    // 私有析构函数
    ~ConfigManager();

    // 禁止复制构造函数和赋值操作符
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

    // 确保配置已初始化
    void ensureInitialized();
    
    // 安全的ensureInitialized版本，适用于const方法
    void ensureInitializedSafe() const;

    // 配置存储
    std::unordered_map<std::string, Any> m_configValues;
    
    // 线程安全锁
    mutable std::mutex m_mutex;

    // 配置变更监听器
    struct Listener {
        std::string key;
        std::function<void(const std::string&, const Any&)> callback;
    };
    std::unordered_map<int, Listener> m_listeners;
    int m_nextListenerId = 1;
    
    // 初始化标记
    bool m_initialized;
    
    // 通知配置变更
    void notifyConfigChanged(const std::string& key, const Any& value);
};

#endif // CONFIGMANAGER_H