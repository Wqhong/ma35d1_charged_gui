# ARM环境运行指南

本指南将帮助您在ARM环境上简单地运行充电桩GUI程序和测试进程，无需复杂的流程。

## 一、在ARM设备上运行的基本要求

1. 支持arm64架构的ARM设备（如新唐MA35D1处理器）
2. 已安装Qt5运行时库
3. 有图形显示界面或支持framebuffer

## 二、获取ARM可执行文件

您有两种方式获取ARM可执行文件：

### 方法1：直接使用已编译好的文件
如果您已经有编译好的ARM可执行文件，可以直接使用：
- GUI程序：`bin/ArmChargerGUI`
- 测试进程：`bin/ArmControlTest`

### 方法2：自己编译ARM版本

```bash
# 安装ARM交叉编译依赖
sudo apt-get install gcc-aarch64-linux-gnu g++-aarch64-linux-gnu

# 一键编译所有版本（包括ARM版本）
./scripts/build.sh --all
# 或者单独编译ARM GUI版本
./scripts/build.sh --arm-gui
# 或者单独编译ARM测试进程
./scripts/build.sh --arm-test

# 注意：build.sh脚本实际上调用cmake/build_all.sh来完成构建
```

编译完成后：
- ARM GUI程序将位于`bin/ArmChargerGUI`
- Linux本地GUI程序将位于`bin/LinuxChargerGUI`
- Linux本地测试进程将位于`bin/LinuxControlTest`
- ARM测试进程将位于`bin/ArmControlTest`

## 三、在ARM设备上运行程序

### 步骤1：将可执行文件传输到ARM设备

使用scp、USB或其他方式将以下文件传输到您的ARM设备上：
- GUI程序：`bin/ArmChargerGUI`
- 测试进程：`bin/ArmControlTest`

### 步骤2：在ARM设备上运行程序

#### 运行GUI程序
在ARM设备的终端中执行以下命令：

```bash
# 添加执行权限
chmod +x ArmChargerGUI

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

# 启动测试进程（模拟业务逻辑）
./ArmControlTest
```

## 四、在ARM环境上的简化流程

与我们在模拟环境中需要设置offscreen平台插件和自动截图不同，在真实的ARM设备上运行要简单得多，因为：

1. 真实的ARM设备通常有图形显示界面或framebuffer支持
2. 不需要额外的截图或图像查看步骤
3. 程序可以直接在设备上显示UI界面
4. 系统针对MA35D1平台做了性能优化，包括CPU负载监控和帧率自适应调整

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
2. 检查UNIX域套接字文件是否存在（通常在/tmp目录下）
3. 查看系统日志中是否有相关错误信息

## 六、测试模式运行

程序默认会自动连接业务逻辑进程，如果您想在没有业务逻辑进程的情况下测试UI，可以使用测试模式：

```bash
# 以测试模式运行，使用内置的测试数据
./ArmChargerGUI --test-mode
```

## 七、MA35D1平台特定功能

项目在MA35D1平台上实现了以下特定功能：

### 7.1 混合通信架构

系统采用UDS+轻量共享内存的混合通信架构：
- **UDS通信**：用于发送控制命令和重要通知
- **共享内存通信**：用于传输实时状态数据，提供高性能数据共享

### 7.2 硬件监控

系统会监控MA35D1平台的硬件状态：
- CPU温度监控，高温时会自动调整帧率
- CPU负载监控，高负载时会自动降低帧率

### 7.3 硬件看门狗

系统集成了硬件看门狗功能，用于监控关键进程，确保系统稳定性。

### 7.4 性能优化

系统针对MA35D1平台做了多项性能优化：
- 帧率自适应调整（根据温度和负载）
- 资源受限环境下的数据传输优化
- 系统资源配置（如CPU亲和性设置）

## 七、总结

在真实的ARM环境上运行充电桩GUI程序非常简单，只需：
1. 获取ARM可执行文件
2. 将文件传输到ARM设备
3. 添加执行权限并运行

与模拟环境不同，您不需要复杂的offscreen设置或自动截图流程，程序可以直接在ARM设备上显示完整的界面。