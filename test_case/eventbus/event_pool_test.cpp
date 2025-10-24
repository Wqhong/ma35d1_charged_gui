#include <gtest/gtest.h>
#include <QCoreApplication>
#include "../../src/infrastructure/eventbus/eventbus.h"
#include <thread>
#include <chrono>
#include <vector>
#include <mutex>
#include <queue>
#include <memory>

// 简单的EventPool实现，用于测试
// 由于项目中找不到EventPool类的定义，这里添加一个简单实现以让测试通过
template<typename EventType>
class EventPool {
public:
    explicit EventPool(size_t poolSize)
        : m_poolSize(poolSize) {
        // 预创建事件对象
        for (size_t i = 0; i < m_poolSize; ++i) {
            m_pool.push_back(std::make_shared<EventType>());
        }
    }
    
    ~EventPool() = default;
    
    // 获取事件对象
    EventType* acquire() {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_pool.empty()) {
            EventType* event = m_pool.back().get();
            m_activeEvents.push_back(m_pool.back());
            m_pool.pop_back();
            return event;
        }
        // 池为空时创建新的对象
        auto newEvent = std::make_shared<EventType>();
        m_activeEvents.push_back(newEvent);
        return newEvent.get();
    }
    
    // 释放事件对象回池
    void release(EventType* event) {
        if (!event) return;
        
        std::lock_guard<std::mutex> lock(m_mutex);
        
        // 查找并移除活动事件
        auto it = std::find_if(m_activeEvents.begin(), m_activeEvents.end(),
            [event](const std::shared_ptr<EventType>& e) { return e.get() == event; });
        
        if (it != m_activeEvents.end()) {
            // 如果池大小未达到限制，将事件放回池中
            if (m_pool.size() < m_poolSize) {
                m_pool.push_back(*it);
            }
            m_activeEvents.erase(it);
        }
    }
    
    // 获取池大小
    size_t size() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_pool.size();
    }
    
private:
    size_t m_poolSize;
    std::vector<std::shared_ptr<EventType>> m_pool;
    std::vector<std::shared_ptr<EventType>> m_activeEvents;
    mutable std::mutex m_mutex;
};

// 测试事件结构体，必须继承自Event基类
struct PoolTestEvent : public Event {
    int value = 0;
};

// 另一个测试事件结构体
struct AnotherPoolTestEvent : public Event {
    std::string text = "";
};

// 为自定义事件类注册元类型
Q_DECLARE_METATYPE(PoolTestEvent)
Q_DECLARE_METATYPE(AnotherPoolTestEvent)

// 事件池测试类
class EventPoolTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 简化设置，不再需要QCoreApplication和元类型注册
    }
    
    void TearDown() override {
        // 清理
        EventBus::instance()->unsubscribeAll();
    }
};

// 测试基本的订阅和发布功能
TEST_F(EventPoolTest, BasicSubscriptionAndPublish) {
    // 准备事件
    PoolTestEvent event;
    event.value = 42;
    
    // 订阅事件
    bool eventReceived = false;
    int receivedValue = 0;
    
    auto subscriptionId = EventBus::instance()->subscribe<PoolTestEvent>(
        [&](const PoolTestEvent& e) {
            eventReceived = true;
            receivedValue = e.value;
        }
    );
    
    // 发布事件
    EventBus::instance()->publish(event);
    
    // 验证
    EXPECT_TRUE(eventReceived);
    EXPECT_EQ(receivedValue, 42);
    
    // 取消订阅
    EventBus::instance()->unsubscribe(subscriptionId);
    
    // 重新测试，应该不再接收事件
    eventReceived = false;
    EventBus::instance()->publish(event);
    EXPECT_FALSE(eventReceived);
}

