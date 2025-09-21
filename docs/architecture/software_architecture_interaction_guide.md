# 系统架构与交互指南

## 1. 文档说明

本文档是 [Arm Charger GUI 项目文档汇总](../project_summary.md) 的详细架构设计文档，主要介绍项目的模块化分层架构、各模块职责、交互流程和核心数据接口设计。

## 2. 项目概述

### 2.1 项目背景
本项目是一个充电枪控制界面的 Qt 应用程序，采用 UI 与业务逻辑分离的架构设计。它主要用于电动汽车充电桩的用户界面，提供充电状态监控、充电参数显示和系统状态管理等功能。

### 2.2 项目目标
- 提供直观友好的充电桩用户界面
- 支持充电过程的完整状态管理
- 实现跨平台兼容性（Linux 本地和 ARM 设备）
- 支持多充电枪管理
- 提供良好的中文显示支持

## 2. 系统架构

### 2.1 架构概述

本项目采用模块化、分层架构设计，将系统划分为界面UI模块、业务逻辑模块、通信模块和测试模块，实现高内聚低耦合的设计目标。各模块之间通过明确定义的接口进行交互，便于独立开发、测试和维护。

项目采用多层架构设计，实现了 UI 与业务逻辑的彻底分离，包含以下核心层次：

- **业务逻辑层**：由 ChargeManager 和测试模块实现，负责处理充电业务逻辑和提供测试数据
- **业务接口层**：由 BusinessInterface 实现，作为业务逻辑层和 UI 层之间的抽象接口
- **状态管理层**：由 UIStateManager、StateManager 和 AppStateManager 共同实现，负责状态转换和 UI 更新
- **UI 层**：由各种状态组件和主窗口组成，负责界面显示和用户交互
- **测试模块**：包括独立的测试进程，模拟真实业务场景，提供测试数据和状态变化

在最新的架构演进中，新增了 BusinessInterface 作为核心抽象层，实现了业务逻辑与 UI 的彻底解耦。UIStateManager 负责接收业务接口的状态变化并更新 UI，同时将 UI 操作转发给业务接口。

这种分层设计使得业务逻辑可以独立于 UI 开发和测试，同时也便于将来将业务逻辑迁移到独立线程或远程服务中。

### 2.2 模块结构与职责

#### 2.2.1 目录结构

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

项目整体结构：

```
/home/wqhong/arm-gui-demo/
├── .gitignore             # Git忽略文件
├── ArmChargerGUI.pro      # Qt项目文件
├── api/                   # API定义
├── project_guide.md       # 项目指南
├── scripts/               # 构建脚本
├── simu_test/             # 模拟测试模块（业务逻辑进程）
├── software_design_document.md # 软件设计文档（已整合到此文档）
└── src/                   # 源代码
    ├── app/               # 应用程序相关代码
    ├── business/          # 业务逻辑模块
    ├── communication/     # 进程间通信模块
    ├── data/              # 数据接口定义
    ├── interface/         # 业务接口抽象层
    ├── resources/         # 资源文件
    ├── statemanagement/   # UI状态管理
    ├── ui/                # UI相关代码
    └── main.cpp           # 主程序入口
```

#### 2.2.2 核心模块职责

