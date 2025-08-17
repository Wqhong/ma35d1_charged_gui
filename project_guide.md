# Charger GUI 项目指导书

## 1. 项目概述

### 1.1 项目背景
本项目是一个充电器GUI应用程序，使用Qt框架开发，支持充电状态监控、充电参数设置和系统状态显示等功能。

### 1.2 项目结构
```
/root/arm-gui-demo/
├── .build_config          # 构建配置文件
├── .gitignore             # Git忽略文件
├── ArmChargerGUI.pro      # Qt项目文件
├── README.build.md        # 构建说明
├── README.md              # 项目说明
├── build_helper.sh        # 构建辅助脚本
├── business/              # 业务逻辑模块
│   ├── chargemanager.cpp  # 充电管理器实现
│   └── chargemanager.h    # 充电管理器头文件
├── images/                # 图标资源
│   ├── car_charged.svg    # 充电完成图标
│   ├── car_charging.svg   # 充电中图标
│   ├── gun_connected.svg  # 充电枪连接图标
│   ├── gun_unused.svg     # 充电枪未使用图标
│   └── maintenance.svg    # 维护状态图标
├── models/                # 数据模型
├── project_guide.md       # 项目指南
├── src/                   # 源代码
│   ├── main.cpp           # 主程序入口
│   ├── mainwindow.cpp     # 主窗口实现
│   ├── mainwindow.h       # 主窗口头文件
│   ├── mainwindow.ui      # 主窗口UI文件
│   ├── moc_predefs.h      # MOC预定义头文件
│   ├── resources.qrc      # 资源文件
│   ├── statemanager.cpp   # 状态管理器实现
│   └── statemanager.h     # 状态管理器头文件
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
├── bin/                   # 二进制输出目录
│   ├── arm/               # ARM架构输出
│   └── local/             # 本地架构输出
└── build/                 # 构建目录
    ├── intermediate/      # 中间文件目录
    │   ├── arm/           # ARM架构中间文件
    │   └── local/         # 本地架构中间文件
    ├── arm/               # ARM架构构建文件
    └── local/             # 本地架构构建文件
```

## 2. 开发环境搭建

### 2.1 系统要求
- Ubuntu 24.04 (WSL或物理机)
- Qt6开发环境

### 2.2 安装Qt开发环境
```bash
# 安装Qt6开发环境
sudo apt-get update
sudo apt-get install -y build-essential qt6-base-dev qt6-tools-dev qt6-tools-dev-tools qtcreator

# 验证安装
qmake6 --version
```

### 2.3 安装ARM交叉编译工具链
```bash
# 安装ARM交叉编译工具链
sudo apt-get install -y gcc-aarch64-linux-gnu g++-aarch64-linux-gnu

# 可选：安装Qt6交叉编译库
sudo apt-get install -y qt6-base-dev:arm64
```

## 3. 项目设计

### 3.1 架构设计
- **UI层**: 基于Qt Widgets，包含主窗口和各状态组件
- **业务逻辑层**: 处理充电管理、状态转换等核心功能
- **数据模型层**: 管理应用程序数据
- **状态管理**: 使用状态模式处理不同充电状态的转换

### 3.2 核心类设计
- `MainWindow`: 主窗口类，负责UI布局和事件处理
- `ChargeManager`: 充电管理类，处理充电逻辑
- `StateManager`: 状态管理类，管理不同充电状态
- 状态组件: 如`ChargingStatusWidget`、`ChargedStatusWidget`等

## 4. 代码实现

### 4.1 主窗口实现
```cpp
// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include "statemanager.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    StateManager *m_stateManager;
    QLabel *m_statusLabel;

private slots:
    void onStateChanged(const QString &state);
};

#endif // MAINWINDOW_H
```

### 4.2 在新环境中快速上手
1. 克隆项目代码库
2. 安装必要的依赖（见2.2和2.3节）
3. 切换到本地构建配置：`./build_helper.sh local`
4. 进入构建目录：`cd build/local`
5. 编译项目：`make clean && make`
6. 运行程序：`./../../bin/local/ArmChargerGUI`

### 4.3 导入到Qt Creator
1. 打开Qt Creator
2. 选择"打开项目"
3. 选择项目目录中的`ArmChargerGUI.pro`文件
4. 按照向导完成项目导入
5. 在项目设置中选择合适的构建套件
6. 编译并运行项目

### 4.2 充电状态管理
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

## 5. 编译与验证

### 5.1 编译项目
```bash
# 使用构建辅助脚本
./build_helper.sh

# 手动编译
qmake ArmChargerGUI.pro
make
```

### 5.2 运行应用程序
```bash
# 直接运行编译好的程序
./ArmChargerGUI
```

### 5.3 故障排除
- **Qt库找不到**: 确保Qt库路径已添加到环境变量
- **依赖缺失**: 使用`ldd ArmChargerGUI`命令检查缺失的依赖库

### 5.4 ARM交叉编译
我们提供了优化后的构建辅助脚本`build_helper.sh`，支持在Linux本地编译和ARM-Linux交叉编译之间无缝切换。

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
ARM架构的编译结果位于`build/arm/bin`目录下，可将生成的可执行文件传输到目标设备上运行。

#### 5.4.4 常见问题解决
- **qmake未找到**: 确保ARM SDK路径正确配置在`build_helper.sh`脚本顶部
- **glibc版本不匹配**: 脚本已添加`--sysroot`参数确保使用交叉编译工具链的库
- **Qt库找不到**: 脚本已自动设置Qt库路径，确保SDK中包含Qt交叉编译库

### 5.5 在编译模式间切换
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
1. 连接充电器硬件
2. 启动应用程序
3. 检查充电状态显示是否正常
4. 测试不同充电模式切换
5. 验证充电参数显示准确性

### 6.2 预期结果
- 应用程序能正确启动并显示主界面
- 能准确反映当前充电状态
- 界面响应流畅，无卡顿现象
- 充电完成后能正确切换到充满状态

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