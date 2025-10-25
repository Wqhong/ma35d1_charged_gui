#include "ConfigValidator.h"
#include <regex>
#include <sstream>
#include <stdexcept>

// RangeValidator构造函数
template <typename T>
RangeValidator<T>::RangeValidator(T minValue, T maxValue) : 
    m_minValue(minValue), 
    m_maxValue(maxValue),
    m_lastError("") {
}

// RangeValidator构造函数（带键名）
template <typename T>
RangeValidator<T>::RangeValidator(T minValue, T maxValue, const std::string& keyName) : 
    m_minValue(minValue), 
    m_maxValue(maxValue),
    m_keyName(keyName),
    m_lastError("") {
}

// RangeValidator validate方法
template <typename T>
bool RangeValidator<T>::validate(const std::string& key, const std::string& value) {
    // 如果指定了键名，只验证特定的键
    if (!m_keyName.empty() && key != m_keyName) {
        return true; // 不验证此键
    }
    
    try {
        // 尝试将字符串转换为目标类型
        std::istringstream iss(value);
        T numValue;
        if (!(iss >> numValue)) {
            m_lastError = "Invalid number format for key: " + key;
            return false;
        }
        
        // 检查是否在范围内
        if (numValue < m_minValue || numValue > m_maxValue) {
            m_lastError = "Value " + value + " for key " + key + " is out of range [" + 
                         std::to_string(m_minValue) + ", " + std::to_string(m_maxValue) + "]";
            return false;
        }
        
        return true;
    } catch (const std::exception& e) {
        m_lastError = "Exception validating value for key " + key + ": " + e.what();
        return false;
    }
}

// RangeValidator getErrorMessage方法
template <typename T>
std::string RangeValidator<T>::getErrorMessage() const {
    return m_lastError;
}

// RegexValidator构造函数
RegexValidator::RegexValidator(const std::string& regexPattern) : 
    m_regexPattern(regexPattern),
    m_lastError("") {
}

// RegexValidator构造函数（带键名）
RegexValidator::RegexValidator(const std::string& regexPattern, const std::string& keyName) : 
    m_regexPattern(regexPattern),
    m_keyName(keyName),
    m_lastError("") {
}

// RegexValidator validate方法
bool RegexValidator::validate(const std::string& key, const std::string& value) {
    // 如果指定了键名，只验证特定的键
    if (!m_keyName.empty() && key != m_keyName) {
        return true; // 不验证此键
    }
    
    try {
        if (!std::regex_match(value, std::regex(m_regexPattern))) {
            m_lastError = "Value " + value + " for key " + key + " does not match pattern";
            return false;
        }
        return true;
    } catch (const std::exception& e) {
        m_lastError = "Exception validating value for key " + key + ": " + e.what();
        return false;
    }
}

// RegexValidator getErrorMessage方法
std::string RegexValidator::getErrorMessage() const {
    return m_lastError;
}

// 显式实例化常用类型
template class RangeValidator<int>;
template class RangeValidator<long>;
template class RangeValidator<long long>;
template class RangeValidator<float>;
template class RangeValidator<double>;