| 模块 | 主要职责 | 文件位置 | <mcfile>引用 |
|------|---------|---------|------------|
| 应用控制器 | 应用初始化、生命周期管理 | src/app/applicationcontroller.h/cpp | <mcfile name="applicationcontroller.h" path="src/app/applicationcontroller.h"></mcfile> |
| 业务逻辑 | 处理充电桩核心业务逻辑 | src/business/chargerbusiness.h/cpp | <mcfile name="chargerbusiness.h" path="src/business/chargerbusiness.h"></mcfile> |
| 进程通信 | 实现进程间数据传输 | src/communication/ipcclient.h/cpp | <mcfile name="ipcclient.h" path="src/communication/ipcclient.h"></mcfile> |
| 数据接口 | 定义统一数据交互格式 | src/data/ | <mcfile name="interfacedefinitions.h" path="src/data/interfacedefinitions.h"></mcfile> |
| UI状态管理 | 管理界面状态转换与数据更新 | src/statemanagement/uistatemanager.h/cpp | <mcfile name="uistatemanager.h" path="src/statemanagement/uistatemanager.h"></mcfile> |
| 业务接口 | 定义业务操作抽象接口 | src/interface/businessinterface.h/cpp | <mcfile name="businessinterface.h" path="src/interface/businessinterface.h"></mcfile> |
| 测试进程 | 独立测试进程实现 | simu_test/chargercontroltest.cpp | <mcfile name="chargercontroltest.cpp" path="simu_test/chargercontroltest.cpp"></mcfile> |
| 主窗口 | 整体布局、时间显示 | src/ui/mainwindow/* | <mcfile name="mainwindow.h" path="src/ui/mainwindow/mainwindow.h"></mcfile> |
| 基础组件 | 所有 UI 组件的基类 | src/ui/components/basewidget.* | <mcfile name="basewidget.h" path="src/ui/components/basewidget.h"></mcfile> |
| 状态组件 | 各状态界面实现 | src/ui/components/*statuswidget.* | <mcfile name="standbystatuswidget.h" path="src/ui/components/standbystatuswidget.h"></mcfile> |

## 3. 需求分析

### 3.1 功能需求
1. **充电枪状态显示**
   - 显示充电枪连接状态
   - 显示充电进度和参数

2. **充电控制**
   - 启动充电功能
   - 停止充电功能
   - 充电完成处理

3. **状态管理**
   - 待机状态
   - 启动充电状态
   - 充电中状态
   - 充电完成状态
   - 维护状态

4. **数据管理**
   - 充电电量统计
   - 充电时长记录
   - 充电费用计算

5. **用户交互**
   - 按钮点击响应
   - 状态切换交互

### 3.2 非功能需求
1. **跨平台支持**
   - Linux 本地编译支持
   - ARM 设备交叉编译支持

2. **语言支持**
   - 中文显示支持

3. **性能要求**
   - 界面响应流畅
   - 资源占用合理

4. **可维护性**
   - 代码结构清晰
   - 模块化设计
   - 便于扩展

## 4. 数据接口设计

### 4.1 统一数据接口体系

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

### 4.2 数据接口示例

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

### 4.3 业务数据结构

```cpp
/**
 * @brief 业务数据结构体
 *
 * 包含UI需要显示的业务数据
 */
struct BusinessData {
    double soc = 0;           // 充电状态(%).
    double current = 0;       // 电流(A)
    double voltage = 0;       // 电压(V)
    double power = 0;         // 功率(kW)
    double energy = 0;        // 能量(kWh)
    int chargingTime = 0;     // 充电时间(分钟)
    double chargedAmount = 0; // 充电金额(元)
    int gunId = 1;            // 充电枪ID
    QString message;          // 提示消息
};
```

### 4.4 充电信息结构体

```cpp
// 充电信息结构体
export struct ChargeInfo {
    double chargedEnergy; // 已充电量(kWh)
    double chargedAmount; // 充电金额(元)
    QDateTime startTime;  // 充电开始时间
    int chargingTime;     // 充电时长(分钟)
    int startSoc;         // 开始SOC值(%).
    QString endReason;    // 结束原因
    double currentSoc;    // 当前SOC值(%).
};

