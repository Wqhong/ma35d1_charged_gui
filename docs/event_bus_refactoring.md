# 事件总线系统重构文档

## 1. 现状分析

### 1.1 当前实现概述

目前项目使用的事件总线系统基于Qt框架实现，采用单例模式提供全局事件通信机制。核心组件包括：

- **EventBus**类：事件总线的核心实现，提供发布/订阅模式的通信机制
- **Event**基类：所有具体事件类型的基类
- 多种具体事件类型：如StateChangedEvent、UserActionEvent等
- 模板方法：使用C++模板实现类型安全的事件发布和订阅

### 1.2 关键功能点

- **线程安全**：通过QMutex实现多线程环境下的安全访问
- **主线程支持**：提供publishOnMainThread方法，确保UI相关事件在主线程执行
- **宏定义支持**：提供EVENT_BUS、SUBSCRIBE、PUBLISH等宏简化使用

### 1.3 代码结构

```
src/common/
├── eventbus.h       // 事件总线头文件，定义核心接口
├── eventbus.cpp     // 事件总线实现文件
└── applicationevents.h // 应用事件类型定义
```

### 1.4 当前存在的问题

1. **单例模式实现不完善**
   - 缺少线程安全的单例创建机制
   - 没有明确的销毁机制

2. **内存管理问题**
   - 没有提供对象级别的订阅管理，对象销毁时可能导致悬空引用
   - 缺少弱引用支持

3. **订阅管理功能有限**
   - 只有全局取消订阅和按类型取消订阅，缺少细粒度的订阅管理
   - 无法获取当前订阅状态

4. **异常处理机制缺失**
   - 缺少对回调函数异常的处理
   - 异常可能导致整个事件分发过程中断

5. **性能优化空间**
   - 事件分发采用线性遍历，大量监听器场景下性能可能下降
   - 缺少事件池机制，频繁创建/销毁事件对象可能导致内存碎片

6. **扩展性不足**
   - 缺少事件过滤和优先级支持
   - 难以支持复杂的事件处理流程

7. **缺少测试覆盖**
   - 没有专门的单元测试验证事件总线的正确性和性能

## 2. 重构目标

### 2.1 核心目标

- **完善单例模式**：实现线程安全的单例创建和适当的销毁机制
- **增强内存安全性**：提供对象级订阅管理和弱引用支持
- **增强订阅管理**：实现细粒度的订阅、取消订阅和状态查询
- **增加异常处理**：优雅处理回调函数异常，确保事件分发不中断
- **性能优化**：优化事件分发和内存使用效率
- **提高扩展性**：支持事件过滤、优先级和复杂处理流程
- **增强可测试性**：添加全面的单元测试

### 2.2 非功能性目标

- **向后兼容性**：确保重构不破坏现有代码
- **文档完善**：提供详细的API文档和使用指南
- **代码质量**：遵循项目编码规范，提高代码可读性和可维护性

## 3. 重构架构设计

### 3.1 整体架构

```
+------------------+
|   EventBus       |
+------------------+
| - instance()     |
| - subscribe()    |
| - publish()      |
| - unsubscribe()  |
+--------+---------+
         |
+--------v---------+
|   Event          |
+------------------+
         ^
         |
+--------+---------+
| 具体事件类型      |
| (StateChanged...)|
+------------------+
         |
+--------v---------+
|   EventListener  |
+------------------+
| - handle()       |
+------------------+
```

### 3.2 核心组件设计

#### 3.2.1 EventBus 类

