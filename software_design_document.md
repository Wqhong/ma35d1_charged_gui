# Arm Charger GUI 软件设计文档

## 1. 项目概述

### 1.1 项目背景
本项目是一个充电枪控制界面的 Qt 应用程序，采用 UI 与业务逻辑分离的架构设计。它主要用于电动汽车充电桩的用户界面，提供充电状态监控、充电参数显示和系统状态管理等功能。

### 1.2 项目目标
- 提供直观友好的充电桩用户界面
- 支持充电过程的完整状态管理
- 实现跨平台兼容性（Linux 本地和 ARM 设备）
- 支持多充电枪管理
- 提供良好的中文显示支持

## 2. 需求分析

### 2.1 功能需求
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

### 2.2 非功能需求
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

## 3. 系统架构

### 3.1 整体架构
项目采用多层架构设计，实现了 UI 与业务逻辑的彻底分离，包含以下核心层次：

- **业务逻辑层**：由 ChargeManager 和 TestBusinessModule 实现，负责处理充电业务逻辑和提供测试数据
- **业务接口层**：由 BusinessInterface 实现，作为业务逻辑层和 UI 层之间的抽象接口
- **状态管理层**：由 UIStateManager、StateManager 和 AppStateManager 共同实现，负责状态转换和 UI 更新
- **UI 层**：由各种状态组件和主窗口组成，负责界面显示和用户交互
- **测试模块**：由 TestBusinessModule 实现，模拟真实业务场景，提供测试数据和状态变化

在最新的架构演进中，新增了 BusinessInterface 作为核心抽象层，实现了业务逻辑与 UI 的彻底解耦。UIStateManager 负责接收业务接口的状态变化并更新 UI，同时将 UI 操作转发给业务接口。TestBusinessModule 用于模拟真实业务场景，提供测试数据和状态变化。

这种分层设计使得业务逻辑可以独立于 UI 开发和测试，同时也便于将来将业务逻辑迁移到独立线程或远程服务中。

![系统架构图]()

### 3.1.1 最新架构演进

最近的架构演进引入了以下核心组件，以实现更彻底的业务逻辑与 UI 分离：

- **AppStates**：定义应用程序状态的枚举，供整个系统使用，确保状态定义的一致性
- **BusinessInterface**：业务逻辑和 UI 之间的抽象接口，处理状态变化和业务操作
- **UIStateManager**：接收业务接口的状态变化信号并更新 UI，将 UI 操作转发给业务接口
- **TestBusinessModule**：模拟真实业务场景，提供测试数据和业务逻辑

这种设计实现了以下优势：
1. 业务逻辑与 UI 完全分离
2. 便于单元测试和集成测试
3. 支持业务逻辑的独立演进
4. 提供统一的状态和数据管理机制

### 3.2 模块划分

