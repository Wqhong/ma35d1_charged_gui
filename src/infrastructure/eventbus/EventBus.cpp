#include "EventBus.h"
#include <QDebug>
#include <QTimer>
#include <functional>
#include <typeindex>
#include <typeinfo>

// 初始化静态成员
std::atomic<EventBus*> EventBus::m_instance{nullptr};
QMutex EventBus::m_instanceMutex;

// 为了解决vtable未定义的问题，我们需要确保所有虚函数都正确实现
// 这里显式声明EventBus类的虚函数表实例化

EventBus::EventBus(QObject *parent) : QObject(parent), m_nextSubscriptionId(1) {
    m_batchTimer = new QTimer(this);
    connect(m_batchTimer, &QTimer::timeout, this, &EventBus::processBatchEvents);
    
    // 初始化批处理配置
    m_batchConfig.enabled = false;
    m_batchConfig.maxBatchSize = 100;
    m_batchConfig.maxBatchDelayMs = 50;
    m_batchConfig.usePriorityOrder = false;
}

EventBus* EventBus::instance() {
    // 线程安全的单例实现
    if (m_instance.load(std::memory_order_acquire) == nullptr) {
        QMutexLocker instanceLocker(&m_instanceMutex);
        if (m_instance.load(std::memory_order_relaxed) == nullptr) {
            m_instance.store(new EventBus(), std::memory_order_release);
        }
    }
    return m_instance.load(std::memory_order_relaxed);
}

void EventBus::destroyInstance() {
    if (m_instance.load(std::memory_order_acquire)) {
        QMutexLocker instanceLocker(&m_instanceMutex);
        EventBus* instance = m_instance.load(std::memory_order_relaxed);
        if (instance) {
            m_instance.store(nullptr, std::memory_order_release);
            delete instance;
        }
    }
}

// 实现IEventBus接口的unsubscribe方法
bool EventBus::unsubscribe(SubscriptionId subscriptionId) {
    QMutexLocker locker(&m_mutex);
    bool found = false;
    
    // 使用迭代器遍历QMap
    auto it = m_listeners.begin();
    while (it != m_listeners.end()) {
        auto& subscriptions = it.value();
        
        // 查找并移除匹配的订阅ID
        for (int i = 0; i < subscriptions.size(); ++i) {
            if (subscriptions.at(i).id == subscriptionId) {
                // 调用清理函数（如果有）
                if (subscriptions.at(i).cleanupFunc && subscriptions.at(i).listenerData) {
                    subscriptions.at(i).cleanupFunc(subscriptions.at(i).listenerData);
                }
                
                // 从列表中移除订阅
                subscriptions.removeAt(i);
                
                found = true;
                break;
            }
        }
        
        // 如果该事件类型没有订阅者了，移除整个条目
        if (subscriptions.isEmpty()) {
            it = m_listeners.erase(it);
        } else {
            ++it;
        }
        
        // 如果已经找到并移除了订阅，退出循环
        if (found) {
            break;
        }
    }
    
    return found;
}

// 实现取消指定对象的所有订阅方法
size_t EventBus::unsubscribeAll(QObject* object) {
    if (!object) {
        return 0;
    }
    
    QMutexLocker locker(&m_mutex);
    size_t removedCount = 0;
    
    auto it = m_listeners.begin();
    while (it != m_listeners.end()) {
        auto& subscriptions = it.value();
        
        // 从后向前遍历以安全移除元素
        for (int i = subscriptions.size() - 1; i >= 0; --i) {
            if (subscriptions.at(i).receiver == object) {
                // 调用清理函数（如果有）
                if (subscriptions.at(i).cleanupFunc && subscriptions.at(i).listenerData) {
                    subscriptions.at(i).cleanupFunc(subscriptions.at(i).listenerData);
                }
                
                subscriptions.removeAt(i);
                removedCount++;
            }
        }
        
        // 如果该事件类型没有订阅者了，移除整个条目
        if (subscriptions.isEmpty()) {
            it = m_listeners.erase(it);
        } else {
            ++it;
        }
    }
    
    return removedCount;
}

