# ARM环境运行指南

## 1. 文档说明

本文档是 [Arm Charger GUI 项目文档汇总](../project_summary.md) 的部署指南文档，提供在ARM设备上运行充电桩GUI程序和测试进程的详细步骤和注意事项。

## 2. 概述

本指南将帮助您在ARM环境上简单地运行充电桩GUI程序和测试进程，无需复杂的流程。

## 一、在ARM设备上运行的基本要求

1. ARM架构设备（支持arm64架构）
2. 已安装Qt5运行时库
3. 有图形显示界面或支持framebuffer

## 二、获取ARM可执行文件

您有两种方式获取ARM可执行文件：

### 方法1：直接使用已编译好的文件
如果您已经有编译好的ARM可执行文件，可以直接使用：
- GUI程序：`bin/ArmChargerGUI`
- 测试进程：`bin/ArmControlTest`

### 方法2：自己编译ARM版本
# 安装ARM交叉编译依赖
由新塘官方提供的工具链，进行安装 aarch64-nuvoton-linux-gnu_sdk-buildroot_installer，安装之后的路径是 /opt/aarch64-nuvoton-linux-gnu_sdk-buildroot/bin

```bash
# 推荐使用CMake构建ARM版本
项目现在推荐使用CMake构建系统来编译ARM版本，命令如下：

```bash
# 一键构建ARM GUI版本
./scripts/build.sh --arm-gui

# 或者使用CMake子目录下的构建脚本
./scripts/cmake/build_all.sh --arm-gui
```

# 注意事项
- 测试进程由构建脚本自动构建，无需手动执行
- CMake构建系统会自动将图标和资源文件打包到可执行文件中
- 如需自定义交叉编译工具链路径，可通过SDK_PATH环境变量设置
```

编译完成后：
- ARM GUI程序将位于`bin/ArmChargerGUI`
- Linux本地GUI程序将位于`bin/LinuxChargerGUI`
- Linux本地测试进程将位于`bin/LinuxControlTest`
- ARM测试进程将位于`bin/ArmControlTest`

## 三、在ARM设备上运行程序

### 步骤1：将可执行文件和依赖库传输到ARM设备

使用scp、USB或其他方式将以下文件传输到您的ARM设备上：
- GUI程序：`bin/ArmChargerGUI`
- 测试进程：`bin/ArmControlTest`
- 依赖库目录：`bin/dlib/` (包含所有Qt和系统依赖库)

### 步骤2：在ARM设备上运行程序

#### 运行GUI程序
在ARM设备的终端中执行以下命令：

```bash
# 添加执行权限
chmod +x ArmChargerGUI

# 设置依赖库路径（确保程序能找到Qt等依赖库）
export LD_LIBRARY_PATH=./dlib:${LD_LIBRARY_PATH}

# 直接运行程序（需要图形界面）
./ArmChargerGUI

# 或者在无图形界面但有framebuffer的环境中运行
./ArmChargerGUI -platform linuxfb
```

#### 运行测试进程
在ARM设备的终端中执行以下命令：

```bash
# 添加执行权限
chmod +x ArmControlTest

# 设置依赖库路径（确保测试进程能找到所需依赖库）
export LD_LIBRARY_PATH=./dlib:${LD_LIBRARY_PATH}

# 启动测试进程（模拟业务逻辑）
./ArmControlTest
```

## 四、在ARM环境上的简化流程

与我们在模拟环境中需要设置offscreen平台插件和自动截图不同，在真实的ARM设备上运行要简单得多，因为：

1. 真实的ARM设备通常有图形显示界面或framebuffer支持
2. 不需要额外的截图或图像查看步骤
3. 程序可以直接在设备上显示UI界面

### 完整测试流程

1. 在一个终端中启动GUI程序：
```bash
./ArmChargerGUI -platform linuxfb
```

2. 在另一个终端中启动测试进程：
```bash
./ArmControlTest
```

3. 观察GUI界面是否能够正确响应测试进程发送的状态变化

测试进程会模拟充电状态变化，包括待机、启动中、充电中、已充满和维护模式，用于验证GUI程序的状态管理和显示功能。

## 五、常见问题及解决方案

### 1. Qt库找不到

如果运行时提示缺少Qt库，请安装Qt5运行时：

