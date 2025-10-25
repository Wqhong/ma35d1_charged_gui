#ifndef EVENTBUS_H
#define EVENTBUS_H

#include <QObject>
#include <QMap>
#include <QList>
#include <QMutex>
#include <QMetaType>
#include <QVariant>
#include <QDebug>
#include <functional>
#include <typeindex>
#include <chrono>
#include <memory>
#include <atomic>
#include "EventFilter.h"

// 事件基类
class Event : public IEvent {
    Q_GADGET
public:
    virtual ~Event() = default;
    
    // 构造函数
    Event(EventPriority priority = EventPriority::NORMAL) : m_priority(priority) {}
    
    // 获取事件类型ID
    std::type_index getEventType() const override {
        return typeid(*this);
    }
    
    // 获取事件名称
    std::string getEventName() const override {
        return getTypeName();
    }
    
    // 获取事件时间戳（毫秒）
    uint64_t getTimestamp() const override {
        auto duration = m_timestamp.time_since_epoch();
        return std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
    }
    
    // 设置事件源
    void setSource(const void* source) override {
        m_source = source;
    }
    
    // 获取事件源
    const void* getSource() const override {
        return m_source;
    }
    
    // 获取事件优先级
    EventPriority getPriority() const override {
        return m_priority;
    }
    
    // 设置事件优先级
    void setPriority(EventPriority priority) override {
        m_priority = priority;
    }
    
    // 检查事件是否已被取消
    bool isCanceled() const override {
        return m_isCanceled;
    }
    
    // 取消事件
    void cancel() override {
        m_isCanceled = true;
    }
    
    // 获取事件类型名称
    virtual std::string getTypeName() const {
        return typeid(*this).name();
    }
    
private:
    // 事件创建时的时间戳
    std::chrono::system_clock::time_point m_timestamp = std::chrono::system_clock::now();
    // 事件源
    const void* m_source = nullptr;
    // 事件优先级
    EventPriority m_priority = EventPriority::NORMAL;
    // 事件取消状态
    bool m_isCanceled = false;
};

// 为Event类注册元类型
Q_DECLARE_METATYPE(std::shared_ptr<Event>)

// 事件总线类 - 实现组件间低耦合通信
class EventBus : public QObject {
    Q_OBJECT

public:
    // 获取单例实例 - 线程安全实现
    static EventBus* instance();
    
    // 销毁单例实例
    static void destroyInstance();
    
    // 注册事件监听器（返回订阅ID）
    template<typename EventType>
    uint64_t subscribe(std::function<void(const EventType&)> listener);
    
    // 带过滤器的订阅方法
    template<typename EventType>
    uint64_t subscribe(std::function<void(const EventType&)> listener, std::shared_ptr<EventFilter> filter);
    
    // 带资源管理的subscribe重载版本
    template<typename EventType>
    uint64_t subscribe(std::function<void(const EventType&)> listener, QObject* receiver, void* resourceData, std::function<void(void*)> cleanupFunc);
    
    // 带资源管理和过滤器的subscribe重载版本
    template<typename EventType>
    uint64_t subscribe(std::function<void(const EventType&)> listener, QObject* receiver, void* resourceData, 
                       std::function<void(void*)> cleanupFunc, std::shared_ptr<EventFilter> filter);
    
    // 对象级别注册（支持自动取消订阅）
    template<typename EventType, typename ReceiverType>
    uint64_t subscribe(ReceiverType* receiver, void (ReceiverType::*method)(const EventType&));
    
    // 对象级别注册（带过滤器）
    template<typename EventType, typename ReceiverType>
    uint64_t subscribe(ReceiverType* receiver, void (ReceiverType::*method)(const EventType&), std::shared_ptr<EventFilter> filter);
    
    // 发布事件
    template<typename EventType>
    void publish(const EventType& event);
    
    // 在主线程中发布事件（适用于UI更新）
    template<typename EventType>
    void publishOnMainThread(const EventType& event);
    
    // 取消订阅（通过订阅ID）
    void unsubscribe(uint64_t subscriptionId);
    
    // 取消指定对象的所有订阅并返回移除数量
    size_t unsubscribeAll(QObject* object);