```cpp
class EventBus : public QObject {
    Q_OBJECT

public:
    // 获取单例实例
    static EventBus* instance();
    
    // 销毁单例实例
    static void destroyInstance();
    
    // 注册事件监听器（返回订阅ID）
    template<typename EventType>
    uint64_t subscribe(std::function<void(const EventType&)> listener);
    
    // 对象级别注册（支持自动取消订阅）
    template<typename EventType, typename ReceiverType>
    uint64_t subscribe(ReceiverType* receiver, void (ReceiverType::*method)(const EventType&));
    
    // 发布事件
    template<typename EventType>
    void publish(const EventType& event);
    
    // 在主线程中发布事件
    template<typename EventType>
    void publishOnMainThread(const EventType& event);
    
    // 取消订阅（通过订阅ID）
    void unsubscribe(uint64_t subscriptionId);
    
    // 取消对象的所有订阅
    void unsubscribeAllForObject(QObject* object);
    
    // 取消特定类型的所有订阅
    template<typename EventType>
    void unsubscribeAllForType();
    
    // 取消所有订阅
    void unsubscribeAll();
    
    // 获取订阅数量
    template<typename EventType>
    int getSubscriptionCount();
    
    // 清空过期订阅（弱引用）
    void cleanExpiredSubscriptions();

private slots:
    // 内部槽函数，用于在主线程中处理事件
    void handleEventInMainThread(const QVariant& eventVariant, const QString& eventTypeName);

private:
    // 私有构造函数
    EventBus(QObject *parent = nullptr);
    
    // 私有析构函数
    ~EventBus();
    
    // 订阅信息结构
    struct Subscription {
        uint64_t id;
        std::function<void(const QVariant&)> listener;
        QObject* receiver; // 可选，用于对象级别订阅管理
        
        // 构造函数
        Subscription(uint64_t id, std::function<void(const QVariant&)> listener, QObject* receiver = nullptr)
            : id(id), listener(std::move(listener)), receiver(receiver) {}
    };
    
    // 事件监听器映射
    QMap<std::type_index, QList<Subscription>> m_listeners;
    
    // 互斥锁
    QMutex m_mutex;
    
    // 单例实例
    static EventBus* m_instance;
    
    // 全局锁（用于单例创建）
    static QMutex m_instanceMutex;
    
    // 订阅ID计数器
    uint64_t m_nextSubscriptionId;
};
```

#### 3.2.2 Event 基类

```cpp
class Event {
public:
    virtual ~Event() = default;
    
    // 获取事件时间戳
    std::chrono::system_clock::time_point getTimestamp() const {
        return m_timestamp;
    }
    
private:
    // 事件创建时的时间戳
    std::chrono::system_clock::time_point m_timestamp = std::chrono::system_clock::now();
};
```

## 4. 具体实现计划

### 4.1 准备工作

1. 创建事件总线测试目录：`tests/eventbus`
2. 编写单元测试文件：`tests/eventbus/event_bus_test.cpp`
3. 配置测试构建系统：`tests/eventbus/CMakeLists.txt`
4. 备份现有实现：创建`src/common/eventbus.h.bak`和`src/common/eventbus.cpp.bak`

### 4.2 核心实现

1. **重构EventBus类**
   - 实现线程安全的单例创建和销毁机制
   - 增加订阅ID管理和对象级订阅支持
   - 优化事件分发逻辑，添加异常处理
   - 增加订阅状态查询和管理功能

2. **增强Event基类**
   - 添加时间戳支持
   - 提供统一的事件接口

3. **优化applicationevents.h**
   - 清理不必要的元类型注册
   - 优化事件数据结构设计

### 4.3 性能优化

1. **事件池机制**：为频繁使用的事件类型实现对象池
2. **分发优化**：优化事件分发逻辑，减少锁争用
3. **弱引用支持**：对长生命周期的对象使用弱引用订阅

### 4.4 测试与验证

1. **单元测试**：验证基本功能、线程安全性、内存管理
2. **集成测试**：在实际应用场景中验证重构后的事件总线
3. **性能测试**：对比重构前后的性能差异

## 5. 向后兼容性保证

为确保重构不破坏现有代码，我们将：

1. 保留原有的宏定义（EVENT_BUS、SUBSCRIBE、PUBLISH等）
2. 保持原有的主要API接口不变
3. 在实现中处理现有代码可能的特殊用法
4. 提供明确的迁移指南

## 6. 文档与示例

1. 更新API文档：详细说明每个方法的用法和注意事项
2. 提供使用示例：针对常见场景提供代码示例
3. 添加最佳实践指南：指导开发者正确使用事件总线

## 7. 风险与应对

1. **线程安全风险**：增加线程安全测试用例，确保在高并发环境下稳定运行
2. **内存泄漏风险**：使用内存检测工具验证内存管理的正确性
3. **性能下降风险**：通过性能测试确保重构后的代码性能不低于原实现
4. **兼容性风险**：进行全面的回归测试，确保不破坏现有功能

## 8. 重构收益

通过本次重构，我们预期获得以下收益：

1. **代码可靠性提升**：完善的错误处理和资源管理机制
2. **系统稳定性增强**：健壮的线程安全实现和内存管理
3. **开发效率提高**：更易用的API和完善的文档支持
4. **扩展性改善**：支持更复杂的事件处理需求
5. **性能优化**：更高效的事件分发机制

## 9. 实施时间表

- **准备阶段**：1天（创建测试环境、备份代码）
- **核心实现**：2天（重构EventBus类、增强Event基类）
- **性能优化**：1天（实现事件池、优化分发逻辑）
- **测试与验证**：2天（编写和运行测试用例）
- **文档更新**：1天（更新API文档和示例）
- **集成与回归**：2天（集成到项目中并进行全面测试）

总计：约9天时间完成整个事件总线的重构工作。