```bash
# 在ARM设备上安装Qt5运行时
sudo apt-get install libqt5widgets5 libqt5gui5 libqt5core5a
```

### 2. 无法显示中文

如果界面中的中文显示不正常，可能需要安装中文字体：

```bash
# 安装中文字体
sudo apt-get install fonts-wqy-microhei
```

### 3. 权限问题

如果无法执行程序，请确保有正确的权限：

```bash
chmod +x ArmChargerGUI_ARM
```

### 4. 显示问题

如果在某些ARM设备上显示异常，可以尝试不同的显示平台：

```bash
# 使用linuxfb平台
./ArmChargerGUI_ARM -platform linuxfb

# 使用eglfs平台（适用于有GPU加速的设备）
./ArmChargerGUI_ARM -platform eglfs
```

### 5. 测试进程相关问题

如果测试进程无法正常工作：

```bash
# 检查是否有执行权限
ls -l ArmControlTest

# 检查依赖项
ldd ArmControlTest

# 查看运行日志
./ArmControlTest > test.log 2>&1
cat test.log
```

### 6. 通信问题

如果GUI程序无法接收测试进程发送的状态更新：

1. 确认两个进程都在运行
2. 检查UNIX域套接字文件是否存在：
   - GUI程序使用的套接字路径：`/tmp/charger_status_socket`
   - MA35通信模块使用的套接字路径：`/tmp/ma35d1_charger_socket`
   - 确保/tmp目录有正确的读写权限
3. 查看系统日志中是否有相关错误信息

**重要注意事项**：
- 程序依赖于`/tmp`目录下创建套接字文件，确保该目录存在且具有读写权限
- 如果在某些安全加固的系统上`/tmp`目录权限受限，可能需要修改代码中定义的套接字路径并重新编译

## 六、测试模式运行

程序默认会自动连接业务逻辑进程，如果您想在没有业务逻辑进程的情况下测试UI，可以使用测试模式：

```bash
# 以测试模式运行，使用内置的测试数据
./ArmChargerGUI_ARM --test-mode
```

### 7. 图标和资源打包

本项目中的图标和字体资源通过Qt的资源系统(.qrc文件)打包，在正常构建过程中会被编译进可执行文件中。主要资源包括：
- 充电枪状态图标（未使用、已连接等）
- 车辆充电状态图标
- 中文字体（wqy-microhei.ttf）用于确保中文正常显示

#### 7.1 资源打包机制
- 资源文件定义在`src/resources/resources.qrc`中，包括图标和字体文件
- 项目的`.pro`文件中已配置RESOURCES选项，确保资源被自动打包
- 交叉编译过程中，Qt会自动将这些资源编译并嵌入到可执行文件中

#### 7.2 资源打包问题排查
如遇到ARM设备上图标显示问题，可以使用项目提供的辅助脚本进行排查和解决：

```bash
# 检查资源配置是否正确
./scripts/arm_resource_helper.sh check

# 手动打包资源并传输到ARM设备
./scripts/arm_resource_helper.sh transfer
```

#### 7.3 手动资源传输步骤
当自动打包不生效时，可以使用以下步骤手动传输资源：

1. 在开发主机上运行辅助脚本：`./scripts/arm_resource_helper.sh transfer`
2. 输入ARM设备的IP地址、用户名和目标路径
3. 脚本会自动打包资源文件并传输到ARM设备
4. 在ARM设备上，先运行`./resource_config.sh`设置环境变量，再启动应用

**注意事项：**
- 构建脚本已移除占位文件生成逻辑，确保构建完整性
- 如遇到资源加载问题，可使用辅助脚本进行排查和手动传输
- 如需自定义图标，可修改`src/resources/images`目录下的图标文件，并重新构建项目

## 七、总结

在真实的ARM环境上运行充电桩GUI程序非常简单，只需：
1. 获取ARM可执行文件
2. 将文件传输到ARM设备
3. 添加执行权限并运行

与模拟环境不同，您不需要复杂的offscreen设置或自动截图流程，程序可以直接在ARM设备上显示完整的界面。

**关键注意事项**：
- 确保设备上的`/tmp`目录有正确的读写权限
- 程序依赖Qt5运行时库，请确保已安装
- 图标和字体资源已通过Qt资源系统打包到可执行文件中，无需额外处理