# Arm Charger GUI 项目指导书

## 1. 项目概述

### 1.1 项目背景
这是一个充电桩图形界面显示项目的Qt应用程序，采用了UI与业务逻辑分离的架构设计。支持充电状态监控、充电参数设置和系统状态显示等功能。

### 1.2 架构说明
项目采用了UI与业务逻辑彻底分离的现代架构设计，通过EventBus实现模块间通信，支持进程间解耦和组件化开发。

为简化构建流程，推荐使用 `./scripts/build.sh` 脚本进行项目构建。该脚本提供了多种构建选项，包括：
- `--linux`: 构建Linux本地版本和单元测试
- `--linux-gui`: 构建Linux GUI版本（必须构建）和测试进程（仅当测试进程不存在时构建）
- `--all`: 构建所有版本（Linux和ARM）

详细构建指导请参考 `scripts/build_guide.md` 文档。

项目采用经典的MVC架构模式，实现了UI与业务逻辑的分离，并增加了测试与业务逻辑的解耦设计：

1. **业务逻辑层 (business)**
   - 包含与充电相关的业务逻辑，如开始充电、停止充电、获取充电状态等
   - `ChargeManager`: 负责管理充电过程，提供充电相关的API

2. **UI层 (ui)**
   - 包含所有UI组件，负责界面展示和用户交互
   - `BaseWidget`: 所有UI组件的基类，提供通用功能
   - 状态组件: 实现不同充电状态下的界面展示

3. **数据模型层 (models)**
   - 存放应用程序的数据模型

4. **状态管理**
   - `StateManager`: 负责管理不同状态之间的切换
   - `UIStateManager`: 应用程序的UI状态管理器，负责实现自动状态切换功能

## 4. 项目结构

项目源码位于`src`目录下，主要包含以下模块：

- **business**: 业务逻辑模块，包含充电业务逻辑、设备管理等
- **communication**: 通信模块，基于UDS+轻量共享内存的混合通信架构，包含MA35CommunicationManager、SharedMemoryManager等组件
- **interface**: 接口模块，定义业务与UI之间的接口，包含BusinessInterface类
- **statemanagement**: 状态管理模块，管理UI状态和业务状态的映射关系，包含UIStateManager类
- **ui**: UI模块，包含所有UI组件和界面实现，如MainWindow、StandbyStatusWidget等
- **utils**: 工具模块，包含通用工具类和函数

`api`目录包含公共接口定义和数据结构，供各个模块之间共享。

`docs`目录包含项目设计文档，如通信模块设计文档。

## 6. 开发环境搭建

### 6.1 必要的开发工具

- Ubuntu 18.04或更高版本的Linux系统
- Qt 5.12.8或更高版本
- ARM交叉编译工具链（用于ARM版本编译）

## 7. 测试脚本说明

项目提供了两个主要测试脚本，用于验证代码质量和功能正确性：

### 7.1 单元测试脚本 - run_all_unit_tests.sh

**位置**：`scripts/run_all_unit_tests.sh`

**功能**：
- 自动运行项目中的所有单元测试程序
- 目前包含9个测试程序：charging_gun_test, charging_gun_selection_test, errorhandling_test, event_bus_test, infra_test, log_adapter_test, logging_test, shm_test, communication_test
- 将测试日志输出到`logs/tests`目录下，按测试程序名称分类存储
- 提供彩色的测试结果输出，清晰显示测试通过或失败状态
- 测试完成后生成汇总报告，包括总测试数、通过数和失败数

**使用方法**：
```bash
chmod +x ./scripts/run_all_unit_tests.sh
./scripts/run_all_unit_tests.sh
```

## 8. 测试模块依赖说明

### 8.1 模拟测试模块 (simu_test目录)
- **依赖要求**：纯Linux开发，**禁止依赖Qt框架**
- **技术栈**：C++、POSIX线程库(pthread)、UNIX域套接字(AF_UNIX)
- **功能**：作为独立进程运行，模拟充电桩状态变化，通过进程间通信通知界面进程
- **开发限制**：不得引入任何Qt相关头文件或库，必须严格遵循Linux原生开发模式

