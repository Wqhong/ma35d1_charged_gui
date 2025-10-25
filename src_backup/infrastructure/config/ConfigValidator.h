#ifndef CONFIGVALIDATOR_H
#define CONFIGVALIDATOR_H

#include <string>
#include <memory>

/**
 * @brief 配置验证器接口
 * 
 * 定义配置验证器的抽象接口，用于验证配置项的有效性
 */
class ConfigValidator {
public:
    /**
     * @brief 虚析构函数
     */
    virtual ~ConfigValidator() = default;
    
    /**
     * @brief 验证配置项
     * @param key 配置项键名
     * @param value 配置项值
     * @return 配置项是否有效
     */
    virtual bool validate(const std::string& key, const std::string& value) = 0;
    
    /**
     * @brief 获取验证失败的错误信息
     * @return 错误信息
     */
    virtual std::string getErrorMessage() const = 0;
};

/**
 * @brief 范围验证器
 * 
 * 验证数值是否在指定范围内的验证器
 */
template <typename T>
class RangeValidator : public ConfigValidator {
private:
    // 最小值
    T m_minValue;
    // 最大值
    T m_maxValue;
    // 键名
    std::string m_keyName;
    // 最后一次错误信息
    std::string m_lastError;
    
public:
    /**
     * @brief 构造函数
     * @param minValue 最小值
     * @param maxValue 最大值
     */
    RangeValidator(T minValue, T maxValue);
    
    /**
     * @brief 构造函数
     * @param minValue 最小值
     * @param maxValue 最大值
     * @param keyName 键名
     */
    RangeValidator(T minValue, T maxValue, const std::string& keyName);
    
    /**
     * @brief 验证配置项
     * @param key 配置项键名
     * @param value 配置项值
     * @return 配置项是否有效
     */
    bool validate(const std::string& key, const std::string& value) override;
    
    /**
     * @brief 获取验证失败的错误信息
     * @return 错误信息
     */
    std::string getErrorMessage() const override;
};

/**
 * @brief 正则表达式验证器
 * 
 * 使用正则表达式验证配置项的验证器
 */
class RegexValidator : public ConfigValidator {
private:
    // 正则表达式模式字符串
    std::string m_regexPattern;
    // 键名
    std::string m_keyName;
    // 最后一次错误信息
    std::string m_lastError;
    
public:
    /**
     * @brief 构造函数
     * @param regexPattern 正则表达式模式
     */
    RegexValidator(const std::string& regexPattern);
    
    /**
     * @brief 构造函数
     * @param regexPattern 正则表达式模式
     * @param keyName 键名
     */
    RegexValidator(const std::string& regexPattern, const std::string& keyName);
    
    /**
     * @brief 验证配置项
     * @param key 配置项键名
     * @param value 配置项值
     * @return 配置项是否有效
     */
    bool validate(const std::string& key, const std::string& value) override;
    
    /**
     * @brief 获取验证失败的错误信息
     * @return 错误信息
     */
    std::string getErrorMessage() const override;
};

#endif // CONFIGVALIDATOR_H