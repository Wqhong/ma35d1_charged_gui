#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QThread>
#include <chrono>
#include <mutex>
#include <vector>
#include "EventBus.h"
#include "IEvent.h"



// 测试事件类
class TestEvent : public Event {
public:
    TestEvent(int data = 0, EventPriority priority = EventPriority::NORMAL) 
        : Event(priority), m_data(data) {}
    
    int getData() const { return m_data; }
    
private:
    int m_data;
};

// 高优先级测试事件类
class HighPriorityEvent : public Event {
public:
    HighPriorityEvent(int data = 0) 
        : Event(EventPriority::HIGH), m_data(data) {}
    
    int getData() const { return m_data; }
    
private:
    int m_data;
};

// 声明元类型，使事件可以在Qt信号槽系统中传递
Q_DECLARE_METATYPE(TestEvent)
Q_DECLARE_METATYPE(HighPriorityEvent)

// 简单的事件处理器类，避免使用复杂的lambda表达式
class EventCounterHandler {
public:
    void handleTestEvent(const TestEvent& event) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_receivedValues.push_back(event.getData());
        m_count++;
    }
    
    void handleHighPriorityEvent(const HighPriorityEvent& event) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_receivedValues.push_back(event.getData());
        m_count++;
    }
    
    int getCount() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_count;
    }
    
    std::vector<int> getReceivedValues() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_receivedValues;
    }
    
    void reset() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_receivedValues.clear();
        m_count = 0;
    }
    
private:
    mutable std::mutex m_mutex;
    std::vector<int> m_receivedValues;
    int m_count = 0;
};

class EventBusBatchTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 获取事件总线实例
        eventBus = EventBus::instance();
        
        // 配置批处理参数
        EventBatchConfig config;
        config.enabled = true;
        config.maxBatchSize = 10;
        config.maxBatchDelayMs = 100;
        config.usePriorityOrder = true;
        eventBus->setBatchConfig(config);
    }

    void TearDown() override {
        // 清理资源
        eventBus->unsubscribeAll();
    }

    EventBus* eventBus;
    EventCounterHandler handler;
};

// 测试基本批处理功能
TEST_F(EventBusBatchTest, BasicBatchProcessing) {
    // 订阅事件
    auto subscriptionId = eventBus->subscribe<TestEvent>(
        std::bind(&EventCounterHandler::handleTestEvent, &handler, std::placeholders::_1)
    );
    
    // 发布多个事件
    for (int i = 0; i < 5; ++i) {
        eventBus->publish(TestEvent(i));
    }
    
    // 等待批处理超时
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    
    // 刷新队列确保所有事件都被处理
    eventBus->flushBatchQueue();
    QCoreApplication::processEvents();
    
    // 验证事件接收顺序
    ASSERT_EQ(handler.getCount(), 5);
    
    // 取消订阅
    eventBus->unsubscribe(subscriptionId);
}

// 测试批处理大小限制
TEST_F(EventBusBatchTest, BatchSizeLimit) {
    // 订阅事件
    auto subscriptionId = eventBus->subscribe<TestEvent>(
        std::bind(&EventCounterHandler::handleTestEvent, &handler, std::placeholders::_1)
    );
    
    // 发布超过批处理大小的事件
    for (int i = 0; i < 15; ++i) {
        eventBus->publish(TestEvent(i));
    }
    
    // 等待处理完成
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    eventBus->flushBatchQueue();
    
    // 验证所有事件都被处理
    ASSERT_EQ(handler.getCount(), 15);
    
    // 取消订阅
    eventBus->unsubscribe(subscriptionId);
}

// 测试禁用批处理
TEST_F(EventBusBatchTest, DisableBatching) {
    // 禁用批处理
    EventBatchConfig config;
    config.enabled = false;
    eventBus->setBatchConfig(config);
    
    // 订阅事件
    auto subscriptionId = eventBus->subscribe<TestEvent>(
        std::bind(&EventCounterHandler::handleTestEvent, &handler, std::placeholders::_1)
    );
    
    // 发布事件
    eventBus->publish(TestEvent(1));
    
    // 不需要等待，应该立即处理
    QCoreApplication::processEvents();
    
    // 验证事件被处理
    ASSERT_EQ(handler.getCount(), 1);
    
    // 取消订阅
    eventBus->unsubscribe(subscriptionId);
}

int main(int argc, char** argv) {
    // 初始化Qt应用程序
    QCoreApplication app(argc, argv);
    
    // 初始化gtest
    ::testing::InitGoogleTest(&argc, argv);
    
    // 注册元类型
    qRegisterMetaType<TestEvent>("TestEvent");
    qRegisterMetaType<HighPriorityEvent>("HighPriorityEvent");
    
    // 运行测试
    return RUN_ALL_TESTS();
}