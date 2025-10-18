#include "eventbus.h"
#include <QCoreApplication>
#include <QThread>

// 初始化静态成员变量
std::atomic<EventBus*> EventBus::m_instance(nullptr);
QMutex EventBus::m_instanceMutex;

EventBus::EventBus(QObject *parent) : QObject(parent), m_nextSubscriptionId(1) {
    qDebug() << "EventBus initialized";
}

EventBus::~EventBus() {
    qDebug() << "EventBus being destroyed, cleaning up all subscriptions";
    // 清理所有监听器
    unsubscribeAll();
    
    // 清理所有事件池
    // 注意：由于类型擦除，我们无法直接删除所有池
    // 在实际使用中，应该手动调用每个已知类型的unregisterEventPool方法
    // 或者为每个类型注册时存储删除函数
    
    qDebug() << "EventBus destruction complete";
}

EventBus* EventBus::instance() {
    // 使用内存序memory_order_acquire确保正确的内存同步
    EventBus* temp = m_instance.load(std::memory_order_acquire);
    if (!temp) {
        QMutexLocker instanceLocker(&m_instanceMutex);
        temp = m_instance.load(std::memory_order_relaxed);
        if (!temp) {
            // 创建实例并连接到应用程序的aboutToQuit信号
            temp = new EventBus(QCoreApplication::instance());
            
            // 如果应用程序对象存在，连接其aboutToQuit信号以在程序退出时销毁单例
            if (QCoreApplication::instance()) {
                QObject::connect(QCoreApplication::instance(), &QCoreApplication::aboutToQuit,
                               []() {
                                   EventBus::destroyInstance();
                               });
            }
            
            // 使用memory_order_release确保实例完全构造后再发布
            m_instance.store(temp, std::memory_order_release);
            qDebug() << "EventBus singleton instance created";
        }
    }
    return temp;
}

void EventBus::destroyInstance() {
    QMutexLocker instanceLocker(&m_instanceMutex);
    EventBus* temp = m_instance.load(std::memory_order_relaxed);
    if (temp) {
        // 断开所有信号连接
        temp->disconnect();
        delete temp;
        m_instance.store(nullptr, std::memory_order_release);
        qDebug() << "EventBus singleton instance destroyed";
    }
}

void EventBus::unsubscribe(uint64_t subscriptionId) {
    if (subscriptionId == 0) {
        return;
    }
    
    QMutexLocker locker(&m_mutex);
    
    // 遍历所有事件类型查找订阅ID
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        QList<Subscription>& subscriptions = it.value();
        
        // 查找并删除对应的订阅
        auto subIt = std::find_if(subscriptions.begin(), subscriptions.end(),
                                [subscriptionId](const Subscription& sub) {
                                    return sub.id == subscriptionId;
                                });
        
        if (subIt != subscriptions.end()) {
            // 存储需要清理的资源信息
            void* listenerData = subIt->listenerData;
            std::function<void(void*)> cleanupFunc = subIt->cleanupFunc;
            
            qDebug() << "Unsubscribing subscription ID:" << subscriptionId;
            
            // 删除订阅
            subscriptions.erase(subIt);
            
            // 如果该事件类型的订阅列表为空，则删除该事件类型
            if (subscriptions.isEmpty()) {
                m_listeners.remove(it.key());
                qDebug() << "Removed empty event type:" << QString::fromStdString(it.key().name());
            }
            
            // 解锁后再清理资源，避免死锁
            locker.unlock();
            
            // 执行清理函数
            if (listenerData && cleanupFunc) {
                try {
                    cleanupFunc(listenerData);
                    qDebug() << "Cleaned up resources for subscription ID:" << subscriptionId;
                } catch (const std::exception& e) {
                    qWarning() << "Exception during resource cleanup for subscription" << subscriptionId << ":" << e.what();
                } catch (...) {
                    qWarning() << "Unknown exception during resource cleanup for subscription" << subscriptionId;
                }
            }
            
            return;
        }
    }
    
    qWarning() << "Failed to unsubscribe, subscription ID not found:" << subscriptionId;
}

