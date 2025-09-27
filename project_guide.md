# Arm Charger GUI 项目指导书

## 1. 项目概述

### 1.1 项目背景
这是一个充电桩图形界面显示项目的Qt应用程序，采用了UI与业务逻辑分离的架构设计。支持充电状态监控、充电参数设置和系统状态显示等功能。

### 1.2 架构说明
为简化构建流程，推荐使用 `./build/scripts/build_all.sh` 脚本进行项目构建。该脚本可以一键构建Linux本地版本和ARM版本，自动编译所有测试进程，并将所有可执行文件复制到`bin`目录。详细构建指导请参考后续章节。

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

### 1.2 项目结构
```
/home/wqhong/arm-gui-demo/
├── .gitignore             # Git忽略文件
├── .trae/                 # Trae AI配置目录
├── ARM运行指南.md         # ARM设备运行指南
├── ArmChargerGUI.pro      # Qt项目文件
├── bin/                   # 可执行文件输出目录
│   ├── ArmChargerGUI      # ARM平台GUI程序
│   ├── ArmControlTest     # ARM平台测试进程
│   ├── LinuxChargerGUI    # Linux本地GUI程序
│   └── LinuxControlTest   # Linux本地测试进程
├── build/                 # 构建目录
│   └── .build_config      # 构建配置文件
├── scripts/               # 构建脚本目录
│   ├── build_guide.md     # 构建指南
│   ├── cmake/             # CMake构建配置
│   │   └── test/          # 测试模块CMake配置
│   │       └── CMakeLists.txt
│   └── qmake/             # QMake构建脚本
│       ├── arm.sh         # ARM构建脚本
│       ├── build_all.sh   # 一键构建所有版本脚本
│       ├── build_arm.sh   # ARM平台构建脚本
│       ├── build_local.sh # Linux本地构建脚本
│       ├── common.sh      # 通用构建函数
│       ├── flex_build.sh  # 灵活构建脚本
│       ├── local.sh       # 本地构建脚本
│       ├── README.md      # 构建脚本说明
│       └── test_build.sh  # 测试进程构建脚本
├── project_guide.md       # 项目指南
├── software_design_document.md # 软件设计文档
├── src/                   # 源代码
│   ├── app/               # 应用程序相关代码
│   ├── appstatemanager.cpp # 应用状态管理器实现
│   ├── appstatemanager.h   # 应用状态管理器头文件
│   ├── business/          # 业务逻辑模块
│   ├── common/            # 通用代码
│   ├── main.cpp           # 主程序入口
│   ├── mainwindow.cpp     # 主窗口实现
│   ├── mainwindow.h       # 主窗口头文件
│   ├── mainwindow.ui      # 主窗口UI文件
│   ├── resources/         # 资源文件目录
│   │   ├── fonts/         # 字体资源
│   │   │   ├── wqy-microhei/      # 文泉驿微米黑字体
│   │   │   │   ├── AUTHORS.txt    # 作者信息
│   │   │   │   ├── ChangeLog.txt  # 变更日志
│   │   │   │   ├── INSTALL.txt    # 安装说明
│   │   │   │   ├── LICENSE_Apache2.txt  # Apache2许可证
│   │   │   │   ├── LICENSE_GPLv3.txt    # GPLv3许可证
│   │   │   │   ├── README.txt     # 说明文档
│   │   │   │   └── wqy-microhei.ttc     # 字体文件
│   │   │   ├── wqy-microhei.tar.gz      # 字体压缩包
│   │   │   └── wqy-microhei.ttf   # 字体文件
│   │   └── images/        # 图标资源
│   │       ├── car_charged.svg    # 充电完成图标
│   │       ├── car_charging.svg   # 充电中图标
│   │       ├── gun_connected.svg  # 充电枪连接图标
│   │       ├── gun_unused.svg     # 充电枪未使用图标
│   │       └── maintenance.svg    # 维护状态图标
│   ├── resources.qrc      # 资源文件
│   ├── statemanager.cpp   # 状态管理器实现
│   ├── statemanager.h     # 状态管理器头文件
│   └── ui/                # UI相关代码
│       └── components/    # UI组件
└── simu_test/              # 模拟测试模块
    ├── chargercontroltest.cpp # 测试进程源文件
└── test/                  # 临时测试目录（完成验证后删除）
```

## 2. 开发环境搭建

### 2.1 系统要求
- Ubuntu (WSL或物理机)
- Qt5.12.8开发环境

### 2.2 安装Qt开发环境
```bash
# 安装基础构建工具
sudo apt-get update
sudo apt-get install -y build-essential

# 手动安装Qt5.12.8到/opt目录
# 请从Qt官网下载安装包并按照官方指南安装
# 安装路径: /opt/Qt5.12.8/5.12.8/gcc_64

# 验证安装
/opt/Qt5.12.8/5.12.8/gcc_64/bin/qmake --version
```

