# ARM GUI项目构建指南

本文档详细记录了ARM GUI项目的构建环境、工具链配置、依赖关系、构建流程以及常见问题解决方案，旨在确保项目能够在不同环境下稳定构建。

## 重要更新通知

**2025年9月20日更新**：项目已引入统一构建入口脚本 `build.sh`，替代了原有的多入口构建方式。现在所有构建操作都应通过这个统一入口执行，详见第4节和第6节的相关说明。

## 构建脚本使用指南

本指南详细介绍了项目中构建脚本的使用方法，包括本地构建和测试构建等功能。

### 1. 构建脚本概述

项目的构建脚本位于 `scripts` 目录下，主要包括：

- **build.sh**: 主构建脚本，提供统一的构建接口
- **tests/**: 测试构建脚本目录
  - **build_all_tests.sh**: 构建所有单元测试
  - **build_eventbus_test.sh**: EventBus测试构建脚本
  - **build_errorhandling_test.sh**: 错误处理测试构建脚本
  - **build_logging_test.sh**: 日志系统测试构建脚本
  - **build_shm_test.sh**: 共享内存测试构建脚本
  - **build_config_test.sh**: 配置管理测试构建脚本
  - **build_infra_coverage_test.sh**: 基础设施覆盖率测试构建脚本
  - **build_integration_tests.sh**: 集成测试构建脚本
  - **build_communication_test.sh**: 通信模块测试构建脚本
  - **build_domain_test.sh**: 领域模型测试构建脚本
  - **build_root_eventbus_test.sh**: 根EventBus测试构建脚本

### 2. 构建准备

在使用构建脚本前，请确保已安装以下依赖：

#### 2.1 本地构建依赖
- Qt 5.12.8 或更高版本
- CMake 3.10 或更高版本
- GCC 7.0 或更高版本
- libqt5svg5-dev

### 3. 主构建脚本 (build.sh)

#### 3.1 脚本功能

`build.sh` 是项目的主构建脚本，提供了统一的构建接口，支持以下功能：

1. 本地构建（Linux）
2. 测试构建

#### 3.2 使用方法

```bash
# 查看帮助信息
./scripts/build.sh --help

# 构建Linux本地版本
./scripts/build.sh --linux

# 构建Linux GUI版本（包含测试）
./scripts/build.sh --linux-gui

# 构建所有版本
./scripts/build.sh --all

# 清理构建产物
./scripts/build.sh --clean
```

#### 3.3 参数说明

| 参数 | 描述 |
|------|------|
| `--help` | 显示帮助信息 |
| `--linux` | 构建Linux本地版本和单元测试 |
| `--linux-gui` | 构建Linux GUI版本（必须构建）和测试进程（仅当测试进程不存在时构建） |
| `--all` | 构建所有版本 |
| `--clean` | 清理构建产物 |

### 4. 测试构建

#### 4.1 构建所有单元测试

```bash
# 使用主构建脚本构建测试
./scripts/build.sh --linux-gui

# 或直接使用测试构建脚本
./scripts/tests/build_all_tests.sh --linux
```

#### 4.2 单独构建特定测试

```bash
# 构建EventBus测试
./scripts/tests/build_eventbus_test.sh

# 构建日志系统测试
./scripts/tests/build_logging_test.sh

# 构建共享内存测试
./scripts/tests/build_shm_test.sh

# 构建配置管理测试
./scripts/tests/build_config_test.sh

# 构建集成测试
./scripts/tests/build_integration_tests.sh

# 构建通信模块测试
./scripts/tests/build_communication_test.sh

# 构建领域模型测试
./scripts/tests/build_domain_test.sh

# 构建根EventBus测试
./scripts/tests/build_root_eventbus_test.sh
```

#### 4.3 运行测试

```bash
# 运行所有测试
./scripts/tests/run_all_tests.sh

# 或单独运行特定测试
./bin/event_bus_test
./bin/log_system_test
./bin/shm_test
./bin/config_system_test
./bin/infra_test
./bin/communication_test
./bin/domain_test
./bin/root_eventbus_test
```

### 5. 构建产物位置

所有构建产物均位于 `bin/` 目录：

- Linux本地版本：`bin/`
- 测试可执行文件：`bin/`

### 6. 常见问题解决

#### 6.1 Qt相关问题

- **qmake未找到**: 确保Qt已正确安装，并将其bin目录添加到环境变量PATH中
- **Qt库找不到**: 可以使用以下命令临时设置Qt环境：
  ```bash
  export LD_LIBRARY_PATH=/path/to/qt/lib:$LD_LIBRARY_PATH
  ```

#### 6.2 其他问题

- **构建失败**: 检查错误日志，确保所有依赖已正确安装
- **权限问题**: 确保脚本有执行权限，使用 `chmod +x script_name.sh` 添加执行权限
- **测试执行问题**: 确保测试进程和GUI进程的启动顺序正确，先启动测试进程，再启动GUI进程
- **通信问题**: 检查测试日志位于 `logs/tests/` 目录，分析通信失败原因

## 1. 项目概述

ARM GUI项目是一个基于Qt框架开发的充电桩界面应用程序，支持本地Linux开发环境构建和ARM平台交叉编译。项目采用模块化设计，包含界面UI模块、业务逻辑模块、通信模块和测试模块。

## 2. 构建环境要求

### 2.1 操作系统要求
- 开发主机：Ubuntu 18.04或更高版本
- ARM目标平台：支持aarch64架构的Linux系统

### 2.2 本地构建工具链
- GCC编译器：建议GCC 9或更高版本
- Qt开发环境：Qt 5.12.8或更高版本
- 构建工具：make、cmake (版本3.10或更高)

### 2.3 ARM交叉编译工具链
- aarch64-nuvoton-linux-gnu交叉编译器（构建ARM版本时的工具链）
- ARM版本Qt5库（位于SDK中）

## 3. 项目目录结构

```
arm-gui-demo/
├── .gitignore                # Git忽略文件配置
├── .trae/                    # Trae AI配置目录
├── ARM运行指南.md             # ARM平台运行指南
├── ArmChargerGUI.pro         # Qt项目配置文件
├── api/                      # API定义目录
│   ├── appstates.h           # 应用状态定义
│   ├── interfacedefinitions.h # 接口定义
│   └── uistatedata.h         # UI状态数据定义
├── build/                    # 构建目录
│   ├── arm/                  # ARM构建中间文件
│   ├── local/                # 本地构建中间文件
│   └── test/                 # 测试模块构建中间文件
├── project_guide.md          # 项目指南
├── scripts/                  # 构建和脚本目录
│   ├── build_guide.md        # 构建指导书
│   └── qmake/                # qmake构建入口，包含构建脚本
│   └── cmake/                # cmake构建入口，包含构建脚本
│   └── tests/                # 单元测试构建和执行脚本目录
│       ├── build_all_tests.sh # 构建所有单元测试
│       ├── build_eventbus_test.sh # EventBus测试构建脚本
│       ├── build_errorhandling_test.sh # 错误处理测试构建脚本
│       ├── build_logging_test.sh # 日志系统测试构建脚本
│       ├── build_shm_test.sh # 共享内存测试构建脚本
│       ├── build_config_test.sh # 配置管理测试构建脚本
│       ├── build_infra_coverage_test.sh # 基础设施覆盖率测试构建脚本
│       ├── build_integration_tests.sh # 集成测试构建脚本
│       ├── build_communication_test.sh # 通信模块测试构建脚本
│       ├── build_domain_test.sh # 领域模型测试构建脚本
│       ├── build_root_eventbus_test.sh # 根EventBus测试构建脚本
│       └── run_all_tests.sh # 运行所有测试脚本
├── simu_test/                # 模拟测试模块（独立进程）
│   ├── CMakeLists.txt        # CMake构建配置
│   ├── charger_control_base.cpp # 充电控制基类实现
│   ├── charger_control_base.h   # 充电控制基类头文件
│   ├── charger_control_test_guide.md # 充电控制测试指南
│   ├── custom_charger_control.cpp # 自定义充电控制实现
│   └── README.md             # 测试模块说明
└── src/                      # 源代码目录
    ├── app/                  # 应用程序主入口
    ├── business/             # 业务逻辑模块
    ├── communication/        # 通信模块
    ├── data/                 # 数据定义
    ├── interface/            # 接口定义
    ├── resources/            # 资源文件
    ├── statemanagement/      # 状态管理
    ├── software_architecture_interaction_guide.md # 软件架构交互指南
    └── ui/                   # UI界面模块
```

## 4. 构建脚本详解

**重要提示**：从2025年9月20日起，项目引入了统一构建入口脚本`scripts/build.sh`，所有构建操作都应通过这个统一入口执行，不再推荐直接使用旧的脚本。

### 4.1 统一构建入口脚本

统一构建入口脚本 `build.sh` 位于 `scripts/` 目录下，它是所有构建操作的统一入口点，内部会调用相应的 cmake 构建脚本。

**主要功能**：
- 提供统一的命令行接口
- 支持构建不同版本（Linux GUI、Linux测试）
- 负责创建必要的目录结构
- 提供清晰的日志输出

| 命令选项 | 功能描述 |
|---------|---------|
| --linux-gui | 构建Linux GUI版本 |
| --linux-test | 构建Linux测试版本 |
| --all | 构建所有版本 |
| --clean | 清理所有构建目录 |
| --help | 显示帮助信息 |

### 4.2 旧版构建脚本（不推荐直接使用）

构建脚本位于`scripts/qmake/`或者`scripts/cmake/`目录下，包含以下主要脚本：

| 脚本名称 | 功能描述 | 使用场景 |
|---------|---------|---------|
| common.sh | 公共配置和函数 | 被其他脚本引用，定义全局变量和通用函数 |
| local.sh | 本地构建脚本 | 在开发机上构建Linux版本 |
| arm.sh | ARM交叉编译脚本 | 为ARM架构构建应用程序 |
| build_all.sh | 一键构建脚本 | 同时构建本地版本、ARM版本和测试进程 |
| test_build.sh | 测试进程构建脚本 | 构建测试进程（业务逻辑模拟进程） |
| build_all_tests.sh | 单元测试总构建脚本 | 一键构建所有单元测试 |
| run_all_tests.sh | 单元测试执行脚本 | 一键执行所有单元测试并验证结果 |

### 4.1 核心构建脚本功能

#### common.sh
- 定义日志颜色和格式化输出函数
- 配置工具链路径和构建选项
- 提供清理构建目录、显示帮助信息等通用函数
- 设置项目根目录、输出目录等环境变量
- 自动检测Qt路径和工具链

#### local.sh
- `check`: 检查本地构建工具链是否已正确安装
- `configure`: 配置本地构建环境，生成Makefile
- `build`: 执行本地构建过程，生成LinuxChargerGUI可执行文件
- `clean`: 清理本地构建目录和中间文件
- `help`: 显示脚本使用帮助

#### build_all.sh
- 一键执行完整构建流程：先完成ARM交叉编译构建，再完成Linux本地构建，最后构建测试进程
- 自动处理构建过程中的错误和异常情况
- 即使ARM工具链不存在，也会尝试进行模拟构建
- 显示构建结果摘要

#### test_build.sh
- 构建测试进程（业务逻辑模拟进程）
- 使用CMake构建系统，支持同时构建本地Linux和ARM版本
- 支持check、configure、build和clean命令
- 在build/test/目录下进行构建
- 自动将可执行文件输出到bin目录

#### build_all_tests.sh
- 位于scripts/tests/目录下，是单元测试构建的统一入口
- 支持--linux参数构建Linux版本测试
- 支持--clean参数清理构建目录
- 内部会自动调用各单元测试用例的构建脚本
- 提供统一的日志输出和构建结果统计

#### run_all_tests.sh
- 位于scripts/tests/目录下，用于一键执行所有单元测试
- 自动验证测试数量与预期是否一致
- 支持失败立即停止功能
- 提供测试结果统计和日志信息

## 5. 依赖管理

### 5.1 系统依赖

```bash
# 安装本地构建基本依赖
sudo apt-get update
sudo apt-get install build-essential cmake

# 安装Qt开发环境
# 可以从Qt官网下载安装包进行安装
```

### 5.2 项目内部依赖

- **界面UI模块**: 依赖Qt5库、业务接口模块
- **业务逻辑模块**: 依赖通信模块、数据定义模块
- **通信模块**: 依赖POSIX线程库、UNIX域套接字
- **测试模块**: 仅依赖标准C++库和pthread库，无需额外安装依赖

## 6. 构建流程

### 6.1 统一构建流程（推荐）

从2025年9月20日起，项目推荐使用统一构建入口脚本`build.sh`进行所有构建操作。

```bash
# 使用统一构建入口脚本构建所有版本
./scripts/build.sh --all

# 构建Linux GUI版本
./scripts/build.sh --linux-gui

# 构建Linux测试版本
./scripts/build.sh --linux-test

# 清理所有构建目录
./scripts/build.sh --clean

# 构建单元测试（通过单元测试专用构建脚本）
./scripts/tests/build_all_tests.sh --linux

# 查看帮助信息
./scripts/build.sh --help
```

使用统一构建入口脚本的优势：
1. 提供统一的命令行接口，简化使用
2. 内部会自动调用正确的cmake构建脚本
3. 保持平台无关性，由外部脚本处理平台差异
4. 构建产物统一输出到bin目录

### 6.2 旧版构建流程（不推荐）

如果需要使用旧版构建脚本，以下是相关命令（不推荐使用）：

```bash
# 一键构建所有版本（本地GUI、ARM GUI、测试进程）
./scripts/qmake/build_all.sh
./scripts/cmake/build_all.sh

# 本地构建流程
./scripts/qmake/local.sh check
./scripts/qmake/local.sh configure
./scripts/qmake/local.sh build

# ARM构建流程
./scripts/qmake/arm.sh check
./scripts/qmake/arm.sh configure
./scripts/qmake/arm.sh build

# 测试进程构建流程
./scripts/qmake/test_build.sh check
./scripts/qmake/test_build.sh configure
./scripts/qmake/test_build.sh build
```

### 6.3 构建输出目录

构建完成后，生成的可执行文件位于项目根目录的`bin/`目录下：

| 可执行文件名称 | 架构 | 模块类型 |
|--------------|------|---------|
| LinuxChargerGUI | x86_64 | 本地GUI界面 |
| LinuxControlTest | x86_64 | 本地测试进程（业务逻辑模拟） |
| event_bus_test | x86_64 | EventBus单元测试 |
| log_system_test | x86_64 | 日志系统单元测试 |
| shm_test | x86_64 | 共享内存单元测试 |
| config_system_test | x86_64 | 配置管理单元测试 |
| infra_test | x86_64 | 集成测试 |
| communication_test | x86_64 | 通信模块测试 |
| domain_test | x86_64 | 领域模型测试 |
| root_eventbus_test | x86_64 | 根EventBus测试 |

## 7. 关键配置点

### 7.1 环境变量配置

以下环境变量对构建过程有重要影响，可在执行构建脚本前设置：

| 环境变量 | 说明 | 默认值 |
|---------|------|-------|
| QT_PATH | Qt安装路径 | 系统默认Qt路径

通过合理配置这些环境变量，可以在不同开发环境中灵活调整构建参数。

### 7.2 CMake配置

项目使用CMake构建系统，配置文件位于`src/CMakeLists.txt`和`simu_test/CMakeLists.txt`，主要特点包括：

1. **平台无关性**：CMake配置文件已优化为平台无关的形式，不包含任何针对特定平台的差异性绑定内容
2. **统一输出目录**：所有构建产物统一输出到项目根目录的`bin/`目录
3. **命名约定**：根据构建类型自动设置可执行文件名称
4. **链接库设置**：根据模块类型链接必要的库

平台相关的差异现在由外部构建脚本处理，CMake文件只负责定义基本的构建规则。

## 8. 测试与验证

### 8.1 单元测试执行流程

单元测试用于验证各个组件的独立功能是否正常，位于项目根目录的test_case目录中。执行单元测试的步骤如下：

1. **构建单元测试**
   ```bash
   # 使用单元测试专用构建脚本
   ./scripts/tests/build_all_tests.sh --linux
   ```

2. **执行单元测试**
   ```bash
   # 使用一键执行脚本运行所有单元测试
   ./scripts/tests/run_all_tests.sh
   ```

   该脚本会自动验证测试数量与预期是否一致，并在任何测试失败时立即停止执行，最后提供测试结果统计。

### 8.2 自验证流程

根据项目规则要求，功能编码和验证完成后，应执行以下步骤进行自验证：

1. **构建测试和GUI版本**
   ```bash
   # 构建所有版本（包括测试和GUI）
   ./scripts/build.sh --all
   # 或仅构建Linux测试和GUI版本
   ./scripts/build.sh --linux-gui --linux-test
   ```

2. 启动测试进程：`./bin/LinuxControlTest`
3. 启动GUI进程：`./bin/LinuxChargerGUI`
4. 观察界面是否能正确显示测试进程发送的状态变化
5. 验证成功后，及时使用git提交保存修改

### 8.2 构建验证命令

```bash
# 检查构建产物是否存在
ls -la bin/

# 验证可执行文件格式
file bin/LinuxChargerGUI
file bin/LinuxControlTest
```

### 8.3 测试进程异常重启验证

根据项目要求，测试进程需支持通过发送SIGHUP信号进行异常重启验证，验证步骤如下：

1. 启动测试进程和GUI进程，确保两者正常通信
2. 向测试进程发送SIGHUP信号：`kill -SIGHUP <测试进程PID>` 或使用 `pkill -SIGHUP LinuxControlTest`（针对Linux版本）
3. 观察测试进程是否重新初始化，并重新连接GUI进程
4. 确认GUI进程是否正常接收并更新来自重新初始化后的测试进程的状态信息

注意：
- 在进行此验证时，需确保测试进程已正确实现信号处理逻辑
- 请注意测试进程可能会存在没有退出的场景，再次测试前务必先kill掉测试进程
- 信号处理应确保测试进程能够重新初始化其状态并重新建立与GUI进程的通信

## 9. 常见问题与解决方案

### 9.1 编译器未找到

如果在构建过程中遇到编译器未找到的错误，可以通过以下方式解决：

1. 确保已安装正确版本的编译器
2. 检查`SDK_PATH`和`CROSS_COMPILE`环境变量是否设置正确
3. 对于本地构建，确保已安装GCC 9或更高版本
4. 对于ARM构建，确保已安装aarch64交叉编译器

### 9.2 Qt版本不兼容

如果遇到Qt版本不兼容的问题，可以尝试以下解决方案：

1. 安装Qt 5.12.8或更高版本
2. 确保已安装Qt的开发包

### 9.3 构建失败

如果构建失败，可以尝试以下解决方案：

1. 清理构建目录：`./scripts/build.sh --clean`
2. 重新执行构建：`./scripts/build.sh --all`或指定具体构建选项
3. 查看详细的错误日志以定位问题

### 9.4 测试进程和GUI进程无法通信

如果测试进程和GUI进程无法通信，可以尝试以下解决方案：

1. 确保两个进程都已正确启动
2. 检查UNIX域套接字文件是否存在
3. 检查权限设置是否正确
4. 查看进程的日志输出以定位问题

## 10. 注意事项与最佳实践

1. **根目录整洁性**
   - 项目根目录应保持整洁，仅保留必要的配置文件、文档和主要目录
   - 所有CMake生成的文件（如CMakeFiles目录、CMakeCache.txt、Makefile、cmake_install.cmake等）必须存放在专门的构建目录中
   - 禁止在项目根目录直接执行cmake命令，应通过项目提供的构建脚本进行构建
   - 使用`./scripts/build.sh`和`./scripts/tests/build_all_tests.sh`等脚本确保CMake文件仅在build目录下生成

2. **构建前准备**
   - 首次构建前，确保已正确安装所有依赖
   - 检查并更新相关环境变量
   - 对于ARM构建，确保工具链路径正确配置

2. **构建过程**
   - 优先使用`build.sh`统一构建入口脚本
   - 遇到问题时，使用`--help`选项查看详细用法
   - 构建完成后，检查`bin/`目录确保所有可执行文件正确生成

3. **代码管理**
   - 每次功能修改后，执行完整构建以确保兼容性
   - 构建成功后，及时提交代码并更新相关文档
   - 遵循项目规则，不将临时生成的代码或编译中间文件提交到代码仓库

4. **问题排查**
   - 遇到构建错误时，检查错误信息并定位问题
   - 优先排查当前工作区的修改
   - 根据错误类型，检查工具链配置、依赖安装或代码语法问题
   - 使用`./scripts/build.sh --clean`清理构建环境后重试构建

## 11. 附录：构建脚本命令参考

### 11.1 统一构建入口脚本（build.sh）

```bash
# 查看帮助信息
./scripts/build.sh --help

# 清理所有构建目录
./scripts/build.sh --clean

# 构建所有版本
./scripts/build.sh --all

# 构建Linux GUI版本
./scripts/build.sh --linux-gui

# 构建Linux测试版本
./scripts/build.sh --linux-test

# 组合使用多个选项
./scripts/build.sh --linux-gui --linux-test
```

### 11.2 单元测试脚本命令参考

以下是单元测试相关脚本的命令参考：

```bash
# 构建所有单元测试（Linux版本）
./scripts/tests/build_all_tests.sh --linux

# 清理单元测试构建目录
./scripts/tests/build_all_tests.sh --clean

# 一键执行所有单元测试
./scripts/tests/run_all_tests.sh
```

### 11.3 旧版构建脚本（不推荐）

以下是旧版构建脚本的命令参考，仅用于参考，不推荐直接使用：

```bash
# 本地构建脚本
./scripts/qmake/local.sh check|configure|build|clean

# ARM构建脚本
./scripts/qmake/arm.sh check|configure|build|clean

# 测试进程构建脚本
./scripts/qmake/test_build.sh check|configure|build|clean

# 一键构建所有版本
./scripts/qmake/build_all.sh

# 清理所有构建目录
./scripts/qmake/clean_all.sh
```