### 8.2 单元测试模块 (test_case目录)
- **依赖要求**：可以使用gtest框架，**根据需要可适当依赖Qt框架**
- **使用原则**：仅当被测试的组件本身依赖Qt时，才在测试中引入Qt依赖
- **功能**：验证各个组件的独立功能是否正常
- **灵活性**：允许根据测试对象的特性选择最适合的测试框架和依赖

### 7.2 GUI测试脚本 - run_gui_with_test.sh

**位置**：`scripts/run_gui_with_test.sh`

**功能**：
- 按照正确的启动顺序自动启动测试进程和GUI进程
- 首先检查并终止已存在的同名进程，避免冲突
- 启动测试进程(LinuxControlTest)并等待其初始化完成
- 然后启动GUI进程(LinuxChargerGUI)并建立通信连接
- 显示两个进程的PID，方便后续管理
- 提供停止应用的命令提示
- 设置45秒自动终止计时器，确保测试流程可控

**使用方法**：
```bash
chmod +x ./scripts/run_gui_with_test.sh
./scripts/run_gui_with_test.sh
```

**GUI校验方法**：

执行GUI测试脚本后，应按照以下方法校验GUI的变化是否符合预期：

1. **状态转换校验**：
   - 观察GUI是否正确显示充电状态的完整循环：待机 → 启动中 → 充电中 → 充电完成 → 未归位 → 待机
   - 确保每个状态转换都平滑自然，没有卡顿或异常闪烁

2. **充电参数校验**：
   - 验证电量显示是否从20%平滑增长到100%
   - 检查电流显示是否稳定在约15.8A
   - 检查电压显示是否稳定在约388.0V
   - 确认充电时长是否合理累积

3. **界面元素校验**：
   - 检查充电枪A和B的状态指示是否正确
   - 验证各状态下的按钮、图标和文本显示是否符合设计规范
   - 确认界面是否响应及时，无延迟或卡死现象

4. **日志分析**：
   - 检查`/tmp/charger_gui.log`文件，确认没有异常错误或警告
   - 验证关键状态转换是否有正确的日志记录

5. **自动终止机制**：
   - 确认脚本在45秒后自动终止两个进程
   - 检查终止过程是否干净，无残留进程

**验证标准**：
- 状态转换完全正确，无遗漏或错误
- 所有充电参数显示准确且稳定
- 界面元素完整显示，无缺失或异常
- 无错误日志或警告信息
- 进程正常启动和终止

如发现任何异常，应立即停止测试并检查代码，确保问题修复后再重新验证。

### 7.3 测试验证要求

为确保代码质量和功能正确性，每次新增代码或重构后必须：
1. 执行单元测试脚本，确保所有单元测试通过
2. 执行GUI测试脚本，验证GUI充电逻辑变化符合预期
3. 测试全部通过后，再使用git进行总结提交

这一流程确保了代码修改不会破坏现有功能，同时保持项目的稳定性和可靠性。

### 6.2 安装Qt

请按照Qt官方文档的指导安装Qt 5.12.8或更高版本。

### 6.3 安装ARM交叉编译工具链

```bash
# 安装ARM交叉编译工具链
sudo apt-get install gcc-aarch64-linux-gnu g++-aarch64-linux-gnu
```

### 6.4 构建项目

项目提供了完整的构建脚本，位于`scripts`目录下。使用以下命令构建项目：

```bash
# 一键编译所有版本（Linux和ARM）
./scripts/build.sh --all

# 或者使用qmake相关脚本
# ./scripts/qmake/build_all.sh
```

## 3. 核心类设计

### 3.1 MainWindow