| 模块 | 主要职责 | 文件位置 | 引用 |
|-----|---------|---------|------|
| 业务逻辑层 | 充电管理、数据处理 | src/business/chargerbusiness.* | <mcfile name="chargerbusiness.h" path="/home/wqhong/arm-gui-demo/src/business/chargerbusiness.h"></mcfile> |
| 业务接口层 | 业务与UI的抽象接口 | src/common/businessinterface.* | <mcfile name="businessinterface.h" path="/home/wqhong/arm-gui-demo/src/common/businessinterface.h"></mcfile> |
| 应用状态定义 | 应用状态枚举定义 | src/common/appstates.h | <mcfile name="appstates.h" path="/home/wqhong/arm-gui-demo/src/common/appstates.h"></mcfile> |
| UI状态管理 | UI状态切换、数据更新 | src/common/uistatemanager.* | <mcfile name="uistatemanager.h" path="/home/wqhong/arm-gui-demo/src/common/uistatemanager.h"></mcfile> |
| 状态管理 | 界面状态切换、事件处理 | src/statemanager.* | <mcfile name="statemanager.h" path="/home/wqhong/arm-gui-demo/src/statemanager.h"></mcfile> |
| 应用状态管理 | 应用全局状态管理、与主窗口交互 | src/appstatemanager.* | <mcfile name="appstatemanager.h" path="/home/wqhong/arm-gui-demo/src/appstatemanager.h"></mcfile> |
| 应用控制 | 应用程序生命周期管理 | src/app/applicationcontroller.* | <mcfile name="applicationcontroller.h" path="/home/wqhong/arm-gui-demo/src/app/applicationcontroller.h"></mcfile> |
| 测试模块 | 业务逻辑测试、模拟、提供测试数据 | src/test/testbusinessmodule.* | <mcfile name="testbusinessmodule.h" path="/home/wqhong/arm-gui-demo/src/test/testbusinessmodule.h"></mcfile> |
| 测试进程 | 独立测试进程实现 | test/chargercontroltest.cpp | <mcfile name="chargercontroltest.cpp" path="/home/wqhong/arm-gui-demo/test/chargercontroltest.cpp"></mcfile> |
| 主窗口 | 整体布局、时间显示 | src/mainwindow.* | <mcfile name="mainwindow.h" path="/home/wqhong/arm-gui-demo/src/mainwindow.h"></mcfile> |
| 基础组件 | 所有 UI 组件的基类 | src/ui/components/basewidget.* | <mcfile name="basewidget.h" path="/home/wqhong/arm-gui-demo/src/ui/components/basewidget.h"></mcfile> |
| 待机状态组件 | 待机界面显示、充电启动 | src/ui/components/standbystatuswidget.* | <mcfile name="standbystatuswidget.h" path="/home/wqhong/arm-gui-demo/src/ui/components/standbystatuswidget.h"></mcfile> |
| 启动状态组件 | 启动充电界面 | src/ui/components/startingstatuswidget.* | <mcfile name="startingstatuswidget.h" path="/home/wqhong/arm-gui-demo/src/ui/components/startingstatuswidget.h"></mcfile> |
| 充电状态组件 | 充电过程界面显示 | src/ui/components/chargingstatuswidget.* | <mcfile name="chargingstatuswidget.h" path="/home/wqhong/arm-gui-demo/src/ui/components/chargingstatuswidget.h"></mcfile> |
| 充电完成组件 | 充电完成界面 | src/ui/components/chargedstatuswidget.* | <mcfile name="chargedstatuswidget.h" path="/home/wqhong/arm-gui-demo/src/ui/components/chargedstatuswidget.h"></mcfile> |
| 维护状态组件 | 维护模式界面 | src/ui/components/maintenancewidget.* | <mcfile name="maintenancewidget.h" path="/home/wqhong/arm-gui-demo/src/ui/components/maintenancewidget.h"></mcfile> |

## 4. 核心功能设计

### 4.1 充电管理 (ChargeManager)

#### 4.1.1 功能描述
ChargeManager 负责管理充电过程中的所有业务逻辑，包括开始充电、停止充电、获取充电状态等功能。它维护了充电枪的状态信息和充电数据。

#### 4.1.2 数据结构
```cpp
// 充电信息结构体
export struct ChargeInfo {
    double chargedEnergy; // 已充电量(kWh)
    double chargedAmount; // 充电金额(元)
    QDateTime startTime;  // 充电开始时间
    int chargingTime;     // 充电时长(分钟)
    int startSoc;         // 开始SOC值(%)
    QString endReason;    // 结束原因
    double currentSoc;    // 当前SOC值(%)
};

// 充电枪状态结构体
export struct GunState {
    bool isCharging = false; // 是否正在充电
    ChargeInfo chargeInfo;   // 充电信息
};
```

#### 4.1.3 主要接口
- `startCharging(int gunId, double startSoc)`: 开始指定充电枪的充电过程
- `stopCharging(int gunId, const QString &reason)`: 停止指定充电枪的充电过程
- `continueCharging(int gunId)`: 继续之前暂停的充电过程
- `isCharging(int gunId) const`: 获取指定充电枪的充电状态
- `getChargeInfo(int gunId) const`: 获取指定充电枪的充电信息

#### 4.1.4 信号
- `chargingStateChanged(int gunId, bool isCharging)`: 充电状态变化信号
- `chargingProgressUpdated(int gunId, double energy, int time)`: 充电进度更新信号

### 4.2 UI状态管理 (UIStateManager)

#### 4.2.1 功能描述
UIStateManager 负责管理应用程序的全局状态，并实现自动状态切换功能。它与 StateManager 协同工作，实现了业务逻辑与UI显示的分离。