// 充电枪状态结构体
export struct GunState {
    bool isCharging = false; // 是否正在充电
    ChargeInfo chargeInfo;   // 充电信息
};
```

## 5. 模块间交互模型

### 5.1 进程间通信模型

本项目采用双进程架构：
- **界面进程**：负责UI渲染和用户交互（基于Qt框架）
- **业务逻辑进程**：负责核心业务逻辑处理（纯Linux开发，不依赖Qt）

两个进程之间通过UNIX域套接字（AF_UNIX）进行通信，遵循以下通信协议：

1. **消息格式**：使用固定长度的消息头+可变长度的消息体结构
2. **消息类型**：定义了多种消息类型，包括状态更新、命令下发、事件通知等
3. **错误处理**：包含完善的错误检测和重连机制

#### 5.1.1 心跳机制

为确保两个进程之间的连接稳定性，系统实现了完善的心跳机制：

- **心跳发送**：界面进程每5秒向业务逻辑进程发送一次心跳包
- **心跳接收与回复**：业务逻辑进程收到心跳包后立即回复确认
- **超时检测**：若界面进程连续3次未收到心跳回复（15秒），则判定连接断开，触发重连机制
- **重连策略**：采用指数退避算法进行重连尝试，最大重试间隔为60秒
- **状态连续性保证**：重连接重构后，业务进程会继续刷新状态数据，确保连接恢复后界面能够立即显示最新的业务状态，无需等待下一个状态更新周期

#### 5.1.2 业务交互流程

业务数据交互遵循以下流程：

1. **命令下发**：界面进程通过IPC客户端发送操作命令（如开始充电、停止充电等）
2. **命令处理**：业务逻辑进程接收并解析命令，执行业务操作
3. **结果返回**：业务逻辑进程将操作结果返回给界面进程
4. **状态更新**：业务逻辑进程定期将状态数据同步到界面进程

#### 5.1.3 GUI交互流程

用户界面与业务逻辑之间的交互流程如下：

1. **用户操作**：用户在界面上执行操作（如点击按钮）
2. **事件捕获**：UI组件捕获用户事件，通过信号槽机制传递给控制器
3. **命令封装**：控制器将用户操作封装为业务命令
4. **命令发送**：通过BusinessInterface接口和IPC客户端将命令发送到业务逻辑进程
5. **结果处理**：接收业务逻辑进程返回的结果，更新UI状态

#### 5.1.4 交互顺序图

```mermaid
sequenceDiagram
    participant UI as 界面进程
    participant IPC_Client as IPC客户端
    participant IPC_Server as IPC服务器
    participant BL as 业务逻辑

    %% 初始化连接
    UI->>IPC_Client: 初始化
    IPC_Client->>IPC_Server: 连接请求
    IPC_Server->>BL: 连接通知
    IPC_Server-->>IPC_Client: 连接确认
    IPC_Client-->>UI: 连接成功

    %% 心跳交互
    loop 每5秒
        UI->>IPC_Client: 发送心跳
        IPC_Client->>IPC_Server: 心跳包
        IPC_Server-->>IPC_Client: 心跳回复
        IPC_Client-->>UI: 心跳确认
    end

    %% 业务操作示例
    UI->>IPC_Client: 开始充电命令
    IPC_Client->>IPC_Server: 命令消息
    IPC_Server->>BL: 处理命令
    BL-->>IPC_Server: 操作结果
    IPC_Server-->>IPC_Client: 结果消息
    IPC_Client-->>UI: 结果通知

    %% 状态更新
    loop 定期同步
        BL->>IPC_Server: 状态变更
        IPC_Server->>IPC_Client: 状态更新消息
        IPC_Client-->>UI: 更新UI显示
    end
```

### 5.2 UI状态管理与数据更新流程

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

### 5.3 应用状态定义

```cpp
/**
 * @brief 应用程序状态枚举
 *
 * 定义了应用程序的所有可能状态，供UI和业务逻辑层共同使用
 * 实现UI与业务逻辑的解耦
 */
enum class AppState {
    Standby,     // 待机状态
    Starting,    // 启动状态
    Charging,    // 充电状态
    Charged,     // 充电完成状态
    Maintenance  // 维护状态
};
```

## 6. 业务接口抽象层

### 6.1 BusinessInterface接口设计

`BusinessInterface`类提供了一个统一的业务操作抽象层，实现了命令模式，允许UI模块通过注册和调用操作来与业务逻辑交互，而不需要直接依赖具体的业务实现。

核心功能包括：
- **操作注册**：允许业务模块注册可用的操作
- **操作执行**：提供统一的接口执行注册的操作
- **结果回调**：支持异步操作的结果回调
- **状态变化处理**：处理应用程序状态变化并通知相关组件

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

    // 注册状态变化处理函数
    void registerStateChangeHandler(AppState state, const StateChangeHandler &handler);

    // 触发状态变化
    void triggerStateChange(AppState state, const BusinessData &data = BusinessData());

    // 获取当前状态
    AppState getCurrentState() const;
};
```

### 6.2 信号

- `stateChanged(AppState state, const BusinessData &data)`: 当应用程序状态发生变化时发出的信号
- `dataUpdated(const BusinessData &data)`: 当业务数据发生更新时发出的信号
- `operationExecuted(const QString &operation, bool success)`: 当业务操作执行完成时发出的信号