MainWindow是整个GUI应用的主窗口，继承自QMainWindow。它负责管理所有UI组件，包括充电枪A和B的状态显示按钮、充电数据显示等。MainWindow通过updateGunAStatus和updateGunBStatus方法更新两个充电枪的状态显示。

### 3.2 BusinessInterface

BusinessInterface是抽象的中间业务层，用于连接业务逻辑层和UI层，实现业务与UI的彻底解耦。它通过triggerStateChange方法和stateChanged信号将状态更新通知UI，支持注册状态变化处理函数和业务操作处理函数。

### 3.3 UIStateManager

UIStateManager负责管理UI的状态切换，根据接收到的业务状态更新UI显示。它通过onStateChanged接收状态变化并调用switchToState切换UI界面；通过updateUIData方法更新数据，并根据gunId区分更新充电枪A或B的状态。

### 3.2 组件集成
应用程序的组件集成在main.cpp中实现，主要包括以下步骤，反映了最新的架构演进和业务与UI的彻底解耦：

1. **环境配置**：设置UTF-8编码，加载中文字体，配置Fusion样式
2. **创建业务接口**：实例化BusinessInterface，作为业务逻辑和UI之间的抽象接口
3. **创建业务组件**：实例化ChargerBusiness，负责与测试进程通信并注册到业务接口
4. **创建状态管理组件**：实例化UIStateManager，用于接收业务接口的状态变化并更新UI
5. **创建主窗口**：实例化MainWindow并与相关组件关联
6. **配置组件连接**：建立业务接口、状态管理器和主窗口之间的连接
7. **启动测试进程**：在单独进程中运行chargercontroltest，模拟充电业务流程
8. **运行应用程序**：启动事件循环并显示主窗口
9. **资源清理**：程序退出时释放所有资源

这种集成方式实现了业务逻辑与UI的彻底解耦，使各组件可以独立开发、测试和演进。UI层通过业务接口与业务逻辑交互，不直接依赖具体的业务实现，提高了系统的灵活性和可维护性。

### 3.3 核心类设计
- `MainWindow`: 主窗口类，负责UI布局和事件处理
- `ChargeManager`: 充电管理类，处理充电逻辑
- `StateManager`: 状态管理类，管理不同充电状态
- `UIStateManager`: UI状态管理器，负责接收业务接口的状态变化并更新UI
- `AppStateManager`: 应用状态管理器，提供全局状态管理功能
- `BusinessInterface`: 业务接口类，作为业务逻辑层和UI层之间的抽象接口
- `TestBusinessModule`: 测试业务模块，模拟真实业务场景，提供测试数据
- `AppStates`: 定义应用程序状态的枚举，供整个系统使用，确保状态定义的一致性
- 状态组件: 如`ChargingStatusWidget`、`ChargedStatusWidget`等

## 4. 代码实现

### 4.6 日志系统

项目集成了一个轻量级、线程安全的日志系统LogManager，用于记录应用程序运行状态、错误信息和调试信息。

#### 4.6.1 日志系统概述

LogManager是一个专为新唐MA35D1芯片Linux开发设计的日志系统，具有以下特性：
- **轻量级设计**：适合资源受限的嵌入式系统
- **线程安全**：多线程环境下安全使用
- **跨环境支持**：同时支持Qt环境和纯C++环境
- **多级日志**：支持DEBUG、INFO、WARNING、ERROR、FATAL五个日志级别
- **多输出目标**：支持控制台输出和文件输出
- **文件滚动**：支持按大小和日期进行日志文件滚动
- **格式化输出**：支持类似printf的格式化字符串
- **单例模式**：全局唯一实例，方便在项目各模块中使用

#### 4.6.2 日志系统初始化

日志系统在应用程序启动时通过ApplicationController进行初始化，具体实现在main.cpp中：