### 2.3 安装ARM交叉编译工具链
```bash
# 安装ARM交叉编译工具链
sudo apt-get install -y gcc-aarch64-linux-gnu g++-aarch64-linux-gnu

# ARM Qt库已包含在SDK中
# SDK路径: /opt/aarch64-nuvoton-linux-gnu_sdk-buildroot
```

## 3. 项目设计

### 3.1 架构设计
项目采用多层架构设计，实现了UI与业务逻辑的彻底分离，包含以下核心层次：

- **业务逻辑层**: 由ChargeManager和TestBusinessModule实现，负责处理充电业务逻辑和提供测试数据
- **业务接口层**: 由BusinessInterface实现，作为业务逻辑层和UI层之间的抽象接口，实现业务与UI的彻底解耦
- **状态管理层**: 由UIStateManager、StateManager和AppStateManager共同实现，负责状态转换和UI更新
- **UI层**: 由各种状态组件和主窗口组成，负责界面显示和用户交互
- **测试模块**: 由独立的chargercontroltest.cpp测试进程实现，模拟真实业务场景，提供测试数据和状态变化，采用纯Linux开发，不依赖Qt框架。

在最新的架构演进中，新增了BusinessInterface作为核心抽象层，实现了业务逻辑与UI的彻底解耦。UIStateManager负责接收业务接口的状态变化并更新UI，同时将UI操作转发给业务接口。ChargerBusiness负责处理与测试进程的通信，接收测试数据并通过业务接口传递给UI层。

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
- **优先使用** `./build/scripts/build_all.sh` 进行构建，该脚本会：
  1. 先执行ARM交叉编译构建
  2. 再执行Linux本地构建
  3. 构建产物均位于 `./bin/` 目录：
     - Linux本地版本：`ArmChargerGUI`
     - ARM版本：`ArmChargerGUI_ARM`

#### 4.3.2 本地构建脚本
- 仅构建Linux本地版本：`./build/scripts/local.sh build`
- 检查本地构建工具链：`./build/scripts/local.sh check`
- 配置本地构建环境：`./build/scripts/local.sh configure`
- 清理本地构建目录：`./build/scripts/local.sh clean`

#### 4.3.3 ARM交叉编译构建
##### 4.3.3.1 一键构建
1. 一键完成检查、配置和ARM构建：`./build/scripts/arm.sh build`
2. ARM构建产物位于：`./bin/`，文件名为 `ArmChargerGUI_ARM`

##### 4.3.3.2 分步构建
1. 检查ARM交叉编译工具链：`./build/scripts/arm.sh check`
2. 配置ARM构建环境：`./build/scripts/arm.sh configure`
3. 执行ARM构建：`./build/scripts/arm.sh build`
4. ARM构建产物位于：`./bin/`，文件名为 `ArmChargerGUI_ARM`

### 4.4 构建脚本其他功能
- 清理本地构建目录：`./build/scripts/local.sh clean`
- 清理ARM构建目录：`./build/scripts/arm.sh clean`
- 显示本地构建脚本帮助：`./build/scripts/local.sh help`
- 显示ARM构建脚本帮助：`./build/scripts/arm.sh help`

详细构建指导请参考 <mcfile name="README.md" path="build/scripts/README.md"></mcfile>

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

### 4.5 应用程序入口点与控制器

#### 4.5.1 应用程序架构概述

应用程序采用了分离关注点的架构设计，将UI展示和业务逻辑清晰分离。新引入的ApplicationController类负责应用程序的初始化、组件管理和生命周期控制，使得main.cpp更加简洁和聚焦。

#### 4.5.2 ApplicationController 类

ApplicationController类是应用程序的核心控制器，负责：
- 初始化应用程序环境（字体、样式、编码等）
- 创建和管理核心组件（主窗口、业务接口、状态管理器等）
- 协调各组件之间的通信和生命周期

以下是ApplicationController类的主要成员函数：

```cpp
// 构造函数
ApplicationController(QObject *parent = nullptr);

// 析构函数，负责释放资源
~ApplicationController();

// 初始化应用程序环境和组件
void initialize();

// 启动应用程序
void start();

// 创建并初始化主窗口
void setupMainWindow();

// 设置应用程序字体
void setupFont();

// 创建并初始化业务接口
void setupBusinessInterface();

// 创建并初始化状态管理器
void setupStateManager();

// 创建并初始化测试业务模块
void setupTestBusinessModule();

// 创建并安装事件过滤器
void setupEventFilter();

// 连接各组件之间的信号和槽
void connectComponents();

// 启动业务模拟
void startBusinessSimulation();

// 清理资源
void cleanup();
```

