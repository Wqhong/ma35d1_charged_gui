#include "eventbus.h"
#include <QCoreApplication>
#include <QThread>
#include <QDebug>

// 初始化静态成员变量
EventBus* EventBus::m_instance = nullptr;
QMutex EventBus::m_instanceMutex;

EventBus::EventBus(QObject *parent) : QObject(parent), m_nextSubscriptionId(1) {
}

EventBus::~EventBus() {
    // 清理所有监听器
    unsubscribeAll();
}

EventBus* EventBus::instance() {
    // 双重检查锁定模式（Double-Checked Locking Pattern）
    if (!m_instance) {
        QMutexLocker instanceLocker(&m_instanceMutex);
        if (!m_instance) {
            m_instance = new EventBus(QCoreApplication::instance());
            
            // 如果应用程序对象存在，连接其aboutToQuit信号以在程序退出时销毁单例
            if (QCoreApplication::instance()) {
                QObject::connect(QCoreApplication::instance(), &QCoreApplication::aboutToQuit,
                               EventBus::destroyInstance);
            }
        }
    }
    return m_instance;
}

void EventBus::destroyInstance() {
    QMutexLocker instanceLocker(&m_instanceMutex);
    if (m_instance) {
        delete m_instance;
        m_instance = nullptr;
    }
}

void EventBus::unsubscribe(uint64_t subscriptionId) {
    if (subscriptionId == 0) {
        qWarning() << "EventBus::unsubscribe: Invalid subscription ID";
        return;
    }
    
    QMutexLocker locker(&m_mutex);
    
    // 遍历所有事件类型的监听器列表
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        const std::type_index& eventType = it.key();
        QList<Subscription>& subscriptions = it.value();
        
        // 查找并移除匹配的订阅
        auto subIt = std::remove_if(subscriptions.begin(), subscriptions.end(),
                                   [subscriptionId](const Subscription& sub) {
                                       return sub.id == subscriptionId;
                                   });
        
        if (subIt != subscriptions.end()) {
            subscriptions.erase(subIt, subscriptions.end());
            // 如果该类型的监听器列表为空，则删除该条目
            if (subscriptions.isEmpty()) {
                m_listeners.remove(eventType);
            }
            return;
        }
    }
    
    qWarning() << "EventBus::unsubscribe: Subscription not found for ID:" << subscriptionId;
}

void EventBus::unsubscribeAllForObject(QObject* object) {
    if (!object) {
        qWarning() << "EventBus::unsubscribeAllForObject: Object is nullptr";
        return;
    }
    
    QMutexLocker locker(&m_mutex);
    
    // 标记需要删除的事件类型
    QList<std::type_index> typesToRemove;
    
    // 遍历所有事件类型的监听器列表
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        const std::type_index& eventType = it.key();
        QList<Subscription>& subscriptions = it.value();
        
        // 查找并移除与指定对象关联的订阅
        auto subIt = std::remove_if(subscriptions.begin(), subscriptions.end(),
                                   [object](const Subscription& sub) {
                                       return sub.receiver == object;
                                   });
        
        if (subIt != subscriptions.end()) {
            subscriptions.erase(subIt, subscriptions.end());
            // 如果该类型的监听器列表为空，则标记删除
            if (subscriptions.isEmpty()) {
                typesToRemove.append(eventType);
            }
        }
    }
    
    // 删除空的事件类型条目
    for (const auto& type : typesToRemove) {
        m_listeners.remove(type);
    }
}

void EventBus::unsubscribeAll() {
    QMutexLocker locker(&m_mutex);
    m_listeners.clear();
}

void EventBus::cleanExpiredSubscriptions() {
    QMutexLocker locker(&m_mutex);
    
    // 标记需要删除的事件类型
    QList<std::type_index> typesToRemove;
    
    // 遍历所有事件类型的监听器列表
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        const std::type_index& eventType = it.key();
        QList<Subscription>& subscriptions = it.value();
        
        // 查找并移除与已销毁对象关联的订阅
        auto subIt = std::remove_if(subscriptions.begin(), subscriptions.end(),
                                   [](const Subscription& sub) {
                                       // 如果订阅关联了对象，但该对象已被销毁
                                       if (sub.receiver) {
                                           // 检查对象是否仍然有效（通过检查其线程状态和对象是否仍然在事件循环中）
                                           // 在Qt中，被销毁的QObject不会有有效的线程关联
                                           // 注意：这不是一个完全可靠的检查方法，但可以捕获大多数情况
                                           return !sub.receiver->thread();
                                       }
                                       return false;
                                   });
        
        if (subIt != subscriptions.end()) {
            subscriptions.erase(subIt, subscriptions.end());
            // 如果该类型的监听器列表为空，则标记删除
            if (subscriptions.isEmpty()) {
                typesToRemove.append(eventType);
            }
        }
    }
    
    // 删除空的事件类型条目
    for (const auto& type : typesToRemove) {
        m_listeners.remove(type);
    }
}

void EventBus::handleEventInMainThread(const QVariant& eventVariant, const QString& eventTypeName) {
    // 确保我们在主线程中处理事件
    if (QThread::currentThread() != QCoreApplication::instance()->thread()) {
        qWarning() << "EventBus::handleEventInMainThread called from non-main thread";
        return;
    }
    
    // 遍历所有注册的事件类型
    QMutexLocker locker(&m_mutex);
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        std::string typeName = it.key().name();
        if (QString::fromStdString(typeName).contains(eventTypeName)) {
            // 找到匹配的事件类型，分发事件
            const auto& subscriptions = it.value();
            
            // 解锁以允许回调中进行其他操作
            locker.unlock();
            
            // 分发事件到所有监听器
            for (const auto& subscription : subscriptions) {
                subscription.listenerFunc(subscription.listenerData, eventVariant);
            }
            
            return;
        }
    }
    
    // 如果找不到匹配的事件类型，记录警告
    qWarning() << "EventBus::handleEventInMainThread: No listeners found for event type:" << eventTypeName;
}