# LogManager - 轻量级日志模块

## 概述

LogManager 是一个为新唐MA35D1芯片Linux开发设计的轻量级、线程安全的日志系统。它支持在Qt环境和非Qt环境下运行，并提供灵活的日志级别控制、日志输出目标配置等功能。

## 特性

- **轻量级设计**：适合资源受限的嵌入式系统
- **线程安全**：多线程环境下安全使用
- **跨环境支持**：同时支持Qt环境和纯C++环境
- **多级日志**：支持DEBUG、INFO、WARNING、ERROR、FATAL五个日志级别
- **多输出目标**：支持控制台输出和文件输出
- **文件滚动**：支持按大小和日期进行日志文件滚动
- **格式化输出**：支持类似printf的格式化字符串
- **单例模式**：全局唯一实例，方便在项目各模块中使用

## 目录结构

```
src/log/
├── logmanager.h     # 日志管理器头文件
├── logmanager.cpp   # 日志管理器实现
├── logexample.cpp   # 使用示例
└── README.md        # 本说明文档
```

## 使用方法

### 初始化

在应用程序启动时初始化日志系统：

```cpp
#include "logmanager.h"

int main() {
    // 获取日志管理器实例
    LogManager* logger = LogManager::getInstance();
    
    // 初始化日志系统，设置日志级别为INFO
    // 可选参数：日志文件路径（默认为控制台输出）
    logger->initialize(LogLevel::INFO);
    
    // 或指定日志文件
    // logger->initialize(LogLevel::INFO, "/var/log/charger_gui.log");
    
    // 使用日志系统
    // ...
    
    // 程序结束时关闭日志系统
    logger->shutdown();
    
    return 0;
}
```

### 记录日志

使用预定义的宏来记录不同级别的日志：

```cpp
// 调试日志
LOG_DEBUG("这是一条调试日志，包含整数: %d，浮点数: %.2f", 42, 3.14);

// 信息日志
LOG_INFO("这是一条信息日志消息");

// 警告日志
LOG_WARNING("这是一条警告日志消息");

// 错误日志
LOG_ERROR("这是一条错误日志消息");

// 致命错误日志
LOG_FATAL("这是一条致命错误日志消息");
```

### 动态调整日志级别

在运行时可以动态调整日志级别：

```cpp
// 获取日志管理器实例
LogManager* logger = LogManager::getInstance();

// 设置日志级别为WARNING（只显示WARNING及以上级别的日志）
logger->setLogLevel(LogLevel::WARNING);

// 切换到最低日志级别（显示所有日志）
logger->setLogLevel(LogLevel::DEBUG);
```

### Qt环境下的特殊使用

在Qt环境下，除了使用标准的日志宏外，还可以使用Qt特有的日志宏：

```cpp
// Qt调试日志
LOG_QDEBUG("这是一条Qt调试日志");

// Qt信息日志
LOG_QINFO("这是一条Qt信息日志");

// Qt警告日志
LOG_QWARNING("这是一条Qt警告日志");

// Qt错误日志
LOG_QERROR("这是一条Qt错误日志");

// Qt字符串格式化示例
QString deviceName = "充电枪1";
int statusCode = 200;
LOG_QINFO(QString("设备 %1 状态码: %2").arg(deviceName).arg(statusCode));
```

## 日志文件滚动策略

当日志文件超过设定大小时，系统会自动创建新的日志文件，并将旧文件重命名（添加时间戳后缀）。默认的滚动大小是5MB。

## 性能考虑

1. **异步记录**：在高频率日志场景下，可以考虑开启异步记录模式
2. **合理设置日志级别**：在生产环境中建议使用INFO或更高级别的日志级别
3. **避免在性能敏感代码中过度使用DEBUG日志**

## 适配新唐MA35D1芯片

- 针对MA35D1芯片的资源限制，优化了内存占用
- 支持在无Qt环境下运行，适合纯Linux C++应用
- 支持交叉编译，可在ARM平台上正常工作

## 注意事项

1. 确保日志文件路径有写权限
2. 单例模式下，确保初始化和关闭操作在正确的时机执行
3. 多线程环境下，无需额外的同步措施
4. 在嵌入式系统中，注意日志文件大小，避免占用过多存储空间

## 示例代码

请参考 `logexample.cpp` 文件，其中包含了各种使用场景的详细示例。