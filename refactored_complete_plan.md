# 充电桩GUI项目完整重构计划与指南

## 1. 重构概述

本重构计划旨在优化现有充电桩GUI项目的架构设计，提升代码质量和可维护性，同时保持功能完整性。重构将遵循小步快跑原则，确保每一步都能验证成功后再进行下一步。

## 2. 重构目标

1. **优化分层架构**：清晰划分表示层、应用层、领域层和基础设施层
2. **增强模块解耦**：减少模块间的直接依赖，通过接口进行交互
3. **提升代码可测试性**：设计便于单元测试的组件和接口
4. **标准化命名和代码风格**：统一项目内的命名规范和编码风格
5. **优化构建系统**：提升构建效率和跨平台兼容性

## 3. 重构策略 - 小步快跑

采用渐进式重构方法，每一步都包含：
- 明确的重构目标
- 可执行的具体步骤
- 验证标准和方法
- 回滚方案（如有必要）

## 4. 重构基本原则与规范

### 4.1 基本原则

#### 4.1.1 小步快跑原则
- **增量式重构**：每次只进行小范围、可验证的重构
- **频繁验证**：每个重构步骤完成后立即进行测试和验证
- **快速迭代**：保持短周期迭代，及时获取反馈并调整方向
- **安全回滚**：确保每个重构步骤都有明确的回滚方案

#### 4.1.2 代码质量保障
- **不降低现有功能**：重构过程中必须保持原有功能的完整性
- **不引入新缺陷**：通过全面测试确保重构后的代码质量
- **逐步提升质量**：每次重构都应有明确的代码质量提升目标

#### 4.1.3 团队协作规范
- **代码评审**：重要重构必须经过团队成员评审
- **文档同步**：重构过程中及时更新相关文档
- **知识分享**：定期分享重构经验和最佳实践

### 4.2 代码规范

#### 4.2.1 命名规范
- **类名**：使用大驼峰命名法，如 `MainWindow`、`ChargeManager`
- **方法名**：使用大驼峰命名法，如 `Initialize()`、`startCharging()`
- **变量名**：使用小驼峰命名法，如 `currentStatus`、`chargingPower`
- **常量和枚举值**：使用全大写字母加下划线，如 `MAX_POWER`、`STATE_CHARGING`
- **成员变量**：以下划线开头，如 `m_status`、`m_powerValue`

#### 4.2.2 代码风格
- **缩进**：使用4个空格进行缩进，不使用制表符
- **大括号**：左大括号不单独占行，右大括号单独占行
- **行长度**：单行代码不超过100个字符
- **空行**：在不同功能块之间添加空行，提高代码可读性
- **空格**：在运算符前后、逗号后添加空格

#### 4.2.3 注释规范
- **文件头注释**：每个文件开头添加版权信息和简要功能描述
- **类注释**：为每个类添加注释，说明其功能、职责和使用场景
- **方法注释**：为每个公共方法添加注释，说明其参数、返回值和异常
- **复杂逻辑注释**：为复杂的业务逻辑和算法添加注释说明

## 5. 架构设计规范

### 5.1 分层架构
- **表示层（UI）**：负责界面展示和用户交互，不包含业务逻辑
- **应用层**：协调领域对象完成业务流程，处理跨领域的业务逻辑
- **领域层**：包含核心业务逻辑和领域对象，是系统的核心
- **基础设施层**：提供技术支持，如日志、配置、通信等

### 5.2 模块划分
- **高内聚低耦合**：每个模块职责单一，模块间依赖清晰
- **接口分离**：使用接口定义模块间的交互，避免直接依赖实现
- **依赖注入**：通过依赖注入实现模块间的解耦

### 5.3 设计模式应用
- **单例模式**：用于全局唯一的组件，如日志管理器、配置管理器
- **观察者模式**：用于事件通知和状态更新
- **工厂模式**：用于创建复杂对象
- **策略模式**：用于封装不同的算法和行为

## 6. 当前重构状态

### 6.1 项目整体架构
项目采用模块化、分层架构设计，包含以下核心层次：
- **表示层（UI）**：负责界面展示和用户交互
- **应用层**：协调领域对象完成业务流程
- **领域层**：包含核心业务逻辑和领域对象
- **基础设施层**：提供技术支持，如日志、配置、通信等

### 6.2 已完成的重构工作

#### 6.2.1 事件总线系统重构
- **完成时间**：最近
- **主要工作**：
  - 完善了EventBus单例模式，实现了基于std::atomic的线程安全创建和销毁
  - 增强了内存安全性，实现了对象级订阅管理和过期订阅自动清理
  - 优化了订阅管理，支持细粒度订阅ID管理和多维度取消订阅
  - 实现了EventPool机制，减少内存分配开销和内存碎片
  - 添加了全面的异常处理机制，防止事件分发中断
  - 创建了专门的测试用例和构建脚本，确保功能正确性
  - 实现了事件批处理机制，提升高并发场景下的性能
  - 修复了EventBus类的vtable未定义链接错误
- **验证结果**：所有测试用例均已通过，包括功能测试、线程安全测试、内存管理测试和性能测试（54ms内成功发布100个事件）

