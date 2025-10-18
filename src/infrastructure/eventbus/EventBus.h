#ifndef EVENTBUS_H
#define EVENTBUS_H

#include <QtCore/QObject>
#include <QtCore/QMap>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QMetaType>
#include <QtCore/QVariant>
#include <QtCore/QDebug>
#include <QtCore/QString>
#include <functional>
#include <typeindex>
#include <chrono>
#include <memory>
#include <atomic>
#include <string>

// 事件基类
class Event {
    Q_GADGET
public:
    virtual ~Event() = default;
    
    // 获取事件时间戳
    std::chrono::system_clock::time_point getTimestamp() const {
        return m_timestamp;
    }
    
    // 获取事件类型名称
    virtual std::string getTypeName() const {
        return typeid(*this).name();
    }
    
private:
    // 事件创建时的时间戳
    std::chrono::system_clock::time_point m_timestamp = std::chrono::system_clock::now();
};

// 确保Event类正确生成元对象数据
Q_DECLARE_METATYPE(Event)

// 为Event类注册元类型（shared_ptr版本）
Q_DECLARE_METATYPE(std::shared_ptr<Event>)

// 事件池模板类 - 用于优化频繁创建/销毁的事件对象
// 支持对象回收和重用，减少内存碎片
// T必须是Event的派生类且具有默认构造函数
template<typename T>
class EventPool {
public:
    explicit EventPool(size_t maxPoolSize = 100) : m_maxPoolSize(maxPoolSize) {}
    ~EventPool() { clear(); }
    
    // 获取对象
    T* acquire() {
        QMutexLocker locker(&m_mutex);
        if (!m_pool.isEmpty()) {
            return m_pool.takeFirst();
        }
        return new T();
    }
    
    // 释放对象
    void release(T* obj) {
        if (!obj) return;
        
        QMutexLocker locker(&m_mutex);
        if (m_pool.size() < m_maxPoolSize) {
            m_pool.append(obj);
        } else {
            delete obj;
        }
    }
    
    // 获取池大小
    size_t size() const {
        QMutexLocker locker(&m_mutex);
        return m_pool.size();
    }
    
    // 清空池
    void clear() {
        QMutexLocker locker(&m_mutex);
        while (!m_pool.isEmpty()) {
            delete m_pool.takeFirst();
        }
    }

private:
    QList<T*> m_pool;
    size_t m_maxPoolSize;
    mutable QMutex m_mutex;
};

// 事件总线类 - 实现组件间低耦合通信
class EventBus : public QObject {
    Q_OBJECT

public:
    // 获取单例实例 - 线程安全实现
    static EventBus* instance();
    
    // 推荐的单例获取接口（与instance()功能相同）
    static EventBus* getInstance();
    
    // 销毁单例实例
    static void destroyInstance();
    
    // 注册事件监听器（返回订阅ID）
    template<typename EventType>
    uint64_t subscribe(std::function<void(const EventType&)> listener);
    
    // 带资源管理的subscribe重载版本
    template<typename EventType>
    uint64_t subscribe(std::function<void(const EventType&)> listener, QObject* receiver, void* resourceData, std::function<void(void*)> cleanupFunc);
    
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
    
    // 注册事件池 - 用于优化频繁创建/销毁的事件对象
    template<typename EventType>
    void registerEventPool(size_t maxPoolSize = 100);
    
    // 获取事件池
    template<typename EventType>
    EventPool<EventType>* getEventPool();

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
        
        // 构造函数
        Subscription(uint64_t id, void* data, void (*func)(void*, const QVariant&), 
                    std::function<void(void*)> cleanup = nullptr, QObject* receiver = nullptr)
            : id(id), listenerData(data), listenerFunc(func), cleanupFunc(cleanup), receiver(receiver) {}
        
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
    
    // 事件池映射
    QMap<std::type_index, void*> m_eventPools;
    
    // 事件池互斥锁
    mutable QMutex m_eventPoolMutex;
    
    // 辅助方法：添加监听器到特定事件类型
    template<typename EventType>
    uint64_t addListener(void* listenerData, void (*listenerFunc)(void*, const QVariant&), QObject* receiver = nullptr);
    
    // 辅助方法：带清理函数的监听器添加
    template<typename EventType>
    uint64_t addListener(void* listenerData, void (*listenerFunc)(void*, const QVariant&), 
                         QObject* receiver, std::function<void(void*)> cleanupFunc);

    // 辅助方法：分发事件到所有监听器
    template<typename EventType>
    void dispatchEvent(const EventType& event);
    
    // 验证对象是否有效（线程安全检查）
    bool isObjectValid(const QObject* obj) const;
};


// 辅助方法实现

