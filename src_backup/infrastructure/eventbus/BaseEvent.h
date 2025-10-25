#ifndef BASEEVENT_H
#define BASEEVENT_H

#include "IEvent.h"
#include <chrono>
#include <QVariant>

/**
 * @brief 基础事件实现类
 * 
 * 实现IEvent接口的基础事件类，提供事件的基本功能
 * 所有具体事件类型都可以继承自这个类
 */
class BaseEvent : public IEvent {
public:
    /**
     * @brief 构造函数
     * @param eventName 事件名称
     * @param priority 事件优先级，默认为NORMAL
     */
    explicit BaseEvent(const std::string& eventName = "BaseEvent", 
                      EventPriority priority = EventPriority::NORMAL);
    
    /**
     * @brief 析构函数
     */
    ~BaseEvent() override;

    /**
     * @brief 获取事件类型ID
     * @return 事件类型ID
     */
    std::type_index getEventType() const override;

    /**
     * @brief 获取事件名称
     * @return 事件名称
     */
    std::string getEventName() const override;

    /**
     * @brief 获取事件时间戳
     * @return 事件时间戳（毫秒）
     */
    uint64_t getTimestamp() const override;

    /**
     * @brief 设置事件源
     * @param source 事件源对象
     */
    void setSource(const void* source) override;

    /**
     * @brief 获取事件源
     * @return 事件源对象
     */
    const void* getSource() const override;

    /**
     * @brief 获取事件优先级
     * @return 事件优先级
     */
    EventPriority getPriority() const override;

    /**
     * @brief 设置事件优先级
     * @param priority 事件优先级
     */
    void setPriority(EventPriority priority) override;

    /**
     * @brief 检查事件是否已被取消
     * @return 事件是否已被取消
     */
    bool isCanceled() const override;

    /**
     * @brief 取消事件
     */
    void cancel() override;

    /**
     * @brief 设置事件数据
     * @tparam T 数据类型
     * @param key 数据键
     * @param value 数据值
     */
    template<typename T>
    void setData(const std::string& key, const T& value) {
        m_data[key] = QVariant::fromValue(value);
    }

    /**
     * @brief 获取事件数据
     * @tparam T 数据类型
     * @param key 数据键
     * @param defaultValue 默认值（如果数据不存在时返回）
     * @return 事件数据
     */
    template<typename T>
    T getData(const std::string& key, const T& defaultValue = T()) const {
        auto it = m_data.find(key);
        if (it != m_data.end() && it->second.canConvert<T>()) {
            return it->second.value<T>();
        }
        return defaultValue;
    }

    /**
     * @brief 检查事件是否包含指定的数据
     * @param key 数据键
     * @return 是否包含指定的数据
     */
    bool hasData(const std::string& key) const;

    /**
     * @brief 清除指定的事件数据
     * @param key 数据键
     */
    void clearData(const std::string& key);

    /**
     * @brief 清除所有事件数据
     */
    void clearAllData();

protected:
    // 事件名称
    std::string m_eventName;
    // 事件时间戳（毫秒）
    uint64_t m_timestamp;
    // 事件源
    const void* m_source;
    // 是否取消事件
    bool m_isCanceled;
    // 事件优先级
    EventPriority m_priority;
    // 事件数据（使用QVariant存储不同类型的数据）
    std::unordered_map<std::string, QVariant> m_data;
};

#endif // BASEEVENT_H