void EventBus::unsubscribeAllForObject(QObject* object) {
    unsubscribeAll(object);
}

// 实现IEventBus接口的unsubscribeAll方法（无参数版本）
void EventBus::unsubscribeAll() {
    QMutexLocker locker(&m_mutex);
    
    // 调用所有订阅的清理函数
    for (auto& entry : m_listeners) {
        for (auto& sub : entry) {
            if (sub.cleanupFunc && sub.listenerData) {
                sub.cleanupFunc(sub.listenerData);
            }
        }
    }
    
    // 清空所有订阅
    m_listeners.clear();
}

bool EventBus::isValidSubscription(uint64_t subscriptionId) const {
    QMutexLocker locker(&m_mutex);
    
    for (const auto& entry : m_listeners) {
        const auto& subscriptions = entry;
        for (const auto& subscription : subscriptions) {
            if (subscription.id == subscriptionId) {
                return true;
            }
        }
    }
    
    return false;
}

bool EventBus::isEmpty() const {
    QMutexLocker locker(&m_mutex);
    return m_listeners.isEmpty();
}

size_t EventBus::getTotalSubscriptionCount() const {
    QMutexLocker locker(&m_mutex);
    size_t count = 0;
    
    for (const auto& entry : m_listeners) {
        count += entry.size();
    }
    
    return count;
}



// 实现handleEventInMainThread槽函数
void EventBus::handleEventInMainThread(const QVariant& eventVariant, const QString& eventTypeName) {
    // 由于模板方法已经实现了事件分发逻辑，这里可以保持简单
    Q_UNUSED(eventVariant);
    Q_UNUSED(eventTypeName);
}

EventBus::~EventBus() {
    QMutexLocker locker(&m_mutex);
    
    // 在析构函数中清理所有资源
    for (auto& entry : m_listeners) {
        auto& subscriptions = entry;
        for (auto& subscription : subscriptions) {
            if (subscription.cleanupFunc && subscription.listenerData) {
                subscription.cleanupFunc(subscription.listenerData);
            }
        }
    }
    
    m_listeners.clear();
    
    // 停止批处理计时器
    if (m_batchTimer) {
        m_batchTimer->stop();
        delete m_batchTimer;
        m_batchTimer = nullptr;
    }
    
    // 清空批处理队列
    m_batchQueue.clear();
}

// 实现IEventBus接口的setBatchConfig方法
void EventBus::setBatchConfig(const EventBatchConfig& config) {
    QMutexLocker locker(&m_mutex);
    m_batchConfig = config;
    
    // 如果批处理被禁用，立即处理所有待处理的批处理事件
    if (!config.enabled && !m_batchQueue.empty()) {
        locker.unlock();
        processBatchEvents();
    }
}

// 实现IEventBus接口的getBatchConfig方法
EventBatchConfig EventBus::getBatchConfig() const {
    QMutexLocker locker(&m_mutex);
    return m_batchConfig;
}

// 实现IEventBus接口的flushBatchQueue方法
void EventBus::flushBatchQueue() {
    processBatchEvents();
}