#### 6.2.2 日志系统重构
- **完成时间**：最近
- **主要工作**：
  - 完善了LogFactory单例模式，实现了基于std::atomic的线程安全创建和销毁
  - 统一了日志格式，清理了重复的日志宏定义并添加了条件编译保护
  - 增强了错误处理机制，为关键操作添加了适当的错误检查
  - 优化了性能，减少锁竞争并实现了异步日志功能
  - 提升了系统扩展性，实现了统一的日志输出器接口
  - 创建了全面的单元测试和集成测试
- **验证结果**：所有测试用例均已通过，包括功能测试、性能测试（804ms内成功记录1000条日志）和稳定性测试

#### 6.2.3 充电枪模块重构
- **完成时间**：最近
- **主要工作**：
  - 创建了缺失的关键头文件（appstates.h、interfacedefinitions.h、uistatedata.h）
  - 修复了测试代码中调用不存在方法（isInUse()）的问题
  - 解决了链接错误，添加了必要的实现文件
  - 完善了状态枚举定义，确保完整性和一致性
  - 优化了测试用例，确保覆盖所有充电枪状态
- **验证结果**：所有测试用例通过率100%，项目构建成功无错误，充电枪状态转换逻辑正确，UI显示正常

#### 6.2.4 配置管理模块重构
- **完成时间**：最近
- **主要工作**：
  - 优化了配置管理器的单例模式实现，增强了线程安全性
  - 分离了功能性代码与测试代码，将测试文件移至test_case目录
  - 创建了配置管理器使用文档README_config_usage.md
  - 增加了覆盖率测试文件config_manager_coverage_test.cpp
  - 调整了CMakeLists.txt配置，优化了头文件包含路径
  - 实现了配置源和配置验证器的接口抽象和具体实现
- **验证结果**：所有测试用例通过率100%，配置读写功能正常，配置验证功能有效

#### 6.2.5 错误处理模块重构
- **完成时间**：最近
- **主要工作**：
  - 优化了错误处理器管理器的单例实现，增强了线程安全性
  - 分离了功能性代码与测试代码，将测试文件移至test_case目录
  - 创建了错误处理模块使用文档README_errorhandling_usage.md
  - 增加了覆盖率测试文件error_handler_coverage_test.cpp，覆盖多线程并发、边界条件等场景
  - 调整了CMakeLists.txt配置，将PRIVATE改为PUBLIC以正确设置头文件包含路径
  - 删除了src目录下的demo和测试文件，保持源码目录纯净
  - 修复了测试用例中的异常处理问题，确保所有测试通过
- **验证结果**：所有测试用例通过率100%，错误处理功能正常，线程安全性得到验证

#### 6.2.6 充电枪仓储模块重构
- **完成时间**：最近
- **主要工作**：
  - 实现了仓储接口与实现分离的架构设计，创建了ChargingGunRepository抽象接口
  - 实现了MemoryChargingGunRepository作为内存存储实现，用于单元测试环境
  - 新增了ChargingGunRepositoryImpl作为生产环境实现，提供实际业务功能
  - 创建了logmanager_mock.h模拟日志管理器，避免单元测试依赖Qt框架
  - 修改build_charging_gun_repository_test.sh构建脚本，支持条件编译
  - 解决了多文件链接时的单例重复定义问题
  - 在各层目录添加了architecture_guide.md架构文档，记录分层架构设计原则
- **验证结果**：
  - 所有9个单元测试全部通过
  - GUI功能测试正常运行
  - 模拟日志管理器成功避免Qt依赖问题
  - 重构后的代码结构更加清晰，可测试性大幅提升

## 7. 重构差距分析

### 7.1 基础设施层重构差距

#### 7.1.1 日志系统重构差距
根据`log_system_refactoring.md`文档和代码分析，日志系统重构工作已基本完成：
- **当前状态**：已实现线程安全的单例、统一的日志格式、增强的错误处理和健壮的资源管理
- **目标状态**：已达成主要目标，系统更加稳定、安全和高效
- **剩余差距**：
  - 可考虑进一步细化日志级别控制
  - 增强配置热更新能力
  - 进一步优化大日志量场景下的性能

#### 7.1.2 事件总线重构差距
根据`event_bus_refactoring.md`文档和代码分析，事件总线系统重构工作已取得重要进展：
- **当前状态**：已实现线程安全的单例、对象级订阅管理、细粒度订阅控制、异常处理、状态查询等核心功能，事件过滤器机制、事件优先级支持，以及事件批处理机制
- **目标状态**：继续增强系统扩展性和高并发性能
- **主要差距**：
  - 高并发场景下的性能还有进一步优化空间
  - 锁策略可以进一步优化，减少锁竞争

#### 7.1.3 配置管理模块重构差距
- **当前状态**：已实现基本的配置加载和管理功能
- **目标状态**：增强配置验证和多源配置支持
- **主要差距**：
  - 配置验证机制还需完善
  - 多源配置管理能力有限
  - 配置变更通知机制缺失

#### 7.1.4 错误处理模块重构差距
- **当前状态**：已实现基本的错误处理功能
- **目标状态**：建立统一的错误处理框架
- **主要差距**：
  - 错误分类和管理还需优化
  - 异常处理机制可进一步完善
  - 错误恢复和故障转移能力有限

### 7.2 通信层重构差距

#### 7.2.1 通信接口重构差距
- **当前状态**：已实现ICommunication接口基类，定义了统一的通信操作方法，包括连接/断开/发送/接收等
- **目标状态**：建立灵活、可扩展的通信框架
- **主要差距**：
  - 通信接口的异常处理机制需要完善
  - 连接状态管理和重连机制可优化
  - 缺少通信超时和重试策略

