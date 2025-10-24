# Linux环境运行指南

本指南将帮助您在Linux环境上运行充电桩GUI程序和测试进程，包括x86_64架构和ARM架构设备的运行说明。

## 一、在Linux x86_64环境上运行的基本要求

1. 支持x86_64架构的Linux系统
2. 已安装Qt5.12.8运行时库
3. 有图形显示界面

## 二、在ARM设备上运行的基本要求

1. 支持ARM架构（如MA35D1）的Linux系统
2. 已安装Qt5.12.8运行时库
3. 有图形显示界面或支持命令行运行

## 三、获取可执行文件

您有两种方式获取可执行文件：

### 方法1：直接使用已编译好的文件

#### x86_64架构版本
如果您已经有编译好的x86_64可执行文件，可以直接使用：
- GUI程序：`bin/LinuxChargerGUI`
- 测试进程：`bin/LinuxControlTest`

#### ARM架构版本
如果您需要在ARM设备上运行，使用以下文件：
- GUI程序：`bin/ArmChargerGUI`
- 测试进程：`bin/ArmControlTest`

### 方法2：自己编译所需版本

```bash
# 安装Linux构建依赖
sudo apt-get install build-essential cmake

# 一键编译所有版本
./scripts/build.sh --all
# 构建Linux GUI版本和单元测试
./scripts/build.sh --linux
# 构建Linux GUI版本（GUI必须构建，测试进程仅在不存在时构建）
./scripts/build.sh --linux-gui
# 单独编译Linux测试进程
./scripts/build.sh --linux-test
# 单独编译ARM GUI版本
./scripts/build.sh --arm-gui
```

编译完成后：
- x86_64版本GUI程序：`bin/LinuxChargerGUI`
- x86_64版本测试进程：`bin/LinuxControlTest`
- ARM版本GUI程序：`bin/ArmChargerGUI`
- ARM版本测试进程：`bin/ArmControlTest`
- 单元测试可执行文件也将位于`bin/`目录下

## 四、在Linux x86_64环境上运行程序

### 步骤1：确保可执行文件在本地系统中

在项目根目录中，编译后的可执行文件将位于：
- GUI程序：`bin/LinuxChargerGUI`
- 测试进程：`bin/LinuxControlTest`

## 五、在ARM设备上运行程序

### 步骤1：将可执行文件传输到ARM设备

首先，将ARM版本的可执行文件传输到ARM设备上：

```bash
# 使用scp将文件传输到ARM设备
scp bin/ArmChargerGUI user@arm-device-ip:/path/to/destination/
scp bin/ArmControlTest user@arm-device-ip:/path/to/destination/
```

### 步骤2：在ARM设备上运行程序的特殊考虑

ARM设备可能有特殊的显示要求和性能考量，以下是在ARM设备上运行的特定说明：

### 步骤2：在Linux x86_64环境上运行程序

#### 运行GUI程序
在Linux终端中执行以下命令：

```bash
# 添加执行权限（如果需要）
chmod +x bin/LinuxChargerGUI

# 直接运行程序
./bin/LinuxChargerGUI
```

#### 运行测试进程
在Linux终端中执行以下命令：

```bash
# 添加执行权限（如果需要）
chmod +x bin/LinuxControlTest

# 启动测试进程（模拟业务逻辑）
./bin/LinuxControlTest
```

### 步骤3：在ARM设备上运行程序

#### 运行GUI程序（ARM设备）
登录到ARM设备后，执行以下命令：

```bash
# 添加执行权限（如果需要）
chmod +x ArmChargerGUI

# 基本运行方式
./ArmChargerGUI

# 在某些ARM设备上可能需要指定显示平台
# 使用linuxfb平台
./ArmChargerGUI -platform linuxfb

# 使用eglfs平台（适用于有GPU加速的设备）
./ArmChargerGUI -platform eglfs
```

#### 运行测试进程（ARM设备）
登录到ARM设备后，执行以下命令：

```bash
# 添加执行权限（如果需要）
chmod +x ArmControlTest

# 启动测试进程（模拟业务逻辑）
./ArmControlTest
```

## 六、测试流程

### 在x86_64环境上的测试流程
根据测试框架要求，请严格按照以下顺序运行程序：

1. **首先启动测试进程**：在一个终端中执行
```bash
./bin/LinuxControlTest
```