### 6.3 使用示例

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

## 7. 核心功能设计

### 7.1 充电管理 (ChargeManager)

#### 7.1.1 功能描述
ChargeManager 负责管理充电过程中的所有业务逻辑，包括开始充电、停止充电、获取充电状态等功能。它维护了充电枪的状态信息和充电数据。

#### 7.1.2 主要接口
- `startCharging(int gunId, double startSoc)`: 开始指定充电枪的充电过程
- `stopCharging(int gunId, const QString &reason)`: 停止指定充电枪的充电过程
- `continueCharging(int gunId)`: 继续之前暂停的充电过程
- `isCharging(int gunId) const`: 获取指定充电枪的充电状态
- `getChargeInfo(int gunId) const`: 获取指定充电枪的充电信息

#### 7.1.3 信号
- `chargingStateChanged(int gunId, bool isCharging)`: 充电状态变化信号
- `chargingProgressUpdated(int gunId, double energy, int time)`: 充电进度更新信号
- `chargingCompleted(int gunId, const ChargeManager::ChargeInfo&)`: 充电完成信号

### 7.2 状态管理 (StateManager)

#### 7.2.1 功能描述
StateManager 负责管理应用程序的不同状态之间的切换，根据用户操作和充电状态变化，切换到相应的界面显示。它与 AppStateManager 协同工作，实现了应用程序的分层状态管理。

#### 7.2.2 主要接口
- `initialize(MainWindow *mainWindow)`: 初始化状态管理器，连接信号和槽
- `switchToState(AppState status)`: 切换到指定状态，更新UI显示
- `currentState() const`: 获取当前状态
- `testChargingCompleted()`: 测试方法，手动触发充电完成

#### 7.2.3 实现细节
```cpp
void StateManager::initialize(MainWindow *mainWindow) {
    m_mainWindow = mainWindow;

    // 获取充电管理器
    m_chargeManager = m_mainWindow->findChild<ChargeManager*>();

    // 获取主内容区域的栈布局
    m_mainLayout = qobject_cast<QStackedLayout*>(m_mainWindow->findChild<QWidget*>("m_mainContent")->layout());

    // 初始化状态窗口映射
    m_stateWidgets[AppState::Standby] = m_mainWindow->findChild<StandbyStatusWidget*>();
    m_stateWidgets[AppState::Starting] = m_mainWindow->findChild<StartingStatusWidget*>();
    m_stateWidgets[AppState::Charging] = m_mainWindow->findChild<ChargingStatusWidget*>();
    m_stateWidgets[AppState::Charged] = m_mainWindow->findChild<ChargedStatusWidget*>();
    m_stateWidgets[AppState::Maintenance] = m_mainWindow->findChild<MaintenanceWidget*>();

    // 连接信号和槽
    connect(m_stateWidgets[AppState::Charged], SIGNAL(returnToStandbyRequested()),
            this, SLOT(handleReturnToStandby()));
    connect(m_stateWidgets[AppState::Charged], SIGNAL(continueChargingRequested()),
            this, SLOT(handleContinueCharging()));
    connect(m_stateWidgets[AppState::Maintenance], SIGNAL(maintenanceCompleted()),
            this, SLOT(handleReturnToStandby()));

    // 连接充电管理器信号
    if (m_chargeManager) {
        // 处理充电状态变化
        connect(m_chargeManager, &ChargeManager::chargingStateChanged, this, [this](int, bool isCharging) {
            if (isCharging) {
                m_isChargingCompleted = false; // 重置标志位
                switchToState(AppState::Charging);
            } else {
                // 如果不是充电状态，且充电未完成，则切换到待机状态
                if (!m_isChargingCompleted) {
                    switchToState(AppState::Standby);
                }
            }
        });

        // 处理充电完成
        connect(m_chargeManager, &ChargeManager::chargingCompleted, this, [this](int, const ChargeManager::ChargeInfo&) {
            m_isChargingCompleted = true;
            switchToState(AppState::Maintenance);
        });
    }

    // 设置初始状态
    switchToState(AppState::Standby);
}

void StateManager::switchToState(AppState status) {
    m_currentStatus = status;

    // 使用栈布局切换到当前状态窗口
    if (m_stateWidgets.contains(status) && m_stateWidgets[status] && m_mainLayout) {
        m_mainLayout->setCurrentWidget(m_stateWidgets[status]);
    }
}
```