#### 7.2.2 通信实现重构差距
- **当前状态**：已实现IpcCommunicationAdapter类，实现了ICommunication接口
- **目标状态**：增强通信实现的稳定性和性能
- **主要差距**：
  - 通信实现的错误恢复能力有限
  - 缺少通信监控和诊断功能
  - 多通道通信支持不足

### 7.3 领域层重构差距

#### 7.3.1 充电枪模块重构差距
根据代码分析，充电枪模块重构工作已基本完成：
- **当前状态**：已实现ChargingGun实体类，包含充电枪ID、状态（GunState）、应用状态（AppState）等成员变量，以及获取/设置状态、检查可用性、开始/停止充电、重置状态等核心方法
- **目标状态**：完善充电枪领域模型和业务逻辑
- **主要差距**：
  - 状态转换逻辑可进一步优化
  - 缺少更完善的单元测试覆盖

#### 7.3.2 充电服务重构差距
- **当前状态**：已实现ChargingService类，负责充电枪初始化、启动/停止、充电枪/会话获取、状态消息处理等
- **目标状态**：优化充电服务的业务逻辑和状态管理
- **主要差距**：
  - 服务内部逻辑较为复杂，可进一步模块化
  - 缺少与仓储层的清晰分离
  - 并发安全性需要加强

#### 7.3.3 领域模型完整性差距
- **当前状态**：已实现ChargingGun和ChargingSession基本模型
- **目标状态**：建立完整的领域模型体系
- **主要差距**：
  - 模型间的关系定义不够清晰
  - 缺少领域事件的定义和使用
  - 领域规则和约束需要进一步明确

### 7.4 整体架构重构差距

#### 7.4.1 分层架构优化
- **当前状态**：基本分层已实现，但层间依赖关系还不够清晰
- **目标状态**：清晰划分各层职责，通过接口进行交互
- **主要差距**：
  - 一些业务逻辑仍分布在UI代码中
  - 模块间直接依赖较多
  - 接口定义不够明确和统一

#### 7.4.2 代码质量和可测试性
- **当前状态**：代码质量参差不齐，一些组件测试难度较大
- **目标状态**：提升代码可读性，设计便于单元测试的组件
- **主要差距**：
  - 部分代码缺少适当的抽象
  - 单元测试覆盖率不足
  - 命名和代码风格不够统一

## 8. 模块级详细重构计划

### 8.0 重构优先级与下一步行动计划

#### 8.0.1 重构优先级排序
基于当前代码分析和重构差距，建议按以下优先级进行后续重构：

1. **高优先级**：
   - 增强事件总线的事件过滤、优先级和批处理机制
   - 完善通信接口的异常处理和连接管理
   - 优化ChargingService的内部逻辑，提高模块化程度

2. **中优先级**：
   - 完善配置验证和多源配置支持
   - 增强错误处理框架的错误分类和异常处理
   - 优化充电枪状态转换逻辑

3. **低优先级**：
   - 增强日志系统的高级功能
   - 完善领域事件的定义和使用
   - 开始应用层服务模块重构

#### 8.0.2 下一步具体行动计划

**第一阶段（1-2周）：**

1. **事件总线性能优化**
   - 实现事件批处理机制
   - 优化锁策略，减少锁竞争
   - 增加高并发场景下的性能测试用例

2. **完善通信接口**
   - 增强通信接口的异常处理机制
   - 优化连接状态管理和重连机制
   - 实现通信超时和重试策略

3. **优化ChargingService**
   - 重构内部逻辑，提高模块化程度
   - 增强并发安全性
   - 完善错误处理和日志记录

**第二阶段（2-3周）：**

1. **优化ChargingService**
   - 重构内部逻辑，提高模块化程度
   - 增强并发安全性
   - 完善错误处理和日志记录

2. **完善配置管理**
   - 增强配置验证机制
   - 实现多源配置管理
   - 添加配置变更通知机制

3. **增强错误处理**
   - 优化错误分类和管理
   - 完善异常处理机制
   - 增强错误恢复和故障转移能力

### 8.1 基础设施层模块重构

#### 8.1.1 日志系统模块

**架构设计**：
- **LogManager**：负责整体日志系统的管理，包括日志器的创建、配置和生命周期管理
- **LogConfig**：负责日志配置的加载、解析和管理
- **LogFormatter**：负责日志消息的格式化
- **LogAppender**：负责日志的输出，定义接口并提供多种实现
- **Logger**：实际的日志记录器，提供不同级别的日志记录方法