#### 4.2.2 数据结构
无特殊数据结构。

#### 4.2.3 主要接口
- `UIStateManager(QObject *parent = nullptr)`: 构造函数
- `setMainWindow(MainWindow *mainWindow)`: 设置主窗口指针
- `start()`: 启动自动状态切换定时器

#### 4.2.4 实现细节

```cpp
UIStateManager::UIStateManager(QObject *parent)
    : QObject(parent)
    , m_mainWindow(nullptr)
    , m_currentState(MainWindow::Status::Standby)
    , m_timer(new QTimer(this))
{
    // 连接定时器信号到状态切换槽函数
    connect(m_timer, &QTimer::timeout, this, &UIStateManager::switchState);
}

void UIStateManager::setMainWindow(MainWindow *mainWindow)
{
    m_mainWindow = mainWindow;
}

void UIStateManager::start()
{
    // 设置定时器间隔为10秒
    m_timer->start(10000);
    qDebug() << "UIStateManager: 自动切换定时器已启动，间隔10秒";
}

void UIStateManager::switchState()
{
    // 循环切换状态：待机 -> 启动 -> 充电中 -> 充电完成 -> 维护 -> 待机
    m_currentState = static_cast<MainWindow::Status>((static_cast<int>(m_currentState) + 1) % 5);
    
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

### 4.3 事件过滤器 (MouseEventFilter)

#### 4.3.1 功能描述
MouseEventFilter 用于捕获应用程序的鼠标点击事件，用于系统监控和日志记录。

#### 4.3.2 数据结构
无特殊数据结构。

#### 4.3.3 主要接口
- `MouseEventFilter(QObject *parent = nullptr)`: 构造函数
- `eventFilter(QObject *watched, QEvent *event)`: 事件过滤器，处理鼠标点击事件
- `determineClickArea(const QPoint &pos)`: 确定鼠标点击区域

#### 4.3.4 实现细节
```cpp
MouseEventFilter::MouseEventFilter(QObject *parent)
    : QObject(parent)
{
}

bool MouseEventFilter::eventFilter(QObject *watched, QEvent *event)
{
    // 处理鼠标点击事件
    if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        QPoint clickPos = mouseEvent->pos();
        
        determineClickArea(clickPos);
        
        // 继续传播事件，不阻止其他处理
        return QObject::eventFilter(watched, event);
    }
    
    // 对于其他事件，使用默认处理
    return QObject::eventFilter(watched, event);
}

void MouseEventFilter::determineClickArea(const QPoint &pos)
{
    // 这里可以根据需要添加点击区域的判断逻辑
    // 例如判断点击是否在特定按钮或区域上
}
```

### 4.4 状态管理 (StateManager)

#### 4.4.1 功能描述
StateManager 负责管理应用程序的不同状态之间的切换，根据用户操作和充电状态变化，切换到相应的界面显示。它与 AppStateManager 协同工作，实现了应用程序的分层状态管理。

#### 4.4.2 数据结构
应用程序有五种主要状态：
```cpp
enum class Status {
    Standby,     // 待机状态
    Starting,    // 启动状态
    Charging,    // 充电状态
    Charged,     // 充电完成状态
    Maintenance  // 维护状态
};
```

#### 4.4.3 主要接口
- `initialize(MainWindow *mainWindow)`: 初始化状态管理器，连接信号和槽
- `switchToState(MainWindow::Status status)`: 切换到指定状态，更新UI显示
- `currentState() const`: 获取当前状态
- `testChargingCompleted()`: 测试方法，手动触发充电完成

#### 4.4.4 实现细节
```cpp
void StateManager::initialize(MainWindow *mainWindow)
{
    m_mainWindow = mainWindow;

    // 获取充电管理器
    m_chargeManager = m_mainWindow->findChild<ChargeManager*>();

    // 获取主内容区域的栈布局
    m_mainLayout = qobject_cast<QStackedLayout*>(m_mainWindow->findChild<QWidget*>("m_mainContent")->layout());

    // 初始化状态窗口映射
    m_stateWidgets[MainWindow::Status::Standby] = m_mainWindow->findChild<StandbyStatusWidget*>();
    m_stateWidgets[MainWindow::Status::Starting] = m_mainWindow->findChild<StartingStatusWidget*>();
    m_stateWidgets[MainWindow::Status::Charging] = m_mainWindow->findChild<ChargingStatusWidget*>();
    m_stateWidgets[MainWindow::Status::Charged] = m_mainWindow->findChild<ChargedStatusWidget*>();
    m_stateWidgets[MainWindow::Status::Maintenance] = m_mainWindow->findChild<MaintenanceWidget*>();

    // 连接信号和槽
    connect(m_stateWidgets[MainWindow::Status::Charged], SIGNAL(returnToStandbyRequested()),
            this, SLOT(handleReturnToStandby()));
    connect(m_stateWidgets[MainWindow::Status::Charged], SIGNAL(continueChargingRequested()),
            this, SLOT(handleContinueCharging()));
    connect(m_stateWidgets[MainWindow::Status::Maintenance], SIGNAL(maintenanceCompleted()),
            this, SLOT(handleReturnToStandby()));

    // 连接充电管理器信号
    if (m_chargeManager) {
        // 处理充电状态变化
        connect(m_chargeManager, &ChargeManager::chargingStateChanged, this, [this](int, bool isCharging) {
            if (isCharging) {
                m_isChargingCompleted = false; // 重置标志位
                switchToState(MainWindow::Status::Charging);
            } else {
                // 如果不是充电状态，且充电未完成，则切换到待机状态
                if (!m_isChargingCompleted) {
                    switchToState(MainWindow::Status::Standby);
                }
            }
        });
        
        // 处理充电完成
        connect(m_chargeManager, &ChargeManager::chargingCompleted, this, [this](int, const ChargeManager::ChargeInfo&) {
            m_isChargingCompleted = true;
            switchToState(MainWindow::Status::Maintenance);
        });
    }

    // 设置初始状态
    switchToState(MainWindow::Status::Standby);
}