```cpp
#include "../log/logmanager.h"

int main(int argc, char *argv[])
{
    // 初始化日志系统
    LogManager::getInstance()->initialize(LogLevel::DEBUG, "/tmp/charger_gui.log", 1024 * 1024);
    LOG_INFO("应用程序启动");
    
    QApplication a(argc, argv);
    ApplicationController controller;
    
    try {
        controller.initialize();
        controller.start();
        
        int ret = a.exec();
        
        // 程序正常退出前关闭日志系统
        LogManager::getInstance()->shutdown();
        return ret;
    }
    catch (const std::exception& e) {
        LOG_ERROR("应用程序异常退出: %s", e.what());
        // 异常退出前关闭日志系统
        LogManager::getInstance()->shutdown();
        return -1;
    }
}
```

#### 4.6.3 记录日志

项目中使用预定义的宏来记录不同级别的日志：

```cpp
// 调试日志
LOG_DEBUG("这是一条调试日志，包含整数: %d，浮点数: %.2f", 42, 3.14);

// 信息日志
LOG_INFO("这是一条信息日志消息");

// 警告日志
LOG_WARNING("这是一条警告日志消息");

// 错误日志
LOG_ERROR("这是一条错误日志消息");

// 致命错误日志
LOG_FATAL("这是一条致命错误日志消息");

// Qt调试日志
LOG_QDEBUG("这是一条Qt调试日志");
```

#### 4.6.4 日志文件配置

日志文件默认配置为：
- 文件路径：`/tmp/charger_gui.log`
- 最大文件大小：1MB（1024 * 1024字节）
- 日志级别：DEBUG（记录所有级别的日志）

可以通过修改initialize方法的参数来调整这些配置：

```cpp
// 修改日志文件路径和最大大小
LogManager::getInstance()->initialize(LogLevel::INFO, "/var/log/charger_gui.log", 5 * 1024 * 1024);
```

#### 4.6.5 动态调整日志级别

在运行时可以动态调整日志级别：

```cpp
// 获取日志管理器实例
LogManager* logger = LogManager::getInstance();

// 设置日志级别为WARNING（只显示WARNING及以上级别的日志）
logger->setLogLevel(LogLevel::WARNING);

// 切换到最低日志级别（显示所有日志）
logger->setLogLevel(LogLevel::DEBUG);
```

#### 4.6.6 日志格式

日志输出格式包含时间戳、日志级别和日志内容：

```
[2023-09-27 00:52:30][DEBUG] 这是一条调试日志
[2023-09-27 00:52:31][INFO] 这是一条信息日志
[2023-09-27 00:52:32][WARNING] 这是一条警告日志
[2023-09-27 00:52:33][ERROR] 这是一条错误日志
[2023-09-27 00:52:34][FATAL] 这是一条致命错误日志
```

#### 4.6.7 日志系统目录结构

```
src/log/
├── logmanager.h     # 日志管理器头文件
├── logmanager.cpp   # 日志管理器实现
├── logexample.cpp   # 使用示例
└── README.md        # 说明文档
```

### 4.1 主窗口实现
```cpp
// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStackedLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QDateTime>
#include <QEvent>

#include "ui/components/standbystatuswidget.h"
#include "ui/components/startingstatuswidget.h"
#include "ui/components/chargingstatuswidget.h"
#include "ui/components/chargedstatuswidget.h"
#include "ui/components/maintenancewidget.h"
#include "business/chargemanager.h"

// 向前声明状态管理器类
class StateManager;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    enum class Status {
        Standby,
        Starting,
        Charging,
        Charged,
        Maintenance
    };

    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // 处理鼠标点击事件，用于测试状态切换（已移除测试代码）
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    // 更新时间显示
    void updateTime();

private:
    // 创建顶部状态栏
    void createTopBar();

    // 创建充电枪选择区域
    void createGunSelection();

    // 创建主内容区域
    void createMainContent();

    // 顶部状态栏组件
    QWidget *m_topBar;
    QLabel *m_logoLabel;
    QLabel *m_timeLabel;
    QPushButton *m_languageButton;
    QPushButton *m_helpButton;
    QPushButton *m_settingsButton;
    QPushButton *m_networkButton;

    // 充电枪选择组件
    QWidget *m_gunSelection;
    QPushButton *m_gunAButton;
    QPushButton *m_gunBButton;

    // 主内容区域组件
    QWidget *m_mainContent;
    StandbyStatusWidget *m_standbyWidget;
    StartingStatusWidget *m_startingWidget;
    ChargingStatusWidget *m_chargingWidget;
    ChargedStatusWidget *m_chargedWidget;
    MaintenanceWidget *m_maintenanceWidget;

    // 定时器用于更新时间
    QTimer *m_timeTimer;

    // 状态管理器
    StateManager *m_stateManager;

    // 充电管理器
    ChargeManager *m_chargeManager;

    // 供状态管理器访问的接口
    friend class StateManager;
};

#endif // MAINWINDOW_H
```

