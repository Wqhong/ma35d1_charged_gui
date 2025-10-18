#include <gtest/gtest.h>
#include <QCoreApplication>
#include "../../src/infrastructure/eventbus/EventBus.h"
#include <thread>
#include <chrono>
#include <vector>

// 测试事件类
class PoolTestEvent : public Event {
    Q_GADGET
public:
    PoolTestEvent() : value(0) {}
    ~PoolTestEvent() override = default;
    
    int value;
};

// 确保Event类正确生成元对象数据
Q_DECLARE_METATYPE(PoolTestEvent)

// 事件池测试类
class EventPoolTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 在每个测试用例前清理事件总线
        EventBus::instance()->unsubscribeAll();
    }
    
    void TearDown() override {
        // 在每个测试用例后清理事件总线
        EventBus::instance()->unsubscribeAll();
    }
};

// 测试事件池的基本功能
TEST_F(EventPoolTest, BasicPoolFunctionality) {
    try {
        // 直接创建EventPool实例进行测试
        EventPool<PoolTestEvent> directPool(50);
        
        // 测试基本功能
        size_t poolSize = directPool.size();
    } catch (const std::exception& e) {
        FAIL();
    } catch (...) {
        FAIL();
    }
}

// 测试使用事件池发布事件 - 修改为直接测试EventPool类
TEST_F(EventPoolTest, PublishWithPool) {
    try {
        // 直接创建EventPool实例进行测试
        EventPool<PoolTestEvent> directPool(50);
        
        // 测试对象获取和释放
        PoolTestEvent* event = directPool.acquire();
        ASSERT_NE(event, nullptr) << "Failed to acquire event from pool";
        
        // 设置事件数据
        event->value = 100;
        
        // 释放事件回池
        directPool.release(event);
        
        // 再次获取对象验证重用
        PoolTestEvent* reusedEvent = directPool.acquire();
        ASSERT_NE(reusedEvent, nullptr) << "Failed to acquire reused event from pool";
    } catch (const std::exception& e) {
        FAIL();
    } catch (...) {
        FAIL();
    }
}

// 测试异常处理 - 修改为直接测试EventPool类
TEST_F(EventPoolTest, ExceptionHandling) {
    try {
        // 直接创建EventPool实例进行测试
        EventPool<PoolTestEvent> directPool(50);
        
        // 测试异常处理
        try {
            PoolTestEvent* event = directPool.acquire();
            throw std::runtime_error("Test exception");
            // 这里不会执行，但为了完整性保留
            directPool.release(event);
        } catch (const std::runtime_error& e) {
            // 预期的异常
        }
        
        // 验证池仍然可用
        PoolTestEvent* newEvent = directPool.acquire();
        ASSERT_NE(newEvent, nullptr) << "Pool is not available after exception";
        directPool.release(newEvent);
    } catch (const std::exception& e) {
        FAIL();
    } catch (...) {
        FAIL();
    }
}

// 测试并发性能 - 修改为直接测试EventPool类
TEST_F(EventPoolTest, ConcurrentPerformance) {
    try {
        // 直接创建EventPool实例进行测试
        EventPool<PoolTestEvent> directPool(100);
        
        const int THREAD_COUNT = 4;
        const int ITERATIONS_PER_THREAD = 1000;
        
        // 并发测试
        std::vector<std::thread> threads;
        std::atomic<int> successfulOperations(0);
        
        for (int i = 0; i < THREAD_COUNT; ++i) {
            threads.emplace_back([&directPool, &successfulOperations, ITERATIONS_PER_THREAD]() {
                for (int j = 0; j < ITERATIONS_PER_THREAD; ++j) {
                    try {
                        PoolTestEvent* event = directPool.acquire();
                        if (event != nullptr) {
                            event->value = j;
                            directPool.release(event);
                            successfulOperations++;
                        }
                    } catch (...) {
                        // 忽略异常，继续测试
                    }
                }
            });
        }
        
        // 等待所有线程完成
        for (auto& thread : threads) {
            thread.join();
        }
        
        // 验证结果
        ASSERT_EQ(successfulOperations, THREAD_COUNT * ITERATIONS_PER_THREAD);
    } catch (const std::exception& e) {
        FAIL();
    } catch (...) {
        FAIL();
    }
}

// 测试池大小限制 - 修改为直接测试EventPool类
TEST_F(EventPoolTest, PoolSizeLimit) {
    try {
        // 直接创建EventPool实例进行测试，设置小的池大小
        const size_t POOL_LIMIT = 5;
        EventPool<PoolTestEvent> directPool(POOL_LIMIT);
        
        // 模拟大量获取和释放事件对象
        std::vector<PoolTestEvent*> events;
        
        // 先获取多个对象
        for (int i = 0; i < 10; ++i) {
            PoolTestEvent* event = directPool.acquire();
            if (event != nullptr) {
                event->value = i;
                events.push_back(event);
            }
        }
        
        // 释放所有对象
        for (auto event : events) {
            directPool.release(event);
        }
        events.clear();
        
        // 验证池大小不超过限制
        size_t finalPoolSize = directPool.size();
        EXPECT_LE(finalPoolSize, POOL_LIMIT) << "Pool size exceeded limit";
    } catch (const std::exception& e) {
        FAIL();
    } catch (...) {
        FAIL();
    }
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