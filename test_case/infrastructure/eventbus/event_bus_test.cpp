#include <QCoreApplication>
#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QString>
#include <functional>
#include <vector>
#include <thread>
#include <atomic>
#include "../../../src/infrastructure/eventbus/EventBus.h"

// 定义一个测试事件类型，继承自Event基类
class TestEvent : public Event {
public:
    TestEvent(int id = 0, const QString& data = "")
        : id(id), data(data) {}
    
    int id;
    QString data;
};

// 为TestEvent注册元类型
Q_DECLARE_METATYPE(TestEvent);

// 定义一个测试类用于对象级别订阅
class TestObject : public QObject {
    Q_OBJECT
public:
    TestObject(QObject *parent = nullptr) : QObject(parent), receivedValue(0) {}
    int receivedValue;

public slots:
    void onTestEvent(const TestEvent& event) {
        receivedValue = event.id;
    }
};

// 用于存储测试结果的全局变量
int g_receivedValue = 0;
QString g_receivedData;

// 测试基本订阅和发布功能，使用lambda表达式
TEST(EventBusTest, BasicSubscriptionAndPublish) {
    // 重置全局变量
    g_receivedValue = 0;
    g_receivedData = "";
    std::cout << "[DEBUG] Starting BasicSubscriptionAndPublish test" << std::endl;

    // 直接使用lambda表达式创建监听器
    std::cout << "[DEBUG] Creating subscription" << std::endl;
    uint64_t subscriptionId = EventBus::instance()->subscribe<TestEvent>([](const TestEvent& event) {
        std::cout << "[DEBUG] Listener called with id=" << event.id << std::endl;
        g_receivedValue = event.id;
        g_receivedData = event.data;
    });
    std::cout << "[DEBUG] Subscription created with id=" << subscriptionId << std::endl;

    // 发布事件
    std::cout << "[DEBUG] Publishing event with id=42" << std::endl;
    TestEvent event(42, "test data");
    EventBus::instance()->publish(event);
    std::cout << "[DEBUG] Event published" << std::endl;

    // 验证事件是否被正确接收
    std::cout << "[DEBUG] Verifying event reception" << std::endl;
    EXPECT_EQ(g_receivedValue, 42);
    EXPECT_EQ(g_receivedData, "test data");

    // 取消订阅
    std::cout << "[DEBUG] Unsubscribing with id=" << subscriptionId << std::endl;
    EventBus::instance()->unsubscribe(subscriptionId);
    std::cout << "[DEBUG] Unsubscribe completed" << std::endl;

    // 再次发布事件（不应被接收）
    TestEvent event2(100, "after unsubscribe");
    EventBus::instance()->publish(event2);

    // 验证事件没有被接收
    EXPECT_EQ(g_receivedValue, 42);
}

// 测试对象级别订阅
TEST(EventBusTest, ObjectLevelSubscription) {
    // 使用动态分配确保对象在测试期间保持有效
    QScopedPointer<TestObject> testObj(new TestObject());

    // 订阅事件，使用指针引用方式捕获
    TestObject* testObjPtr = testObj.data();
    uint64_t subscriptionId = EventBus::instance()->subscribe<TestEvent>(
        [testObjPtr](const TestEvent& event) {
            if (testObjPtr) {
                testObjPtr->onTestEvent(event);
            }
        }
    );

    // 发布事件
    TestEvent event(24, "object test");
    EventBus::instance()->publish(event);

    // 验证事件是否被正确接收
    EXPECT_EQ(testObj->receivedValue, 24);

    // 取消订阅
    EventBus::instance()->unsubscribe(subscriptionId);
}

// 测试多个监听器
TEST(EventBusTest, MultipleSubscriptions) {
    // 重置全局变量
    g_receivedValue = 0;
    g_receivedData = "";
    
    // 创建多个lambda监听器
    uint64_t id1 = EventBus::instance()->subscribe<TestEvent>([](const TestEvent& event) {
        g_receivedValue = event.id;
    });
    
    uint64_t id2 = EventBus::instance()->subscribe<TestEvent>([](const TestEvent& event) {
        g_receivedData = event.data;
    });
    
    // 发布事件
    TestEvent event(30, "multi listener test");
    EventBus::instance()->publish(event);
    
    // 验证两个监听器都收到了事件
    EXPECT_EQ(g_receivedValue, 30);
    EXPECT_EQ(g_receivedData, "multi listener test");
    
    // 取消所有订阅
    EventBus::instance()->unsubscribe(id1);
    EventBus::instance()->unsubscribe(id2);
}

