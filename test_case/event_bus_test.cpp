#include "gtest/gtest.h"
#include "common/eventbus.h"
#include <QCoreApplication>
#include <QThread>
#include <atomic>
#include <chrono>
#include <vector>

// 定义测试事件类
class TestEvent : public Event {
public:
    TestEvent(int value = 0) : value_(value) {}
    int value() const { return value_; }
    void setValue(int value) { value_ = value; }

private:
    int value_;
};

class AnotherTestEvent : public Event {
public:
    AnotherTestEvent(const QString& message = "") : message_(message) {}
    QString message() const { return message_; }

private:
    QString message_;
};

// 测试事件总线的基本订阅与发布功能
TEST(EventBusTest, BasicSubscriptionAndPublish) {
    // 获取事件总线实例
    EventBus* bus = EventBus::instance();
    ASSERT_TRUE(bus != nullptr);

    // 计数器，用于验证事件是否被处理
    int eventCount = 0;
    int receivedValue = 0;

    // 创建订阅
    auto subscriptionId = bus->subscribe<TestEvent>([&eventCount, &receivedValue](const TestEvent& event) {
        eventCount++;
        receivedValue = event.value();
    });

    // 验证订阅成功
    ASSERT_TRUE(subscriptionId > 0);
    EXPECT_TRUE(bus->isValidSubscription(subscriptionId));

    // 发布事件
    TestEvent event(42);
    EXPECT_TRUE(bus->publish(event));

    // 验证事件被正确处理
    EXPECT_EQ(eventCount, 1);
    EXPECT_EQ(receivedValue, 42);

    // 取消订阅
    EXPECT_TRUE(bus->unsubscribe(subscriptionId));
    EXPECT_FALSE(bus->isValidSubscription(subscriptionId));

    // 再次发布事件，验证不再接收
    eventCount = 0;
    EXPECT_FALSE(bus->publish(TestEvent(100)));
    EXPECT_EQ(eventCount, 0);
}

// 测试对象级别的订阅
TEST(EventBusTest, ObjectLevelSubscription) {
    // 获取事件总线实例
    EventBus* bus = EventBus::instance();
    ASSERT_TRUE(bus != nullptr);

    // 测试对象类
    class TestObject : public QObject {
    public:
        TestObject() : eventCount(0), receivedValue(0) {}

        void handleTestEvent(const TestEvent& event) {
            eventCount++;
            receivedValue = event.value();
        }

        int eventCount;
        int receivedValue;
    };

    // 创建测试对象
    TestObject testObj;

    // 创建对象级别的订阅
    auto subscriptionId = bus->subscribe<TestEvent>(&testObj, &TestObject::handleTestEvent);

    // 验证订阅成功
    ASSERT_TRUE(subscriptionId > 0);
    EXPECT_TRUE(bus->isValidSubscription(subscriptionId));

    // 发布事件
    TestEvent event(123);
    EXPECT_TRUE(bus->publish(event));

    // 验证事件被正确处理
    EXPECT_EQ(testObj.eventCount, 1);
    EXPECT_EQ(testObj.receivedValue, 123);

    // 取消订阅
    EXPECT_TRUE(bus->unsubscribe(subscriptionId));
    EXPECT_FALSE(bus->isValidSubscription(subscriptionId));

    // 再次发布事件，验证不再接收
    testObj.eventCount = 0;
    bus->publish(TestEvent(456));
    EXPECT_EQ(testObj.eventCount, 0);
}

// 测试对象销毁后的自动清理
TEST(EventBusTest, ObjectDestructionCleanup) {
    // 获取事件总线实例
    EventBus* bus = EventBus::instance();
    ASSERT_TRUE(bus != nullptr);

    // 测试对象类
    class TestObject : public QObject {
    public:
        TestObject() : eventCount(0) {}
        void handleTestEvent(const TestEvent&) { eventCount++; }
        int eventCount;
    };

    uint64_t subscriptionId = 0;
    {
        // 创建测试对象并订阅
        TestObject* testObj = new TestObject();
        subscriptionId = bus->subscribe<TestEvent>(testObj, &TestObject::handleTestEvent);
        ASSERT_TRUE(subscriptionId > 0);
        
        // 验证订阅有效
        EXPECT_TRUE(bus->isValidSubscription(subscriptionId));
        
        // 发布事件，应该被处理
        TestEvent event(123);
        EXPECT_TRUE(bus->publish(event));
        EXPECT_EQ(testObj->eventCount, 1);
        
        // 销毁对象
        delete testObj;
    }
    
    // 清理过期订阅
    bus->cleanExpiredSubscriptions();
    
    // 验证订阅已失效
    EXPECT_FALSE(bus->isValidSubscription(subscriptionId));
    
    // 再次发布事件，不应被处理
    int externalCount = 0;
    auto externalSubId = bus->subscribe<TestEvent>([&externalCount](const TestEvent&) {
        externalCount++;
    });
    
    bus->publish(TestEvent(456));
    EXPECT_EQ(externalCount, 1);
    
    // 清理
    bus->unsubscribe(externalSubId);
}

