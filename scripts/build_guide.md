# ARM GUI项目构建指导

本文档详细记录了ARM GUI项目的构建环境、工具链配置、依赖关系、构建流程以及常见问题解决方案，旨在确保项目能够在不同环境下稳定构建。

## 1. 项目概述

ARM GUI项目是一个基于Qt框架开发的充电桩界面应用程序，支持本地Linux开发环境构建和ARM平台交叉编译。项目采用模块化设计，包含界面UI模块、业务逻辑模块、通信模块和测试模块。

## 2. 构建环境要求

### 2.1 操作系统要求
- 开发主机：Ubuntu 18.04或更高版本
- ARM目标平台：支持aarch64架构的Linux系统

### 2.2 本地构建工具链
- GCC编译器：建议GCC 9或更高版本
- Qt开发环境：Qt 5.12.8
  - 安装路径：`/opt/Qt5.12.8/5.12.8/gcc_64`
- 构建工具：make、cmake (版本3.10或更高)

### 2.3 ARM交叉编译工具链
- aarch64-linux-gnu-g++交叉编译器
- 或aarch64-nuvoton-linux-gnu交叉编译器
- ARM版本Qt5库（位于SDK中）

## 3. 项目目录结构

```
arm-gui-demo/
├── .gitignore                # Git忽略文件配置
├── ArmChargerGUI.pro         # Qt项目配置文件
├── build/                    # 构建目录
│   ├── .build_config         # 构建配置文件
│   └── scripts/              # 构建脚本目录
├── src/                      # 源代码目录
│   ├── app/                  # 应用程序主入口
│   ├── business/             # 业务逻辑模块
│   ├── communication/        # 通信模块
│   ├── data/                 # 数据定义
│   ├── interface/            # 接口定义
│   ├── resources/            # 资源文件
│   ├── statemanagement/      # 状态管理
│   └── ui/                   # UI界面模块
└── test/                     # 测试模块
    ├── chargercontroltest.cpp # 测试进程主文件
    └── testbusinessmodule.cpp # 测试业务模块
    
构建目录结构扩展：
└── build/                    # 构建目录
    ├── test/                 # 测试模块CMake构建目录
    │   └── CMakeLists.txt    # 测试模块CMake配置文件
```

## 4. 构建脚本详解

构建脚本位于`scripts/qmake/`目录下，包含以下主要脚本：

| 脚本名称 | 功能描述 | 使用场景 |
|---------|---------|---------|
| common.sh | 公共配置和函数 | 被其他脚本引用，定义全局变量和通用函数 |
| local.sh | 本地构建脚本 | 在开发机上构建Linux版本 |
| arm.sh | ARM交叉编译脚本 | 为ARM架构构建应用程序 |
| build_all.sh | 一键构建脚本 | 同时构建本地版本和ARM版本 |
| build_local.sh | 本地构建封装脚本 | 本地构建的另一种封装形式 |
| build_arm.sh | ARM构建封装脚本 | ARM构建的另一种封装形式 |
| flex_build.sh | 灵活构建脚本 | 支持自定义构建参数 |
| test_build.sh | 测试进程构建脚本 | 构建测试进程（业务逻辑模拟进程） |

### 4.1 核心构建脚本功能

#### common.sh
- 定义日志颜色和格式化输出函数
- 配置工具链路径和构建选项
- 提供清理构建目录、显示帮助信息等通用函数
- 设置项目根目录、输出目录等环境变量

#### local.sh & arm.sh
- `check`: 检查构建工具链是否已正确安装
- `configure`: 配置构建环境，生成Makefile
- `build`: 执行构建过程，生成可执行文件
- `clean`: 清理构建目录和中间文件
- `help`: 显示脚本使用帮助

#### build_all.sh
- 依次执行本地构建和ARM构建
- 自动处理构建过程中的错误和异常情况
- 调用test_build.sh构建测试进程

#### test_build.sh
- 构建测试进程（业务逻辑模拟进程）
- 使用CMake构建系统，支持同时构建本地Linux和ARM版本
- 自动检测交叉编译器是否存在
- 在build/test/目录下进行构建

## 5. 依赖管理

### 5.1 系统依赖

