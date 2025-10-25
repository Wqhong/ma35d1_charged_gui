#ifndef CONFIGSOURCE_H
#define CONFIGSOURCE_H

#include <string>
#include <map>
#include <memory>

/**
 * @brief 配置源接口
 * 
 * 定义配置源的抽象接口，支持从不同来源加载配置数据
 */
class ConfigSource {
public:
    /**
     * @brief 虚析构函数
     */
    virtual ~ConfigSource() = default;
    
    /**
     * @brief 从配置源加载配置
     * @param configMap 用于存储加载的配置数据的映射表
     * @return 是否加载成功
     */
    virtual bool loadConfig(std::map<std::string, std::string>& configMap) = 0;
    
    /**
     * @brief 检查配置是否发生变化
     * @return 配置是否发生变化
     */
    virtual bool isConfigChanged() const = 0;
};

/**
 * @brief 文件配置源
 * 
 * 从文件加载配置数据的实现
 */
class FileConfigSource : public ConfigSource {
public:
    /**
     * @brief 构造函数
     * @param filePath 配置文件路径
     */
    explicit FileConfigSource(const std::string& filePath);
    
    /**
     * @brief 从文件加载配置
     * @param configMap 用于存储加载的配置数据的映射表
     * @return 是否加载成功
     */
    bool loadConfig(std::map<std::string, std::string>& configMap) override;
    
    /**
     * @brief 检查配置文件是否发生变化
     * @return 配置文件是否发生变化
     */
    bool isConfigChanged() const override;
    
    /**
     * @brief 获取配置文件路径
     * @return 配置文件路径
     */
    std::string getFilePath() const;
    
    /**
     * @brief 设置配置文件路径
     * @param filePath 配置文件路径
     */
    void setFilePath(const std::string& filePath);
    
private:
    // 配置文件路径
    std::string m_filePath;
    // 上次修改时间
    time_t m_lastModifiedTime;
};

#endif // CONFIGSOURCE_H