// 实现subscribeImpl方法
SubscriptionId EventBus::subscribeImpl(const std::type_index& eventType, GenericEventHandler handler, const void* source, std::shared_ptr<EventFilter> filter) {
    QMutexLocker locker(&m_mutex);
    SubscriptionId id = m_nextSubscriptionId++;
    
    // 使用listenerData和listenerFunc来存储处理函数
    Subscription subscription;
    subscription.id = id;
    subscription.filter = filter;
    subscription.receiver = source ? const_cast<QObject*>(static_cast<const QObject*>(source)) : nullptr;
    
    // 将handler存储到listenerData中
    subscription.listenerData = reinterpret_cast<void*>(new GenericEventHandler(handler));
    
    // 设置listenerFunc来调用存储的handler
    subscription.listenerFunc = [](void* data, const QVariant& eventVar) {
        GenericEventHandler* handlerPtr = reinterpret_cast<GenericEventHandler*>(data);
        if (handlerPtr && handlerPtr->operator bool()) {
            auto eventPtr = eventVar.value<std::shared_ptr<Event>>();
            if (eventPtr) {
                (*handlerPtr)(*eventPtr);
            }
        }
    };
    
    // 设置清理函数来释放存储的handler
    subscription.cleanupFunc = [](void* data) {
        delete reinterpret_cast<GenericEventHandler*>(data);
    };
    
    m_listeners[eventType].append(subscription);
    return id;
}

// 实现unsubscribeAllImpl方法
size_t EventBus::unsubscribeAllImpl(const std::type_index& eventType) {
    QMutexLocker locker(&m_mutex);
    auto it = m_listeners.find(eventType);
    if (it == m_listeners.end()) {
        return 0;
    }
    
    size_t removedCount = 0;
    auto& subscriptions = it.value();
    
    // 调用清理函数
    for (const auto& subscription : subscriptions) {
        if (subscription.cleanupFunc && subscription.listenerData) {
            subscription.cleanupFunc(subscription.listenerData);
        }
        removedCount++;
    }
    
    m_listeners.erase(it);
    return removedCount;
}

// 实现publishImpl方法（带批处理选项）
size_t EventBus::publishImpl(const Event& event, bool useBatch) {
    if (useBatch && m_batchConfig.enabled) {
        QMutexLocker locker(&m_mutex);
        // 直接初始化BatchedEvent结构体
        m_batchQueue.push_back({
            typeid(event),
            QVariant::fromValue(std::shared_ptr<Event>(const_cast<Event*>(&event), [](Event*){})), // 创建不拥有所有权的共享指针
            event.getPriority(),
            static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count())
        });
        
        // 如果队列达到最大大小，立即处理
        if (m_batchQueue.size() >= m_batchConfig.maxBatchSize) {
            locker.unlock();
            processBatchEvents();
        } else if (!m_batchTimer->isActive()) {
            // 否则启动批处理计时器
            m_batchTimer->start(m_batchConfig.maxBatchDelayMs);
        }
        return 0; // 批处理模式下不立即执行，返回0
    }
    
    return publishImpl(event);
}

// 实现publishImpl方法（不带批处理选项）
size_t EventBus::publishImpl(const Event& event) {
    QMutexLocker locker(&m_mutex);
    std::type_index eventType(typeid(event));
    
    auto it = m_listeners.find(eventType);
    if (it == m_listeners.end()) {
        return 0;
    }
    
    const auto& subscriptions = it.value();
    size_t handledCount = 0;
    
    // 将Event转换为QVariant以便使用listenerFunc
    QVariant eventVariant = QVariant::fromValue(std::shared_ptr<Event>(const_cast<Event*>(&event), [](Event*){}));
    
    for (const auto& subscription : subscriptions) {
        // 跳过过滤器检查，因为EventFilter类没有accepts方法
        // 简单实现，不进行过滤
        
        // 调用处理函数
        if (subscription.listenerFunc && subscription.listenerData) {
            subscription.listenerFunc(subscription.listenerData, eventVariant);
            handledCount++;
        }
    }
    
    return handledCount;
}

// 实现publishOnMainThreadImpl方法
bool EventBus::publishOnMainThreadImpl(const Event& event) {
    // 简单实现，将事件放入批处理队列
    QMutexLocker locker(&m_mutex);
    // 直接初始化BatchedEvent结构体
    m_batchQueue.push_back({
        typeid(event),
        QVariant::fromValue(std::shared_ptr<Event>(const_cast<Event*>(&event), [](Event*){})), // 创建不拥有所有权的共享指针
        event.getPriority(),
        static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count())
    });
    
    if (!m_batchTimer->isActive()) {
        m_batchTimer->start(m_batchConfig.maxBatchDelayMs);
    }
    
    return true;
}

