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