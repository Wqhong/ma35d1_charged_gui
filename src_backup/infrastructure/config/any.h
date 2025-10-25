#ifndef ANY_H
#define ANY_H

#include <typeinfo>
#include <memory>
#include <string>

/**
 * @brief Any类型 - 用于存储任意类型的值
 * 
 * 这是一个简化版本的Any类型，用于在配置管理中存储和传递不同类型的值
 */
class Any {
public:
    Any() : m_content(nullptr) {}
    
    template<typename T>
    Any(const T& value) : m_content(new Holder<T>(value)) {}
    
    Any(const Any& other) : m_content(other.m_content ? other.m_content->clone() : nullptr) {}
    
    Any(Any&& other) noexcept : m_content(other.m_content) {
        other.m_content = nullptr;
    }
    
    ~Any() {
        delete m_content;
    }
    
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
    
    bool empty() const {
        return m_content == nullptr;
    }
    
    const std::type_info& type() const {
        return m_content ? m_content->type() : typeid(void);
    }
    
    template<typename T>
    const T& cast() const {
        if (type() != typeid(T)) {
            throw std::bad_cast();
        }
        return static_cast<Holder<T>*>(m_content)->value;
    }
    
    // 转换为字符串的辅助方法
    std::string toString() const {
        return m_content ? m_content->toString() : "";
    }
    
private:
    // 基类接口
    class Placeholder {
    public:
        virtual ~Placeholder() = default;
        virtual Placeholder* clone() const = 0;
        virtual const std::type_info& type() const = 0;
        virtual std::string toString() const = 0;
    };
    
    // 具体类型持有者
    template<typename T>
    class Holder : public Placeholder {
    public:
        Holder(const T& value) : value(value) {}
        
        Placeholder* clone() const override {
            return new Holder(value);
        }
        
        const std::type_info& type() const override {
            return typeid(T);
        }
        
        std::string toString() const override {
            // 基本类型的字符串转换
            if (std::is_same<T, std::string>::value) {
                return value;
            } else if (std::is_arithmetic<T>::value) {
                return std::to_string(value);
            } else if (std::is_same<T, bool>::value) {
                return value ? "true" : "false";
            } else {
                return "[unsupported type]";
            }
        }
        
        T value;
    };
    
    Placeholder* m_content;
};

// 配置变更监听器类型定义
typedef std::function<void(const std::string&, const Any&)> ConfigChangeListener;

#endif // ANY_H