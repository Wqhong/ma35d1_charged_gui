# 软件架构设计与交互模型指南

## 1. 架构概述

本项目采用模块化、分层架构设计，将系统划分为界面UI模块、业务逻辑模块、通信模块和测试模块，实现高内聚低耦合的设计目标。各模块之间通过明确定义的接口进行交互，便于独立开发、测试和维护。

## 2. 模块结构与职责

### 2.1 目录结构

```
src/
├── app/             # 应用程序入口和控制器
├── business/        # 业务逻辑模块
├── communication/   # 进程间通信模块
├── data/            # 数据接口定义
├── interface/       # 业务接口抽象层
├── statemanagement/ # UI状态管理
├── ui/              # 界面组件
└── resources/       # 资源文件
```

### 2.2 核心模块职责

| 模块 | 主要职责 | 文件位置 | <mcfile>引用 |
|------|---------|---------|------------|
| 应用控制器 | 应用初始化、生命周期管理 | src/app/applicationcontroller.h/cpp | <mcfile name="applicationcontroller.h" path="src/app/applicationcontroller.h"></mcfile> |
| 业务逻辑 | 处理充电桩核心业务逻辑 | src/business/chargerbusiness.h/cpp | <mcfile name="chargerbusiness.h" path="src/business/chargerbusiness.h"></mcfile> |
| 进程通信 | 实现进程间数据传输 | src/communication/ipcclient.h/cpp | <mcfile name="ipcclient.h" path="src/communication/ipcclient.h"></mcfile> |
| 数据接口 | 定义统一数据交互格式 | src/data/ | <mcfile name="interfacedefinitions.h" path="src/data/interfacedefinitions.h"></mcfile> |
| UI状态管理 | 管理界面状态转换与数据更新 | src/statemanagement/uistatemanager.h/cpp | <mcfile name="uistatemanager.h" path="src/statemanagement/uistatemanager.h"></mcfile> |
| 业务接口 | 定义业务操作抽象接口 | src/interface/businessinterface.h/cpp | <mcfile name="businessinterface.h" path="src/interface/businessinterface.h"></mcfile> |

## 3. 数据接口设计

### 3.1 统一数据接口体系

项目采用基于C++结构体的统一数据接口体系，定义了不同状态下的数据交互格式。所有数据接口都遵循命名规范，包含版本控制和状态标识，确保接口兼容性和可扩展性。

核心数据接口文件位于`src/data/`目录下，包括：

| 接口文件 | 功能描述 | 应用场景 |
|---------|---------|---------|
| interfacedefinitions.h | 定义基础数据类型和通用结构 | 所有模块共享的基础数据定义 |
| uistatedata.h | 定义UI状态和状态转换数据 | UI状态管理和切换 |
| standbyinterface.h | 待机状态数据接口 | 充电桩待机模式 |
| startinginterface.h | 启动状态数据接口 | 充电桩启动过程 |
| charginginterface.h | 充电状态数据接口 | 充电过程监控和控制 |
| chargedinterface.h | 充电完成状态数据接口 | 充电完成后的状态展示 |
| maintenanceinterface.h | 维护模式数据接口 | 设备维护和升级 |

### 3.2 数据接口示例

每个数据接口都包含：
- 版本号字段（确保向后兼容性）
- 时间戳字段（数据有效性验证）
- 关键状态数据字段（根据状态类型不同而变化）

例如充电状态接口定义：

```cpp
struct ChargingData {
    int version;                 // 版本号
    time_t timestamp;            // 时间戳
    float current;               // 充电电流(A)
    float voltage;               // 充电电压(V)
    float soc;                   // 荷电状态(%)
    int remainingTimeMinutes;    // 剩余充电时间(分钟)
    ChargingMode mode;           // 充电模式
    ChargingStatus status;       // 充电状态
};
```

## 4. 模块间交互模型

### 4.1 进程间通信模型

本项目采用双进程架构：
- **界面进程**：负责UI渲染和用户交互（基于Qt框架）
- **业务逻辑进程**：负责核心业务逻辑处理（纯Linux开发，不依赖Qt）

两个进程之间通过UNIX域套接字（AF_UNIX）进行通信，遵循以下通信协议：

1. **消息格式**：使用固定长度的消息头+可变长度的消息体结构
2. **消息类型**：定义了多种消息类型，包括状态更新、命令下发、事件通知等
3. **错误处理**：包含完善的错误检测和重连机制

### 4.2 UI状态管理与数据更新流程

UI状态管理由`UIStateManager`类负责，实现了状态模式来处理不同界面状态之间的转换和数据更新。

核心交互流程如下：

1. **数据接收**：通过通信模块接收业务逻辑进程发送的状态数据
2. **数据转换**：将接收到的原始数据转换为对应的界面数据接口格式
3. **状态分发**：根据当前UI状态，调用对应状态的处理函数
4. **UI更新**：通过信号槽机制通知界面组件更新显示

关键代码流程：

```cpp
// UIStateManager处理数据更新的核心流程
void UIStateManager::updateUIData(const QByteArray &data) {
    // 解析数据类型和状态
    UIDataHeader header = parseDataHeader(data);
    
    // 根据状态类型分发到不同处理函数
    switch(header.stateType) {
        case UIState::Standby:
            handleStandbyData(data);
            break;
        case UIState::Starting:
            handleStartingData(data);
            break;
        // 其他状态处理...
    }
}
```