### 4.2 事件过滤器实现

事件过滤器用于捕获应用程序的鼠标点击事件，用于系统监控和日志记录：

```cpp
// 事件过滤器实现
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
}```

### 4.2 在新环境中快速上手
1. 克隆项目代码库
2. 安装必要的依赖（见2.2和2.3节）
```3. **推荐使用一键构建脚本**（先编译ARM版本，再编译本地版本）：
   ```bash
   ./scripts/qmake/build_all.sh
   ```
   其他构建方式（仅在特殊情况下使用）：
   - 仅构建Linux本地版本：`./scripts/qmake/local.sh build`
   - 仅构建ARM版本：`./scripts/qmake/arm.sh build`
4. 运行Linux本地程序：`./bin/ArmChargerGUI`
5. ARM版本可执行文件：`./bin/ArmChargerGUI_ARM` (需在ARM设备上运行)

### 4.3 构建脚本说明
#### 4.3.1 一键构建脚本（推荐）
- **优先使用** `./scripts/build.sh` 进行构建，该脚本会：
  1. 执行Linux本地构建
  2. 构建产物位于 `./bin/` 目录：
     - Linux本地版本：`ArmChargerGUI`

#### 4.3.2 本地构建脚本
- 构建Linux本地版本：`./scripts/build.sh --linux`
- 构建Linux GUI版本（包含测试）：`./scripts/build.sh --linux-gui`
- 构建所有版本：`./scripts/build.sh --all`
2. ARM构建产物位于：`./bin/`，文件名为 `ArmChargerGUI_ARM`

##### 4.3.3.2 测试构建
1. 构建所有单元测试：`./scripts/tests/build_all_tests.sh --linux`
2. 单元测试产物位于：`./bin/`目录下

### 4.4 构建脚本其他功能
- 查看构建脚本帮助：`./scripts/build.sh --help`

详细构建指导请参考 <mcfile name="build_guide.md" path="scripts/build_guide.md"></mcfile>

### 4.3 导入到Qt Creator
1. 打开Qt Creator
2. 选择"打开项目"
3. 选择项目目录中的`ArmChargerGUI.pro`文件
4. 按照向导完成项目导入
5. 在项目设置中选择合适的构建套件
6. 编译并运行项目

### 4.4 充电状态管理
```cpp
// statemanager.cpp
#include "statemanager.h"

StateManager::StateManager(QObject *parent) : QObject(parent)
{
    m_currentState = State::Standby;
}

