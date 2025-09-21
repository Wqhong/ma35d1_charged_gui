# Arm Charger GUI 项目

## 项目简介

本项目是一个充电枪控制界面的Qt应用程序，采用UI与业务逻辑分离的架构设计。支持充电状态监控、充电参数设置和系统状态显示等功能，适用于电动汽车充电桩的用户界面。

## 文档结构

项目文档已统一整理到`docs`目录下，采用层次化结构组织：

```
docs/
├── project_summary.md              # 项目文档汇总（导航文档）
├── architecture/                   # 架构设计相关文档
│   ├── software_architecture_interaction_guide.md  # 系统架构与交互指南
│   └── MA35D1_Communication_Module_Design.md       # MA35D1通信模块设计
├── deployment/                     # 部署相关文档
│   └── ARM运行指南.md               # ARM环境运行指南
└── development/                    # 开发相关文档
    └── project_guide.md            # 项目结构与开发规范
```

## 快速开始

### 1. 查看项目汇总文档

首先阅读[项目文档汇总](docs/project_summary.md)，了解项目的整体架构和文档组织。

### 2. 环境搭建

请参考[项目结构与开发规范](docs/development/project_guide.md)中的开发环境搭建部分，配置您的开发环境。

### 3. 构建项目

项目提供了一键构建脚本，支持构建Linux本地版本和ARM版本：

```bash
# 一键构建所有版本
./scripts/qmake/build_all.sh
```

详细的构建指南请参考`docs/development/project_guide.md`。

### 4. 运行项目

构建完成后，可执行文件将位于`bin`目录下：

```bash
# 在Linux环境运行本地GUI程序
./bin/LinuxChargerGUI

# 运行测试进程
./bin/LinuxControlTest
```

在ARM设备上运行的详细步骤，请参考[ARM环境运行指南](docs/deployment/ARM运行指南.md)。

## 项目特点

- **模块化分层架构**：系统分为界面UI模块、业务逻辑模块、通信模块和测试模块
- **进程间通信**：采用UNIX域套接字实现高效通信
- **状态管理**：完善的状态模式，支持多种充电状态的平滑切换
- **跨平台支持**：同时支持Linux本地开发环境和ARM嵌入式设备
- **中文显示支持**：内置中文字体，确保良好的显示效果

## 目录结构概览

```
/home/wqhong/arm-gui-demo/
├── docs/                # 文档目录
├── src/                 # 源代码目录
├── scripts/             # 构建脚本目录
├── bin/                 # 可执行文件输出目录
├── simu_test/           # 模拟测试模块
└── test_case/           # 测试用例
```

## 联系方式

如有任何问题或建议，请联系项目维护人员。