**接口设计**：
```cpp
// LogAppender接口
typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_FATAL
} LogLevel;

class LogAppender {
public:
    virtual ~LogAppender() = default;
    virtual void append(LogLevel level, const std::string& message) = 0;
    virtual void setLogLevel(LogLevel level) = 0;
    virtual LogLevel getLogLevel() const = 0;
    virtual void setFormatter(std::shared_ptr<LogFormatter> formatter) = 0;
    virtual void shutdown() = 0;
};

// LogFormatter接口
class LogFormatter {
public:
    virtual ~LogFormatter() = default;
    virtual std::string format(LogLevel level, const std::string& module,
                              const std::string& message, const std::string& timestamp) = 0;
};

// LogManager接口
class LogManager {
public:
    static LogManager& instance();

    std::shared_ptr<Logger> getLogger(const std::string& module);
    void setGlobalLogLevel(LogLevel level);
    void addGlobalAppender(std::shared_ptr<LogAppender> appender);
    void removeGlobalAppender(std::shared_ptr<LogAppender> appender);
    void shutdown();
};

// Logger接口
class Logger {
public:
    virtual ~Logger() = default;
    virtual void debug(const std::string& message) = 0;
    virtual void info(const std::string& message) = 0;
    virtual void warning(const std::string& message) = 0;
    virtual void error(const std::string& message) = 0;
    virtual void fatal(const std::string& message) = 0;
    virtual void setLogLevel(LogLevel level) = 0;
    virtual LogLevel getLogLevel() const = 0;
    virtual void addAppender(std::shared_ptr<LogAppender> appender) = 0;
    virtual void removeAppender(std::shared_ptr<LogAppender> appender) = 0;
};
```

**实现计划**：
1. **阶段一**（1-2天）：
   - 实现LogConfig类，支持从文件加载配置
   - 实现基本的LogFormatter类
   - 定义LogAppender接口及基本实现骨架

2. **阶段二**（2-3天）：
   - 实现ConsoleAppender和FileAppender
   - 重构LogManager，使其作为工厂和管理器
   - 实现Logger类，作为实际的日志记录器

3. **阶段三**（1-2天）：
   - 优化线程安全性，减少锁竞争
   - 实现异步日志功能
   - 添加批量处理机制

4. **阶段四**（1天）：
   - 添加完整的单元测试
   - 集成到现有项目中
   - 保留老的日志接口作为过渡

**老接口兼容性**：创建适配器类，将新的日志系统接口适配到老的接口，确保平滑过渡。

#### 8.1.2 事件总线模块

**架构设计**：
- **EventBus**：单例模式，负责事件的发布和订阅管理
- **Event**：事件基类，所有具体事件都继承自此类
- **Subscription**：表示事件订阅关系，包含订阅ID和回调函数
- **EventFilter**：事件过滤器接口，用于过滤不需要处理的事件
- **BatchedEvent**：批处理事件结构，用于优化高并发场景下的事件处理

**接口设计**：
```cpp
// Event基类
class Event {
public:
    virtual ~Event() = default;
    virtual std::string getEventType() const = 0;
};

// EventFilter接口
class EventFilter {
public:
    virtual ~EventFilter() = default;
    virtual bool shouldProcess(const Event& event) = 0;
};

// EventBus接口
class EventBus {
public:
    using SubscriptionId = uint64_t;
    using EventCallback = std::function<void(const std::shared_ptr<Event>&)>;

    static EventBus& instance();

    template<typename T>
    SubscriptionId subscribe(EventCallback callback);

    template<typename T>
    SubscriptionId subscribe(EventCallback callback, std::shared_ptr<EventFilter> filter);

    // 对象级订阅
    template<typename T, typename ObjType>
    SubscriptionId subscribe(ObjType* object, void (ObjType::*method)(const std::shared_ptr<Event>&));

    bool unsubscribe(SubscriptionId subscriptionId);

    template<typename T>
    void publish(std::shared_ptr<T> event, bool useBatch = true);

    size_t getSubscriptionCount() const;
    bool hasSubscribersForType(const std::string& eventType) const;
    
    // 批处理相关方法
    void setBatchConfig(size_t maxBatchSize, int maxBatchIntervalMs);
    void flushBatchQueue();

    void shutdown();
};
```

**实现状态**：

**已完成**：
1. **阶段一**和**阶段二**全部内容
   - 线程安全的单例模式实现
   - SubscriptionId管理，支持细粒度的订阅控制
   - 对象级订阅和自动取消订阅
   - 弱引用支持，避免内存泄漏
   - 异常处理机制

2. **阶段三大部分内容**
   - 事件池机制，减少内存分配开销
   - 事件过滤支持：已实现EventFilter接口，支持基于事件类型、事件源的过滤，已实现组合过滤器
   - 事件优先级机制：已定义事件优先级枚举，已实现优先级属性设置和获取
   - 事件批处理机制：已实现事件批处理队列、定时处理和手动刷新功能

**待完成**：
1. **阶段三中剩余内容**
   - 进一步优化锁策略，减少锁竞争
   - 增加更多高并发场景下的性能测试用例

2. **阶段四**全部内容（部分已完成）
   - 添加完整的单元测试和集成测试（部分已完成）
   - 集成到现有项目中（已完成）
   - 保留老的事件总线接口作为过渡

**老接口兼容性**：创建适配器，将新的事件总线接口适配到老的接口，确保平滑过渡。

#### 8.1.3 配置管理模块

**架构设计**：
- **ConfigManager**：负责配置的加载、解析、缓存和管理
- **ConfigSource**：配置源接口，支持不同来源的配置（文件、环境变量、远程等）
- **ConfigValidator**：配置验证器接口，用于验证配置的有效性

#### 8.1.4 错误处理模块

**架构设计**：
- **IErrorHandler**：错误处理器接口，定义统一的错误处理方法
- **ErrorHandlerManager**：错误处理器管理器，负责管理多个错误处理器的注册和调用
- **StdErrorHandler**：标准错误处理器实现，提供基本的错误处理功能
- **ErrorLevel**：错误级别枚举，区分不同严重程度的错误

