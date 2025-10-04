#include "EventBus.h"
#include "IEvent.h"
#include <iostream>
#include <chrono>

/**
 * @brief 获取事件总线单例实例
 * @return 事件总线实例
 */
EventBus& EventBus::getInstance() {
    static EventBus instance;
    return instance;
}

/**
 * @brief 构造函数
 */
EventBus::EventBus() 
    : m_nextSubscriptionId(1),
      m_isInitialized(false),
      m_isRunning(false) {
    // 初始化时设置当前线程为主线程
    m_mainThreadId = std::this_thread::get_id();
}

/**
 * @brief 析构函数
 */
EventBus::~EventBus() {
    // 确保在析构函数中关闭事件总线
    if (m_isRunning) {
        shutdown();
    }
}

/**
 * @brief 初始化事件总线
 * @return 是否初始化成功
 */
bool EventBus::initialize() {
    if (m_isInitialized) {
        return true;
    }

    try {
        m_isRunning = true;
        // 启动事件分发线程
        m_eventDispatchThread = std::thread(&EventBus::eventDispatchLoop, this);
        m_isInitialized = true;
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Failed to initialize EventBus: " << e.what() << std::endl;
        m_isRunning = false;
        m_isInitialized = false;
        return false;
    }
}

/**
 * @brief 关闭事件总线
 */
void EventBus::shutdown() {
    if (!m_isRunning) {
        return;
    }

    m_isRunning = false;
    m_mainThreadEventQueueCV.notify_one();

    if (m_eventDispatchThread.joinable()) {
        m_eventDispatchThread.join();
    }

    // 清空所有订阅
    { 
        std::lock_guard<std::mutex> lock(m_mutex);
        m_subscriptionsById.clear();
        m_subscriptionsByType.clear();
    }

    // 清空主线程事件队列
    { 
        std::lock_guard<std::mutex> lock(m_mainThreadEventQueueMutex);
        std::queue<std::unique_ptr<IEvent>> empty;
        std::swap(m_mainThreadEventQueue, empty);
    }

    m_isInitialized = false;
}

/**
 * @brief 设置主线程ID
 * @param threadId 主线程ID
 */
void EventBus::setMainThreadId(std::thread::id threadId) {
    m_mainThreadId = threadId;
}

/**
 * @brief 获取主线程ID
 * @return 主线程ID
 */
std::thread::id EventBus::getMainThreadId() const {
    return m_mainThreadId;
}

/**
 * @brief 实现订阅的纯虚函数
 * @param eventType 事件类型
 * @param handler 事件处理函数
 * @param source 事件源对象
 * @return 订阅ID
 */
SubscriptionId EventBus::subscribeImpl(const std::type_index& eventType, GenericEventHandler handler, const void* source) {
    SubscriptionId id = m_nextSubscriptionId++;
    
    // 使用自定义构造函数创建SubscriptionInfo对象
    uint64_t timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    SubscriptionInfo info(id, eventType, handler, timestamp, source, true);

    std::lock_guard<std::mutex> lock(m_mutex);
    m_subscriptionsById.insert({id, info});
    m_subscriptionsByType[eventType].push_back(id);

    return id;
}

/**
 * @brief 实现取消特定类型所有订阅的纯虚函数
 * @param eventType 事件类型
 * @return 取消的订阅数量
 */
size_t EventBus::unsubscribeAllImpl(const std::type_index& eventType) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_subscriptionsByType.find(eventType);
    if (it == m_subscriptionsByType.end()) {
        return 0;
    }

    size_t count = 0;
    for (SubscriptionId id : it->second) {
        auto subscriptionIt = m_subscriptionsById.find(id);
        if (subscriptionIt != m_subscriptionsById.end()) {
            m_subscriptionsById.erase(subscriptionIt);
            count++;
        }
    }

    m_subscriptionsByType.erase(it);
    return count;
}

/**
 * @brief 实现发布事件的纯虚函数
 * @param event 事件对象
 * @return 有多少个订阅者收到了事件
 */
size_t EventBus::publishImpl(const IEvent& event) {
    // 如果当前线程是主线程，则直接处理事件
    if (std::this_thread::get_id() == m_mainThreadId) {
        // 收集订阅者数量
        size_t subscriberCount = 0;
        std::type_index eventType = event.getEventType();
        
        { 
            std::lock_guard<std::mutex> lock(m_mutex);
            auto it = m_subscriptionsByType.find(eventType);
            if (it != m_subscriptionsByType.end()) {
                subscriberCount = it->second.size();
            }
        }
        
        processEvent(event);
        return subscriberCount;
    } else {
        // 否则，将事件发布到主线程
        return publishOnMainThreadImpl(event) ? 1 : 0;
    }
}

/**
 * @brief 实现在主线程发布事件的纯虚函数
 * @param event 事件对象
 * @return 是否成功发布到主线程
 */