// 取消指定对象的所有订阅并返回移除数量
size_t EventBus::unsubscribeAll(QObject* object) {
    if (!object) {
        qWarning() << "EventBus::unsubscribeAll: Object is nullptr";
        return 0;
    }

    QMutexLocker locker(&m_mutex);

    // 标记需要删除的事件类型
    QList<std::type_index> typesToRemove;
    // 用于存储需要清理的资源
    QList<std::pair<void*, std::function<void(void*)>>> resourcesToClean;
    
    // 计算移除的订阅数量
    size_t removedCount = 0;

    // 遍历所有事件类型的监听器列表
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        const std::type_index& eventType = it.key();
        QList<Subscription>& subscriptions = it.value();
        size_t originalSize = subscriptions.size();

        // 查找并移除与指定对象关联的订阅
        auto subIt = std::remove_if(subscriptions.begin(), subscriptions.end(),
                                   [object, &resourcesToClean](const Subscription& sub) {
                                       if (sub.receiver == object && sub.listenerData && sub.cleanupFunc) {
                                           resourcesToClean.append({sub.listenerData, sub.cleanupFunc});
                                       }
                                       return sub.receiver == object;
                                   });

        if (subIt != subscriptions.end()) {
            size_t removed = originalSize - subscriptions.size();
            removedCount += removed;
            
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

    qDebug() << "Unsubscribed all" << removedCount << "subscriptions for object" << object;

    // 解锁后再清理资源，避免死锁
    locker.unlock();

    // 清理资源
    for (const auto& resource : resourcesToClean) {
        if (resource.first && resource.second) {
            try {
                resource.second(resource.first);
            } catch (const std::exception& e) {
                qWarning() << "Exception during resource cleanup:" << e.what();
            } catch (...) {
                qWarning() << "Unknown exception during resource cleanup";
            }
        }
    }
    
    return removedCount;
}

// 取消对象的所有订阅（兼容旧版本）
void EventBus::unsubscribeAllForObject(QObject* object) {
    unsubscribeAll(object);
}

void EventBus::unsubscribeAll() {
    QMutexLocker locker(&m_mutex);
    
    // 存储需要清理的资源信息
    QList<std::pair<void*, std::function<void(void*)>>> resourcesToClean;
    size_t subscriptionCount = 0;
    
    // 收集所有资源
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        const QList<Subscription>& subscriptions = it.value();
        subscriptionCount += subscriptions.size();
        
        for (const auto& subscription : subscriptions) {
            if (subscription.listenerData && subscription.cleanupFunc) {
                resourcesToClean.append({subscription.listenerData, subscription.cleanupFunc});
            }
        }
    }
    
    qDebug() << "Unsubscribing all" << subscriptionCount << "subscriptions";
    
    // 清空所有监听器列表
    m_listeners.clear();
    
    // 解锁后再清理资源，避免死锁
    locker.unlock();
    
    // 执行清理函数
    size_t cleanedCount = 0;
    for (const auto& resource : resourcesToClean) {
        if (resource.first && resource.second) {
            try {
                resource.second(resource.first);
                cleanedCount++;
            } catch (const std::exception& e) {
                qWarning() << "Exception during resource cleanup:" << e.what();
            } catch (...) {
                qWarning() << "Unknown exception during resource cleanup";
            }
        }
    }
    
    qDebug() << "Completed unsubscribeAll, cleaned up" << cleanedCount << "resources";
}

bool EventBus::isValidSubscription(uint64_t subscriptionId) const {
    if (subscriptionId == 0) {
        return false;
    }
    
    QMutexLocker locker(&m_mutex);
    
    // 遍历所有事件类型查找订阅ID
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        const QList<Subscription>& subscriptions = it.value();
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
    
    size_t totalCount = 0;
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        totalCount += it.value().size();
    }
    
    return totalCount;
}

bool EventBus::isObjectValid(const QObject* obj) const {
    if (!obj) {
        return false;
    }
    
    // 在Qt中，对象被销毁后其线程指针会变为nullptr
    // 这是一种简单但不够完全可靠的检查方法
    return obj->thread() != nullptr;
}

