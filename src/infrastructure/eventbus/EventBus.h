#ifndef EVENTBUS_H
#define EVENTBUS_H

#include "IEventBus.h"
#include <functional>
#include <unordered_map>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <thread>
#include <queue>

/**
 * @brief 事件订阅信息结构
 */
struct SubscriptionInfo {
    // 订阅ID
    SubscriptionId id;
    // 事件类型
    std::type_index eventType;
    // 事件处理函数
    GenericEventHandler handler;
    // 订阅时间戳（毫秒）
    uint64_t timestamp;
    // 事件源对象（可选）
    const void* source;
    // 是否活跃
    bool isActive;

    // 自定义构造函数，确保eventType有值
    SubscriptionInfo(SubscriptionId subId, const std::type_index& type, GenericEventHandler func,
                     uint64_t ts = 0, const void* src = nullptr, bool active = true)
        : id(subId), eventType(type), handler(std::move(func)), timestamp(ts), source(src), isActive(active) {}
};

/**
 * @brief 事件总线实现类
 * 
 * 实现IEventBus接口的事件总线类，提供线程安全的事件发布和订阅机制
 * 支持异步事件处理和主线程事件分发
 */
class EventBus : public IEventBus {
public:
    /**
     * @brief 获取事件总线单例实例
     * @return 事件总线实例
     */
    static EventBus& getInstance();

    /**
     * @brief 构造函数
     */
    EventBus();
    
    /**
     * @brief 析构函数
     */
    ~EventBus() override;

    /**
     * @brief 取消特定ID的订阅
     * @param id 订阅ID
     * @return 是否取消成功
     */
    bool unsubscribe(SubscriptionId id) override;

    /**
     * @brief 取消与特定对象关联的所有订阅
     * @param object 对象指针
     * @return 取消的订阅数量
     */
    size_t unsubscribeAll(const void* object) override;

    /**
     * @brief 清理过期的订阅
     * @return 清理的订阅数量
     */
    size_t cleanupExpiredSubscriptions() override;

    /**
     * @brief 获取当前的订阅数量
     * @return 订阅数量
     */
    size_t getSubscriptionCount() const override;

    /**
     * @brief 初始化事件总线
     * @return 是否初始化成功
     */
    bool initialize();

    /**
     * @brief 关闭事件总线
     */
    void shutdown();

    /**
     * @brief 设置主线程ID
     * @param threadId 主线程ID
     */
    void setMainThreadId(std::thread::id threadId);

    /**
     * @brief 获取主线程ID
     * @return 主线程ID
     */
    std::thread::id getMainThreadId() const;

protected:
    /**
     * @brief 实现订阅的纯虚函数
     * @param eventType 事件类型
     * @param handler 事件处理函数
     * @param source 事件源对象
     * @return 订阅ID
     */
    SubscriptionId subscribeImpl(const std::type_index& eventType, GenericEventHandler handler, const void* source = nullptr) override;

    /**
     * @brief 实现取消特定类型所有订阅的纯虚函数
     * @param eventType 事件类型
     * @return 取消的订阅数量
     */
    size_t unsubscribeAllImpl(const std::type_index& eventType) override;

    /**
     * @brief 实现发布事件的纯虚函数
     * @param event 事件对象
     * @return 有多少个订阅者收到了事件
     */
    size_t publishImpl(const IEvent& event) override;

    /**
     * @brief 实现在主线程发布事件的纯虚函数
     * @param event 事件对象
     * @return 是否成功发布到主线程
     */
    bool publishOnMainThreadImpl(const IEvent& event) override;

    /**
     * @brief 实现获取特定类型事件订阅数量的纯虚函数
     * @param eventType 事件类型
     * @return 订阅数量
     */
    size_t getSubscriptionCountImpl(const std::type_index& eventType) const override;

private:
    /**
     * @brief 主线程事件分发循环
     */
    void eventDispatchLoop();

    /**
     * @brief 执行事件处理
     * @param event 事件对象
     */
    void processEvent(const IEvent& event);

    // 订阅信息映射（按订阅ID）
    std::unordered_map<SubscriptionId, SubscriptionInfo> m_subscriptionsById;
    // 订阅信息映射（按事件类型）
    std::unordered_map<std::type_index, std::vector<SubscriptionId>> m_subscriptionsByType;
    // 互斥锁，保证线程安全
    mutable std::mutex m_mutex;
    // 下一个订阅ID
    std::atomic<SubscriptionId> m_nextSubscriptionId;
    // 是否初始化
    std::atomic<bool> m_isInitialized;
    // 是否正在运行
    std::atomic<bool> m_isRunning;
    // 主线程ID
    std::thread::id m_mainThreadId;
    // 主线程事件队列
    std::queue<std::unique_ptr<IEvent>> m_mainThreadEventQueue;
    // 主线程事件队列互斥锁
    std::mutex m_mainThreadEventQueueMutex;
    // 主线程事件队列条件变量
    std::condition_variable m_mainThreadEventQueueCV;
    // 事件分发线程
    std::thread m_eventDispatchThread;
};

#endif // EVENTBUS_H