void StateManager::setState(State state)
{
    if (m_currentState != state) {
        m_currentState = state;
        QString stateStr;
        switch (state) {
        case State::Standby:
            stateStr = "待机状态";
            break;
        case State::Starting:
            stateStr = "启动中";
            break;
        case State::Charging:
            stateStr = "充电中";
            break;
        case State::Charged:
            stateStr = "已充满";
            break;
        case State::Maintenance:
            stateStr = "维护模式";
            break;
        }
        emit stateChanged(stateStr);
    }
}
```

## 5. 通信机制

项目采用多层次通信机制：

### 5.1 业务-UI通信

UI层与业务逻辑层之间通过BusinessInterface进行通信：

1. 业务逻辑层通过BusinessInterface的triggerStateChange方法通知UI层状态变化
2. UI层通过BusinessInterface的registerStateChangeHandler方法注册状态变化处理函数
3. 业务逻辑层通过BusinessInterface的executeBusinessOperation方法执行业务操作
4. UI层通过BusinessInterface的registerBusinessOperation方法注册业务操作处理函数

### 5.2 进程间通信

在MA35D1平台上，项目采用基于UDS+轻量共享内存的混合通信架构：

1. **UDS通信**：用于发送控制命令和重要通知，基于UNIX域套接字实现
2. **共享内存通信**：用于传输实时状态数据，提供高性能数据共享
3. **硬件监控**：通过MA35HwMonitor监控系统温度、CPU负载等硬件状态
4. **硬件看门狗**：通过MA35Watchdog实现关键进程监控和自动重启功能

这种多层次通信机制确保了系统的高可靠性和实时性，同时适应MA35D1平台的资源受限环境。

## 7. 测试框架

项目包含测试模块，用于验证界面进程的功能是否正常：

1. **界面进程**：启动后会自动连接业务逻辑进程，接收状态变化通知并更新界面
2. **测试进程**：模拟充电桩的状态变化过程，并通过进程间通信将状态通知给界面进程

测试进程在运行过程中，可以通过发送SIGHUP信号让其重新初始化，测试界面的响应能力。

### 7.1 运行测试

使用以下命令构建并运行测试：

```bash
# 编译所有版本（包括测试进程）
./scripts/build.sh --all

# 运行Linux版本的GUI程序
./bin/LinuxChargerGUI

# 在另一个终端中运行Linux版本的测试进程
./bin/LinuxControlTest
```

### 5.2 运行应用程序

#### 5.2.1 运行GUI程序
```bash
# 运行本地构建的程序（推荐）
./bin/ArmChargerGUI

# 或指定完整路径
/home/wqhong/arm-gui-demo/bin/ArmChargerGUI
```

#### 5.2.2 运行测试进程
```bash
# 运行本地测试进程
./bin/LinuxControlTest

# 使用脚本同时运行GUI和测试进程（推荐）
./scripts/run_gui_with_test.sh
```

> **注意**：构建脚本会在`./bin/`目录下生成`ArmChargerGUI`可执行文件，无需进入子目录。

### 5.3 故障排除

#### 5.3.1 测试进程相关问题

如果测试进程无法正常工作：

```bash
# 检查编译是否成功
ls -l bin/LinuxControlTest

# 查看测试进程运行日志
./bin/LinuxControlTest > test.log 2>&1
cat test.log

