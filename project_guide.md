# Arm Charger GUI 项目指导书

## 1. 项目概述

### 1.1 项目背景
这是一个充电枪控制界面的Qt应用程序，采用了UI与业务逻辑分离的架构设计。支持充电状态监控、充电参数设置和系统状态显示等功能。

### 1.2 架构说明
为简化构建流程，推荐使用 `./build/scripts/build_all.sh` 脚本进行项目构建。该脚本可以一键构建Linux本地版本和ARM版本，无需手动执行多个构建命令。详细构建指导请参考后续章节。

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

### 1.2 项目结构
```
/home/wqhong/arm-gui-demo/
├── .build_config          # 构建配置文件
├── .gitignore             # Git忽略文件
├── ArmChargerGUI.pro      # Qt项目文件
├── README.build.md        # 构建说明
├── README.md              # 项目说明
├── business/              # 业务逻辑模块
│   ├── chargemanager.cpp  # 充电管理器实现
│   └── chargemanager.h    # 充电管理器头文件
├── fonts/                 # 字体资源
│   ├── wqy-microhei/      # 文泉驿微米黑字体
│   │   ├── AUTHORS.txt    # 作者信息
│   │   ├── ChangeLog.txt  # 变更日志
│   │   ├── INSTALL.txt    # 安装说明
│   │   ├── LICENSE_Apache2.txt  # Apache2许可证
│   │   ├── LICENSE_GPLv3.txt    # GPLv3许可证
│   │   ├── README.txt     # 说明文档
│   │   └── wqy-microhei.ttc     # 字体文件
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
│   ├── common/            # 通用代码
│   │   └── appenums.h     # 应用枚举定义
│   ├── data/              # 数据相关代码
│   ├── main.cpp           # 主程序入口
│   ├── mainwindow.cpp     # 主窗口实现
│   ├── mainwindow.h       # 主窗口头文件
│   ├── mainwindow.ui      # 主窗口UI文件
│   ├── moc_predefs.h      # MOC预定义头文件
│   ├── resources.qrc      # 资源文件
│   ├── statemanager.cpp   # 状态管理器实现
│   ├── statemanager.h     # 状态管理器头文件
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
└── build/                 # 构建目录
    ├── arm/               # ARM架构构建文件和输出
    │   └── bin/           # ARM架构可执行文件
    ├── local/             # 本地架构构建文件和输出
    │   └── bin/           # 本地架构可执行文件
    └── scripts/           # 构建脚本
        ├── common.sh      # 公共配置和函数
        ├── build_local.sh # 本地构建脚本
        ├── build_arm.sh   # ARM交叉编译脚本
        └── README.md      # 构建脚本说明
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
3. **推荐使用一键构建脚本**（先编译ARM版本，再编译本地版本）：
   ```bash
   ./build/scripts/build_all.sh
   ```
   其他构建方式（仅在特殊情况下使用）：
   - 仅构建Linux本地版本：`./build/scripts/build_local_only.sh`
   - 仅构建ARM版本：`./build/scripts/build_arm_only.sh`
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
- 仅构建Linux本地版本：`./build/scripts/build_local_only.sh`（默认执行build命令）
- 检查本地构建工具链：`./build/scripts/build_local_only.sh check`
- 配置本地构建环境：`./build/scripts/build_local_only.sh configure`
- 清理本地构建目录：`./build/scripts/build_local_only.sh clean`

#### 4.3.3 ARM交叉编译构建
##### 4.3.3.1 一键构建
1. 一键完成检查、配置和ARM构建：`./build/scripts/build_arm_only.sh`
2. ARM构建产物位于：`./bin/`，文件名为 `ArmChargerGUI_ARM`

##### 4.3.3.2 分步构建
1. 检查ARM交叉编译工具链：`./build/scripts/build_arm.sh check`
2. 配置ARM构建环境：`./build/scripts/build_arm.sh configure`
3. 执行ARM构建：`./build/scripts/build_arm.sh build`
4. ARM构建产物位于：`./bin/`，文件名为 `ArmChargerGUI_ARM`

### 4.4 构建脚本其他功能
- 清理本地构建目录：`./build/scripts/build_local.sh clean`
- 清理ARM构建目录：`./build/scripts/build_arm.sh clean`
- 显示本地构建脚本帮助：`./build/scripts/build_local.sh help`
- 显示ARM构建脚本帮助：`./build/scripts/build_arm.sh help`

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

## 5. 编译与验证

### 5.1 编译项目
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
```bash
# 运行本地构建的程序（推荐）
./bin/ArmChargerGUI

# 或指定完整路径
/home/wqhong/arm-gui-demo/bin/ArmChargerGUI
```

> **注意**：构建脚本会在`./bin/`目录下生成`ArmChargerGUI`可执行文件，无需进入子目录。

### 5.3 故障排除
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
1. 连接充电器硬件（可选）
2. 启动应用程序
3. 检查充电状态显示是否正常
4. 测试不同充电模式切换
5. 验证充电参数显示准确性

### 6.2 预期结果
- 应用程序能正确启动并显示主界面
- 能准确反映当前充电状态
- 界面响应流畅，无卡顿现象
- 充电完成后能正确切换到充满状态
- 中文显示正常，无乱码现象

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