ApplicationController类的设计遵循了单一职责原则，每个方法都有明确的职责，使得代码易于理解和维护。通过这种集中管理的方式，我们实现了应用程序组件的松散耦合和灵活配置。

#### 4.5.3 main.cpp 实现细节

重构后的main.cpp非常简洁，仅负责创建应用程序实例和控制器，并启动应用程序：

```cpp
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    ApplicationController controller;

    controller.initialize();
    controller.start();

    int ret = a.exec();

    return ret;
}
```

#### 4.5.4 组件集成流程

重构后的应用程序采用了控制器模式进行组件集成，流程如下：

1. **应用程序初始化**：
   - main.cpp创建QApplication和ApplicationController实例
   - 调用controller.initialize()方法启动初始化流程

2. **环境配置**（在ApplicationController中执行）：
   - 设置UTF-8编码以支持国际化
   - 加载和配置中文字体，确保中文正常显示
   - 设置Fusion样式，提供跨平台一致的界面外观

3. **核心组件创建**（在ApplicationController中执行）：
   - 创建MainWindow实例作为应用程序主界面
   - 创建BusinessInterface实例作为业务逻辑接口
   - 创建UIStateManager实例，负责应用程序自动状态管理
   - 创建TestBusinessModule实例，用于生成模拟业务数据
   - 创建MouseEventFilter实例，负责捕获和记录鼠标点击事件

4. **组件关系建立**（在ApplicationController中执行）：
   - 将主窗口引用传递给UIStateManager
   - 将事件过滤器安装到QApplication
   - 连接各组件之间的信号和槽

5. **应用程序启动**：
   - main.cpp调用controller.start()方法
   - 显示主窗口
   - 启动自动状态切换和业务模拟

6. **应用程序运行**：
   - main.cpp启动Qt事件循环，处理系统事件

7. **资源清理**：
   - ApplicationController的析构函数负责释放动态分配的资源

通过ApplicationController的引入，我们实现了UI展示和业务逻辑的清晰分离，使得应用程序架构更加模块化、可测试和易于维护。这种设计也为将来的功能扩展提供了更好的灵活性。

## 5. 编译与验证

### 5.1 编译项目

#### 5.1.1 测试进程编译

项目包含一个独立的测试进程，用于模拟充电业务逻辑并验证GUI程序的功能：

```bash
# 编译Linux本地测试进程
cd test && make

# 编译ARM测试进程
cd test && make ARM=1

# 清理测试进程编译文件
cd test && make clean
```

测试进程编译完成后：
- Linux本地版本：`test/LinuxControlTest`
- ARM版本：`test/ArmControlTest`
重构后的`build_helper.sh`脚本统一了本地和ARM构建流程，提供了更简洁的使用方式：

```bash
# 检查构建环境（根据当前配置自动检测本地或ARM构建）
./build_helper.sh check

# 执行构建
./build_helper.sh build

# 清理构建文件
./build_helper.sh clean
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
cd test && ./LinuxControlTest

# 或在ARM设备上运行ARM测试进程
./ArmControlTest
```

> **注意**：构建脚本会在`./bin/`目录下生成`ArmChargerGUI`可执行文件，无需进入子目录。

### 5.3 故障排除

#### 5.3.1 测试进程相关问题

如果测试进程无法正常工作：

```bash
# 检查编译是否成功
ls -l test/LinuxControlTest
ls -l test/ArmControlTest

# 查看测试进程运行日志
cd test && ./LinuxControlTest > test.log 2>&1
cat test.log

# 检查依赖关系
ldd test/LinuxControlTest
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

#### 5.4.1 ARM交叉编译环境准备
1. 确保已安装ARM交叉编译工具链
   ```bash
   sudo apt-get install -y gcc-aarch64-linux-gnu g++-aarch64-linux-gnu
   ```
2. 安装Nuvoton ARM SDK (如适用)
   ```bash
   # 假设SDK已下载到本地
   sudo tar -xvf aarch64-nuvoton-linux-gnu_sdk-buildroot.tar.gz -C /opt/
   ```

#### 5.4.2 使用构建脚本进行ARM交叉编译
重构后的构建脚本简化了ARM交叉编译流程，通过统一的接口实现不同构建类型的切换。

#### 5.4.1 ARM交叉编译环境准备
1. 确保已安装ARM交叉编译工具链
   ```bash
   sudo apt-get install -y gcc-aarch64-linux-gnu g++-aarch64-linux-gnu
   ```
2. 安装Nuvoton ARM SDK (如适用)
   ```bash
   # 假设SDK已下载到本地
   sudo tar -xvf aarch64-nuvoton-linux-gnu_sdk-buildroot.tar.gz -C /opt/
   ```

#### 5.4.2 使用构建脚本进行ARM交叉编译
```bash
# 切换到ARM交叉编译配置
./build_helper.sh arm

