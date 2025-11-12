#include "EventBus.h"

// 为Event类提供必要的元对象实现
// 由于Event类需要支持Qt元对象系统，需要提供基本的元对象信息

// 为Event类定义元对象字符串表
static const uint qt_meta_data_Event[] = {
    8,       // revision
    0,       // classname
    0, 0,    // classinfo
    0, 0,    // methods
    0, 0,    // properties
    0, 0,    // enums/sets
    0, 0,    // constructors
    0,       // flags
    0,       // signalCount
};

static const char qt_meta_stringdata_Event[] = {
    "Event\0"
};

// 定义Event类的元对象
const QMetaObject Event::staticMetaObject = {
    { &QObject::staticMetaObject, reinterpret_cast<const QByteArrayData*>(qt_meta_stringdata_Event), 
      qt_meta_data_Event, nullptr, nullptr, nullptr }
};

// 实现metaObject方法
const QMetaObject* Event::metaObject() const {
    return &staticMetaObject;
}

// 实现qt_metacall方法
int Event::qt_metacall(QMetaObject::Call call, int id, void** argv) {
    Q_UNUSED(call);
    Q_UNUSED(id);
    Q_UNUSED(argv);
    return -1;
}

// 初始化静态成员
std::atomic<EventBus*> EventBus::m_instance{nullptr};
QMutex EventBus::m_instanceMutex;

EventBus::EventBus(QObject *parent) : QObject(parent), m_nextSubscriptionId(1) {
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

bool EventBus::unsubscribe(uint64_t subscriptionId) {
    QMutexLocker locker(&m_mutex);
    
    bool found = false;
    // 使用迭代器遍历QMap
    auto it = m_listeners.begin();
    while (it != m_listeners.end()) {
        auto& subscriptions = it.value();
        
        // 查找并移除匹配的订阅ID
        for (int i = 0; i < subscriptions.size(); ++i) {
            if (subscriptions.at(i).id == subscriptionId) {
                // 获取要移除的订阅
                Subscription sub = subscriptions.at(i);
                
                // 从列表中移除订阅
                subscriptions.removeAt(i);
                
                // 调用清理函数（如果有）
                if (sub.cleanupFunc && sub.listenerData) {
                    sub.cleanupFunc(sub.listenerData);
                }
                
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
    
    // 返回是否找到并移除了订阅
    return found;
}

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

void EventBus::unsubscribeAll() {
    QMutexLocker locker(&m_mutex);
    
    // 清理所有订阅的资源
    for (auto& entry : m_listeners) {
        auto& subscriptions = entry;
        for (const auto& subscription : subscriptions) {
            if (subscription.cleanupFunc && subscription.listenerData) {
                subscription.cleanupFunc(subscription.listenerData);
            }
        }
    }
    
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

void EventBus::cleanExpiredSubscriptions() {
    QMutexLocker locker(&m_mutex);
    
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
            }
        }
        
        // 如果该事件类型没有订阅者了，移除整个条目
        if (subscriptions.isEmpty()) {
            it = m_listeners.erase(it);
        } else {
            ++it;
        }
    }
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

bool EventBus::isObjectValid(const QObject* obj) const {
    if (!obj) {
        return false;
    }
    
    // 检查对象是否有效（在Qt中，无效对象的thread()方法可能返回nullptr）
    return obj->thread() != nullptr;
}

// 实现handleEventInMainThread槽函数
void EventBus::handleEventInMainThread(const QVariant& eventVariant, const QString& eventTypeName) {
    // 由于模板方法已经实现了事件分发逻辑，这里可以保持简单
    Q_UNUSED(eventVariant);
    Q_UNUSED(eventTypeName);
}

// 实现IEventBus接口的虚函数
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
            if (subscriptions.at(i).listenerData == object) {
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

size_t EventBus::getSubscriptionCount() const {
    QMutexLocker locker(&m_mutex);
    size_t count = 0;
    
    for (const auto& entry : m_listeners) {
        count += entry.size();
    }
    
    return count;
}

void EventBus::setBatchConfig(const EventBatchConfig& config) {
    m_batchConfig = config;
}

EventBatchConfig EventBus::getBatchConfig() const {
    return m_batchConfig;
}

void EventBus::flushBatchQueue() {
    // 实现批处理队列刷新逻辑
    // 这个方法应该处理队列中的所有事件
}

void EventBus::processBatchEvents() {
    // 实现批处理事件的逻辑
    QMutexLocker locker(&m_mutex);
    // 这里可以实现实际的批处理逻辑
}

SubscriptionId EventBus::subscribeImpl(const std::type_index& /*eventType*/, GenericEventHandler /*handler*/, const void* /*source*/, std::shared_ptr<EventFilter> /*filter*/) {
    // 这个方法的实现需要与现有的模板订阅方法兼容
    // 由于当前实现使用了不同的内部存储结构，这里返回一个临时的订阅ID
    return 0;
}

size_t EventBus::unsubscribeAllImpl(const std::type_index& eventType) {
    QMutexLocker locker(&m_mutex);
    
    if (m_listeners.contains(eventType)) {
        auto& subscriptions = m_listeners[eventType];
        size_t count = subscriptions.size();
        
        // 清理所有订阅的资源
        for (const auto& subscription : subscriptions) {
            if (subscription.cleanupFunc && subscription.listenerData) {
                subscription.cleanupFunc(subscription.listenerData);
            }
        }
        
        m_listeners.remove(eventType);
        return count;
    }
    
    return 0;
}

size_t EventBus::publishImpl(const Event& /*event*/) {
    // 实现事件发布的具体逻辑
    // 由于当前实现使用了QVariant，这里需要进行适配
    return 0;
}

size_t EventBus::publishImpl(const Event& event, bool useBatch) {
    // 实现带批处理选项的事件发布逻辑
    if (useBatch && m_batchConfig.enabled) {
        // 加入批处理队列
        return 0;
    } else {
        return publishImpl(event);
    }
}

bool EventBus::publishOnMainThreadImpl(const Event& /*event*/) {
    // 实现主线程事件发布逻辑
    // 由于当前实现使用了QVariant，这里需要进行适配
    return false;
}

size_t EventBus::getSubscriptionCountImpl(const std::type_index& eventType) const {
    QMutexLocker locker(&m_mutex);
    
    if (m_listeners.contains(eventType)) {
        return m_listeners[eventType].size();
    }
    
    return 0;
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
}