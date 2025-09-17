# 构建脚本使用说明

本目录包含项目的构建脚本，分为本地构建和ARM交叉编译两种模式。

## 目录结构
```
scripts/qmake/
├── common.sh         # 公共配置和函数
├── local.sh          # 本地构建脚本
├── arm.sh            # ARM交叉编译脚本
├── build_all.sh      # 一键构建脚本
├── test_build.sh     # 测试进程构建脚本
└── README.md         # 本说明文件
```

## 脚本说明

### common.sh
包含公共的配置和函数，被其他构建脚本引用。定义了日志颜色、工具链路径和通用函数（如清理构建目录、显示帮助信息等）。

### local.sh
本地构建脚本，用于在开发机上构建应用程序。

**用法:**
```bash
# 检查本地构建工具链
./scripts/qmake/local.sh check

# 配置本地构建环境
./scripts/qmake/local.sh configure

# 执行本地构建
./scripts/qmake/local.sh build

# 清理本地构建目录
./scripts/qmake/local.sh clean

# 显示帮助信息
./scripts/qmake/local.sh help
```

### arm.sh
ARM交叉编译脚本，用于为ARM架构构建应用程序。

**用法:**
```bash
# 检查ARM交叉编译工具链
./scripts/qmake/arm.sh check

# 配置ARM构建环境
./scripts/qmake/arm.sh configure

# 执行ARM构建
./scripts/qmake/arm.sh build

# 清理ARM构建目录
./scripts/qmake/arm.sh clean

# 显示帮助信息
./scripts/qmake/arm.sh help
```

### build_all.sh
一键构建脚本，同时构建本地版本和ARM版本。

**用法:**
```bash
# 一键构建所有版本
./scripts/qmake/build_all.sh
```

## 构建产物
构建完成后，可执行文件将位于项目根目录的以下目录：
- 本地构建: `bin/LinuxChargerGUI`
- ARM构建: `bin/ArmChargerGUI`
- 测试进程: 
  - 本地版本: `bin/LinuxControlTest`
  - ARM版本: `bin/ArmControlTest`

## 自动构建流程
推荐使用脚本自动构建：

```bash
# 本地构建完整流程
./scripts/qmake/local.sh configure
./scripts/qmake/local.sh build

# ARM交叉编译完整流程
./scripts/qmake/arm.sh configure
./scripts/qmake/arm.sh build

# 一键构建（先ARM后本地）
./scripts/qmake/build_all.sh

# 构建测试进程
# 测试进程由build_all.sh自动构建，无需手动执行
```

## 工具链要求

### 本地构建
- GCC编译器 (建议GCC 9+)
- Qt5.12.8开发环境 (已配置路径: `/opt/Qt5.12.8/5.12.8/gcc_64`)

### ARM交叉编译
- aarch64-nuvoton-linux-gnu交叉编译器 或 aarch64-linux-gnu-g++交叉编译器
- ARM版本Qt5库 (位于SDK中)
- 相关工具链组件

### 测试进程构建
测试进程构建脚本(test_build.sh)会自动：
- 使用CMake进行构建，支持本地构建和ARM交叉编译
- 自动检测编译器前缀和环境设置
- 根据构建类型选择合适的编译选项
- 由build_all.sh自动调用，无需手动执行

**用法:**
```bash
# 检查测试进程构建环境
./scripts/qmake/test_build.sh check

# 配置测试进程构建环境
./scripts/qmake/test_build.sh configure

# 执行测试进程构建
./scripts/qmake/test_build.sh build

# 清理测试进程构建目录
./scripts/qmake/test_build.sh clean

# 显示帮助信息
./scripts/qmake/test_build.sh help
```

## 安装依赖

```bash
# 安装本地构建依赖
sudo apt-get update
sudo apt-get install build-essential

# 安装ARM交叉编译工具链
sudo apt-get install gcc-aarch64-linux-gnu g++-aarch64-linux-gnu

# 注意：Qt5.12.8需要手动安装到/opt目录

# 测试进程依赖
# 测试进程仅依赖标准C++库，无需额外安装依赖
```
1. 确保已安装所需的构建工具和依赖项。
2. 根据实际环境修改`common.sh`中的路径配置（如Qt路径、SDK路径等）。
3. 首次使用前请先运行`configure`命令配置构建环境。

## 常见问题

1. **交叉编译时找不到工具链**
   确保已安装ARM交叉编译工具链，并且工具链路径已添加到环境变量中。测试进程构建脚本会自动检测编译器是否存在。

2. **Qt版本不兼容**
   确保开发板上的Qt版本与编译环境中的Qt版本兼容。建议使用Qt5。

3. **运行时库问题**
   交叉编译的应用程序需要在开发板上有相应的Qt运行时库支持。

4. **Makefile不在根目录**
   本项目的Makefile已移至`build/local`和`build/arm`目录下，请进入相应目录执行make命令。

5. **UI头文件缺失**
   如果删除了ui_*.h文件，只需执行`make clean && make`即可自动重新生成。