### 7.3 UI组件设计

#### 7.3.1 基础组件 (BaseWidget)
BaseWidget 是所有 UI 组件的基类，提供了通用功能和接口，便于统一管理和交互。

主要接口：
- `setData(const QVariant &data)`: 设置组件数据
- `getData() const`: 获取组件数据
- `updateDisplay()`: 更新组件显示
- `name() const`: 获取组件名称
- `setName(const QString &name)`: 设置组件名称

#### 7.3.2 状态组件

**待机状态组件 (StandbyStatusWidget)**
- 显示充电桩待机状态
- 提供充电枪选择功能
- 提供启动充电按钮

**启动状态组件 (StartingStatusWidget)**
- 显示启动充电过程
- 提供返回待机功能

**充电状态组件 (ChargingStatusWidget)**
- 显示充电过程中的各项参数
- 提供停止充电功能

**充电完成组件 (ChargedStatusWidget)**
- 显示充电完成信息
- 提供返回待机功能

**维护状态组件 (MaintenanceWidget)**
- 显示维护模式信息
- 提供退出维护模式功能

### 7.4 主窗口 (MainWindow)

#### 7.4.1 功能描述
MainWindow 是应用程序的主窗口，负责整体布局和时间显示等通用功能。它不包含测试代码，事件处理由外部的 MouseEventFilter 负责。

#### 7.4.2 主要接口
- `eventFilter(QObject *watched, QEvent *event)`: 事件过滤器（已移除测试代码，仅调用父类方法）
- `updateTime()`: 更新时间显示
- `createTopBar()`: 创建顶部状态栏
- `createGunSelection()`: 创建充电枪选择区域
- `createMainContent()`: 创建主内容区域

## 8. 构建系统

### 8.1 构建配置
项目使用 qmake 构建系统，支持两种构建模式：
- **本地构建**：在开发机上构建，生成可直接运行的 Linux 程序
- **ARM 交叉编译**：为 ARM 架构设备构建，生成适用于目标设备的程序

构建配置通过构建脚本控制，主要位于 `scripts/` 目录下。

### 8.2 构建脚本
项目提供了以下构建脚本：
- `scripts/build_all.sh`: 一键构建脚本，依次执行 ARM 交叉编译和本地构建
- `scripts/build_arm.sh`: ARM 交叉编译脚本
- `scripts/build_local.sh`: 本地构建脚本
- `scripts/common.sh`: 公共脚本，包含通用配置和函数

#### 8.2.1 脚本使用方法

**一键构建脚本**
```bash
# 执行一键构建（ARM交叉编译 + 本地构建）
./scripts/build_all.sh
```

**单独构建脚本**
```bash
# ARM构建
./scripts/build_arm.sh check      # 检查ARM交叉编译工具链
./scripts/build_arm.sh configure  # 配置ARM构建环境
./scripts/build_arm.sh build      # 执行ARM构建
./scripts/build_arm.sh clean      # 清理ARM构建目录

# 本地构建
./scripts/build_local.sh check     # 检查本地构建工具链
./scripts/build_local.sh configure # 配置本地构建环境
./scripts/build_local.sh build     # 执行本地构建
./scripts/build_local.sh clean     # 清理本地构建目录
```

### 8.3 构建输出
构建完成后，可执行文件位于 `bin` 目录下：
- `bin/ArmChargerGUI`: Linux 本地版本可执行文件
- `bin/LinuxChargerGUI`: Linux 本地版本可执行文件
- `bin/ArmChargerGUI_ARM`: ARM 架构版本可执行文件
- `bin/ArmControlTest`: ARM架构测试进程
- `bin/LinuxControlTest`: Linux本地测试进程

## 9. 技术栈

