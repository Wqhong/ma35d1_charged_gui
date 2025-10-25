#ifndef IEVENTBUS_H
#define IEVENTBUS_H

#include <string>
#include <functional>
#include <memory>
#include <vector>
#include <typeindex>
#include "IEvent.h"
#include "EventFilter.h"

// 订阅ID类型定义
typedef size_t SubscriptionId;

// 订阅回调函数类型
template<typename EventType>
using EventHandler = std::function<void(const EventType&)>;

// 通用回调函数类型（用于内部存储）
using GenericEventHandler = std::function<void(const IEvent&)>;

/**
 * @brief 事件总线接口
 * 
 * 定义事件总线系统的抽象接口，提供事件的订阅、发布和管理功能
 */
class IEventBus {
public:
    virtual ~IEventBus() = default;

    /**
     * @brief 订阅特定类型的事件
     * @tparam EventType 事件类型
     * @param handler 事件处理函数
     * @return 订阅ID，用于取消订阅
     */
    template<typename EventType>
    SubscriptionId subscribe(EventHandler<EventType> handler, const void* source = nullptr) {
        return subscribe(handler, source, nullptr);
    }

    /**
     * @brief 订阅特定类型的事件（带过滤器）
     * @tparam EventType 事件类型
     * @param handler 事件处理函数
     * @param source 源对象指针
     * @param filter 事件过滤器，可为nullptr
     * @return 订阅ID，用于取消订阅
     */
    template<typename EventType>
    SubscriptionId subscribe(EventHandler<EventType> handler, const void* source, std::shared_ptr<EventFilter> filter) {
        // 包装特定类型的处理函数为通用处理函数
        auto genericHandler = [handler](const IEvent& event) {
            try {
                const EventType& specificEvent = dynamic_cast<const EventType&>(event);
                handler(specificEvent);
            } catch (const std::bad_cast&) {
                // 类型转换失败，忽略这个事件
            }
        };
        
        // 调用通用订阅方法
        return subscribeImpl(typeid(EventType), genericHandler, source, filter);
    }

    /**
     * @brief 订阅特定类型的事件，并与特定对象关联
     * @tparam EventType 事件类型
     * @tparam ClassType 对象类型
     * @param object 对象指针
     * @param memberFunction 成员函数指针
     * @return 订阅ID，用于取消订阅
     */
    template<typename EventType, typename ClassType>
    SubscriptionId subscribe(ClassType* object, void (ClassType::*memberFunction)(const EventType&)) {
        // 创建一个绑定到对象的处理函数
        auto handler = [object, memberFunction](const EventType& event) {
            (object->*memberFunction)(event);
        };
        
        // 调用通用订阅方法，并传递对象指针作为source
        return subscribe(handler, object, nullptr);
    }

    /**
     * @brief 订阅特定类型的事件，与特定对象关联并使用过滤器
     * @tparam EventType 事件类型
     * @tparam ClassType 对象类型
     * @param object 对象指针
     * @param memberFunction 成员函数指针
     * @param filter 事件过滤器
     * @return 订阅ID，用于取消订阅
     */
    template<typename EventType, typename ClassType>
    SubscriptionId subscribe(ClassType* object, void (ClassType::*memberFunction)(const EventType&), std::shared_ptr<EventFilter> filter) {
        // 创建一个绑定到对象的处理函数
        auto handler = [object, memberFunction](const EventType& event) {
            (object->*memberFunction)(event);
        };
        
        // 调用通用订阅方法，并传递对象指针作为source和过滤器
        return subscribe(handler, object, filter);
    }

    /**
     * @brief 取消特定ID的订阅
     * @param id 订阅ID
     * @return 是否取消成功
     */
    virtual bool unsubscribe(SubscriptionId id) = 0;

    /**
     * @brief 取消与特定对象关联的所有订阅
     * @param object 对象指针
     * @return 取消的订阅数量
     */
    virtual size_t unsubscribeAll(const void* object) = 0;

    /**
     * @brief 取消特定类型事件的所有订阅
     * @tparam EventType 事件类型
     * @return 取消的订阅数量
     */
    template<typename EventType>
    size_t unsubscribeAll() {
        return unsubscribeAllImpl(typeid(EventType));
    }

    /**
     * @brief 发布事件
     * @tparam EventType 事件类型
     * @param event 事件对象
     * @return 有多少个订阅者收到了事件
     */
    template<typename EventType>
    size_t publish(const EventType& event) {
        // 确保EventType继承自IEvent
        static_assert(std::is_base_of<IEvent, EventType>::value, 
                      "EventType must inherit from IEvent");
        
        // 调用通用发布方法
        return publishImpl(event);
    }

    /**
     * @brief 在主线程中发布事件（适用于GUI应用程序）
     * @tparam EventType 事件类型
     * @param event 事件对象
     * @return 是否成功发布到主线程
     */
    template<typename EventType>
    bool publishOnMainThread(const EventType& event) {
        // 确保EventType继承自IEvent
        static_assert(std::is_base_of<IEvent, EventType>::value, 
                      "EventType must inherit from IEvent");
        
        // 调用通用主线程发布方法
        return publishOnMainThreadImpl(event);
    }

    /**
     * @brief 清理过期的订阅
     * @return 清理的订阅数量
     */
    virtual size_t cleanupExpiredSubscriptions() = 0;

    /**
     * @brief 获取当前的订阅数量
     * @return 订阅数量
     */
    virtual size_t getSubscriptionCount() const = 0;

    /**
     * @brief 获取特定类型事件的订阅数量
     * @tparam EventType 事件类型
     * @return 订阅数量
     */
    template<typename EventType>
    size_t getSubscriptionCount() const {
        return getSubscriptionCountImpl(typeid(EventType));
    }

protected:
    // 实现订阅的纯虚函数
    virtual SubscriptionId subscribeImpl(const std::type_index& eventType, GenericEventHandler handler, const void* source = nullptr, std::shared_ptr<EventFilter> filter = nullptr) = 0;
    // 实现取消特定类型所有订阅的纯虚函数
    virtual size_t unsubscribeAllImpl(const std::type_index& eventType) = 0;
    // 实现发布事件的纯虚函数
    virtual size_t publishImpl(const IEvent& event) = 0;
    // 实现在主线程发布事件的纯虚函数
    virtual bool publishOnMainThreadImpl(const IEvent& event) = 0;
    // 实现获取特定类型事件订阅数量的纯虚函数
    virtual size_t getSubscriptionCountImpl(const std::type_index& eventType) const = 0;
};

#endif // IEVENTBUS_H