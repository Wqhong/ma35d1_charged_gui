#include "EventBus.h"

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

void EventBus::unsubscribe(uint64_t subscriptionId) {
    QMutexLocker locker(&m_mutex);
    
    // 使用迭代器遍历QMap
    auto it = m_listeners.begin();
    while (it != m_listeners.end()) {
        auto& subscriptions = it.value();
        bool found = false;
        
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
