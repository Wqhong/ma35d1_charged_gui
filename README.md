# Arm Charger GUI

这是一个充电枪控制界面的Qt应用程序，采用了UI与业务逻辑分离的架构设计。

## 项目结构

```
arm-gui-demo/
├── .build_config          # 构建配置文件
├── .gitignore             # Git忽略文件
├── ArmChargerGUI.pro      # Qt项目文件
├── README.build.md        # 构建说明
├── README.md              # 项目说明
├── build_helper.sh        # 构建辅助脚本
├── business/              # 业务逻辑层
│   ├── chargemanager.cpp  # 充电管理器实现
│   └── chargemanager.h    # 充电管理器头文件
├── images/                # 图片资源
│   ├── car_charged.svg    # 充电完成图标
│   ├── car_charging.svg   # 充电中图标
│   ├── gun_connected.svg  # 充电枪连接图标
│   ├── gun_unused.svg     # 充电枪未使用图标
│   └── maintenance.svg    # 维护状态图标
├── models/                # 数据模型层
├── project_guide.md       # 项目指南
├── src/                   # 源代码
│   ├── main.cpp           # 程序入口
│   ├── mainwindow.cpp     # 主窗口实现
│   ├── mainwindow.h       # 主窗口头文件
│   ├── mainwindow.ui      # 主窗口UI文件
│   ├── moc_predefs.h      # MOC预定义头文件
│   ├── resources.qrc      # 资源文件
│   ├── statemanager.cpp   # 状态管理器实现
│   └── statemanager.h     # 状态管理器头文件
├── ui/                    # UI层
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

## 架构说明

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

## 编译运行

### 本地编译
```bash
# 切换到本地构建配置
./build_helper.sh local

# 进入构建目录并编译
cd build/local
make clean && make

# 运行程序
./../../bin/local/ArmChargerGUI
```

### ARM交叉编译
```bash
# 切换到ARM构建配置
./build_helper.sh arm

# 进入构建目录并编译
cd build/arm
make clean && make

# 编译产物位于bin/arm目录
```

### 使用Qt Creator
1. 打开项目文件 `ArmChargerGUI.pro`
2. 选择合适的构建套件
3. 编译并运行项目