# 检查依赖关系
ldd bin/LinuxControlTest
```
- **Qt库找不到**: 确保Qt库路径已添加到环境变量，或使用以下命令临时设置:
  ```bash
  export LD_LIBRARY_PATH=/opt/Qt5.12.8/5.12.8/gcc_64/lib/:$LD_LIBRARY_PATH
  ```
- **依赖缺失**: 使用`ldd ./bin/local/ArmChargerGUI`命令检查缺失的依赖库
- **乱码问题**: 由于项目从Qt6迁移到Qt5，需要确保正确设置UTF-8编码和中文字体：
   1. 系统环境变量设置：
      ```bash
      export LANG=zh_CN.UTF-8
      export LC_ALL=zh_CN.UTF-8
      ```
   2. 安装中文字体（Ubuntu系统）：
      ```bash
      sudo apt-get update
      sudo apt-get install -y fonts-wqy-microhei fonts-wqy-zenhei xfonts-wqy fonts-noto-cjk
      ```
   3. 验证字体安装：
      ```bash
      fc-list :lang=zh
      ```
      如果输出为空，表示字体安装失败。请尝试以下命令：
      ```bash
      # 检查字体文件是否存在
      ls -la /usr/share/fonts/wqy/

      # 如果不存在，手动下载并安装
      mkdir -p ~/.fonts
      wget -O ~/.fonts/wqy-microhei.ttf https://github.com/wqy/wqy-microhei/raw/master/wqy-microhei.ttc
      fc-cache -fv
      ```
   4. 在代码中添加Qt5编码和字体设置（已完成）：
      - 添加了UTF-8编码设置
      - 添加了中文字体自动检测和设置
      - 添加了字体抗锯齿设置
   5. 故障排除：
      - 如果中文仍然乱码，尝试重启系统
      - 检查Qt版本是否为5.12.8
      - 确认所有中文文本都使用了`tr()`函数进行国际化处理
      - 尝试使用Qt的字体回退机制：
        ```cpp
        QFont font;
        font.setFamily("SimHei, WenQuanYi Micro Hei, Heiti TC, Microsoft YaHei, Arial Unicode MS, FreeSans");
        a.setFont(font);
        ```
- **图标加载失败**: 这是因为应用程序无法找到图标资源，可以忽略此警告或确保图标文件存在于正确的路径中

### 5.4 ARM交叉编译

### 5.4 测试构建和运行

#### 5.4.1 构建测试
项目提供了完整的测试构建脚本，位于`scripts/tests`目录：

```bash
# 构建所有单元测试（推荐）
./scripts/tests/build_all_tests.sh --linux

# 单独构建特定测试
./scripts/tests/build_eventbus_test.sh
./scripts/tests/build_shm_test.sh
./scripts/tests/build_integration_tests.sh
```

#### 5.4.2 运行测试
```bash
# 运行所有单元测试
./scripts/tests/run_all_tests.sh

