# Arm Charger GUI 项目

## 项目简介

本项目是一个充电枪控制界面的Qt应用程序，采用UI与业务逻辑分离的架构设计。它主要用于电动汽车充电桩的用户界面，提供充电状态监控、充电参数显示和系统状态管理等功能。

## 快速导航

- [项目文档汇总](docs/project_summary.md) - 完整的项目总体介绍和详细文档导航
- [系统架构与交互指南](docs/architecture/software_architecture_interaction_guide.md) - 架构设计详情
- [MA35D1通信模块设计](docs/architecture/MA35D1_Communication_Module_Design.md) - 通信模块实现细节
- [ARM环境运行指南](docs/deployment/ARM运行指南.md) - 部署和运行说明
- [项目结构与开发规范](docs/development/project_guide.md) - 开发相关文档

## 项目特点

- **模块化分层架构**：系统分为界面UI模块、业务逻辑模块、通信模块和测试模块，实现高内聚低耦合的设计目标
- **进程间通信**：采用UNIX域套接字实现界面进程与业务逻辑进程间的高效通信
- **状态管理**：实现了完善的状态模式，支持多种充电状态的平滑切换
- **跨平台支持**：同时支持Linux本地开发环境和ARM嵌入式设备运行
- **中文显示支持**：内置中文字体，确保在各种环境下的良好显示效果

## 快速开始

### 1. 查看项目汇总文档

请首先阅读[项目文档汇总](docs/project_summary.md)，获取项目的完整概览、架构设计和详细模块说明。

### 2. 环境搭建与构建

参考[项目结构与开发规范](docs/development/project_guide.md)搭建开发环境，然后使用一键构建脚本编译项目：

```bash
# 一键构建所有版本（包括ARM版本和Linux本地版本）
./scripts/qmake/build_all.sh
```

### 3. 运行项目

构建完成后，可执行文件位于`bin`目录下：

```bash
# 在Linux环境运行本地GUI程序
./bin/LinuxChargerGUI

# 在另一个终端运行测试进程
./bin/LinuxControlTest
```

对于ARM设备的详细运行指南，请参考[ARM环境运行指南](docs/deployment/ARM运行指南.md)。

## 文档结构

本项目的文档采用层次化结构，主要集中在`docs`目录下：

```
docs/
├── project_summary.md              # 项目文档汇总（核心导航文档）
├── architecture/                   # 架构设计相关文档
├── deployment/                     # 部署相关文档
└── development/                    # 开发相关文档
```

## 联系方式

如有任何问题或建议，请联系项目维护人员。