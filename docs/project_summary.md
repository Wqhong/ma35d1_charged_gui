# Arm Charger GUI 项目文档汇总

## 1. 项目概述

### 1.1 项目背景
本项目是一个充电枪控制界面的Qt应用程序，采用UI与业务逻辑分离的架构设计。它主要用于电动汽车充电桩的用户界面，提供充电状态监控、充电参数显示和系统状态管理等功能。

### 1.2 项目目标
- 提供直观友好的充电桩用户界面
- 支持充电过程的完整状态管理
- 实现跨平台兼容性（Linux本地和ARM设备）
- 支持多充电枪管理
- 提供良好的中文显示支持

### 1.3 核心功能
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

## 2. 系统架构与设计

### 2.1 整体架构
本项目采用模块化、分层架构设计，将系统划分为界面UI模块、业务逻辑模块、通信模块和测试模块，实现高内聚低耦合的设计目标。各模块之间通过明确定义的接口进行交互，便于独立开发、测试和维护。

项目采用多层架构设计，实现了UI与业务逻辑的彻底分离，包含以下核心层次：
- **业务逻辑层**：由ChargeManager和测试模块实现，负责处理充电业务逻辑和提供测试数据
- **业务接口层**：由BusinessInterface实现，作为业务逻辑层和UI层之间的抽象接口
- **状态管理层**：由UIStateManager、StateManager和AppStateManager共同实现，负责状态转换和UI更新
- **UI层**：由各种状态组件和主窗口组成，负责界面显示和用户交互
- **测试模块**：包括独立的测试进程，模拟真实业务场景，提供测试数据和状态变化

详细架构设计请参考[系统架构与交互指南](architecture/software_architecture_interaction_guide.md)。

### 2.2 通信架构
项目采用基于UDS+轻量共享内存的混合通信架构，实现业务进程和UI进程之间的高效数据传输。该架构特别针对新唐MA35D1（Cortex-A35双核1GHz，128MB~256MB RAM）的Linux嵌入式平台进行了优化，有效解决了资源受限与实时性平衡问题。

详细通信模块设计请参考[MA35D1通信模块设计](architecture/MA35D1_Communication_Module_Design.md)。

### 2.3 项目特点
- **模块化分层架构**：系统分为界面UI模块、业务逻辑模块、通信模块和测试模块，实现高内聚低耦合的设计目标
- **进程间通信**：采用UNIX域套接字实现界面进程与业务逻辑进程间的高效通信
- **状态管理**：实现了完善的状态模式，支持多种充电状态的平滑切换
- **跨平台支持**：同时支持Linux本地开发环境和ARM嵌入式设备运行
- **中文显示支持**：内置中文字体，确保在各种环境下的良好显示效果

## 3. 文档导航

### 3.1 架构设计
- [系统架构与交互指南](architecture/software_architecture_interaction_guide.md)：详细介绍系统的模块化分层架构、各模块职责及交互流程
- [MA35D1通信模块设计](architecture/MA35D1_Communication_Module_Design.md)：针对新唐MA35D1平台的通信模块实现细节

### 3.2 部署指南
- [ARM环境运行指南](deployment/ARM运行指南.md)：在ARM设备上运行程序的详细步骤和注意事项

### 3.3 开发指南
- [项目结构与开发规范](development/project_guide.md)：项目的整体结构、开发环境搭建和编码规范

## 4. 目录结构与模块说明

### 4.1 目录结构概览

```
/home/wqhong/arm-gui-demo/
├── docs/                # 文档目录
│   ├── architecture/    # 架构设计文档
│   ├── deployment/      # 部署指南文档
│   ├── development/     # 开发相关文档
│   └── project_summary.md # 项目文档汇总
├── src/                 # 源代码目录
├── scripts/             # 构建脚本目录
├── bin/                 # 可执行文件输出目录
└── simu_test/           # 模拟测试模块
```

### 4.2 主要源代码模块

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

### 4.3 核心模块职责

| 模块 | 主要职责 | 文件位置 | 详细文档 |
|------|---------|---------|---------|
| 应用控制器 | 应用初始化、生命周期管理 | src/app/applicationcontroller.h/cpp | [系统架构与交互指南](architecture/software_architecture_interaction_guide.md) |
| 业务逻辑 | 处理充电桩核心业务逻辑 | src/business/chargerbusiness.h/cpp | [系统架构与交互指南](architecture/software_architecture_interaction_guide.md) |
| 进程通信 | 实现进程间数据传输 | src/communication/ipcclient.h/cpp | [MA35D1通信模块设计](architecture/MA35D1_Communication_Module_Design.md) |
| 数据接口 | 定义统一数据交互格式 | src/data/ | [系统架构与交互指南](architecture/software_architecture_interaction_guide.md) |
| UI状态管理 | 管理界面状态转换与数据更新 | src/statemanagement/uistatemanager.h/cpp | [系统架构与交互指南](architecture/software_architecture_interaction_guide.md) |
| 业务接口 | 定义业务操作抽象接口 | src/interface/businessinterface.h/cpp | [系统架构与交互指南](architecture/software_architecture_interaction_guide.md) |
| 测试进程 | 独立测试进程实现 | simu_test/chargercontroltest.cpp | [系统架构与交互指南](architecture/software_architecture_interaction_guide.md) |
| 主窗口 | 整体布局、时间显示 | src/ui/mainwindow/* | [系统架构与交互指南](architecture/software_architecture_interaction_guide.md) |

## 5. 快速开始

### 5.1 环境搭建
请参考[项目结构与开发规范](development/project_guide.md)中的开发环境搭建部分。

### 5.2 构建项目
项目提供了多种构建脚本，可以根据需要选择合适的构建方式：

```bash
# 一键构建所有版本（包括ARM版本和Linux本地版本）
./scripts/qmake/build_all.sh

# 单独编译ARM版本
./scripts/qmake/arm.sh configure
./scripts/qmake/arm.sh build

# 单独编译Linux本地版本
./scripts/qmake/local.sh configure
./scripts/qmake/local.sh build
```

详细构建指南请参考[项目结构与开发规范](development/project_guide.md)中的构建部分。

### 5.3 运行项目

#### 5.3.1 在Linux本地运行

```bash
# 启动GUI程序
./bin/LinuxChargerGUI

# 在另一个终端启动测试进程
./bin/LinuxControlTest
```

#### 5.3.2 在ARM设备上运行
详细ARM设备运行指南请参考[ARM环境运行指南](deployment/ARM运行指南.md)。

## 6. 联系方式

如有任何问题或建议，请联系项目维护人员。