template<typename EventType>
void EventBus::registerEventPool(size_t maxPoolSize) {
    try {
        QMutexLocker locker(&m_eventPoolMutex);
        std::type_index eventTypeIndex = typeid(EventType);
        
        // 安全地查找并删除现有池
        if (m_eventPools.contains(eventTypeIndex)) {
            void* existingPool = m_eventPools[eventTypeIndex];
            if (existingPool) {
                delete static_cast<EventPool<EventType>*>(existingPool);
                m_eventPools.remove(eventTypeIndex);
            }
        }
        
        // 安全地创建新池
        EventPool<EventType>* newPool = nullptr;
        try {
            newPool = new EventPool<EventType>(maxPoolSize);
            m_eventPools[eventTypeIndex] = newPool;
        } catch (const std::bad_alloc&) {
            // 处理内存分配失败
            qFatal("Failed to allocate memory for event pool");
        }
    } catch (...) {
        // 捕获所有异常，防止测试崩溃
        qFatal("Unexpected exception in registerEventPool");
    }
}

template<typename EventType>
EventPool<EventType>* EventBus::getEventPool() {
    QMutexLocker locker(&m_eventPoolMutex);
    auto it = m_eventPools.find(typeid(EventType));
    if (it != m_eventPools.end()) {
        return static_cast<EventPool<EventType>*>(it.value());
    }
    return nullptr;
}

template<typename EventType>
uint64_t EventBus::addListener(void* listenerData, void (*listenerFunc)(void*, const QVariant&), QObject* receiver, std::function<void(void*)> cleanupFunc) {
    QMutexLocker locker(&m_mutex);
    
    // 生成唯一的订阅ID
    uint64_t subscriptionId = m_nextSubscriptionId++;
    
    // 添加订阅
    m_listeners[typeid(EventType)].append(Subscription(subscriptionId, listenerData, listenerFunc, cleanupFunc, receiver));
    
    return subscriptionId;
}

// 不带清理函数的重载版本（向后兼容）
template<typename EventType>
uint64_t EventBus::addListener(void* listenerData, void (*listenerFunc)(void*, const QVariant&), QObject* receiver) {
    return addListener<EventType>(listenerData, listenerFunc, receiver, std::function<void(void*)>());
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
        subscription.listenerFunc(subscription.listenerData, eventVariant);
    }
}

// 模板方法实现

// 注册事件监听器（返回订阅ID）
template<typename EventType>
uint64_t EventBus::subscribe(std::function<void(const EventType&)> listener) {
    return subscribe<EventType>(listener, nullptr, nullptr, nullptr);
}

// 带资源管理的subscribe重载版本
template<typename EventType>
uint64_t EventBus::subscribe(std::function<void(const EventType&)> listener, QObject* receiver, void* resourceData, std::function<void(void*)> cleanupFunc) {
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
    
    return addListener<EventType>(subscriptionData, listenerFunc, receiver, combinedCleanup);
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
    
    return addListener<EventType>(pair, listenerFunc, receiver, cleanupFunc);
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

// 使用事件池发布事件
template<typename EventType, typename Func>
bool publishWithPool(const Func& processor, std::function<void(const std::exception&)> errorHandler = nullptr) {
    try {
        // 获取事件总线实例并检查是否有效
        EventBus* eventBus = EventBus::instance();
        if (!eventBus) {
            throw std::runtime_error("EventBus instance is nullptr");
        }
        
        // 获取或创建事件池
        auto pool = eventBus->getEventPool<EventType>();
        if (!pool) {
            eventBus->registerEventPool<EventType>();
            pool = eventBus->getEventPool<EventType>();
            if (!pool) {
                throw std::runtime_error("Failed to create event pool");
            }
        }
        
        // 获取事件对象
        EventType* event = pool->acquire();
        if (!event) {
            throw std::runtime_error("Failed to acquire event");
        }
        
        try {
            // 处理事件
            processor(event);
            // 发布事件
            eventBus->publish(*event);
        } catch (...) {
            // 异常时释放对象
            pool->release(event);
            throw;
        }
        
        // 归还对象
        pool->release(event);
        return true;
    } catch (const std::exception& e) {
        if (errorHandler) {
            errorHandler(e);
        }
        return false;
    }
}

// 宏定义，简化事件发布和订阅
#define EVENT_BUS EventBus::instance()
#define SUBSCRIBE_LAMBDA(EventType, listener) EVENT_BUS->subscribe<EventType>(listener)
#define SUBSCRIBE_METHOD(EventType, receiver, method) EVENT_BUS->subscribe<EventType>(receiver, &method)
#define SUBSCRIBE(EventType, method) EVENT_BUS->subscribe<EventType>(this, &method) // 兼容旧版本
#define PUBLISH(EventType, event) EVENT_BUS->publish<EventType>(event)
#define PUBLISH_ON_MAIN_THREAD(EventType, event) EVENT_BUS->publishOnMainThread<EventType>(event)
#define PUBLISH_WITH_POOL(EventType, factory, onFailure) publishWithPool<EventType>(factory, onFailure)

// 注册自定义类型到Qt元类型系统
#define declare_meta_type(T) Q_DECLARE_METATYPE(T)

#endif // EVENTBUS_H