| 技术/工具 | 用途 | 引用 |
|----------|-----|------|
| C++ | 主要开发语言 | 所有源文件 |
| Qt 5 | UI框架、事件处理、跨平台支持 | <mcfile name="ArmChargerGUI.pro" path="ArmChargerGUI.pro"></mcfile> |
| qmake | 构建系统 | <mcfile name="ArmChargerGUI.pro" path="ArmChargerGUI.pro"></mcfile> |
| bash | 构建脚本 | <mcfile name="build_all.sh" path="scripts/build_all.sh"></mcfile> |
| 文泉驿微米黑 | 中文字体支持 | <mcfile name="main.cpp" path="src/main.cpp"></mcfile> |
| UNIX域套接字 | 进程间通信 | <mcfile name="ipcclient.h" path="src/communication/ipcclient.h"></mcfile> |

## 10. 关键算法与实现

### 10.1 状态模式实现
项目使用了改进的状态模式来管理不同的界面状态。在重构后的架构中，状态管理分为两层：

1. **外层状态管理**：由 AppStateManager 负责，接收外部事件（如鼠标点击）并管理全局状态
2. **内层状态管理**：由 StateManager 负责，根据状态切换 UI 组件显示

这种设计实现了业务逻辑与测试代码的解耦，使得状态管理可以在独立线程中运行。

#### 10.1.1 UIStateManager 自动状态切换实现
```cpp
// 自动状态切换实现
void UIStateManager::switchState()
{
    // 循环切换状态：待机 -> 启动 -> 充电中 -> 充电完成 -> 维护 -> 待机
    m_currentState = static_cast<AppState>((static_cast<int>(m_currentState) + 1) % 5);

    qDebug() << "UIStateManager: 状态已切换至：" << static_cast<int>(m_currentState);

    // 通知主窗口更新状态
    if (m_mainWindow) {
        StateManager *stateManager = m_mainWindow->findChild<StateManager*>();
        if (stateManager) {
            stateManager->switchToState(m_currentState);
        }
    }
}
```

### 10.2 中文字体支持
项目实现了完善的中文字体支持机制，确保在不同平台上都能正确显示中文。首先尝试加载嵌入式字体，如果失败则使用字体回退机制。

```cpp
// 中文字体设置
export void setupChineseFont() {
    // 尝试加载嵌入式字体
    int fontId = fontDB.addApplicationFont(":/fonts/wqy-microhei.ttf");
    if (fontId != -1) {
        QStringList fontFamilies = fontDB.applicationFontFamilies(fontId);
        if (!fontFamilies.isEmpty()) {
            font.setFamily(fontFamilies.at(0));
        }
    } else {
        // 如果嵌入式字体加载失败，使用字体回退机制
        font.setFamily("SimHei, WenQuanYi Micro Hei, Heiti TC, Microsoft YaHei, Arial Unicode MS, FreeSans");
    }
}
```

### 10.3 充电数据管理
ChargeManager 类实现了充电数据的管理逻辑，包括充电电量、充电时长、充电费用等数据的计算和存储。

## 11. 测试

### 11.1 测试概述
项目包含独立的测试模块，主要用于模拟真实业务场景，验证界面进程的功能是否正常。测试模块位于 simu_test 目录下，实现为独立的业务逻辑进程。

### 11.2 测试框架

1. **界面进程**：启动界面进程，界面进程会自动连接业务逻辑进程，业务逻辑进程会自动改变界面状态，界面进程会自动接收业务逻辑进程的状态变化通知，界面进程会自动更新界面状态

2. **测试进程**：即工程中的业务逻辑进程，模拟充电桩的变化过程中，并通过进程间通信将状态通知给页面进程，用来验证界面进程的业务逻辑模块的功能是否正常。当前测试进程实现尽可能简单即可，只需要模拟充电桩的变化过程，不需要模拟用户的操作。测试进程的实现要基于C++语言，采用POSIX线程库（pthread）实现多线程，采用UNIX域套接字（AF_UNIX）实现进程间通信。

3. **目录结构**：
   - simu_test目录是模拟测试的目录，用来测试业务逻辑进程的功能是否正常
   - test目录为临时测试目录，完成临时验证后要删除掉

### 11.3 自动状态切换功能

#### 11.3.1 功能描述
应用程序实现了基于定时器的自动状态切换功能，每10秒循环切换五种应用状态（待机、启动、充电中、充电完成、维护）。这一功能用于演示和测试状态管理系统的正确性和界面切换的流畅性。

