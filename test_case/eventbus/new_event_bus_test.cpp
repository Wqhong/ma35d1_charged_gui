#include <gtest/gtest.h>
#include <memory>
#include <thread>
#include <atomic>
#include <vector>
#include <iostream>
#include <chrono>
#include "../../src/infrastructure/eventbus/EventBus.h"
#include "../../src/infrastructure/eventbus/IEvent.h"
#include "../../src/infrastructure/eventbus/IEventBus.h"

// 测试事件类1
class TestEvent1 : public IEvent {
public:
    TestEvent1(int id = 0, const std::string& data = "") 
        : m_id(id), m_data(data), m_timestamp(0), m_source(nullptr), m_canceled(false) {
        m_timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
    
    std::type_index getEventType() const override {
        return typeid(TestEvent1);
    }
    
    std::string getEventName() const override {
        return "TestEvent1";
    }
    
    uint64_t getTimestamp() const override {
        return m_timestamp;
    }
    
    void setSource(const void* source) override {
        m_source = source;
    }
    
    const void* getSource() const override {
        return m_source;
    }
    
    bool isCanceled() const override {
        return m_canceled;
    }
    
    void cancel() override {
        m_canceled = true;
    }
    
    // 测试数据
    int getId() const { return m_id; }
    const std::string& getData() const { return m_data; }
    
private:
    int m_id;
    std::string m_data;
    uint64_t m_timestamp;
    const void* m_source;
    bool m_canceled;
};

// 测试事件类2
class TestEvent2 : public IEvent {
public:
    TestEvent2(double value = 0.0, bool flag = false) 
        : m_value(value), m_flag(flag), m_timestamp(0), m_source(nullptr), m_canceled(false) {
        m_timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
    
    std::type_index getEventType() const override {
        return typeid(TestEvent2);
    }
    
    std::string getEventName() const override {
        return "TestEvent2";
    }
    
    uint64_t getTimestamp() const override {
        return m_timestamp;
    }
    
    void setSource(const void* source) override {
        m_source = source;
    }
    
    const void* getSource() const override {
        return m_source;
    }
    
    bool isCanceled() const override {
        return m_canceled;
    }
    
    void cancel() override {
        m_canceled = true;
    }
    
    // 测试数据
    double getValue() const { return m_value; }
    bool getFlag() const { return m_flag; }
    
private:
    double m_value;
    bool m_flag;
    uint64_t m_timestamp;
    const void* m_source;
    bool m_canceled;
};

// 测试对象类，用于测试成员函数订阅
class TestEventListener {
public:
    TestEventListener() : m_receivedEvent1(false), m_receivedEvent2(false), 
                          m_event1Id(0), m_event2Value(0.0) {}
    
    void onEvent1(const TestEvent1& event) {
        m_receivedEvent1 = true;
        m_event1Id = event.getId();
        m_event1Data = event.getData();
    }
    
    void onEvent2(const TestEvent2& event) {
        m_receivedEvent2 = true;
        m_event2Value = event.getValue();
        m_event2Flag = event.getFlag();
    }
    
    // 验证方法
    bool hasReceivedEvent1() const { return m_receivedEvent1; }
    bool hasReceivedEvent2() const { return m_receivedEvent2; }
    int getEvent1Id() const { return m_event1Id; }
    const std::string& getEvent1Data() const { return m_event1Data; }
    double getEvent2Value() const { return m_event2Value; }
    bool getEvent2Flag() const { return m_event2Flag; }
    
