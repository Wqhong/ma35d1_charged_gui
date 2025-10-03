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

// 事件基类
class Event {
public:
    virtual ~Event() = default;
};

// 事件总线类 - 实现组件间低耦合通信
class EventBus : public QObject {
    Q_OBJECT

public:
    // 获取单例实例
    static EventBus* instance();
    
    // 注册事件监听器
    template<typename EventType>
    void subscribe(std::function<void(const EventType&)> listener);
    
    // 发布事件
    template<typename EventType>
    void publish(const EventType& event);
    
    // 在主线程中发布事件（适用于UI更新）
    template<typename EventType>
    void publishOnMainThread(const EventType& event);
    
    // 取消所有事件订阅
    void unsubscribeAll();
    
    // 取消特定类型的所有订阅
    template<typename EventType>
    void unsubscribeAllForType();

private slots:
    // 内部槽函数，用于在主线程中处理事件
    void handleEventInMainThread(const QVariant& eventVariant, const QString& eventTypeName);

private:
    // 私有构造函数（单例模式）
    EventBus(QObject *parent = nullptr);
    
    // 事件监听器映射
    QMap<std::type_index, QList<std::function<void(const QVariant&)>>> m_listeners;
    
    // 互斥锁，保证线程安全
    QMutex m_mutex;
    
    // 单例实例
    static EventBus* m_instance;
};

// 模板方法实现

template<typename EventType>
void EventBus::subscribe(std::function<void(const EventType&)> listener) {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    
    QMutexLocker locker(&m_mutex);
    
    // 将监听器转换为通用类型
    auto genericListener = [listener](const QVariant& eventVariant) {
        if (eventVariant.canConvert<EventType>()) {
            listener(eventVariant.value<EventType>());
        }
    };
    
    m_listeners[typeid(EventType)].append(genericListener);
}

template<typename EventType>
void EventBus::publish(const EventType& event) {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    
    QMutexLocker locker(&m_mutex);
    
    // 复制监听器列表以避免回调时的锁争用
    QList<std::function<void(const QVariant&)>> listenersCopy = m_listeners.value(typeid(EventType));
    
    locker.unlock(); // 解锁以允许回调中进行其他操作
    
    // 分发事件到所有监听器
    for (const auto& listener : listenersCopy) {
        listener(QVariant::fromValue(event));
    }
}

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

template<typename EventType>
void EventBus::unsubscribeAllForType() {
    static_assert(std::is_base_of<Event, EventType>::value, "EventType must inherit from Event");
    
    QMutexLocker locker(&m_mutex);
    m_listeners.remove(typeid(EventType));
}

// 宏定义，简化事件发布和订阅
#define EVENT_BUS EventBus::instance()
#define SUBSCRIBE(EventType, listener) EVENT_BUS->subscribe<EventType>(listener)
#define PUBLISH(EventType, event) EVENT_BUS->publish<EventType>(event)
#define PUBLISH_ON_MAIN_THREAD(EventType, event) EVENT_BUS->publishOnMainThread<EventType>(event)

#endif // EVENTBUS_H