2. **然后启动GUI程序**：在另一个终端中执行
```bash
./bin/LinuxChargerGUI
```

3. 观察GUI界面是否能够正确响应测试进程发送的状态变化

### 在ARM设备上的测试流程

1. **首先启动测试进程**：在一个终端中执行
```bash
./ArmControlTest
```

2. **然后启动GUI程序**：在另一个终端中执行
```bash
./ArmChargerGUI
```

3. 观察GUI界面是否能够正确响应测试进程发送的状态变化

测试进程会模拟充电状态变化，包括待机、启动中、充电中、已充满和维护模式，用于验证GUI程序的状态管理和显示功能。

### 重要说明

- 必须先启动测试进程，再启动GUI进程，否则可能导致连接失败
- 测试进程收到SIGHUP信号会重新初始化并重新连接界面进程
- GUI进程的日志记录在/tmp/charger_gui.log中，可用于问题分析
- 使用Ctrl+C可以优雅退出程序
- 在ARM设备上，可能需要根据设备性能调整GUI渲染参数

## 七、常见问题及解决方案

### 1. Qt库找不到

在x86_64系统上：
```bash
# 安装Qt5运行时
sudo apt-get install libqt5widgets5 libqt5gui5 libqt5core5a
```

在ARM设备上：
```bash
# 安装Qt5运行时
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
# 对于x86_64版本
chmod +x bin/LinuxChargerGUI
chmod +x bin/LinuxControlTest

# 对于ARM版本
chmod +x ArmChargerGUI
chmod +x ArmControlTest
```

### 4. 显示问题（ARM设备特有）

如果在ARM设备上显示异常，可以尝试不同的显示平台：

```bash
# 使用linuxfb平台
./ArmChargerGUI -platform linuxfb

# 使用eglfs平台（适用于有GPU加速的设备）
./ArmChargerGUI -platform eglfs
```

### 5. 测试进程相关问题

如果测试进程无法正常工作：

```bash
# 检查是否有执行权限
ls -l bin/LinuxControlTest  # 对于x86_64版本
ls -l ArmControlTest       # 对于ARM版本

# 检查依赖项
ldd bin/LinuxControlTest   # 对于x86_64版本
ldd ArmControlTest        # 对于ARM版本

# 查看运行日志
./bin/LinuxControlTest > test.log 2>&1  # 对于x86_64版本
./ArmControlTest > test.log 2>&1       # 对于ARM版本
cat test.log
```

### 6. 通信问题

如果GUI程序无法接收测试进程发送的状态更新：

1. 确认两个进程都在运行
2. 检查UNIX域套接字文件是否存在（通常在/tmp目录下）
3. 查看系统日志中是否有相关错误信息

## 八、测试模式运行

程序默认会自动连接业务逻辑进程，如果您想在没有业务逻辑进程的情况下测试UI，可以使用测试模式：

```bash
# 对于x86_64版本
./bin/LinuxChargerGUI --test-mode

# 对于ARM版本
./ArmChargerGUI --test-mode
```

## 九、ARM平台特定功能

在ARM设备（如MA35D1）上，系统实现了以下特定功能：

### 9.1 硬件监控

系统会监控ARM平台的硬件状态：
- CPU温度监控，高温时会自动调整帧率
- CPU负载监控，高负载时会自动降低帧率

### 9.2 硬件看门狗

系统集成了硬件看门狗功能，用于监控关键进程，确保系统稳定性。

### 9.3 性能优化

系统针对ARM平台做了多项性能优化：
- 帧率自适应调整（根据温度和负载）
- 资源受限环境下的数据传输优化
- 系统资源配置（如CPU亲和性设置）

## 十、总结

### 在x86_64环境上运行
1. 获取x86_64可执行文件
2. 确保有执行权限
3. 按照测试流程运行程序

### 在ARM设备上运行
1. 获取ARM可执行文件
2. 将文件传输到ARM设备
3. 确保有执行权限
4. 根据ARM设备特性选择合适的显示平台
5. 按照测试流程运行程序

通信模块功能在x86_64和ARM架构上基本相同，确保了跨平台的一致性和可靠性。
3. 添加执行权限并运行

与模拟环境不同，您不需要复杂的offscreen设置或自动截图流程，程序可以直接在ARM设备上显示完整的界面。