void EventBus::cleanExpiredSubscriptions() {
    QMutexLocker locker(&m_mutex);
    
    // 标记需要删除的事件类型
    QList<std::type_index> typesToRemove;
    // 用于存储需要清理的资源
    QList<std::pair<void*, std::function<void(void*)>>> resourcesToClean;
    
    // 统计过期订阅数量
    size_t expiredCount = 0;
    
    // 遍历所有事件类型的监听器列表
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        const std::type_index& eventType = it.key();
        QList<Subscription>& subscriptions = it.value();
        
        // 查找并移除过期的订阅
        auto subIt = std::remove_if(subscriptions.begin(), subscriptions.end(),
                                   [&resourcesToClean, &expiredCount](const Subscription& sub) {
                                       bool isExpired = sub.isExpired();
                                       if (isExpired) {
                                           expiredCount++;
                                           if (sub.listenerData && sub.cleanupFunc) {
                                               resourcesToClean.append({sub.listenerData, sub.cleanupFunc});
                                           }
                                       }
                                       return isExpired;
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
    
    if (expiredCount > 0) {
        qDebug() << "Cleaned up" << expiredCount << "expired subscriptions";
    }
    
    // 解锁后再清理资源，避免死锁
    locker.unlock();
    
    // 清理资源
    for (const auto& resource : resourcesToClean) {
        if (resource.first && resource.second) {
            try {
                resource.second(resource.first);
            } catch (const std::exception& e) {
                qWarning() << "Exception during resource cleanup:" << e.what();
            } catch (...) {
                qWarning() << "Unknown exception during resource cleanup";
            }
        }
    }
}

void EventBus::handleEventInMainThread(const QVariant& eventVariant, const QString& eventTypeName) {
    // 确保我们在主线程中处理事件
    QCoreApplication* app = QCoreApplication::instance();
    if (!app || QThread::currentThread() != app->thread()) {
        qWarning() << "EventBus::handleEventInMainThread called from non-main thread or app instance is null";
        return;
    }
    
    // 遍历所有注册的事件类型
    QMutexLocker locker(&m_mutex);
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        std::string typeName = it.key().name();
        if (QString::fromStdString(typeName).contains(eventTypeName)) {
            // 找到匹配的事件类型，复制订阅列表以避免在回调期间锁定
            QList<Subscription> subscriptionsCopy = it.value();
            
            // 解锁以允许回调中进行其他操作
            locker.unlock();
            
            // 分发事件到所有监听器
            for (const auto& subscription : subscriptionsCopy) {
                try {
                    // 在调用监听器前检查对象是否有效
                    if (!subscription.receiver || isObjectValid(subscription.receiver)) {
                        subscription.listenerFunc(subscription.listenerData, eventVariant);
                    }
                } catch (const std::exception& e) {
                    qWarning() << "Exception in event listener:" << e.what();
                } catch (...) {
                    qWarning() << "Unknown exception in event listener";
                }
            }
            
            return;
        }
    }
    
    // 如果找不到匹配的事件类型，记录警告
    qWarning() << "EventBus::handleEventInMainThread: No listeners found for event type:" << eventTypeName;
}

// 模板方法实现

// 发布事件模板方法，支持在任意线程中发布事件
// T 必须是 Event 的派生类
// event 是事件对象的引用
// 注意：publish和publishOnMainThread方法的模板实现已经在头文件中定义
// 这里不再重复实现，避免编译错误


// 特化订阅方法模板，为不同类型的监听器提供具体实现

// 注意：std::function版本的subscribe方法实现已经在头文件中定义
// 这里不再重复实现，避免编译错误

// 添加常用事件类型的显式模板实例化，避免链接错误
// 这里只是占位，实际使用时应该替换为项目中实际的事件类型
// 注意：需要在使用EventBus的地方包含对应的事件头文件

// 为Event基类提供基本的模板实例化
// 在实际应用中，应该为每个具体的事件类型添加实例化

// 定义一个基础事件类用于模板实例化
class BasicEvent : public Event {
    Q_GADGET
public:
    BasicEvent() = default;
    ~BasicEvent() override = default;
    
    std::string getTypeName() const override {
        return "BasicEvent";
    }
};

// 为BasicEvent注册元类型
Q_DECLARE_METATYPE(BasicEvent)

// 包含必要的moc文件
#include "EventBus.moc"

// 注意：subscribe方法的模板实现已经在头文件中定义
// 这里不再重复实现，避免编译错误