    // 取消对象的所有订阅（兼容旧版本）
    void unsubscribeAllForObject(QObject* object);
    
    // 取消特定类型的所有订阅
    template<typename EventType>
    void unsubscribeAllForType();
    
    // 取消所有订阅
    void unsubscribeAll();
    
    // 获取订阅数量
    template<typename EventType>
    int getSubscriptionCount();
    
    // 检查订阅ID是否有效
    bool isValidSubscription(uint64_t subscriptionId) const;
    
    // 清空过期订阅（弱引用）
    void cleanExpiredSubscriptions();
    
    // 检查事件总线是否为空
    bool isEmpty() const;
    
    // 获取当前总订阅数
    size_t getTotalSubscriptionCount() const;

private slots:
    // 内部槽函数，用于在主线程中处理事件
    void handleEventInMainThread(const QVariant& eventVariant, const QString& eventTypeName);

private:
    // 私有构造函数（单例模式）
    EventBus(QObject *parent = nullptr);
    
    // 私有析构函数
    ~EventBus();
    
    // 订阅信息结构
    struct Subscription {
        uint64_t id;
        void* listenerData; // 存储监听器数据的指针
        void (*listenerFunc)(void*, const QVariant&); // 函数指针用于调用监听器
        std::function<void(void*)> cleanupFunc; // 清理函数，用于释放listenerData
        QObject* receiver; // 可选，用于对象级别订阅管理
        std::shared_ptr<EventFilter> filter; // 事件过滤器，可为nullptr
        
        // 默认构造函数，供QVector使用
        Subscription() : id(0), listenerData(nullptr), listenerFunc(nullptr), receiver(nullptr) {}
        
        // 参数化构造函数
        Subscription(uint64_t id, void* data, void (*func)(void*, const QVariant&), 
                    std::function<void(void*)> cleanup = nullptr, QObject* receiver = nullptr, 
                    std::shared_ptr<EventFilter> filter = nullptr)
            : id(id), listenerData(data), listenerFunc(func), cleanupFunc(cleanup), receiver(receiver), filter(filter) {}
        
        // 检查订阅是否过期
        bool isExpired() const {
            return receiver && !receiver->thread();
        }
    };
    
    // 事件监听器映射
    QMap<std::type_index, QList<Subscription>> m_listeners;
    
    // 互斥锁，保证线程安全
    mutable QMutex m_mutex;
    
    // 单例实例
    static std::atomic<EventBus*> m_instance;
    
    // 全局锁（用于单例创建）
    static QMutex m_instanceMutex;
    
    // 订阅ID计数器 - 使用原子操作确保线程安全
    std::atomic<uint64_t> m_nextSubscriptionId;
    
    // 辅助方法：添加监听器到特定事件类型
    template<typename EventType>
    uint64_t addListener(void* listenerData, void (*listenerFunc)(void*, const QVariant&), QObject* receiver = nullptr, 
                         std::shared_ptr<EventFilter> filter = nullptr);
    
    // 辅助方法：带清理函数的监听器添加
    template<typename EventType>
    uint64_t addListener(void* listenerData, void (*listenerFunc)(void*, const QVariant&), 
                         QObject* receiver, std::function<void(void*)> cleanupFunc, 
                         std::shared_ptr<EventFilter> filter = nullptr);

    // 辅助方法：分发事件到所有监听器
    template<typename EventType>
    void dispatchEvent(const EventType& event);
    
    // 验证对象是否有效（线程安全检查）
    bool isObjectValid(const QObject* obj) const;
};


// 辅助方法实现

template<typename EventType>
uint64_t EventBus::addListener(void* listenerData, void (*listenerFunc)(void*, const QVariant&), QObject* receiver, 
                             std::function<void(void*)> cleanupFunc, std::shared_ptr<EventFilter> filter) {
    QMutexLocker locker(&m_mutex);
    
    // 生成唯一的订阅ID
    uint64_t subscriptionId = m_nextSubscriptionId++;
    
    // 添加订阅
    m_listeners[typeid(EventType)].append(Subscription(subscriptionId, listenerData, listenerFunc, cleanupFunc, receiver, filter));
    
    return subscriptionId;
}

