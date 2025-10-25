#include "EventBus.h"
#include <iostream>

// 初始化静态成员
std::atomic<EventBus*> EventBus::m_instance{nullptr};
QMutex EventBus::m_instanceMutex;

EventBus::EventBus(QObject *parent) : QObject(parent), m_nextSubscriptionId(1) {
    std::cout << "EventBus initialized" << std::endl;
}

EventBus* EventBus::instance() {
    // 线程安全的单例实现
    if (m_instance.load(std::memory_order_acquire) == nullptr) {
        QMutexLocker instanceLocker(&m_instanceMutex);
        if (m_instance.load(std::memory_order_relaxed) == nullptr) {
            m_instance.store(new EventBus(), std::memory_order_release);
            std::cout << "EventBus singleton instance created" << std::endl;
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
            std::cout << "EventBus singleton instance destroyed" << std::endl;
        }
    }
}

void EventBus::unsubscribe(uint64_t subscriptionId) {
    QMutexLocker locker(&m_mutex);
    
    // 使用迭代器遍历QMap
    QMap<std::type_index, QList<Subscription>>::iterator it = m_listeners.begin();
    while (it != m_listeners.end()) {
        QList<Subscription>& subscriptions = it.value();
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

// 实现handleEventInMainThread槽函数
void EventBus::handleEventInMainThread(const QVariant& eventVariant, const QString& eventTypeName) {
    // 这里需要实现事件处理逻辑
    std::cout << "Handling event in main thread: " << eventTypeName.toStdString() << std::endl;
}

EventBus::~EventBus() {
    QMutexLocker locker(&m_mutex);
    
    // 在析构函数中清理所有资源
    QMap<std::type_index, QList<Subscription>>::iterator it = m_listeners.begin();
    while (it != m_listeners.end()) {
        QList<Subscription>& subscriptions = it.value();
        
        for (int i = 0; i < subscriptions.size(); ++i) {
            Subscription& subscription = subscriptions[i];
            if (subscription.cleanupFunc && subscription.listenerData) {
                subscription.cleanupFunc(subscription.listenerData);
            }
        }
        
        ++it;
    }
    
    m_listeners.clear();
    std::cout << "EventBus destroyed" << std::endl;
}
