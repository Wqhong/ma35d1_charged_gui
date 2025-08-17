# 构建指南

本项目支持两种构建方式：本地WSL构建和ARM交叉编译。

## 构建方式切换

使用`build_helper.sh`脚本可以轻松切换构建方式：

```bash
# 切换到本地构建
./build_helper.sh local

# 切换到ARM交叉编译
./build_helper.sh arm

# 检查当前工具链状态
./build_helper.sh check

# 显示帮助信息
./build_helper.sh help
```

切换构建方式后，脚本会自动在`build/local`或`build/arm`目录下生成Makefile。

## 手动配置

如果需要手动配置构建方式，可以使用以下命令：

```bash
# 本地构建
mkdir -p build/local
qmake BUILD_TYPE=local -o build/local/Makefile
cd build/local
make clean && make

# ARM交叉编译
mkdir -p build/arm
qmake BUILD_TYPE=arm -o build/arm/Makefile
cd build/arm
make clean && make
```

## 构建输出路径

- 本地构建: 可执行文件位于`bin/local`目录
- ARM交叉编译: 可执行文件位于`bin/arm`目录

所有中间文件位于`build/intermediate`目录下的对应架构子目录中。

## 工具链要求

### 本地构建
- GCC编译器 (建议GCC 11+)
- Qt6开发环境

### ARM交叉编译
- aarch64-linux-gnu-gcc交叉编译器
- Qt6交叉编译库
- 相关工具链组件

## 安装依赖

```bash
# 安装本地构建依赖
sudo apt-get update
sudo apt-get install build-essential qt6-base-dev qt6-tools-dev qt6-tools-dev-tools

# 安装ARM交叉编译依赖
sudo apt-get install gcc-aarch64-linux-gnu g++-aarch64-linux-gnu

# 安装Qt6交叉编译库 (可选)
sudo apt-get install qt6-base-dev:arm64
```

## 常见问题

1. **交叉编译时找不到工具链**
   确保已安装ARM交叉编译工具链，并且工具链路径已添加到环境变量中。

2. **Qt版本不兼容**
   确保开发板上的Qt版本与编译环境中的Qt版本兼容。建议使用Qt6。

3. **运行时库问题**
   交叉编译的应用程序需要在开发板上有相应的Qt运行时库支持。

4. **Makefile不在根目录**
   本项目的Makefile已移至`build/local`和`build/arm`目录下，请进入相应目录执行make命令。

5. **UI头文件缺失**
   如果删除了ui_*.h文件，只需执行`make clean && make`即可自动重新生成。