# 检查ARM工具链状态
./build_helper.sh check

# 执行ARM构建
./build_helper.sh build

# 清理ARM构建目录
./build_helper.sh clean
```

#### 5.4.3 编译结果
ARM架构的编译结果位于`bin/arm/`目录下，可将生成的可执行文件传输到目标设备上运行。

#### 5.4.4 常见问题解决
- **qmake未找到**: 确保ARM SDK路径正确配置在`build_helper.sh`脚本顶部
- **glibc版本不匹配**: 脚本已添加`--sysroot`参数确保使用交叉编译工具链的库
- **Qt库找不到**: 脚本已自动设置Qt库路径，确保SDK中包含Qt交叉编译库

### 5.5 在编译模式间切换
重构后的脚本使用统一的命令接口，通过参数指定构建类型：

```bash
# 切换到本地编译
./build_helper.sh local

# 切换到ARM交叉编译
./build_helper.sh arm

# 查看当前构建类型
./build_helper.sh check
```

## 6. 功能验证

### 6.1 验证步骤
项目提供了统一的验证脚本系统，位于`test_case`目录下：
- `test_verify.sh` - 主验证脚本，支持多种验证模式
- `reset_verify.sh` - 专门用于测试独立复位功能的脚本

完整验证步骤如下：
1. 启动GUI程序（./bin/LinuxChargerGUI）
2. 启动测试进程（./bin/LinuxControlTest），检查GUI程序是否能正确接收测试进程发送的状态变化
3. 进程间通信异常测试：
   - 测试进程异常退出：关闭测试进程，检查GUI程序是否能自动切换到维护界面
   - 测试进程异常重启：关闭测试进程，测试进程再次重启，检查GUI程序是否能正确连接到测试进程并刷新界面显示
4. 独立复位测试：
   - 启动GUI进程和测试进程
   - 向测试进程发送SIGHUP信号触发独立复位
   - 验证测试进程是否能正确处理信号并保持运行
   - 验证GUI进程是否能继续与测试进程通信

### 验证结果
**测试进程异常重启验证已通过**

验证执行报告：
1. 初始状态：成功启动GUI进程（LinuxChargerGUI）和测试进程（LinuxControlTest）
2. 通信建立：GUI进程能够正确接收测试进程发送的状态变化并更新界面显示
3. 关闭过程：成功关闭测试进程，GUI进程保持运行状态
4. 重启过程：成功重启测试进程
5. 重连结果：GUI进程能够重新连接到测试进程并继续显示状态更新
6. 结论：GUI进程在测试进程完全关闭再重启后能够继续正常工作

验证工具：reset_verify.sh脚本
验证日志：验证过程生成了详细的日志文件，包括gui_log.txt（GUI进程日志）、control_test_log.txt（初始测试进程日志）和control_test_restart_log.txt（重启后测试进程日志）

### 6.1.1 使用test_verify.sh脚本
test_verify.sh脚本支持三种验证模式：
- `build` - 仅测试构建配置
- `reset` - 仅测试独立复位功能
- `all` - 测试构建配置和独立复位功能（默认）

运行完整的功能验证测试：
```bash
chmod +x test_case/test_verify.sh
test_case/test_verify.sh all
```

### 6.1.2 使用test_verify.sh测试独立复位
运行独立复位功能测试：
```bash
test_case/test_verify.sh reset
```

### 6.1.3 直接使用reset_verify.sh脚本
也可以直接运行独立复位验证脚本：
```bash
chmod +x test_case/reset_verify.sh
test_case/reset_verify.sh
```

### 6.2 预期结果
- 应用程序能正确启动并停留在系统维护界面，
- 能够连接测试进程，能准确反映当前充电状态（待机、启动中、充电中、已充满、维护模式），界面响应流畅，无卡顿现象，中文显示正常，无乱码现象，充电参数（如电量、电流、电压等）能正常显示并更新
- 测试进程能通过UNIX域套接字与GUI程序正常通信，通信丢失时界面自动切换显示到维护界面。测试进程恢复之后，连接重新建立并恢复正常显示
- 先启动测试进程，再启动界面进程，界面进程可以正常连接到测试进程并刷新界面显示；关闭测试进程后界面进程刷新显示为系统维护界面，测试进程会重新启动，测试进程和界面进程重新连接，测试进程会重新改变状态，从维护界面切换到其他界面；关闭界面进程并重启后，界面进程会重新连接到测试进程并刷新界面显示。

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