void StateManager::switchToState(MainWindow::Status status)
{
    m_currentStatus = status;

    // 使用栈布局切换到当前状态窗口
    if (m_stateWidgets.contains(status) && m_stateWidgets[status] && m_mainLayout) {
        m_mainLayout->setCurrentWidget(m_stateWidgets[status]);
    }
}```

### 4.5 主窗口 (MainWindow)

#### 4.5.1 功能描述
MainWindow 是应用程序的主窗口，负责整体布局和时间显示等通用功能。经过重构后，它不再包含测试代码，事件处理由外部的 MouseEventFilter 负责。

#### 4.5.2 主要接口
- `eventFilter(QObject *watched, QEvent *event)`: 事件过滤器（已移除测试代码，仅调用父类方法）
- `updateTime()`: 更新时间显示
- `createTopBar()`: 创建顶部状态栏
- `createGunSelection()`: 创建充电枪选择区域
- `createMainContent()`: 创建主内容区域

#### 4.5.3 实现细节
经过重构后，主窗口的事件过滤器现在只是调用父类的方法，实际的事件处理由外部的MouseEventFilter类负责：

```cpp
// 事件过滤器已移除测试代码，测试功能现在由外部的MouseEventFilter处理
bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    return QMainWindow::eventFilter(watched, event);
}```

### 4.6 UI 组件设计

#### 4.6.1 基础组件 (BaseWidget)
BaseWidget 是所有 UI 组件的基类，提供了通用功能和接口，便于统一管理和交互。

主要接口：
- `setData(const QVariant &data)`: 设置组件数据
- `getData() const`: 获取组件数据
- `updateDisplay()`: 更新组件显示
- `name() const`: 获取组件名称
- `setName(const QString &name)`: 设置组件名称

#### 4.6.2 状态组件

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

## 4.7 应用状态定义 (AppStates)

### 4.7.1 功能描述
AppStates 定义了应用程序的所有可能状态，作为全局枚举供整个系统使用，确保状态定义的一致性。这是新架构中的基础组件，用于实现业务逻辑层和 UI 层之间的状态信息共享。

### 4.7.2 状态枚举定义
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

## 4.8 业务接口 (BusinessInterface)

### 4.8.1 功能描述
BusinessInterface 是业务逻辑层和 UI 层之间的抽象接口，实现了业务与 UI 的彻底解耦。它负责处理状态变化和业务操作，支持注册回调函数来处理特定状态变化和业务操作。

### 4.8.2 数据结构
```cpp
/**
 * @brief 业务数据结构体
 * 
 * 包含UI需要显示的业务数据
 */