// 不带清理函数的重载版本（向后兼容）
template<typename EventType>
uint64_t EventBus::addListener(void* listenerData, void (*listenerFunc)(void*, const QVariant&), QObject* receiver, 
                             std::shared_ptr<EventFilter> filter) {
    return addListener<EventType>(listenerData, listenerFunc, receiver, std::function<void(void*)>(), filter);
}

template<typename EventType>
void EventBus::dispatchEvent(const EventType& event) {
    QMutexLocker locker(&m_mutex);
    
    // 检查是否有该类型的监听器
    auto it = m_listeners.find(typeid(EventType));
    if (it == m_listeners.end()) {
        return; // 没有监听器，直接返回
    }
    
    // 复制监听器列表以避免回调时的锁争用
    QList<Subscription> listenersCopy = it.value();
    
    locker.unlock(); // 解锁以允许回调中进行其他操作
    
    // 将事件转换为QVariant一次
    QVariant eventVariant = QVariant::fromValue(event);
    
    // 分发事件到所有监听器
    for (const auto& subscription : listenersCopy) {
        // 如果有过滤器，检查事件是否应该被处理
        if (subscription.filter && !subscription.filter->shouldProcess(event)) {
            continue; // 跳过不符合过滤条件的事件
        }
        
        subscription.listenerFunc(subscription.listenerData, eventVariant);
    }
}

// 模板方法实现

// 注册事件监听器（返回订阅ID）
template<typename EventType>
uint64_t EventBus::subscribe(std::function<void(const EventType&)> listener) {
    return subscribe<EventType>(listener, nullptr, nullptr, nullptr, nullptr);
}

// 带过滤器的订阅方法
template<typename EventType>
uint64_t EventBus::subscribe(std::function<void(const EventType&)> listener, std::shared_ptr<EventFilter> filter) {
    return subscribe<EventType>(listener, nullptr, nullptr, nullptr, filter);
}

// 带资源管理的subscribe重载版本
template<typename EventType>
uint64_t EventBus::subscribe(std::function<void(const EventType&)> listener, QObject* receiver, void* resourceData, std::function<void(void*)> cleanupFunc) {
    return subscribe<EventType>(listener, receiver, resourceData, cleanupFunc, nullptr);
}

// 带过滤器的subscribe重载版本
template<typename EventType>
uint64_t EventBus::subscribe(std::function<void(const EventType&)> listener, QObject* receiver, void* resourceData, 
                            std::function<void(void*)> cleanupFunc, std::shared_ptr<EventFilter> filter) {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    
    if (!listener) {
        qWarning() << "EventBus::subscribe: Listener is nullptr";
        return 0; // 返回无效的订阅ID
    }
    
    // 创建一个结构体来存储所有需要的数据
    struct SubscriptionData {
        std::function<void(const EventType&)>* listenerCopy;
        void* resourceData;
        std::function<void(void*)> cleanupFunc;
    };
    
    // 创建监听器和数据的副本
    std::function<void(const EventType&)>* listenerCopy = new std::function<void(const EventType&)>(listener);
    SubscriptionData* subscriptionData = new SubscriptionData{listenerCopy, resourceData, cleanupFunc};
    
    // 定义监听器函数
    auto listenerFunc = [](void* data, const QVariant& eventVariant) {
        SubscriptionData* subscriptionData = static_cast<SubscriptionData*>(data);
        std::function<void(const EventType&)>* listenerPtr = subscriptionData->listenerCopy;
        if (listenerPtr && eventVariant.canConvert<EventType>()) {
            try {
                (*listenerPtr)(eventVariant.value<EventType>());
            } catch (const std::exception& e) {
                // 捕获并记录异常，确保事件分发不中断
                qWarning() << "Exception in event listener:" << e.what();
            } catch (...) {
                qWarning() << "Unknown exception in event listener";
            }
        }
    };
    
    // 定义无捕获的清理函数
    auto combinedCleanup = [](void* data) {
        if (data) {
            SubscriptionData* subscriptionData = static_cast<SubscriptionData*>(data);
            // 清理用户资源
            if (subscriptionData->resourceData && subscriptionData->cleanupFunc) {
                subscriptionData->cleanupFunc(subscriptionData->resourceData);
            }
            // 清理监听器
            delete subscriptionData->listenerCopy;
            // 清理数据结构
            delete subscriptionData;
        }
    };
    
    return addListener<EventType>(subscriptionData, listenerFunc, receiver, combinedCleanup, filter);
}