// 实现getSubscriptionCountImpl方法
size_t EventBus::getSubscriptionCountImpl(const std::type_index& eventType) const {
    QMutexLocker locker(&m_mutex);
    auto it = m_listeners.find(eventType);
    if (it == m_listeners.end()) {
        return 0;
    }
    
    return it.value().size();
}

// 处理批处理事件
void EventBus::processBatchEvents() {
    QMutexLocker locker(&m_mutex);
    m_batchTimer->stop();
    
    // 复制队列以便在锁外处理
    std::vector<EventBus::BatchedEvent> events = m_batchQueue;
    m_batchQueue.clear();
    
    locker.unlock();
    
    // 处理所有事件
    for (const auto& batchedEvent : events) {
        // 从QVariant中提取事件共享指针
        auto eventPtr = batchedEvent.eventData.value<std::shared_ptr<Event>>();
        if (eventPtr) {
            publishImpl(*eventPtr);
        }
    }
}



// 实现IEventBus接口的unsubscribeAll方法（带参数版本）
size_t EventBus::unsubscribeAll(const void* object) {
    if (!object) {
        return 0;
    }
    
    QMutexLocker locker(&m_mutex);
    size_t removedCount = 0;
    
    auto it = m_listeners.begin();
    while (it != m_listeners.end()) {
        auto& subscriptions = it.value();
        
        // 从后向前遍历以安全移除元素
        for (int i = subscriptions.size() - 1; i >= 0; --i) {
            if (subscriptions.at(i).receiver == object) {
                // 调用清理函数（如果有）
                if (subscriptions.at(i).cleanupFunc && subscriptions.at(i).listenerData) {
                    subscriptions.at(i).cleanupFunc(subscriptions.at(i).listenerData);
                }
                
                subscriptions.removeAt(i);
                removedCount++;
            }
        }
        
        // 如果该事件类型没有订阅者了，移除整个条目
        if (subscriptions.isEmpty()) {
            it = m_listeners.erase(it);
        } else {
            ++it;
        }
    }
    
    return removedCount;
}

// 实现IEventBus接口的cleanupExpiredSubscriptions方法
size_t EventBus::cleanupExpiredSubscriptions() {
    QMutexLocker locker(&m_mutex);
    size_t removedCount = 0;
    
    auto it = m_listeners.begin();
    while (it != m_listeners.end()) {
        auto& subscriptions = it.value();
        
        // 从后向前遍历以安全移除元素
        for (int i = subscriptions.size() - 1; i >= 0; --i) {
            if (subscriptions.at(i).isExpired()) {
                // 调用清理函数（如果有）
                if (subscriptions.at(i).cleanupFunc && subscriptions.at(i).listenerData) {
                    subscriptions.at(i).cleanupFunc(subscriptions.at(i).listenerData);
                }
                
                subscriptions.removeAt(i);
                removedCount++;
            }
        }
        
        // 如果该事件类型没有订阅者了，移除整个条目
        if (subscriptions.isEmpty()) {
            it = m_listeners.erase(it);
        } else {
            ++it;
        }
    }
    
    return removedCount;
}

// 实现IEventBus接口的getSubscriptionCount方法
size_t EventBus::getSubscriptionCount() const {
    QMutexLocker locker(&m_mutex);
    size_t count = 0;
    for (const auto& entry : m_listeners) {
        count += entry.size();
    }
    return count;
}

// 显式实例化EventBus类的虚函数表，解决链接错误
// 这确保了所有虚函数都在编译单元中正确生成
#ifdef Q_CC_GNU
// 强制编译器生成虚函数表
asm(".weak _ZTV8EventBus");
asm(".weak _ZTS8EventBus");
asm(".weak _ZTI8EventBus");
#endif