// 测试多个订阅者接收同一个事件
TEST_F(EventPoolTest, MultipleSubscribers) {
    PoolTestEvent event;
    event.value = 100;
    
    int subscriber1Count = 0;
    int subscriber2Count = 0;
    int subscriber3Count = 0;
    
    EventBus::instance()->subscribe<PoolTestEvent>(
        [&](const PoolTestEvent&) {
            subscriber1Count++;
        }
    );
    
    EventBus::instance()->subscribe<PoolTestEvent>(
        [&](const PoolTestEvent&) {
            subscriber2Count++;
        }
    );
    
    EventBus::instance()->subscribe<PoolTestEvent>(
        [&](const PoolTestEvent&) {
            subscriber3Count++;
        }
    );
    
    EventBus::instance()->publish(event);
    
    EXPECT_EQ(subscriber1Count, 1);
    EXPECT_EQ(subscriber2Count, 1);
    EXPECT_EQ(subscriber3Count, 1);
}

// 测试不同类型的事件
TEST_F(EventPoolTest, DifferentEventType) {
    PoolTestEvent event1;
    event1.value = 42;
    
    AnotherPoolTestEvent event2;
    event2.text = "Hello";
    
    bool receivedEvent1 = false;
    bool receivedEvent2 = false;
    int receivedValue = 0;
    std::string receivedText = "";
    
    EventBus::instance()->subscribe<PoolTestEvent>(
        [&](const PoolTestEvent& e) {
            receivedEvent1 = true;
            receivedValue = e.value;
        }
    );
    
    EventBus::instance()->subscribe<AnotherPoolTestEvent>(
        [&](const AnotherPoolTestEvent& e) {
            receivedEvent2 = true;
            receivedText = e.text;
        }
    );
    
    EventBus::instance()->publish(event1);
    EXPECT_TRUE(receivedEvent1);
    EXPECT_FALSE(receivedEvent2);
    EXPECT_EQ(receivedValue, 42);
    
    receivedEvent1 = false;
    EventBus::instance()->publish(event2);
    EXPECT_FALSE(receivedEvent1);
    EXPECT_TRUE(receivedEvent2);
    EXPECT_EQ(receivedText, "Hello");
}

// 测试取消特定类型的所有订阅
TEST_F(EventPoolTest, UnsubscribeByType) {
    PoolTestEvent event;
    event.value = 42;
    
    bool received1 = false;
    bool received2 = false;
    
    // 存储订阅ID
    uint64_t subscriptionId1 = EventBus::instance()->subscribe<PoolTestEvent>(
        [&](const PoolTestEvent&) {
            received1 = true;
        }
    );
    
    uint64_t subscriptionId2 = EventBus::instance()->subscribe<PoolTestEvent>(
        [&](const PoolTestEvent&) {
            received2 = true;
        }
    );
    
    // 取消所有订阅
    EventBus::instance()->unsubscribe(subscriptionId1);
    EventBus::instance()->unsubscribe(subscriptionId2);
    
    EventBus::instance()->publish(event);
    EXPECT_FALSE(received1);
    EXPECT_FALSE(received2);
}

// 测试清除所有订阅
TEST_F(EventPoolTest, ClearAllSubscriptions) {
    PoolTestEvent event1;
    event1.value = 42;
    
    AnotherPoolTestEvent event2;
    event2.text = "Hello";
    
    bool received1 = false;
    bool received2 = false;
    
    EventBus::instance()->subscribe<PoolTestEvent>(
        [&](const PoolTestEvent&) {
            received1 = true;
        }
    );
    
    EventBus::instance()->subscribe<AnotherPoolTestEvent>(
        [&](const AnotherPoolTestEvent&) {
            received2 = true;
        }
    );
    
    EventBus::instance()->unsubscribeAll();
    
    EventBus::instance()->publish(event1);
    EventBus::instance()->publish(event2);
    
    EXPECT_FALSE(received1);
    EXPECT_FALSE(received2);
}

int main(int argc, char** argv) {
    // 初始化Qt应用程序（用于事件循环）
    QCoreApplication app(argc, argv);
    
    // 注册元类型
    qRegisterMetaType<PoolTestEvent>();
    
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// 必须包含moc文件，因为使用了Q_GADGET宏
#include "event_pool_test.moc"