// 对象级别注册（支持自动取消订阅）
template<typename EventType, typename ReceiverType>
uint64_t EventBus::subscribe(ReceiverType* receiver, void (ReceiverType::*method)(const EventType&)) {
    return subscribe<EventType, ReceiverType>(receiver, method, nullptr);
}

// 带过滤器的对象级别注册
template<typename EventType, typename ReceiverType>
uint64_t EventBus::subscribe(ReceiverType* receiver, void (ReceiverType::*method)(const EventType&), std::shared_ptr<EventFilter> filter) {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    static_assert(std::is_base_of<QObject, ReceiverType>::value, "ReceiverType must inherit from QObject");
    
    if (!receiver) {
        qWarning() << "EventBus::subscribe: Receiver is nullptr";
        return 0; // 返回无效的订阅ID
    }
    
    // 创建一个结构体来存储接收器和方法
    struct ObjectMethodPair {
        ReceiverType* receiver;
        void (ReceiverType::*method)(const EventType&);
    };
    
    ObjectMethodPair* pair = new ObjectMethodPair{receiver, method};
    
    // 定义监听器函数
    auto listenerFunc = [](void* data, const QVariant& eventVariant) {
        ObjectMethodPair* pair = static_cast<ObjectMethodPair*>(data);
        if (pair && pair->receiver && eventVariant.canConvert<EventType>()) {
            try {
                EventType event = eventVariant.value<EventType>();
                // 检查对象是否仍然有效
                if (pair->receiver->thread()) {
                    (pair->receiver->*(pair->method))(event);
                }
            } catch (const std::exception& e) {
                qWarning() << "Exception in object event listener:" << e.what();
            } catch (...) {
                qWarning() << "Unknown exception in object event listener";
            }
        }
    };
    
    // 定义清理函数
    auto cleanupFunc = [](void* data) {
        if (data) {
            delete static_cast<ObjectMethodPair*>(data);
        }
    };
    
    return addListener<EventType>(pair, listenerFunc, receiver, cleanupFunc, filter);
}

// 发布事件
template<typename EventType>
void EventBus::publish(const EventType& event) {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    
    dispatchEvent<EventType>(event);
}

// 在主线程中发布事件（适用于UI更新）
template<typename EventType>
void EventBus::publishOnMainThread(const EventType& event) {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    
    // 将事件转换为QVariant并通过信号槽机制在主线程中处理
    QVariant eventVariant = QVariant::fromValue(event);
    QString eventTypeName = QString::fromStdString(typeid(EventType).name());
    
    QMetaObject::invokeMethod(
        this, 
        "handleEventInMainThread",
        Qt::QueuedConnection,
        Q_ARG(QVariant, eventVariant),
        Q_ARG(QString, eventTypeName)
    );
}

// 取消特定类型的所有订阅
template<typename EventType>
void EventBus::unsubscribeAllForType() {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    
    QMutexLocker locker(&m_mutex);
    m_listeners.remove(typeid(EventType));
}

// 获取订阅数量
template<typename EventType>
int EventBus::getSubscriptionCount() {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    
    QMutexLocker locker(&m_mutex);
    auto it = m_listeners.find(typeid(EventType));
    if (it == m_listeners.end()) {
        return 0;
    }
    
    return it.value().size();
}

// 宏定义，简化事件发布和订阅
#define EVENT_BUS EventBus::instance()
#define SUBSCRIBE(EventType, listener) EVENT_BUS->subscribe<EventType>(listener)
#define PUBLISH(EventType, event) EVENT_BUS->publish<EventType>(event)
#define PUBLISH_ON_MAIN_THREAD(EventType, event) EVENT_BUS->publishOnMainThread<EventType>(event)

// 注册自定义类型到Qt元类型系统
#define declare_meta_type(T) Q_DECLARE_METATYPE(T)

#endif // EVENTBUS_H