bool EventBus::publishOnMainThreadImpl(const IEvent& /* event */) {
    try {
        // 注意：由于IEvent接口没有clone方法，这里简化实现
        // 实际应用中可能需要重新设计事件系统以支持主线程发布
        std::cerr << "EventBus::publishOnMainThreadImpl is not fully implemented due to missing clone method in IEvent interface" << std::endl;
        return false;
    } catch (const std::exception& e) {
        std::cerr << "Failed to publish event to main thread: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 实现获取特定类型事件订阅数量的纯虚函数
 * @param eventType 事件类型
 * @return 订阅数量
 */
size_t EventBus::getSubscriptionCountImpl(const std::type_index& eventType) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_subscriptionsByType.find(eventType);
    if (it == m_subscriptionsByType.end()) {
        return 0;
    }
    return it->second.size();
}

/**
 * @brief 取消特定ID的订阅
 * @param id 订阅ID
 * @return 是否取消成功
 */
bool EventBus::unsubscribe(SubscriptionId id) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_subscriptionsById.find(id);
    if (it == m_subscriptionsById.end()) {
        return false;
    }

    // 从类型映射中移除
    const std::type_index& eventType = it->second.eventType;
    auto typeIt = m_subscriptionsByType.find(eventType);
    if (typeIt != m_subscriptionsByType.end()) {
        auto& ids = typeIt->second;
        auto removeIt = std::remove(ids.begin(), ids.end(), id);
        if (removeIt != ids.end()) {
            ids.erase(removeIt, ids.end());
            if (ids.empty()) {
                m_subscriptionsByType.erase(typeIt);
            }
        }
    }

    // 从ID映射中移除
    m_subscriptionsById.erase(it);
    return true;
}

/**
 * @brief 取消与特定对象关联的所有订阅
 * @param object 对象指针
 * @return 取消的订阅数量
 */
size_t EventBus::unsubscribeAll(const void* object) {
    if (!object) {
        return 0;
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<SubscriptionId> idsToRemove;

    // 查找与指定对象关联的所有订阅ID
    for (const auto& pair : m_subscriptionsById) {
        if (pair.second.source == object) {
            idsToRemove.push_back(pair.first);
        }
    }

    // 从订阅映射中移除这些ID
    size_t removedCount = 0;
    for (SubscriptionId id : idsToRemove) {
        auto it = m_subscriptionsById.find(id);
        if (it != m_subscriptionsById.end()) {
            // 从类型映射中移除
            const std::type_index& eventType = it->second.eventType;
            auto typeIt = m_subscriptionsByType.find(eventType);
            if (typeIt != m_subscriptionsByType.end()) {
                auto& ids = typeIt->second;
                auto removeIt = std::remove(ids.begin(), ids.end(), id);
                if (removeIt != ids.end()) {
                    ids.erase(removeIt, ids.end());
                    if (ids.empty()) {
                        m_subscriptionsByType.erase(typeIt);
                    }
                }
            }

            // 从ID映射中移除
            m_subscriptionsById.erase(it);
            removedCount++;
        }
    }

    return removedCount;
}

/**
 * @brief 清理过期的订阅
 * @return 清理的订阅数量
 */
size_t EventBus::cleanupExpiredSubscriptions() {
    // 注意：此方法未完全实现，因为在当前设计中没有设置订阅的过期时间
    // 实际实现时需要根据具体需求进行修改
    std::cerr << "EventBus::cleanupExpiredSubscriptions is not fully implemented" << std::endl;
    return 0;
}

/**
 * @brief 获取当前的订阅数量
 * @return 订阅数量
 */
size_t EventBus::getSubscriptionCount() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_subscriptionsById.size();
}

/**
 * @brief 主线程事件分发循环
 */
void EventBus::eventDispatchLoop() {
    while (m_isRunning) {
        std::unique_ptr<IEvent> event;
        
        { 
            std::unique_lock<std::mutex> lock(m_mainThreadEventQueueMutex);
            // 等待事件或退出信号
            m_mainThreadEventQueueCV.wait(lock, [this] {
                return !m_isRunning || !m_mainThreadEventQueue.empty();
            });
            
            if (!m_isRunning && m_mainThreadEventQueue.empty()) {
                break;
            }
            
            if (!m_mainThreadEventQueue.empty()) {
                event = std::move(m_mainThreadEventQueue.front());
                m_mainThreadEventQueue.pop();
            }
        }
        
        if (event) {
            processEvent(*event);
        }
    }
}

/**
 * @brief 执行事件处理
 * @param event 事件对象
 */
void EventBus::processEvent(const IEvent& event) {
    std::vector<GenericEventHandler> handlers;
    std::type_index eventType = event.getEventType();
    
    // 收集处理函数
    { 
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_subscriptionsByType.find(eventType);
        if (it != m_subscriptionsByType.end()) {
            for (SubscriptionId id : it->second) {
                auto subscriptionIt = m_subscriptionsById.find(id);
                if (subscriptionIt != m_subscriptionsById.end() && subscriptionIt->second.isActive) {
                    handlers.push_back(subscriptionIt->second.handler);
                }
            }
        }
    }
    
    // 执行处理函数
    for (const auto& handler : handlers) {
        try {
            handler(event);
        } catch (const std::exception& e) {
            std::cerr << "Exception in event handler: " << e.what() << std::endl;
        }
    }
}