struct BusinessData {
    double soc = 0;           // 充电状态(%)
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

### 4.8.3 主要接口
- `registerStateChangeHandler(AppState state, const StateChangeHandler &handler)`: 注册状态变化处理函数
- `triggerStateChange(AppState state, const BusinessData &data = BusinessData())`: 触发状态变化
- `registerBusinessOperation(const QString &operation, const BusinessOperationHandler &handler)`: 注册业务操作处理函数
- `executeBusinessOperation(const QString &operation, int gunId = 0, const QString &param = "")`: 执行业务操作
- `getCurrentState() const`: 获取当前状态

### 4.8.4 信号
- `stateChanged(AppState state, const BusinessData &data)`: 当应用程序状态发生变化时发出的信号
- `dataUpdated(const BusinessData &data)`: 当业务数据发生更新时发出的信号
- `operationExecuted(const QString &operation, bool success)`: 当业务操作执行完成时发出的信号

## 5. 项目结构

```
/home/wqhong/arm-gui-demo/
├── .gitignore             # Git忽略文件
├── ArmChargerGUI.pro      # Qt项目文件
├── business/              # 业务逻辑模块
│   ├── chargemanager.cpp  # 充电管理器实现
│   └── chargemanager.h    # 充电管理器头文件
├── fonts/                 # 字体资源
│   ├── wqy-microhei/      # 文泉驿微米黑字体
│   ├── wqy-microhei.tar.gz      # 字体压缩包
│   └── wqy-microhei.ttf   # 字体文件
├── images/                # 图标资源
│   ├── car_charged.svg    # 充电完成图标
│   ├── car_charging.svg   # 充电中图标
│   ├── gun_connected.svg  # 充电枪连接图标
│   ├── gun_unused.svg     # 充电枪未使用图标
│   └── maintenance.svg    # 维护状态图标
├── project_guide.md       # 项目指南
├── src/                   # 源代码
│   ├── app/               # 应用程序相关代码
│   ├── common/            # 通用代码和接口
│   │   ├── appenums.h     # 应用枚举定义
│   │   ├── appstates.h    # 应用状态枚举定义
│   │   ├── businessinterface.cpp  # 业务接口实现
│   │   ├── businessinterface.h    # 业务接口头文件
│   │   ├── uistatemanager.cpp     # UI状态管理器实现
│   │   └── uistatemanager.h       # UI状态管理器头文件
│   ├── data/              # 数据相关代码
│   ├── main.cpp           # 主程序入口
│   ├── mainwindow.cpp     # 主窗口实现
│   ├── mainwindow.h       # 主窗口头文件
│   ├── mainwindow.ui      # 主窗口UI文件
│   ├── moc_predefs.h      # MOC预定义头文件
│   ├── resources.qrc      # 资源文件
│   ├── statemanager.cpp   # 状态管理器实现
│   ├── statemanager.h     # 状态管理器头文件
│   ├── test/              # 测试代码
│   │   ├── testbusinessmodule.cpp  # 测试业务模块实现
│   │   └── testbusinessmodule.h    # 测试业务模块头文件
│   └── ui/                # UI相关代码
│       ├── components/    # UI组件
│       ├── pages/         # 页面
│       └── resources/     # UI资源
├── ui/                    # UI组件
│   ├── components/        # UI组件
│   │   ├── basewidget.cpp       # 基础组件实现
│   │   ├── basewidget.h         # 基础组件头文件
│   │   ├── basewidget.ui        # 基础组件UI文件
│   │   ├── standbystatuswidget.cpp   # 待机状态组件实现
│   │   ├── standbystatuswidget.h     # 待机状态组件头文件
│   │   ├── standbystatuswidget.ui    # 待机状态组件UI文件
│   │   ├── startingstatuswidget.cpp  # 启动状态组件实现
│   │   ├── startingstatuswidget.h    # 启动状态组件头文件
│   │   ├── startingstatuswidget.ui   # 启动状态组件UI文件
│   │   ├── chargingstatuswidget.cpp  # 充电状态组件实现
│   │   ├── chargingstatuswidget.h    # 充电状态组件头文件
│   │   ├── chargingstatuswidget.ui   # 充电状态组件UI文件
│   │   ├── chargedstatuswidget.cpp   # 充电完成状态组件实现
│   │   ├── chargedstatuswidget.h     # 充电完成状态组件头文件
│   │   ├── chargedstatuswidget.ui    # 充电完成状态组件UI文件
│   │   ├── maintenancewidget.cpp     # 维护状态组件实现
│   │   ├── maintenancewidget.h       # 维护状态组件头文件
│   │   └── maintenancewidget.ui      # 维护状态组件UI文件
│   └── layouts/           # 布局文件
└── build/                 # 构建相关
    ├── .build_config      # 构建配置文件
    └── scripts/           # 构建脚本
        ├── README.md      # 脚本说明
        ├── arm.sh         # ARM交叉编译脚本
        ├── build_all.sh   # 一键构建脚本
        ├── common.sh      # 公共脚本
        └── local.sh       # 本地构建脚本
```

## 6. 构建系统

### 6.1 构建配置
项目使用 qmake 构建系统，支持两种构建模式：
- **本地构建**：在开发机上构建，生成可直接运行的 Linux 程序
- **ARM 交叉编译**：为 ARM 架构设备构建，生成适用于目标设备的程序

构建配置通过 `.build_config` 文件和 `ArmChargerGUI.pro` 项目文件控制。

### 6.2 构建脚本
项目提供了以下构建脚本：
- `build/scripts/build_all.sh`: 一键构建脚本，依次执行 ARM 交叉编译和本地构建
- `build/scripts/arm.sh`: ARM 交叉编译脚本，包含检查、配置、构建等功能
- `build/scripts/local.sh`: 本地构建脚本，包含检查、配置、构建等功能
- `build/scripts/common.sh`: 公共脚本，包含通用配置和函数

#### 6.2.1 脚本使用方法

**一键构建脚本**
```bash
# 执行一键构建（ARM交叉编译 + 本地构建）
./build/scripts/build_all.sh
```

**单独构建脚本**
```bash
# ARM构建
./build/scripts/arm.sh check      # 检查ARM交叉编译工具链
./build/scripts/arm.sh configure  # 配置ARM构建环境
./build/scripts/arm.sh build      # 执行ARM构建
./build/scripts/arm.sh clean      # 清理ARM构建目录

# 本地构建
./build/scripts/local.sh check     # 检查本地构建工具链
./build/scripts/local.sh configure # 配置本地构建环境
./build/scripts/local.sh build     # 执行本地构建
./build/scripts/local.sh clean     # 清理本地构建目录
```

### 6.3 构建输出
构建完成后，可执行文件位于 `bin` 目录下：
- `bin/ArmChargerGUI`: Linux 本地版本可执行文件
- `bin/ArmChargerGUI_ARM`: ARM 架构版本可执行文件

## 7. 技术栈

| 技术/工具 | 用途 | 引用 |
|----------|-----|------|
| C++ | 主要开发语言 | 所有源文件 |
| Qt 5 | UI框架、事件处理、跨平台支持 | <mcfile name="ArmChargerGUI.pro" path="/home/wqhong/arm-gui-demo/ArmChargerGUI.pro"></mcfile> |
| qmake | 构建系统 | <mcfile name="ArmChargerGUI.pro" path="/home/wqhong/arm-gui-demo/ArmChargerGUI.pro"></mcfile> |
| bash | 构建脚本 | <mcfile name="build_all.sh" path="/home/wqhong/arm-gui-demo/build/scripts/build_all.sh"></mcfile> |
|文泉驿微米黑| 中文字体支持 | <mcfile name="main.cpp" path="/home/wqhong/arm-gui-demo/src/main.cpp"></mcfile> |

## 8. 关键算法与实现

### 8.1 状态模式实现
项目使用了改进的状态模式来管理不同的界面状态。在重构后的架构中，状态管理分为两层：

1. **外层状态管理**：由 AppStateManager 负责，接收外部事件（如鼠标点击）并管理全局状态
2. **内层状态管理**：由 StateManager 负责，根据状态切换 UI 组件显示

这种设计实现了业务逻辑与测试代码的解耦，使得状态管理可以在独立线程中运行。

#### 8.1.1 UIStateManager 自动状态切换实现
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

#### 8.1.2 StateManager 状态切换实现
```cpp
// 状态切换实现
export void StateManager::switchToState(AppState status) {
    // 记录当前状态
    m_currentStatus = status;
    
    // 根据状态ID获取对应的窗口部件
    BaseWidget* widget = m_stateWidgets.value(status);
    
    // 如果找到对应窗口部件，则切换到该窗口
    if (widget) {
        m_mainLayout->setCurrentWidget(widget);
    }
}
```

### 8.2 中文字体支持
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

### 8.3 充电数据管理
ChargeManager 类实现了充电数据的管理逻辑，包括充电电量、充电时长、充电费用等数据的计算和存储。

## 9. 配置、部署与开发

### 9.1 开发环境配置
- Qt 5 开发环境
- GCC 编译器
- ARM 交叉编译工具链（用于 ARM 构建）

### 9.2 构建配置
- 本地构建：`BUILD_TYPE=local`
- ARM 构建：`BUILD_TYPE=arm`
- 构建配置文件：`.build_config`

### 9.3 部署说明
- **本地部署**：直接运行 `bin/ArmChargerGUI`
- **ARM 设备部署**：将 `bin/ArmChargerGUI_ARM` 复制到 ARM 设备上运行

## 10. 扩展与维护

### 10.1 代码规范
项目遵循 C++ 标准编码规范，确保代码的可读性和可维护性。

### 10.2 扩展指南
如需扩展新功能，建议按照以下步骤进行：
1. 在业务逻辑层 (business/) 添加新的功能类或扩展现有类
2. 在 UI 层 (ui/) 添加对应的界面组件
3. 在状态管理 (statemanager.*) 中添加新的状态处理逻辑
4. 更新构建脚本以适应新的依赖需求

### 10.3 维护建议
- 定期检查代码质量
- 确保资源文件路径正确
- 测试在不同平台上的兼容性
- 及时修复已知问题

## 12. 测试

### 12.1 测试概述
项目包含内置的测试功能，主要用于验证状态管理系统的正确性和界面切换的流畅性。当前实现了两种主要的测试方式：通过鼠标点击任意位置切换界面状态，以及手动触发充电完成状态。

### 12.2 自动状态切换功能

#### 12.2.1 功能描述
应用程序实现了基于定时器的自动状态切换功能，每10秒循环切换五种应用状态（待机、启动、充电中、充电完成、维护）。这一功能用于演示和测试状态管理系统的正确性和界面切换的流畅性。

#### 12.2.2 实现细节
自动状态切换功能由UIStateManager类实现：

```cpp
// 在UIStateManager构造函数中初始化定时器并连接信号槽
UIStateManager::UIStateManager(QObject *parent)
    : QObject(parent)
    , m_mainWindow(nullptr)
    , m_currentState(MainWindow::Status::Standby)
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
    m_currentState = static_cast<MainWindow::Status>((static_cast<int>(m_currentState) + 1) % 5);
    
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

### 12.3 主函数集成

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

### 12.4 测试用例说明

| 测试用例 | 测试目的 | 测试方法 | 预期结果 |
|--------|---------|---------|---------|
| 自动状态切换测试 | 验证状态管理系统的正确性 | 运行应用程序并观察 | 每10秒自动循环切换五种状态 |
| 状态连续性测试 | 验证状态之间的平滑过渡 | 观察多次状态切换 | 界面无卡顿、显示正常 |

### 12.5 测试注意事项
- 自动状态切换功能用于演示和测试目的
- 状态切换顺序为：待机 → 启动 → 充电中 → 充电完成 → 维护 → 待机
- 测试过程中，应关注各状态下UI显示是否正确，交互是否正常

## 13. 总结

Arm Charger GUI 是一个功能完整的充电枪控制界面应用程序，采用了清晰的架构设计和模块化的代码组织。通过状态模式管理不同的界面状态，实现了灵活的用户交互体验。同时，项目支持跨平台构建，可以在开发机和 ARM 设备上运行。通过完善的中文字体支持，确保了在中文环境下的良好显示效果。

该项目包含内置的测试功能，方便开发人员快速验证状态管理系统和界面切换的正确性。软件设计文档提供了详细的技术信息，便于开发人员理解、维护和扩展该应用程序。