**接口设计**：
```cpp
// ErrorLevel枚举
typedef enum {
    ERROR_LEVEL_DEBUG,
    ERROR_LEVEL_INFO,
    ERROR_LEVEL_WARNING,
    ERROR_LEVEL_ERROR,
    ERROR_LEVEL_FATAL
} ErrorLevel;

// IErrorHandler接口
class IErrorHandler {
public:
    virtual ~IErrorHandler() = default;

    // 处理错误信息
    virtual bool handleError(ErrorLevel level, const std::string& module,
                            const std::string& errorMessage) = 0;

    // 处理异常
    virtual bool handleException(const std::exception& ex, const std::string& module) = 0;

    // 设置错误处理器的激活状态
    virtual void setActive(bool active) = 0;
    virtual bool isActive() const = 0;

    // 设置错误级别阈值
    virtual void setErrorLevel(ErrorLevel level) = 0;
    virtual ErrorLevel getErrorLevel() const = 0;
};

// ErrorHandlerManager接口
class ErrorHandlerManager {
public:
    static ErrorHandlerManager& instance();

    // 错误处理器管理
    bool addHandler(std::shared_ptr<IErrorHandler> handler);
    bool removeHandler(std::shared_ptr<IErrorHandler> handler);
    bool removeAllHandlers();
    size_t getHandlerCount() const;

    // 错误处理方法
    bool handleError(ErrorLevel level, const std::string& module,
                    const std::string& errorMessage);
    bool handleException(const std::exception& ex, const std::string& module);

    // 设置全局错误级别
    void setGlobalErrorLevel(ErrorLevel level);
    ErrorLevel getGlobalErrorLevel() const;

    // 关闭管理器
    void shutdown();
};
```

**实现计划**：
1. **阶段一**（1天）：
   - 定义IErrorHandler接口和ErrorLevel枚举
   - 实现ErrorHandlerManager单例模式

2. **阶段二**（1-2天）：
   - 实现StdErrorHandler标准错误处理器
   - 增强ErrorHandlerManager的线程安全性

3. **阶段三**（1天）：
   - 添加完整的单元测试，包括多线程并发测试
   - 创建使用文档和示例代码

4. **阶段四**（1天）：
   - 集成到现有项目中
   - 优化构建配置，分离测试代码
class ConfigSource {
public:
    virtual ~ConfigSource() = default;
    virtual bool loadConfig(std::map<std::string, std::string>& configMap) = 0;
    virtual bool isConfigChanged() const = 0;
};

// ConfigValidator接口
class ConfigValidator {
public:
    virtual ~ConfigValidator() = default;
    virtual bool validate(const std::string& key, const std::string& value) = 0;
    virtual std::string getErrorMessage() const = 0;
};

// ConfigManager接口
class ConfigManager {
public:
    static ConfigManager& instance();

    bool initialize();
    bool reload();

    template<typename T>
    T getValue(const std::string& key, const T& defaultValue = T());

    bool setValue(const std::string& key, const std::string& value);
    bool hasKey(const std::string& key) const;

    void addConfigSource(std::shared_ptr<ConfigSource> source);
    void addConfigValidator(std::shared_ptr<ConfigValidator> validator);

    void shutdown();
};
```

**实现计划**：
1. **阶段一**（1天）：
   - 定义ConfigManager接口和基本实现
   - 实现文件配置源

2. **阶段二**（1-2天）：
   - 实现配置验证器
   - 添加配置缓存机制

3. **阶段三**（1天）：
   - 添加完整的单元测试
   - 集成到现有项目中

### 8.2 通信层模块重构

#### 8.2.1 通信接口抽象

**架构设计**：
- **ICommunication**：通信接口基类，定义统一的通信操作
- **IpcClient**：IPC通信实现
- **NetworkClient**：网络通信实现（如果需要）
- **CommunicationFactory**：通信客户端工厂类

**接口设计**：
```cpp
// ICommunication接口
class ICommunication {
public:
    virtual ~ICommunication() = default;

    virtual bool connect() = 0;
    virtual bool disconnect() = 0;
    virtual bool isConnected() const = 0;

    virtual bool sendData(const std::vector<uint8_t>& data) = 0;
    virtual bool sendData(const std::string& data) = 0;

    virtual std::vector<uint8_t> receiveData(size_t maxSize) = 0;
    virtual std::string receiveString(size_t maxSize) = 0;

    virtual void setReceiveCallback(std::function<void(const std::vector<uint8_t>&)> callback) = 0;

    virtual int getLastError() const = 0;
    virtual std::string getLastErrorString() const = 0;
};

// CommunicationFactory
class CommunicationFactory {
public:
    enum CommunicationType {
        IPC,
        NETWORK
    };

    static std::shared_ptr<ICommunication> createCommunication(CommunicationType type, const std::string& connectionString);
};
```

**实现计划**：
1. **阶段一**（1-2天）：
   - 定义统一的通信接口
   - 重构IpcClient，使其实现新的接口

2. **阶段二**（2-3天）：
   - 优化连接管理和重连机制
   - 增强错误处理和恢复能力
   - 实现线程安全的数据收发

3. **阶段三**（1天）：
   - 添加完整的单元测试
   - 集成到现有项目中

### 8.3 领域层模块重构

#### 8.3.1 充电枪模块

**架构设计**：
- **ChargingGun**：充电枪实体类，包含充电枪的状态和基本操作
- **ChargingGunService**：充电枪领域服务，包含充电枪相关的业务逻辑
- **ChargingGunRepository**：充电枪仓储接口，用于持久化充电枪数据

**接口设计**：
```cpp
// ChargingGun实体
class ChargingGun {
public:
    enum GunState {
        IDLE,
        CONNECTED,
        CHARGING,
        DISCONNECTING,
        ERROR
    };

