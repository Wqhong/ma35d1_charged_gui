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

## 手动配置

如果需要手动配置构建方式，可以使用以下命令：

```bash
# 本地构建
qmake BUILD_TYPE=local
make clean && make

# ARM交叉编译
qmake BUILD_TYPE=arm
make clean && make
```

## 构建输出路径

- 本地构建: 可执行文件位于项目根目录
- ARM交叉编译: 可执行文件位于`/root/arm-gui-demo/bin/arm`目录

## 工具链要求

### 本地构建
- GCC编译器
- Qt开发环境

### ARM交叉编译
- arm-linux-gnueabi-gcc交叉编译器
- 相关工具链组件

## 安装依赖

```bash
# 安装本地构建依赖
sudo apt-get install build-essential qt5-default

# 安装ARM交叉编译依赖
sudo apt-get install gcc-arm-linux-gnueabi g++-arm-linux-gnueabi
```

## 常见问题

1. **交叉编译时找不到工具链**
   确保已安装ARM交叉编译工具链，并且工具链路径已添加到环境变量中。

2. **Qt版本不兼容**
   确保开发板上的Qt版本与编译环境中的Qt版本兼容。

3. **运行时库问题**
   交叉编译的应用程序需要在开发板上有相应的Qt运行时库支持。