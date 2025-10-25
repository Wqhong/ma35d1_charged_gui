#ifndef IEVENT_H
#define IEVENT_H

#include <string>
#include <memory>
#include <typeindex>
#include <QVariant>

/**
 * @brief 事件优先级枚举
 */
enum class EventPriority {
    LOW = 0,      // 低优先级事件
    NORMAL = 1,   // 普通优先级事件
    HIGH = 2,     // 高优先级事件
    CRITICAL = 3  // 关键优先级事件
};

/**
 * @brief 事件基类
 * 
 * 定义事件系统的基础接口，所有具体事件类型都应该继承自这个类
 */
class IEvent {
public:
    virtual ~IEvent() = default;

    /**
     * @brief 获取事件类型ID
     * @return 事件类型ID
     */
    virtual std::type_index getEventType() const = 0;

    /**
     * @brief 获取事件名称
     * @return 事件名称
     */
    virtual std::string getEventName() const = 0;

    /**
     * @brief 获取事件时间戳
     * @return 事件时间戳（毫秒）
     */
    virtual uint64_t getTimestamp() const = 0;

    /**
     * @brief 设置事件源
     * @param source 事件源对象
     */
    virtual void setSource(const void* source) = 0;

    /**
     * @brief 获取事件源
     * @return 事件源对象
     */
    virtual const void* getSource() const = 0;

    /**
     * @brief 获取事件优先级
     * @return 事件优先级
     */
    virtual EventPriority getPriority() const = 0;

    /**
     * @brief 设置事件优先级
     * @param priority 事件优先级
     */
    virtual void setPriority(EventPriority priority) = 0;

    /**
     * @brief 检查事件是否已被取消
     * @return 事件是否已被取消
     */
    virtual bool isCanceled() const = 0;

    /**
     * @brief 取消事件
     */
    virtual void cancel() = 0;
};

#endif // IEVENT_H