```bash
# 安装本地构建基本依赖
sudo apt-get update
sudo apt-get install build-essential cmake

# ARM交叉编译工具链获取方式
# 注意：ARM交叉编译工具链不是通过在线安装的，而是需要从芯片厂商获取适配好的工具链
# 不同芯片平台需要使用对应的专用工具链
# 工具链获取后，需要配置环境变量CROSS_COMPILE指向正确的工具链路径

# Qt5.12.8需要手动安装到/opt目录
# 注意：Qt安装路径必须与common.sh中的配置一致
```

### 5.2 项目内部依赖

- **界面UI模块**: 依赖Qt5库、业务接口模块
- **业务逻辑模块**: 依赖通信模块、数据定义模块
- **通信模块**: 依赖POSIX线程库、UNIX域套接字
- **测试模块**: 仅依赖标准C++库，无需额外安装依赖

## 6. 构建流程

### 6.1 完整构建流程

```bash
# 1. 一键构建所有版本（推荐）
./scripts/qmake/build_all.sh

# 2. 分步构建（适用于调试）
# 2.1 配置本地构建环境
./scripts/qmake/local.sh configure
# 2.2 执行本地构建
./scripts/qmake/local.sh build
# 2.3 配置ARM构建环境
./scripts/qmake/arm.sh configure
# 2.4 执行ARM构建
./scripts/qmake/arm.sh build
# 2.5 构建测试进程
./scripts/qmake/test_build.sh configure
./scripts/qmake/test_build.sh build
```

### 6.2 构建输出目录

构建完成后，生成的可执行文件位于项目根目录的`bin/`目录下：

| 可执行文件名称 | 架构 | 模块类型 |
|--------------|------|---------|
| LinuxChargerGUI | x86_64 | 本地GUI界面 |
| ArmChargerGUI | ARM | ARM GUI界面 |
| LinuxControlTest | x86_64 | 本地测试进程（业务逻辑模拟） |
| ArmControlTest | ARM | ARM测试进程（业务逻辑模拟） |

## 7. 关键配置点

### 7.1 工具链路径配置

在`common.sh`文件中，需要正确配置以下路径：

- Qt安装路径：`QT_PATH`
- ARM工具链路径：`ARM_TOOLCHAIN_PATH`
- 项目根目录：`PROJECT_ROOT`
- 输出目录：`OUTPUT_DIR`

### 7.2 编译选项配置

- 本地构建：通过`local.sh`中的`configure`函数设置
- ARM构建：通过`arm.sh`中的`configure`函数设置
- 测试进程构建：通过`test_build.sh`中的编译选项设置

## 8. 常见问题与解决方案

### 8.1 测试进程可执行文件被误删除

**问题描述**：构建完成后，`bin/`目录中的`LinuxControlTest`文件消失。

**解决方案**：已修复构建脚本中的清理逻辑，具体修改如下：

1. 在`build_all.sh`中，删除了可能影响`bin/`目录的`make clean`命令
2. 在`test_build.sh`的`clean_build`函数中，修改了文件清理逻辑，仅删除中间文件而保留可执行文件
3. 修复了`test_build.sh`中的CMakeLists.txt路径引用问题，将路径从`$BUILD_DIR/CMakeLists.txt`更新为`$PROJECT_ROOT/scripts/cmake/test/CMakeLists.txt`
4. 修改了可执行文件检查逻辑，将路径从`$PROJECT_ROOT/scripts/bin/$TARGET_FILE`改为`$PROJECT_ROOT/bin/$TARGET_FILE`，删除了复制文件逻辑

