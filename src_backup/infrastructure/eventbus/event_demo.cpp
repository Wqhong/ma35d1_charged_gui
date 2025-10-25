#include "EventBus.h"
#include "BaseEvent.h"
#include <iostream>
#include <thread>
#include <chrono>

/**
 * @brief 自定义事件类，用于演示
 */
class CustomEvent : public BaseEvent {
public:
    /**
     * @brief 构造函数
     * @param message 消息内容
     * @param value 整数值
     */
    CustomEvent(const std::string& message, int value) 
        : BaseEvent("CustomEvent") {
        setMessage(message);
        setValue(value);
    }

    /**
     * @brief 获取消息内容
     * @return 消息内容
     */
    std::string getMessage() const {
        return getData<std::string>("message", "");
    }

    /**
     * @brief 设置消息内容
     * @param message 消息内容
     */
    void setMessage(const std::string& message) {
        setData("message", message);
    }

    /**
     * @brief 获取整数值
     * @return 整数值
     */
    int getValue() const {
        return getData<int>("value", 0);
    }

    /**
     * @brief 设置整数值
     * @param value 整数值
     */
    void setValue(int value) {
        setData("value", value);
    }

    /**
     * @brief 克隆事件对象
     * @return 事件对象的副本
     */
    IEvent* clone() const override {
        return new CustomEvent(getMessage(), getValue());
    }
};

/**
 * @brief 另一个自定义事件类
 */
class AnotherEvent : public BaseEvent {
public:
    /**
     * @brief 构造函数
     * @param data 数据内容
     */
    explicit AnotherEvent(double data) 
        : BaseEvent("AnotherEvent") {
        setData("data", data);
    }

    /**
     * @brief 获取数据内容
     * @return 数据内容
     */
    double getData() const {
        return getData<double>("data", 0.0);
    }

    /**
     * @brief 克隆事件对象
     * @return 事件对象的副本
     */
    IEvent* clone() const override {
        return new AnotherEvent(getData());
    }
};

/**
 * @brief 事件总线演示程序
 */
int main() {
    std::cout << "=== EventBus Demo ===" << std::endl;

    // 初始化事件总线
    EventBus& eventBus = EventBus::getInstance();
    if (!eventBus.initialize()) {
        std::cerr << "Failed to initialize EventBus!" << std::endl;
        return 1;
    }

    std::cout << "EventBus initialized successfully." << std::endl;

    // 订阅CustomEvent
    SubscriptionId customEventSubscription = eventBus.subscribe<CustomEvent>([](const CustomEvent& event) {
        std::cout << "Received CustomEvent: " << event.getMessage() 
                  << ", Value: " << event.getValue() 
                  << ", Timestamp: " << event.getTimestamp() << std::endl;
    });

    std::cout << "Subscribed to CustomEvent with ID: " << customEventSubscription << std::endl;

    // 订阅AnotherEvent
    SubscriptionId anotherEventSubscription = eventBus.subscribe<AnotherEvent>([](const AnotherEvent& event) {
        std::cout << "Received AnotherEvent: " << event.getData() 
                  << ", Timestamp: " << event.getTimestamp() << std::endl;
    });

    std::cout << "Subscribed to AnotherEvent with ID: " << anotherEventSubscription << std::endl;

    // 订阅所有类型的事件（通用处理）
    SubscriptionId allEventsSubscription = eventBus.subscribe<IEvent>([](const IEvent& event) {
        std::cout << "Generic handler received event: " << event.getEventName() << std::endl;
    });

    std::cout << "Subscribed to all events with ID: " << allEventsSubscription << std::endl;

    // 发布几个事件
    std::cout << "\nPublishing events..." << std::endl;
    eventBus.publish(CustomEvent("Hello EventBus!", 42));
    eventBus.publish(AnotherEvent(3.14159));
    eventBus.publish(CustomEvent("Another test message", 100));

    // 测试异步事件处理
    std::cout << "\nTesting asynchronous event handling..." << std::endl;
    std::thread asyncThread([&]() {
        // 设置当前线程为主线程，以便在该线程上处理事件
        eventBus.setMainThreadId(std::this_thread::get_id());
        
        // 等待一会儿
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        
        // 发布事件
        eventBus.publish(CustomEvent("Async event message", 200));
        eventBus.publish(AnotherEvent(2.71828));
        
        // 等待事件处理完成
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    });

    // 等待异步线程完成
    asyncThread.join();

    // 测试取消订阅
    std::cout << "\nTesting unsubscribe..." << std::endl;
    bool unsubscribed = eventBus.unsubscribe(customEventSubscription);
    std::cout << "Unsubscribe CustomEvent: " << (unsubscribed ? "Success" : "Failed") << std::endl;

    // 再次发布事件，验证取消订阅是否生效
    std::cout << "\nPublishing events after unsubscribe..." << std::endl;
    eventBus.publish(CustomEvent("This should not be received by CustomEvent handler", 300));
    eventBus.publish(AnotherEvent(1.41421));

    // 获取订阅数量
    std::cout << "\nCurrent subscription count: " << eventBus.getSubscriptionCount() << std::endl;
    std::cout << "Subscription count for AnotherEvent: " 
              << eventBus.getSubscriptionCount<AnotherEvent>() << std::endl;

    // 取消所有AnotherEvent的订阅
    size_t canceledCount = eventBus.unsubscribeAll<AnotherEvent>();
    std::cout << "Canceled " << canceledCount << " subscriptions for AnotherEvent" << std::endl;

    // 再次获取订阅数量
    std::cout << "Updated subscription count: " << eventBus.getSubscriptionCount() << std::endl;

    // 关闭事件总线
    std::cout << "\nShutting down EventBus..." << std::endl;
    eventBus.shutdown();

    std::cout << "EventBus demo completed successfully!" << std::endl;
    return 0;
}