// 测试多个监听器订阅同一事件
TEST(EventBusTest, MultipleSubscriptions) {
    // 获取事件总线实例
    EventBus* bus = EventBus::instance();
    ASSERT_TRUE(bus != nullptr);

    // 计数器，用于验证每个监听器是否都接收到事件
    int listener1Count = 0;
    int listener2Count = 0;

    // 创建两个不同的订阅
    auto subId1 = bus->subscribe<TestEvent>([&listener1Count](const TestEvent&) {
        listener1Count++;
    });

    auto subId2 = bus->subscribe<TestEvent>([&listener2Count](const TestEvent&) {
        listener2Count++;
    });

    // 验证订阅成功
    ASSERT_TRUE(subId1 > 0);
    ASSERT_TRUE(subId2 > 0);
    EXPECT_EQ(bus->getTotalSubscriptionCount(), 2);

    // 发布事件
    TestEvent event(789);
    EXPECT_TRUE(bus->publish(event));

    // 验证两个监听器都接收到了事件
    EXPECT_EQ(listener1Count, 1);
    EXPECT_EQ(listener2Count, 1);

    // 取消一个订阅
    EXPECT_TRUE(bus->unsubscribe(subId1));
    EXPECT_EQ(bus->getTotalSubscriptionCount(), 1);

    // 再次发布事件
    bus->publish(TestEvent(101));

    // 验证只有一个监听器接收到事件
    EXPECT_EQ(listener1Count, 1); // 这个不应该增加
    EXPECT_EQ(listener2Count, 2); // 这个应该增加到2

    // 清理：取消所有订阅
    EXPECT_TRUE(bus->unsubscribe(subId2));
    EXPECT_EQ(bus->getTotalSubscriptionCount(), 0);
}

// 测试取消所有订阅
TEST(EventBusTest, UnsubscribeAll) {
    // 获取事件总线实例
    EventBus* bus = EventBus::instance();
    ASSERT_TRUE(bus != nullptr);

    // 创建多个订阅
    auto subId1 = bus->subscribe<TestEvent>([](const TestEvent&) {});
    auto subId2 = bus->subscribe<AnotherTestEvent>([](const AnotherTestEvent&) {});
    auto subId3 = bus->subscribe<TestEvent>([](const TestEvent&) {});

    // 验证订阅成功
    ASSERT_TRUE(subId1 > 0);
    ASSERT_TRUE(subId2 > 0);
    ASSERT_TRUE(subId3 > 0);
    EXPECT_EQ(bus->getTotalSubscriptionCount(), 3);

    // 取消所有订阅
    EXPECT_TRUE(bus->unsubscribeAll());
    EXPECT_TRUE(bus->isEmpty());
    EXPECT_EQ(bus->getTotalSubscriptionCount(), 0);

    // 验证所有订阅都已取消
    EXPECT_FALSE(bus->isValidSubscription(subId1));
    EXPECT_FALSE(bus->isValidSubscription(subId2));
    EXPECT_FALSE(bus->isValidSubscription(subId3));
}

// 测试取消对象所有订阅
TEST(EventBusTest, UnsubscribeAllForObject) {
    // 获取事件总线实例
    EventBus* bus = EventBus::instance();
    ASSERT_TRUE(bus != nullptr);

    // 测试对象类
    class TestObject : public QObject {
    public:
        TestObject() {}
        void handleTestEvent(const TestEvent&) {}
        void handleAnotherEvent(const AnotherTestEvent&) {}
    };

    TestObject testObj;

    // 为同一对象创建多个不同事件的订阅
    auto subId1 = bus->subscribe<TestEvent>(&testObj, &TestObject::handleTestEvent);
    auto subId2 = bus->subscribe<AnotherTestEvent>(&testObj, &TestObject::handleAnotherEvent);
    
    // 同时创建其他对象的订阅作为对照
    int controlCount = 0;
    auto controlSubId = bus->subscribe<TestEvent>([&controlCount](const TestEvent&) {
        controlCount++;
    });

    // 验证订阅成功
    ASSERT_TRUE(subId1 > 0);
    ASSERT_TRUE(subId2 > 0);
    ASSERT_TRUE(controlSubId > 0);
    EXPECT_EQ(bus->getTotalSubscriptionCount(), 3);

    // 取消特定对象的所有订阅
    EXPECT_TRUE(bus->unsubscribeAllForObject(&testObj));
    EXPECT_EQ(bus->getTotalSubscriptionCount(), 1); // 应该只剩对照订阅

    // 验证特定对象的订阅已取消，其他订阅仍然有效
    EXPECT_FALSE(bus->isValidSubscription(subId1));
    EXPECT_FALSE(bus->isValidSubscription(subId2));
    EXPECT_TRUE(bus->isValidSubscription(controlSubId));

    // 发布事件验证
    bus->publish(TestEvent(123));
    EXPECT_EQ(controlCount, 1);

    // 清理
    bus->unsubscribe(controlSubId);
}