**修复代码**：
```bash
# build_all.sh中的修改
# 原代码
cd "$PROJECT_ROOT/test" && make clean > /dev/null 2>&1

# 修改后
cd "$PROJECT_ROOT/test"
# 注释掉make clean，改为手动删除中间文件，避免影响bin目录
rm -f Makefile *.o

# test_build.sh中的修改
# 原代码
make distclean > /dev/null 2>&1
rm -f Makefile *.o LinuxControlTest ArmControlTest

# 修改后
# 注释掉make distclean，避免误删bin目录中的可执行文件
rm -f Makefile *.o  # 只删除中间文件，保留可执行文件

# 检查CMakeLists.txt文件路径修改
# 原代码
if [ ! -f "$BUILD_DIR/CMakeLists.txt" ]; then
    echo "错误：CMakeLists.txt文件不存在！"
    exit 1
fi

# 修改后
if [ ! -f "$PROJECT_ROOT/scripts/cmake/test/CMakeLists.txt" ]; then
    echo "错误：CMakeLists.txt文件不存在！"
    exit 1
fi

# 可执行文件检查路径修改
# 原代码
if [ -f "$PROJECT_ROOT/scripts/bin/$TARGET_FILE" ]; then
    echo "[成功] $TARGET_FILE 构建成功！"
    # 复制到项目根目录bin目录
    cp "$PROJECT_ROOT/scripts/bin/$TARGET_FILE" "$PROJECT_ROOT/bin/"
else
    echo "[失败] $TARGET_FILE 构建失败！"
    # ARM构建时检查交叉编译器
    if [ "$BUILD_TYPE" = "arm" ]; then
        check_cross_compiler
    fi
    exit 1
fi

# 修改后
if [ -f "$PROJECT_ROOT/bin/$TARGET_FILE" ]; then
    echo "[成功] $TARGET_FILE 构建成功！"
else
    echo "[失败] $TARGET_FILE 构建失败！"
    # ARM构建时检查交叉编译器
    if [ "$BUILD_TYPE" = "arm" ]; then
        check_cross_compiler
    fi
    exit 1
fi
```

### 8.2 ARM交叉编译器未找到

**问题描述**：执行ARM构建时，提示找不到aarch64-linux-gnu-g++编译器。

**解决方案**：
1. 安装ARM交叉编译工具链：`sudo apt-get install gcc-aarch64-linux-gnu g++-aarch64-linux-gnu`
2. 或根据实际使用的交叉编译器，修改相关脚本中的编译器路径

### 8.3 Qt版本不兼容

**问题描述**：构建或运行时出现Qt版本不兼容错误。

**解决方案**：确保使用Qt5.12.8版本，并且开发板上的Qt运行时库版本与编译环境中的版本一致。

### 8.4 UI头文件缺失

**问题描述**：编译时提示找不到ui_*.h文件。

**解决方案**：删除构建目录中的中间文件，重新构建：`make clean && make`，系统会自动重新生成UI头文件。

## 9. 测试与验证

### 9.1 自验证流程

根据项目规则要求，功能编码和验证完成后，应执行以下步骤进行自验证：

1. 运行构建脚本，确保所有模块编译通过
2. 启动测试进程：`./bin/LinuxControlTest`（本地Linux版本）或 `./bin/ArmControlTest`（ARM版本）
3. 启动GUI进程：`./bin/LinuxChargerGUI`（本地Linux版本）或 `./bin/ArmChargerGUI`（ARM版本）
4. 观察界面是否能正确显示测试进程发送的状态变化
5. 验证成功后，及时使用git提交保存修改

### 9.2 构建验证命令

```bash
# 检查构建产物是否存在
ls -la bin/

# 验证可执行文件格式
file bin/LinuxChargerGUI
file bin/ArmChargerGUI
file bin/LinuxControlTest
file bin/ArmControlTest
```

## 10. 注意事项与最佳实践

1. **构建前准备**
   - 首次构建前，确保已正确安装所有依赖
   - 检查并更新`common.sh`中的路径配置
   - 运行`configure`命令配置构建环境

2. **构建过程**
   - 优先使用`build_all.sh`一键构建
   - 遇到问题时，使用分步构建进行调试
   - 构建完成后，检查`bin/`目录确保所有可执行文件正确生成

3. **代码管理**
   - 每次功能修改后，执行完整构建以确保兼容性
   - 构建成功后，及时提交代码并更新相关文档
   - 遵循项目规则，不将临时生成的代码或编译中间文件提交到代码仓库

4. **问题排查**
   - 遇到构建错误时，检查错误信息并定位问题
   - 优先排查当前工作区的修改
   - 根据错误类型，检查工具链配置、依赖安装或代码语法问题

## 11. 附录：环境变量配置

以下环境变量对构建过程有重要影响：

| 环境变量 | 说明 | 默认值 |
|---------|------|-------|
| CROSS_COMPILE | ARM编译器前缀 | aarch64-linux-gnu- |
| QT_PATH | Qt安装路径 | /opt/Qt5.12.8/5.12.8/gcc_64 |
| PROJECT_ROOT | 项目根目录 | 脚本所在目录的父目录 |
| OUTPUT_DIR | 输出目录 | $PROJECT_ROOT/bin |

通过合理配置这些环境变量，可以在不同开发环境中灵活调整构建参数。