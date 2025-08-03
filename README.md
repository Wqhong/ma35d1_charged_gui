# Arm Charger GUI

这是一个充电枪控制界面的Qt应用程序，采用了UI与业务逻辑分离的架构设计。

## 项目结构

```
arm-gui-demo/
├── business/              # 业务逻辑层
│   ├── chargemanager.cpp  # 充电管理器实现
│   └── chargemanager.h    # 充电管理器头文件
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
├── images/                # 图片资源
├── models/                # 数据模型层
├── main.cpp               # 程序入口
├── mainwindow.cpp         # 主窗口实现
├── mainwindow.h           # 主窗口头文件
├── mainwindow.ui          # 主窗口UI文件
├── statemanager.cpp       # 状态管理器实现
├── statemanager.h         # 状态管理器头文件
├── ArmChargerGUI.pro      # Qt项目文件
└── README.md              # 项目说明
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

1. 使用Qt Creator打开项目文件 `ArmChargerGUI.pro`
2. 编译并运行项目