// 测试多线程发布事件
TEST(EventBusTest, MultiThreadedPublish) {
    // 获取事件总线实例
    EventBus* bus = EventBus::instance();
    ASSERT_TRUE(bus != nullptr);

    // 用于线程同步的变量
    std::atomic<int> eventCount(0);

    // 创建订阅
    auto subscriptionId = bus->subscribe<TestEvent>([&eventCount](const TestEvent&) {
        eventCount++;
    });

    // 验证订阅成功
    ASSERT_TRUE(subscriptionId > 0);

    // 创建多个线程同时发布事件
    const int THREAD_COUNT = 5;
    const int EVENTS_PER_THREAD = 10;
    std::vector<std::thread> threads;

    for (int i = 0; i < THREAD_COUNT; i++) {
        threads.emplace_back([bus, i]() {
            for (int j = 0; j < EVENTS_PER_THREAD; j++) {
                TestEvent event(i * 100 + j);
                bus->publish(event);
                // 小延迟，增加并发可能性
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        });
    }

    // 等待所有线程完成
    for (auto& thread : threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }

    // 验证所有事件都被处理
    EXPECT_EQ(eventCount.load(), THREAD_COUNT * EVENTS_PER_THREAD);

    // 清理：取消订阅
    EXPECT_TRUE(bus->unsubscribe(subscriptionId));
}

// 测试主线程发布
TEST(EventBusTest, PublishInMainThread) {
    // 确保有应用程序实例
    if (!QCoreApplication::instance()) {
        int argc = 0;
        char** argv = nullptr;
        new QCoreApplication(argc, argv);
    }

    // 获取事件总线实例
    EventBus* bus = EventBus::instance();
    ASSERT_TRUE(bus != nullptr);

    // 计数器，用于验证事件是否被处理
    std::atomic<int> eventCount(0);
    std::atomic<int> receivedValue(0);

    // 创建订阅
    auto subscriptionId = bus->subscribe<TestEvent>([&eventCount, &receivedValue](const TestEvent& event) {
        eventCount++;
        receivedValue = event.value();
    });

    // 验证订阅成功
    ASSERT_TRUE(subscriptionId > 0);

    // 模拟在非主线程中调用publishInMainThread
    std::thread worker([bus]() {
        TestEvent event(42);
        EXPECT_TRUE(bus->publishInMainThread(event));
    });

    // 等待工作线程完成
    if (worker.joinable()) {
        worker.join();
    }

    // 处理事件循环，确保事件被处理
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);

    // 验证事件被处理
    EXPECT_EQ(eventCount.load(), 1);
    EXPECT_EQ(receivedValue.load(), 42);

    // 清理
    EXPECT_TRUE(bus->unsubscribe(subscriptionId));
}

// 测试空事件总线
TEST(EventBusTest, EmptyEventBus) {
    // 获取事件总线实例
    EventBus* bus = EventBus::instance();
    ASSERT_TRUE(bus != nullptr);

    // 确保事件总线为空
    if (!bus->isEmpty()) {
        bus->unsubscribeAll();
    }

    EXPECT_TRUE(bus->isEmpty());
    EXPECT_EQ(bus->getTotalSubscriptionCount(), 0);

    // 发布事件到空的事件总线
    TestEvent event(42);
    EXPECT_FALSE(bus->publish(event));

    // 测试无效订阅ID
    EXPECT_FALSE(bus->unsubscribe(0));
    EXPECT_FALSE(bus->unsubscribe(999999));
    EXPECT_FALSE(bus->isValidSubscription(0));
}

// 测试异常处理
TEST(EventBusTest, ExceptionHandling) {
    // 获取事件总线实例
    EventBus* bus = EventBus::instance();
    ASSERT_TRUE(bus != nullptr);

    // 创建一个会抛出异常的订阅
    auto exceptionSubId = bus->subscribe<TestEvent>([](const TestEvent&) {
        throw std::runtime_error("Test exception");
    });

    // 创建一个正常的订阅作为对照
    int controlCount = 0;
    auto controlSubId = bus->subscribe<TestEvent>([&controlCount](const TestEvent&) {
        controlCount++;
    });

    // 发布事件，即使有异常，程序也不应该崩溃，其他监听器应该继续工作
    EXPECT_TRUE(bus->publish(TestEvent(42)));
    EXPECT_EQ(controlCount, 1);

    // 清理
    bus->unsubscribe(exceptionSubId);
    bus->unsubscribe(controlSubId);
}