# ARM GUI 依赖库拷贝指南

本文档介绍了ARM版GUI应用程序依赖的动态库以及如何使用提供的脚本进行库文件的拷贝。

## 依赖库分析

通过分析项目的构建脚本和SDK路径，我们确定ARM版GUI应用程序主要依赖以下几类库：

### 1. Qt5 核心库

- `libQt5Widgets.so.5.12.8` - Qt窗口部件库
- `libQt5Gui.so.5.12.8` - Qt图形库
- `libQt5Core.so.5.12.8` - Qt核心功能库
- `libQt5Network.so.5.12.8` - Qt网络功能库
- `libQt5DBus.so.5.12.8` - Qt D-Bus通信库
- `libQt5Xml.so.5.12.8` - Qt XML处理库
- `libQt5PrintSupport.so.5.12.8` - Qt打印支持库
- `libQt5Sql.so.5.12.8` - Qt数据库支持库
- `libQt5Concurrent.so.5.12.8` - Qt并发编程库
- `libQt5OpenGL.so.5.12.8` - Qt OpenGL支持库

### 2. 系统基础库

- `libgcc_s.so` - GCC运行时库
- `libc-2.32.so` - C标准库
- `libm-2.32.so` - 数学库
- `libpthread-2.32.so` - POSIX线程库

### 3. 未找到但可能需要的库

- `libstdc++.so.6` - C++标准库（通常在目标ARM设备上预装）

## 提供的脚本

本目录下提供了两个脚本用于拷贝依赖库：

### 1. `copy_arm_libs.sh`

原始版本的脚本，尝试使用查找功能自动定位库文件。

### 2. `copy_arm_libs_direct.sh` (推荐)

直接指定库文件路径和名称的脚本，更可靠。已成功拷贝所有Qt库和主要系统库。

## 使用方法

1. 确保您的ARM工具链路径正确设置（默认为`/opt/aarch64-nuvoton-linux-gnu_sdk-buildroot`）

2. 为脚本添加执行权限（如果尚未添加）：
   ```bash
   chmod +x scripts/copy_arm_libs_direct.sh
   ```

3. 运行脚本：
   ```bash
   ./scripts/copy_arm_libs_direct.sh
   ```

4. 所有依赖库将被拷贝到项目的`bin`目录中，**作为实际文件而不是符号链接**

## 在目标ARM设备上运行

在目标ARM设备上，您可能需要设置`LD_LIBRARY_PATH`环境变量，以确保应用程序能够找到这些库：

```bash
export LD_LIBRARY_PATH=/path/to/bin:${LD_LIBRARY_PATH}
./bin/your_application
```

## 注意事项

1. 如果脚本无法找到某个特定的库，可能需要手动检查SDK路径或在目标设备上安装缺失的库

2. 不同版本的SDK可能有不同的库路径结构，如有必要，请修改脚本中的路径设置

3. 如果应用程序在运行时仍然报告缺失某些库，可以使用`ldd`工具（ARM版本）进一步分析依赖关系