// 主函数
int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// 测试多线程发布事件
TEST(EventBusTest, MultiThreadedPublish) {
    // 重置全局变量
    g_receivedValue = 0;
    g_receivedData = "";

    // 创建一个共享的计数器来跟踪接收到的事件数量
    std::atomic<int> receivedCount(0);
    const int NUM_EVENTS = 100;

    // 订阅事件
    uint64_t subscriptionId = EventBus::instance()->subscribe<TestEvent>([&receivedCount](const TestEvent& event) {
        ++receivedCount;
    });

    // 创建多个线程同时发布事件
    std::vector<std::thread> threads;
    const int NUM_THREADS = 5;
    
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back([i]() {
            for (int j = 0; j < NUM_EVENTS / NUM_THREADS; ++j) {
                TestEvent event(i * 1000 + j, "multi-thread test");
                EventBus::instance()->publish(event);
                // 小延迟以增加线程交错的可能性
                std::this_thread::sleep_for(std::chrono::microseconds(10));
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
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    // 验证所有事件都被接收
    EXPECT_EQ(receivedCount, NUM_EVENTS);

    // 取消订阅
    EventBus::instance()->unsubscribe(subscriptionId);
}

// 应用事件测试
TEST(EventBusTest, ApplicationEvents) {
    // 对于这个测试，我们假设应用程序中可能定义了一些标准事件
    // 在这里，我们使用TestEvent作为应用事件的示例
    
    // 重置全局变量
    g_receivedValue = 0;
    g_receivedData = "";

    // 订阅应用事件
    uint64_t subscriptionId = EventBus::instance()->subscribe<TestEvent>([](const TestEvent& event) {
        g_receivedValue = event.id;
        g_receivedData = event.data;
    });

    // 模拟应用事件的发布，例如系统初始化完成、配置更新等
    TestEvent systemInitEvent(1, "system_init_complete");
    EventBus::instance()->publish(systemInitEvent);

    // 验证事件被正确接收
    EXPECT_EQ(g_receivedValue, 1);
    EXPECT_EQ(g_receivedData, "system_init_complete");

    // 模拟配置更新事件
    TestEvent configUpdateEvent(2, "config_updated");
    EventBus::instance()->publish(configUpdateEvent);

    // 验证事件被正确接收
    EXPECT_EQ(g_receivedValue, 2);
    EXPECT_EQ(g_receivedData, "config_updated");

    // 取消订阅
    EventBus::instance()->unsubscribe(subscriptionId);
}

// 资源清理测试
TEST(EventBusTest, ResourceCleanup) {
    // 创建一个共享的计数器来跟踪资源是否被清理
    std::atomic<bool> resourceCleaned(false);
    
    // 创建一个需要管理的资源
    struct TestResource {
        int id;
        std::string name;
    };
    
    TestResource* resource = new TestResource{42, "test_resource"};
    
    // 创建一个自定义的清理函数
    auto cleanupFunc = [&resourceCleaned](void* data) {
        if (data) {
            delete static_cast<TestResource*>(data);
            resourceCleaned = true;
        }
    };
    
    // 订阅事件并传递资源和清理函数
    uint64_t subscriptionId = EventBus::instance()->subscribe<TestEvent>(
        [](const TestEvent&) { /* 空实现 */ },
        nullptr,  // receiver参数
        resource, // 资源指针
        cleanupFunc // 清理函数
    );
    
    // 验证初始状态（资源尚未被清理）
    EXPECT_FALSE(resourceCleaned);
    
    // 取消订阅，这应该触发资源清理
    EventBus::instance()->unsubscribe(subscriptionId);
    
    // 验证资源是否被正确清理
    EXPECT_TRUE(resourceCleaned);
}

#include "event_bus_test.moc"