    ChargingGun(int gunId);

    int getId() const;
    GunState getState() const;
    void setState(GunState state);

    double getCurrentPower() const;
    void setCurrentPower(double power);

    double getTotalEnergy() const;
    void setTotalEnergy(double energy);

    bool isConnected() const;
    bool isCharging() const;

    // 领域行为
    bool connect();
    bool disconnect();
    bool startCharging();
    bool stopCharging();

private:
    int id_;
    GunState state_;
    double currentPower_;
    double totalEnergy_;
};

// ChargingGunRepository接口
class ChargingGunRepository {
public:
    virtual ~ChargingGunRepository() = default;

    virtual std::shared_ptr<ChargingGun> getGunById(int gunId) = 0;
    virtual std::vector<std::shared_ptr<ChargingGun>> getAllGuns() = 0;
    virtual bool saveGun(const std::shared_ptr<ChargingGun>& gun) = 0;
    virtual bool deleteGun(int gunId) = 0;
};

// ChargingGunService
class ChargingGunService {
public:
    ChargingGunService(std::shared_ptr<ChargingGunRepository> repository);

    bool initialize();

    std::shared_ptr<ChargingGun> getGunById(int gunId);
    std::vector<std::shared_ptr<ChargingGun>> getAllGuns();

    bool connectGun(int gunId);
    bool disconnectGun(int gunId);
    bool startCharging(int gunId);
    bool stopCharging(int gunId);

    bool updateGunStatus(int gunId, ChargingGun::GunState state);

private:
    std::shared_ptr<ChargingGunRepository> repository_;
};
```

**实现计划**：
1. **阶段一**（2-3天）：
   - 定义ChargingGun实体类
   - 实现基本的状态管理和行为

2. **阶段二**（2-3天）：
   - 实现ChargingGunRepository接口
   - 实现ChargingGunService，包含业务逻辑

3. **阶段三**（1-2天）：
   - 添加完整的单元测试
   - 集成到现有项目中

### 8.4 应用层模块重构

#### 8.4.1 应用服务模块

**架构设计**：
- **ApplicationService**：应用服务基类
- **ChargingSessionService**：充电会话应用服务
- **UserInteractionService**：用户交互应用服务

**接口设计**：
```cpp
// ApplicationService基类
class ApplicationService {
public:
    virtual ~ApplicationService() = default;
    virtual bool initialize() = 0;
    virtual void shutdown() = 0;
};

// ChargingSessionService
class ChargingSessionService : public ApplicationService {
public:
    ChargingSessionService(std::shared_ptr<ChargingGunService> gunService,
                          std::shared_ptr<EventBus> eventBus);

    bool initialize() override;
    void shutdown() override;

    // 充电会话管理
    bool startNewSession(int gunId, const std::string& userId);
    bool endSession(int sessionId);
    std::shared_ptr<ChargingSession> getSessionById(int sessionId);

    // 充电控制
    bool pauseCharging(int sessionId);
    bool resumeCharging(int sessionId);
    bool setChargingPower(int sessionId, double power);