#### 11.3.2 实现细节
自动状态切换功能由UIStateManager类实现：

```cpp
// 在UIStateManager构造函数中初始化定时器并连接信号槽
UIStateManager::UIStateManager(QObject *parent)
    : QObject(parent)
    , m_mainWindow(nullptr)
    , m_currentState(AppState::Standby)
    , m_timer(new QTimer(this))
{
    // 连接定时器信号到状态切换槽函数
    connect(m_timer, &QTimer::timeout, this, &UIStateManager::switchState);
}

// 启动自动状态切换定时器
void UIStateManager::start()
{
    // 设置定时器间隔为10秒
    m_timer->start(10000);
    qDebug() << "UIStateManager: 自动切换定时器已启动，间隔10秒";
}

// 定时器触发的状态切换函数
void UIStateManager::switchState()
{
    // 循环切换状态：待机 -> 启动 -> 充电中 -> 充电完成 -> 维护 -> 待机
    m_currentState = static_cast<AppState>((static_cast<int>(m_currentState) + 1) % 5);

    qDebug() << "UIStateManager: 状态已切换至：" << static_cast<int>(m_currentState);

    // 通知主窗口更新状态
    if (m_mainWindow) {
        StateManager *stateManager = m_mainWindow->findChild<StateManager*>();
        if (stateManager) {
            stateManager->switchToState(m_currentState);
        }
    }
}
```

### 11.3.3 主函数集成

自动状态切换功能在main函数中初始化并启动：

```cpp
// 创建UI状态管理器
UIStateManager uiStateManager;

// 创建鼠标事件过滤器
MouseEventFilter *eventFilter = new MouseEventFilter();
a.installEventFilter(eventFilter);

// 创建并显示主窗口
MainWindow w;
w.show();

// 将主窗口与状态管理器关联
uiStateManager.setMainWindow(&w);

// 启动自动状态切换
uiStateManager.start();
```

## 12. 开发与维护指南

### 12.1 新增功能流程

1. **需求分析**：明确功能需求和交互流程
2. **接口设计**：在`src/data/`目录下定义相关数据接口
3. **业务实现**：在业务模块中实现核心逻辑
4. **UI实现**：在UI模块中创建或更新界面组件
5. **状态管理**：在`UIStateManager`中添加状态处理逻辑
6. **测试验证**：使用测试模块验证功能正确性

### 12.2 代码规范
项目遵循 C++ 标准编码规范，确保代码的可读性和可维护性。

### 12.3 扩展指南
如需扩展新功能，建议按照以下步骤进行：
1. 在业务逻辑层 (business/) 添加新的功能类或扩展现有类
2. 在 UI 层 (ui/) 添加对应的界面组件
3. 在状态管理 (statemanagement.*) 中添加新的状态处理逻辑
4. 更新构建脚本以适应新的依赖需求

### 12.4 维护建议
- 定期检查代码质量
- 确保资源文件路径正确
- 测试在不同平台上的兼容性
- 及时修复已知问题

## 13. 配置、部署与开发

### 13.1 开发环境配置
- Qt 5 开发环境
- GCC 编译器
- ARM 交叉编译工具链（用于 ARM 构建）

### 13.2 构建配置
- 本地构建：`BUILD_TYPE=local`
- ARM 构建：`BUILD_TYPE=arm`

### 13.3 部署说明
- **本地部署**：直接运行 `bin/ArmChargerGUI`
- **ARM 设备部署**：将 `bin/ArmChargerGUI_ARM` 复制到 ARM 设备上运行

## 14. 总结

Arm Charger GUI 是一个功能完整的充电枪控制界面应用程序，采用了清晰的架构设计和模块化的代码组织。通过状态模式管理不同的界面状态，实现了灵活的用户交互体验。同时，项目支持跨平台构建，可以在开发机和 ARM 设备上运行。通过完善的中文字体支持，确保了在中文环境下的良好显示效果。

该项目包含独立的测试模块，方便开发人员快速验证状态管理系统和界面切换的正确性。此架构交互指南提供了详细的技术信息，便于开发人员理解、维护和扩展该应用程序。