    // 重置状态
    void reset() {
        m_receivedEvent1 = false;
        m_receivedEvent2 = false;
        m_event1Id = 0;
        m_event1Data.clear();
        m_event2Value = 0.0;
        m_event2Flag = false;
    }
    
private:
    bool m_receivedEvent1;
    bool m_receivedEvent2;
    int m_event1Id;
    std::string m_event1Data;
    double m_event2Value;
    bool m_event2Flag;
};

// 测试基本的订阅和发布功能
TEST(NewEventBusTest, BasicSubscriptionAndPublish) {
    auto& eventBus = EventBus::getInstance();
    ASSERT_TRUE(eventBus.initialize());
    
    // 重置接收状态
    bool received = false;
    int receivedId = 0;
    std::string receivedData;
    
    // 订阅事件
    auto subscriptionId = eventBus.subscribe<TestEvent1>(
        [&received, &receivedId, &receivedData](const TestEvent1& event) {
            received = true;
            receivedId = event.getId();
            receivedData = event.getData();
        }
    );
    
    // 发布事件
    TestEvent1 event(42, "test data");
    size_t publishedCount = eventBus.publish(event);
    
    // 验证事件是否被正确接收
    EXPECT_EQ(publishedCount, 1);
    EXPECT_TRUE(received);
    EXPECT_EQ(receivedId, 42);
    EXPECT_EQ(receivedData, "test data");
    
    // 取消订阅
    EXPECT_TRUE(eventBus.unsubscribe(subscriptionId));
    
    // 再次发布事件（不应被接收）
    received = false;
    receivedId = 0;
    receivedData.clear();
    
    TestEvent1 event2(100, "after unsubscribe");
    publishedCount = eventBus.publish(event2);
    
    // 验证事件没有被接收
    EXPECT_EQ(publishedCount, 0);
    EXPECT_FALSE(received);
    
    // 关闭事件总线
    eventBus.shutdown();
}

// 测试对象成员函数订阅
TEST(NewEventBusTest, ObjectMemberSubscription) {
    auto& eventBus = Infrastructure::EventBus::getInstance();
    ASSERT_TRUE(eventBus.initialize());
    
    TestEventListener listener;
    
    // 订阅事件到对象成员函数
    auto subscriptionId1 = eventBus.subscribe<TestEvent1>(&listener, &TestEventListener::onEvent1);
    auto subscriptionId2 = eventBus.subscribe<TestEvent2>(&listener, &TestEventListener::onEvent2);
    
    // 发布事件1
    TestEvent1 event1(42, "test data");
    size_t publishedCount1 = eventBus.publish(event1);
    
    // 验证事件1是否被正确接收
    EXPECT_EQ(publishedCount1, 1);
    EXPECT_TRUE(listener.hasReceivedEvent1());
    EXPECT_FALSE(listener.hasReceivedEvent2());
    EXPECT_EQ(listener.getEvent1Id(), 42);
    EXPECT_EQ(listener.getEvent1Data(), "test data");
    
    // 重置状态
    listener.reset();
    
    // 发布事件2
    TestEvent2 event2(3.14, true);
    size_t publishedCount2 = eventBus.publish(event2);
    
    // 验证事件2是否被正确接收
    EXPECT_EQ(publishedCount2, 1);
    EXPECT_FALSE(listener.hasReceivedEvent1());
    EXPECT_TRUE(listener.hasReceivedEvent2());
    EXPECT_EQ(listener.getEvent2Value(), 3.14);
    EXPECT_TRUE(listener.getEvent2Flag());
    
    // 取消订阅
    EXPECT_TRUE(eventBus.unsubscribe(subscriptionId1));
    EXPECT_TRUE(eventBus.unsubscribe(subscriptionId2));
    
    // 关闭事件总线
    eventBus.shutdown();
}

// 测试多个订阅者
TEST(NewEventBusTest, MultipleSubscribers) {
    auto& eventBus = Infrastructure::EventBus::getInstance();
    ASSERT_TRUE(eventBus.initialize());
    
    // 创建多个订阅者
    std::atomic<int> receivedCount(0);
    const int numSubscribers = 5;
    std::vector<SubscriptionId> subscriptionIds;
    
    for (int i = 0; i < numSubscribers; ++i) {
        auto id = eventBus.subscribe<TestEvent1>(
            [&receivedCount](const TestEvent1&) {
                receivedCount++;
            }
        );
        subscriptionIds.push_back(id);
    }
    
    // 发布事件
    TestEvent1 event(42, "multi subscriber test");
    size_t publishedCount = eventBus.publish(event);
    
    // 验证所有订阅者都收到了事件
    EXPECT_EQ(publishedCount, numSubscribers);
    EXPECT_EQ(receivedCount, numSubscribers);
    
    // 取消所有订阅
    for (auto id : subscriptionIds) {
        EXPECT_TRUE(eventBus.unsubscribe(id));
    }
    
    // 关闭事件总线
    eventBus.shutdown();
}

// 测试多线程发布事件
TEST(NewEventBusTest, MultiThreadedPublish) {
    auto& eventBus = Infrastructure::EventBus::getInstance();
    ASSERT_TRUE(eventBus.initialize());
    
    // 创建共享计数器跟踪接收到的事件数量
    std::atomic<int> receivedCount(0);
    const int numEvents = 1000;
    
    // 订阅事件
    auto subscriptionId = eventBus.subscribe<TestEvent1>(
        [&receivedCount](const TestEvent1&) {
            receivedCount++;
        }
    );
    
    // 创建多个线程同时发布事件
    const int numThreads = 10;
    std::vector<std::thread> threads;
    
    for (int i = 0; i < numThreads; ++i) {
        threads.emplace_back([&eventBus, i, numEvents, numThreads]() {
            const int eventsPerThread = numEvents / numThreads;
            for (int j = 0; j < eventsPerThread; ++j) {
                TestEvent1 event(i * 1000 + j, "multi-thread test");
                eventBus.publish(event);
                // 小延迟以增加线程交错的可能性
                std::this_thread::sleep_for(std::chrono::microseconds(5));
            }
        });
    }
    
    // 等待所有线程完成
    for (auto& thread : threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    
    // 给事件总线一点时间处理所有事件
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    // 验证所有事件都被接收
    EXPECT_EQ(receivedCount, numEvents);
    
    // 取消订阅
    EXPECT_TRUE(eventBus.unsubscribe(subscriptionId));
    
    // 关闭事件总线
    eventBus.shutdown();
}

// 测试取消特定类型的所有订阅
TEST(NewEventBusTest, UnsubscribeAllOfType) {
    auto& eventBus = Infrastructure::EventBus::getInstance();
    ASSERT_TRUE(eventBus.initialize());
    
    // 订阅多种类型的事件
    std::vector<SubscriptionId> event1Subscriptions;
    std::vector<SubscriptionId> event2Subscriptions;
    
    const int numEvent1Subscribers = 3;
    const int numEvent2Subscribers = 2;
    
    for (int i = 0; i < numEvent1Subscribers; ++i) {
        auto id = eventBus.subscribe<TestEvent1>([](const TestEvent1&) {});
        event1Subscriptions.push_back(id);
    }
    
    for (int i = 0; i < numEvent2Subscribers; ++i) {
        auto id = eventBus.subscribe<TestEvent2>([](const TestEvent2&) {});
        event2Subscriptions.push_back(id);
    }
    
    // 验证初始订阅数量
    EXPECT_EQ(eventBus.template getSubscriptionCount<TestEvent1>(), numEvent1Subscribers);
    EXPECT_EQ(eventBus.template getSubscriptionCount<TestEvent2>(), numEvent2Subscribers);
    
    // 取消TestEvent1类型的所有订阅
    size_t canceledCount = eventBus.template unsubscribeAll<TestEvent1>();
    EXPECT_EQ(canceledCount, numEvent1Subscribers);
    
    // 验证取消后的订阅数量
    EXPECT_EQ(eventBus.template getSubscriptionCount<TestEvent1>(), 0);
    EXPECT_EQ(eventBus.template getSubscriptionCount<TestEvent2>(), numEvent2Subscribers);
    
    // 取消所有订阅
    canceledCount = eventBus.template unsubscribeAll<TestEvent2>();
    EXPECT_EQ(canceledCount, numEvent2Subscribers);
    
    // 关闭事件总线
    eventBus.shutdown();
}

// 测试事件取消功能
TEST(NewEventBusTest, EventCancellation) {
    auto& eventBus = EventBus::getInstance();
    ASSERT_TRUE(eventBus.initialize());
    
    // 创建一个可以取消事件的订阅者
    std::atomic<bool> eventCanceled(false);
    
    auto subscriptionId = eventBus.subscribe<TestEvent1>(
        [&eventCanceled](const TestEvent1& event) {
            if (event.isCanceled()) {
                eventCanceled = true;
            }
        }
    );
    
    // 发布普通事件
    TestEvent1 normalEvent(42, "normal event");
    eventBus.publish(normalEvent);
    
    // 验证事件没有被取消
    EXPECT_FALSE(eventCanceled);
    
    // 发布取消的事件
    TestEvent1 canceledEvent(100, "canceled event");
    canceledEvent.cancel();
    eventBus.publish(canceledEvent);
    
    // 验证事件已被取消
    EXPECT_TRUE(eventCanceled);
    
    // 取消订阅
    EXPECT_TRUE(eventBus.unsubscribe(subscriptionId));
    
    // 关闭事件总线
    eventBus.shutdown();
}

// 测试事件总线初始化和关闭
TEST(NewEventBusTest, InitializeAndShutdown) {
    auto& eventBus = EventBus::getInstance();
    
    // 测试多次初始化
    EXPECT_TRUE(eventBus.initialize());
    EXPECT_TRUE(eventBus.initialize()); // 应该返回true，但实际上没有做任何操作
    
    // 订阅一个事件
    auto subscriptionId = eventBus.subscribe<TestEvent1>([](const TestEvent1&) {});
    EXPECT_EQ(eventBus.getSubscriptionCount(), 1);
    
    // 关闭事件总线
    eventBus.shutdown();
    
    // 验证关闭后所有订阅都被清除
    EXPECT_EQ(eventBus.getSubscriptionCount(), 0);
    
    // 测试再次初始化
    EXPECT_TRUE(eventBus.initialize());
    
    // 关闭事件总线
    eventBus.shutdown();
}

// 测试事件源设置
TEST(NewEventBusTest, EventSource) {
    auto& eventBus = EventBus::getInstance();
    ASSERT_TRUE(eventBus.initialize());
    
    // 存储接收到的事件源
    const void* receivedSource = nullptr;
    
    auto subscriptionId = eventBus.subscribe<TestEvent1>(
        [&receivedSource](const TestEvent1& event) {
            receivedSource = event.getSource();
        }
    );
    
    // 创建一个作为事件源的对象
    int sourceObject = 42;
    
    // 发布带有事件源的事件
    TestEvent1 event(100, "event with source");
    event.setSource(&sourceObject);
    eventBus.publish(event);
    
    // 验证事件源是否正确传递
    EXPECT_EQ(receivedSource, &sourceObject);
    
    // 取消订阅
    EXPECT_TRUE(eventBus.unsubscribe(subscriptionId));
    
    // 关闭事件总线
    eventBus.shutdown();
}

// 测试清理过期订阅
TEST(NewEventBusTest, CleanupExpiredSubscriptions) {
    // 注意：这个测试假设EventBus有一个清理过期订阅的机制
    // 根据当前的实现，EventBus可能没有自动过期机制
    // 这个测试主要是为了完整性，实际的过期机制可能需要在EventBus中添加
    
    auto& eventBus = EventBus::getInstance();
    ASSERT_TRUE(eventBus.initialize());
    
    // 订阅一些事件
    std::vector<SubscriptionId> subscriptionIds;
    for (int i = 0; i < 5; ++i) {
        auto id = eventBus.subscribe<TestEvent1>([](const TestEvent1&) {});
        subscriptionIds.push_back(id);
    }
    
    // 验证初始订阅数量
    EXPECT_EQ(eventBus.getSubscriptionCount(), 5);
    
    // 手动取消一些订阅
    for (size_t i = 0; i < subscriptionIds.size() / 2; ++i) {
        eventBus.unsubscribe(subscriptionIds[i]);
    }
    
    // 调用清理方法（当前实现可能没有实际效果）
    size_t cleanedCount = eventBus.cleanupExpiredSubscriptions();
    
    // 验证清理后的订阅数量
    EXPECT_EQ(eventBus.getSubscriptionCount(), subscriptionIds.size() / 2);
    
    // 取消剩余订阅
    for (size_t i = subscriptionIds.size() / 2; i < subscriptionIds.size(); ++i) {
        eventBus.unsubscribe(subscriptionIds[i]);
    }
    
    // 关闭事件总线
    eventBus.shutdown();
}