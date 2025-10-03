#ifndef EVENTBUS_H
#define EVENTBUS_H

#include <QObject>
#include <QMap>
#include <QList>
#include <QMutex>
#include <QMetaType>
#include <QVariant>
#include <functional>
#include <typeindex>
#include <chrono>

// 事件基类
class Event {
public:
    virtual ~Event() = default;
    
    // 获取事件时间戳
    std::chrono::system_clock::time_point getTimestamp() const {
        return m_timestamp;
    }
    
private:
    // 事件创建时的时间戳
    std::chrono::system_clock::time_point m_timestamp = std::chrono::system_clock::now();
};

// 事件总线类 - 实现组件间低耦合通信
class EventBus : public QObject {
    Q_OBJECT

public:
    // 获取单例实例
    static EventBus* instance();
    
    // 销毁单例实例
    static void destroyInstance();
    
    // 注册事件监听器（返回订阅ID）
    template<typename EventType>
    uint64_t subscribe(std::function<void(const EventType&)> listener);
    
    // 对象级别注册（支持自动取消订阅）
    template<typename EventType, typename ReceiverType>
    uint64_t subscribe(ReceiverType* receiver, void (ReceiverType::*method)(const EventType&));
    
    // 发布事件
    template<typename EventType>
    void publish(const EventType& event);
    
    // 在主线程中发布事件（适用于UI更新）
    template<typename EventType>
    void publishOnMainThread(const EventType& event);
    
    // 取消订阅（通过订阅ID）
    void unsubscribe(uint64_t subscriptionId);
    
    // 取消对象的所有订阅
    void unsubscribeAllForObject(QObject* object);
    
    // 取消特定类型的所有订阅
    template<typename EventType>
    void unsubscribeAllForType();
    
    // 取消所有订阅
    void unsubscribeAll();
    
    // 获取订阅数量
    template<typename EventType>
    int getSubscriptionCount();
    
    // 清空过期订阅（弱引用）
    void cleanExpiredSubscriptions();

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
        std::function<void(const QVariant&)> listener;
        QObject* receiver; // 可选，用于对象级别订阅管理
        
        // 构造函数
        Subscription(uint64_t id, std::function<void(const QVariant&)> listener, QObject* receiver = nullptr)
            : id(id), listener(std::move(listener)), receiver(receiver) {}
    };
    
    // 事件监听器映射
    QMap<std::type_index, QList<Subscription>> m_listeners;
    
    // 互斥锁，保证线程安全
    QMutex m_mutex;
    
    // 单例实例
    static EventBus* m_instance;
    
    // 全局锁（用于单例创建）
    static QMutex m_instanceMutex;
    
    // 订阅ID计数器
    uint64_t m_nextSubscriptionId;
};

// 模板方法实现

// 注册事件监听器（返回订阅ID）
template<typename EventType>
uint64_t EventBus::subscribe(std::function<void(const EventType&)> listener) {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    
    QMutexLocker locker(&m_mutex);
    
    // 生成唯一的订阅ID
    uint64_t subscriptionId = m_nextSubscriptionId++;
    
    // 将监听器转换为通用类型
    auto genericListener = [listener](const QVariant& eventVariant) {
        if (eventVariant.canConvert<EventType>()) {
            try {
                listener(eventVariant.value<EventType>());
            } catch (const std::exception& e) {
                // 捕获并记录异常，确保事件分发不中断
                qWarning() << "Exception in event listener:" << e.what();
            } catch (...) {
                qWarning() << "Unknown exception in event listener";
            }
        }
    };
    
    m_listeners[typeid(EventType)].append(Subscription(subscriptionId, genericListener));
    
    return subscriptionId;
}

// 对象级别注册（支持自动取消订阅）
template<typename EventType, typename ReceiverType>
uint64_t EventBus::subscribe(ReceiverType* receiver, void (ReceiverType::*method)(const EventType&)) {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    static_assert(std::is_base_of<QObject, ReceiverType>::value, "ReceiverType must inherit from QObject");
    
    if (!receiver) {
        qWarning() << "EventBus::subscribe: Receiver is nullptr";
        return 0; // 返回无效的订阅ID
    }
    
    // 创建绑定到对象的监听器
    auto listener = [receiver, method](const EventType& event) {
        // 检查对象是否仍然有效
        if (receiver->thread() && receiver->thread()->isRunning()) {
            (receiver->*method)(event);
        }
    };
    
    // 调用通用订阅方法并传入receiver指针
    QMutexLocker locker(&m_mutex);
    uint64_t subscriptionId = m_nextSubscriptionId++;
    
    auto genericListener = [listener](const QVariant& eventVariant) {
        if (eventVariant.canConvert<EventType>()) {
            try {
                listener(eventVariant.value<EventType>());
            } catch (const std::exception& e) {
                qWarning() << "Exception in object event listener:" << e.what();
            } catch (...) {
                qWarning() << "Unknown exception in object event listener";
            }
        }
    };
    
    m_listeners[typeid(EventType)].append(Subscription(subscriptionId, genericListener, receiver));
    
    return subscriptionId;
}

// 发布事件
template<typename EventType>
void EventBus::publish(const EventType& event) {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    
    QMutexLocker locker(&m_mutex);
    
    // 检查是否有该类型的监听器
    auto it = m_listeners.find(typeid(EventType));
    if (it == m_listeners.end()) {
        return; // 没有监听器，直接返回
    }
    
    // 复制监听器列表以避免回调时的锁争用
    QList<Subscription> listenersCopy = it.value();
    
    locker.unlock(); // 解锁以允许回调中进行其他操作
    
    // 分发事件到所有监听器
    for (const auto& subscription : listenersCopy) {
        subscription.listener(QVariant::fromValue(event));
    }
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

#endif // EVENTBUS_H