# 单独运行特定测试
./bin/event_bus_test
./bin/shm_test
./bin/infra_test
```

#### 5.4.3 测试日志
测试日志存储在`logs/tests/`目录下，可用于分析测试结果：

```bash
ls -la logs/tests/
cat logs/tests/event_bus_test.log
```

## 6. 功能验证

项目提供了两种主要的验证方式：**模拟测试**和**单元测试**，用于验证不同层面的功能是否正常。

### 6.1 模拟测试（业务功能验证）

模拟测试模块位于`simu_test`目录，用于验证界面进程与业务逻辑进程之间的交互是否正常。

#### 6.1.1 验证工具
- `scripts/run_gui_with_test.sh` - 主验证脚本，按照正确的顺序启动测试进程和GUI进程

#### 6.1.2 验证步骤
1. 确保已构建好Linux版本的可执行文件（LinuxChargerGUI和LinuxControlTest）
2. 运行验证脚本启动测试进程和GUI进程：
   ```bash
   chmod +x scripts/run_gui_with_test.sh
   ./scripts/run_gui_with_test.sh
   ```
3. 观察GUI界面是否能正确接收测试进程发送的状态变化
4. 测试进程异常退出测试：手动关闭测试进程，检查GUI是否自动切换到维护界面
5. 测试进程重启测试：手动重启测试进程，检查GUI是否能重新连接并恢复正常显示

#### 6.1.3 验证原理
`run_gui_with_test.sh`脚本会按照以下顺序执行：
1. 首先杀死任何已存在的测试进程和GUI进程
2. 启动测试进程（LinuxControlTest）
3. 等待测试进程初始化完成并创建UNIX域套接字
4. 启动GUI进程（LinuxChargerGUI）
5. 验证两个进程是否成功启动并正常运行

### 6.2 单元测试（组件功能验证）

单元测试模块位于`test_case`目录，用于验证各个组件的独立功能是否正常。

#### 6.2.1 验证工具
- `scripts/tests/build_all_tests.sh` - 统一构建所有单元测试的脚本（**专注于单元测试构建，不包含GUI构建**）
- `scripts/tests/run_all_tests.sh` - 一键执行所有单元测试可执行文件的脚本
- 各个组件测试脚本：
  - `build_eventbus_test.sh` - EventBus组件测试
  - `build_errorhandling_test.sh` - 错误处理模块测试
  - `build_logging_test.sh` - 日志系统测试
  - `build_shm_test.sh` - 共享内存测试
  - `build_config_test.sh` - 配置管理系统测试
  - `build_infra_coverage_test.sh` - 基础设施覆盖率测试
  - `build_integration_tests.sh` - 集成测试
  - `build_communication_test.sh` - 通信模块测试
  - `build_domain_test.sh` - 领域模型测试
  - `build_root_eventbus_test.sh` - 根EventBus测试

#### 6.2.2 单元测试命名规范
所有单元测试的可执行文件遵循以下命名规范：
- EventBus测试: `event_bus_test`
- 错误处理模块测试: `error_handler_test`
- 日志系统测试: `log_system_test`
- 共享内存测试: `shm_test`
- 配置管理测试: `config_system_test`
- 基础设施覆盖率测试: `infra_coverage_test`
- 集成测试: `infra_test`
- 通信模块测试: `communication_test`
- 领域模型测试: `domain_test`
- 根EventBus测试: `root_eventbus_test`

#### 6.2.3 验证步骤
1. 构建所有单元测试：
   ```bash
   ./scripts/tests/build_all_tests.sh --linux
   ```
   
   **注意**：
   - 构建Linux GUI版本时会自动同时构建Linux测试版本：
     ```bash
     ./scripts/build.sh --linux-gui
     ```
   - 构建所有版本时会先构建单元测试：
     ```bash
     ./scripts/build.sh --all
     ```
2. 一键执行所有单元测试：
   ```bash
   ./scripts/tests/run_all_tests.sh
   ```
   *run_all_tests.sh脚本会自动校验可执行文件数量是否符合预期，并在出现执行失败时立即停止*
3. 查看测试日志验证测试结果：
   ```bash
   ls -la logs/tests/
   cat logs/tests/event_bus_test.log
   cat logs/tests/log_system_test.log
   cat logs/tests/shm_test.log
   ```
4. 也可以单独运行特定的测试可执行文件：
   ```bash
   ./bin/config_system_test
   ./bin/infra_test
   ```

#### 6.2.3 测试组件
当前项目包含以下测试组件：
- **EventBus测试** - 验证事件总线的发布/订阅机制
- **Log系统测试** - 验证日志系统的功能和性能
- **共享内存测试** - 验证进程间共享内存通信
- **配置管理测试** - 验证配置系统的功能
- **集成测试** - 验证不同组件之间的集成功能
- **通信模块测试** - 验证通信接口和适配器的功能
- **领域模型测试** - 验证领域模型和服务的功能
- **根EventBus测试** - 验证根EventBus的功能

### 6.3 预期结果

#### 6.3.1 模拟测试预期结果
- 应用程序能正确启动并停留在系统维护界面
- 能够连接测试进程，能准确反映当前充电状态（待机、启动中、充电中、已充满、维护模式）
- 界面响应流畅，无卡顿现象，中文显示正常，无乱码现象
- 充电参数（如电量、电流、电压等）能正常显示并更新
- 通信丢失时界面自动切换显示到维护界面，测试进程恢复后，连接重新建立并恢复正常显示

#### 6.3.2 单元测试预期结果
- 所有单元测试用例全部通过
- 各组件功能正常，无崩溃或异常行为
- 集成测试验证组件间交互正常


## 7. 扩展功能

### 7.1 建议功能
- 添加充电曲线显示
- 实现远程监控功能
- 添加数据日志记录
- 优化触摸交互体验

### 7.2 技术路线
- 使用Qt Charts实现数据可视化
- 集成MQTT协议实现远程通信
- 使用SQLite存储日志数据
- 针对触摸设备优化UI控件