    // 会话查询
    std::vector<std::shared_ptr<ChargingSession>> getActiveSessions();
    std::vector<std::shared_ptr<ChargingSession>> getSessionsByUser(const std::string& userId);

private:
    std::shared_ptr<ChargingGunService> gunService_;
    std::shared_ptr<EventBus> eventBus_;
    std::map<int, std::shared_ptr<ChargingSession>> activeSessions_;
    int nextSessionId_;
};
```

**实现计划**：
1. **阶段一**（2-3天）：
   - 定义ApplicationService基类
   - 实现ChargingSessionService

2. **阶段二**（2-3天）：
   - 实现其他必要的应用服务
   - 集成领域服务和基础设施

3. **阶段三**（1-2天）：
   - 添加完整的单元测试和集成测试
   - 集成到现有项目中

### 8.5 表示层模块重构

#### 8.5.1 UI组件重构

**架构设计**：
- 采用MVVM模式，分离视图和业务逻辑
- 视图组件只负责展示和用户交互
- 视图模型负责数据绑定和业务逻辑协调
- 控制器负责视图之间的导航和协调

**实现计划**：
1. **阶段一**（3-4天）：
   - 重构UI组件，优化层次结构
   - 减少组件间的直接依赖
   - 实现基本的视图模型

2. **阶段二**（3-4天）：
   - 完善数据绑定机制
   - 实现命令模式，处理用户交互
   - 重构控制器，实现视图导航

3. **阶段三**（2-3天）：
   - 优化界面响应速度
   - 提升视觉设计一致性
   - 进行全面的UI测试

## 9. 重构实施流程

### 9.1 重构准备
1. **现状分析**：分析待重构代码的结构、依赖和功能
2. **目标设定**：明确重构的具体目标和预期收益
3. **风险评估**：识别可能的风险和应对措施
4. **测试准备**：准备充分的测试用例，确保重构前后功能一致

### 9.2 重构实施
1. **创建分支**：为重构创建专门的分支
2. **小步重构**：按照计划逐步实施重构
3. **持续集成**：使用CI工具确保每次提交都能通过构建和测试
4. **代码审查**：定期进行代码审查，确保重构质量

### 9.3 重构验证
1. **单元测试**：运行单元测试，确保功能正确性
2. **集成测试**：测试模块间的交互是否正常
3. **性能测试**：验证重构后性能是否符合要求
4. **GUI构建验证**：每次重构或添加新代码后，必须编译构建Linux GUI版本，确保整体项目编译正常。注意：构建Linux GUI版本时会自动同时构建Linux测试版本
5. **用户验收**：必要时进行用户验收测试

### 9.4 重构收尾
1. **文档更新**：更新相关文档，如架构图、API文档等
2. **知识分享**：分享重构经验和教训
3. **合并分支**：将重构分支合并到主分支
4. **版本发布**：根据需要发布新版本

## 10. 测试规范

### 10.1 单元测试
- **覆盖率要求**：核心业务逻辑的单元测试覆盖率不低于80%
- **独立性要求**：单元测试之间相互独立，不依赖外部环境
- **自动化要求**：单元测试必须自动化执行
- **本地开发验证**：单元测试仅在本地Linux环境进行开发和验证，不需要构建ARM版本

### 10.2 集成测试
- **场景覆盖**：覆盖主要的业务流程和交互场景
- **环境模拟**：模拟真实的运行环境和数据
- **自动化要求**：集成测试必须自动化执行

### 10.3 端到端测试
- **用户场景**：基于用户实际使用场景设计测试用例
- **环境要求**：在接近真实的环境中进行测试
- **结果验证**：验证最终输出结果是否符合预期
- **快速验证**：每次提交前必验证，先执行测试进程在执行GUI进程，能够完成一次完整的充电状态循环

## 11. 构建与部署规范

### 11.1 构建系统
- **CMake优先**：优先使用CMake进行构建，减少对特定IDE的依赖
- **脚本化构建**：将构建过程脚本化，确保构建的一致性和可重复性
- **跨平台支持**：确保构建系统能够支持Linux和ARM平台

### 11.2 依赖管理
- **版本锁定**：锁定第三方库的版本，避免版本不一致导致的问题
- **本地依赖**：对于重要的第三方库，考虑将其作为本地依赖进行管理
- **依赖隔离**：不同模块的依赖尽量隔离，避免冲突

### 11.3 部署流程
- **自动化部署**：使用自动化工具进行部署
- **环境配置**：明确不同环境的配置要求和差异
- **回滚机制**：建立完善的部署回滚机制

## 12. src目录调整详细步骤

### 12.1 调整背景

为了更好地遵循四层架构原则（表示层、应用层、领域层、基础设施层），优化代码组织和模块划分，现制定详细的src目录调整步骤。

### 12.2 目录调整步骤与进度

#### 12.2.1 调整内容与进度

##### 阶段一：准备工作（已完成）
- 环境准备与状态记录：已完成src目录结构记录和文件数量统计
- 备份当前src目录结构：已完成src目录备份
- 创建新目录结构：已创建符合四层架构的详细目录结构

##### 阶段二：文件迁移（部分完成）
- API层文件迁移与调整：**已完成**
  - 已将src/api下的appstates.h、interfacedefinitions.h、uistatedata.h移动到项目根目录api目录
  - 已优化类型转换（QString→std::string）
  - 已修复类型定义问题
- 表示层文件迁移与调整：未完成
- 应用层文件迁移与调整：部分完成（已优化日志打印格式）
- 领域层文件迁移与调整：未完成
- 基础设施层文件迁移与调整：未完成
- 公共资源迁移与调整：未完成

##### 阶段二（补充）：架构指导文档创建（**已完成**）
- 已在各层根目录创建architecture_guide.md文件，详细描述各层的当前状态、演进目标、优化重构点和实施计划
  - API层架构指导文档：已完成
  - 应用层架构指导文档：已完成
  - 领域层架构指导文档：已完成
  - 基础设施层架构指导文档：已完成
  - 表示层架构指导文档：已完成

##### 阶段三：更新文件引用和构建配置（部分完成）
- 更新CMake构建配置：**已完成**
  - 已调整CMakeLists.txt引用，删除对qt_ui_types.h的引用
- 创建子目录CMakeLists.txt：未完成
- 跨层引用路径更新：部分完成（已更新部分引用路径）
- 资源文件路径更新：未完成

##### 阶段四：构建和测试验证（已完成）
- 清理旧的构建产物：已完成
- 构建测试：已完成，Linux GUI版本成功编译
- 验证调整结果：已完成，项目可正常构建
- 运行单元测试：已完成
- 验证GUI功能：已验证

##### 阶段五：清理和文档更新（部分完成）
- 清理旧目录：已创建清理脚本，待验证所有测试通过后执行
- 清理临时文件：未完成
- 更新项目文档：**已完成**（已更新refactored_complete_plan.md，标记已完成工作并调整下一步计划）
- 代码审查：已完成初步审查

### 12.3 回滚策略

如果在调整过程中出现严重问题，可执行以下回滚步骤：

1. **停止当前调整**
   - 记录当前进度和遇到的问题

2. **恢复备份**
   - 执行命令：
     ```bash
     rm -rf /home/wqhong/arm-gui-demo/src
     mv /home/wqhong/arm-gui-demo/src_backup /home/wqhong/arm-gui-demo/src
     ```

3. **重新构建**
   - 清理旧构建：`rm -rf /home/wqhong/arm-gui-demo/build*`
   - 重新构建：`cd /home/wqhong/arm-gui-demo && ./scripts/build.sh`

4. **验证回滚成功**
   - 运行测试：`cd /home/wqhong/arm-gui-demo && ./scripts/run_all_unit_tests.sh`
  
### 12.3 回滚策略

如果在调整过程中出现严重问题，可执行以下回滚步骤：

1. **停止当前调整**
   - 记录当前进度和遇到的问题

2. **恢复备份**
   - 执行命令：
     ```bash
     rm -rf /home/wqhong/arm-gui-demo/src
     mv /home/wqhong/arm-gui-demo/src_backup /home/wqhong/arm-gui-demo/src
     ```

3. **重新构建**
   - 清理旧构建：`rm -rf /home/wqhong/arm-gui-demo/build*`
   - 重新构建：`cd /home/wqhong/arm-gui-demo && ./scripts/build.sh`

4. **验证回滚成功**
   - 运行测试：`cd /home/wqhong/arm-gui-demo && ./scripts/run_all_unit_tests.sh`

## 13. 风险与应对

| 风险项 | 风险等级 | 应对措施 |
|-------|---------|---------|
| 需求变更 | 中 | 建立变更控制流程，确保重构范围明确 |
| 技术债务积累 | 高 | 定期审查代码，及时清理技术债务 |
| 集成问题 | 中 | 加强持续集成和自动化测试 |
| 团队协作问题 | 低 | 定期沟通，确保团队成员理解重构目标和进度 |

## 14. 当前重构进展与下一步计划

### 14.1 已完成的重构工作
1. **基础设施层核心模块重构**
   - 事件总线模块：已完成架构设计、接口定义和实现，包括线程安全单例、对象级订阅管理、事件过滤、事件批处理机制等；修复了vtable未定义链接错误
   - 日志系统：已完成重构，支持多种日志级别和输出目标，实现线程安全单例和统一日志格式
   - 配置管理模块：已完成设计和实现，增强了线程安全性和配置验证
   - 错误处理模块：已完成架构设计和实现，分离了功能性代码与测试代码

2. **领域层核心模块重构**
   - 充电枪模块：已完成重构，修复了测试代码问题，完善了状态枚举定义
   - 充电枪仓储模块：已完成接口与实现分离，创建了MemoryChargingGunRepository和ChargingGunRepositoryImpl，实现了依赖注入

3. **API层优化**
   - 已将核心接口定义文件迁移到项目根目录api目录
   - 已优化类型转换，减少QString依赖

4. **文档体系建设**
   - 已在各层根目录创建详细的architecture_guide.md指导文档
   - 已更新重构计划文档
   - 已创建充电枪仓储模块重构文档和事件总线重构文档

5. **构建系统优化**
   - 已调整CMake构建配置
   - 已验证Linux GUI版本成功编译
   - 已修改测试构建脚本，支持条件编译
   - 已优化EventBus测试的构建系统，创建专门的批处理测试用例

6. **测试体系完善**
   - 已创建logmanager_mock.h模拟日志管理器，避免单元测试依赖Qt框架
   - 已通过全部9个单元测试
   - 已验证GUI功能测试正常运行
   - 已创建EventBusBatchTest测试用例，验证批处理功能

### 14.2 下一步重构重点

#### 14.2 下一步重构重点

#### 近期计划（1-2周）
1. **事件总线完善（剩余工作）**
   - 进一步优化锁策略，减少锁竞争
   - 增加更多高并发场景下的性能测试用例

2. **通信层实现**
   - 完成通信接口抽象设计和实现
   - 实现基于UNIX域套接字的进程间通信
   - 处理通信异常和重连机制

3. **ChargingService优化**
   - 重构内部逻辑，提高模块化程度
   - 增强并发安全性
   - 完善错误处理和日志记录
   - 优化充电枪状态转换逻辑

4. **应用层重构准备**
   - 设计ChargingSessionService架构
   - 建立应用服务与领域服务的协作机制

5. **领域模型完整性增强**
   - 明确模型间的关系定义
   - 定义领域事件
   - 明确领域规则和约束

#### 中期计划（2-4周）
1. **表示层重构**
   - 采用MVVM模式重构UI组件
   - 实现视图模型，处理数据绑定
   - 优化视图之间的导航和协调

2. **基础设施层完善**
   - 完善事件总线的发布订阅机制
   - 增强日志系统的性能和可靠性
   - 实现配置热更新功能

3. **测试体系完善**
   - 增加单元测试覆盖率
   - 实现更多集成测试场景
   - 完善端到端测试用例

## 15. 重构收益预期

1. **代码可维护性提升**：预计提升30%-50%
2. **开发效率提升**：预计提升20%-30%
3. **系统稳定性提升**：预计提升25%-40%
4. **缺陷率降低**：预计降低30%-40%
5. **新功能开发周期缩短**：预计缩短20%-35%

通过本重构计划的实施，我们将构建一个更加健壮、灵活和可维护的充电桩GUI系统，为后续功能扩展和性能优化奠定坚实基础。