## 5. 业务接口抽象层

### 5.1 BusinessInterface接口设计

`BusinessInterface`类提供了一个统一的业务操作抽象层，实现了命令模式，允许UI模块通过注册和调用操作来与业务逻辑交互，而不需要直接依赖具体的业务实现。

核心功能包括：
- **操作注册**：允许业务模块注册可用的操作
- **操作执行**：提供统一的接口执行注册的操作
- **结果回调**：支持异步操作的结果回调

```cpp
// 业务接口核心方法
class BusinessInterface {
public:
    // 注册业务操作
    void registerBusinessOperation(const QString &operation, const BusinessOperationHandler &handler);
    
    // 执行业务操作
    bool executeBusinessOperation(const QString &operation, const QVariant &params = QVariant());
    
    // 异步执行业务操作带回调
    void executeBusinessOperationAsync(const QString &operation, 
                                     const QVariant &params = QVariant(),
                                     const BusinessOperationCallback &callback = nullptr);
};
```

### 5.2 使用示例

业务模块注册操作：

```cpp
// 业务模块注册操作
void ChargerBusiness::initialize() {
    // 获取业务接口单例
    BusinessInterface *businessInterface = BusinessInterface::instance();
    
    // 注册开始充电操作
    businessInterface->registerBusinessOperation("startCharging", [this](const QVariant &params) {
        // 实现开始充电的业务逻辑
        return startChargingProcess(params.toInt());
    });
    
    // 注册停止充电操作
    businessInterface->registerBusinessOperation("stopCharging", [this](const QVariant &params) {
        // 实现停止充电的业务逻辑
        return stopChargingProcess();
    });
}
```

UI模块调用操作：

```cpp
// UI模块调用业务操作
void ChargingWidget::onStartChargingClicked() {
    // 获取业务接口单例
    BusinessInterface *businessInterface = BusinessInterface::instance();
    
    // 执行开始充电操作
    bool result = businessInterface->executeBusinessOperation("startCharging", 1);
    
    if (!result) {
        // 处理操作失败
        showErrorMessage(tr("Failed to start charging"));
    }
}
```

## 6. 开发与维护指南

### 6.1 新增功能流程

1. **需求分析**：明确功能需求和交互流程
2. **接口设计**：在`src/data/`目录下定义相关数据接口
3. **业务实现**：在业务模块中实现核心逻辑
4. **UI实现**：在UI模块中创建或更新界面组件
5. **状态管理**：在`UIStateManager`中添加状态处理逻辑
6. **测试验证**：使用测试模块验证功能正确性

### 6.2 接口版本控制

当需要修改现有数据接口时，必须遵循以下版本控制规则：

1. 递增接口版本号
2. 保持向后兼容性，不要删除已有字段
3. 新增字段应提供默认值
4. 在注释中明确标记版本变更内容

### 6.3 代码规范

1. **命名规范**：
   - 类名使用PascalCase
   - 函数和变量名使用camelCase
   - 常量使用全大写+下划线
   - 私有成员变量以m_为前缀

2. **注释规范**：
   - 为每个类、函数添加详细注释
   - 注释应放在代码上方
   - 关键逻辑添加行注释

3. **错误处理**：
   - 使用异常处理机制
   - 所有错误都应有明确的错误码和错误信息
   - 关键操作应有日志记录

### 6.4 构建与测试

1. **构建流程**：
   ```bash
   # 使用构建脚本构建所有版本
   bash ./build/scripts/build_all.sh
   
   # 单独构建Linux版本
   bash ./build/scripts/build_local.sh
   
   # 单独构建ARM版本
   bash ./build/scripts/build_arm.sh
   ```

2. **测试流程**：
   ```bash
   # 运行测试进程
   ./bin/LinuxControlTest
   
   # 运行GUI进程
   ./bin/LinuxChargerGUI
   ```

3. **验证要点**：
   - 确保Linux和ARM版本都能正常构建
   - 验证所有状态转换是否正确
   - 检查进程间通信是否稳定
   - 测试异常情况的处理

## 7. 常见问题与解决方案

### 7.1 通信问题

**症状**：UI进程无法接收业务逻辑进程的状态更新
**解决步骤**：
1. 检查套接字文件是否存在和权限是否正确
2. 验证消息格式是否符合协议规范
3. 检查通信模块的错误日志
4. 确认防火墙设置是否阻止了通信

### 7.2 状态转换问题

**症状**：界面状态转换不正确或不响应
**解决步骤**：
1. 检查`UIStateManager`中的状态转换逻辑
2. 验证状态数据是否正确解析
3. 确认状态信号是否正确连接到UI组件
4. 检查是否存在状态循环或死锁

### 7.3 性能问题

**症状**：界面卡顿或响应延迟
**解决步骤**：
1. 优化数据传输大小，减少不必要的数据
2. 检查是否在UI线程中执行了耗时操作
3. 优化状态更新频率，避免过度刷新
4. 使用数据缓存减少重复计算

## 8. 总结

本项目通过模块化设计和明确定义的接口实现了业务逻辑与界面显示的解耦，使得系统更易于维护和扩展。开发者在持续开发过程中应严格遵循本文档中描述的架构设计和交互模型，确保系统的一致性和稳定性。

通过统一的数据接口体系和业务操作抽象层，项目为未来功能扩展和技术演进提供了良好的基础框架。