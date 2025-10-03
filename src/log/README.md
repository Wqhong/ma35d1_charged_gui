# 日志系统使用指南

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
- **模块级控制**：可以为不同模块设置不同的日志级别
- **动态配置**：支持运行时动态修改日志配置
- **单例模式**：全局唯一实例，方便在项目各模块中使用

## 目录结构

```
src/log/
├── logmanager.h     # 日志管理器头文件
├── logmanager.cpp   # 日志管理器实现
├── logconfig.h      # 日志配置类头文件
├── logconfig.cpp    # 日志配置类实现
├── logmacros.h      # 日志宏定义
├── logutils.cpp     # 日志工具函数
└── README.md        # 本说明文档
```

## 日志级别

系统支持以下日志级别（按严重性从低到高排序）：
- DEBUG：调试信息，通常用于开发阶段
- INFO：一般信息，记录正常的运行状态
- WARNING：警告信息，表示潜在问题但不影响正常运行
- ERROR：错误信息，表示发生了错误但系统仍可继续运行
- FATAL：致命错误，通常会导致程序终止

## 基本使用方法

### 1. 初始化日志系统

```cpp
// 方法1：使用默认配置初始化
LogManager::getInstance()->initialize();

// 方法2：使用自定义配置初始化
LogConfig::getInstance()->initializeDefaultConfig();

// 设置全局日志级别
LogConfig::getInstance()->setGlobalLogLevel(LogLevel::DEBUG);

// 设置输出选项
LogConfig::getInstance()->setConsoleOutputEnabled(true);
LogConfig::getInstance()->setFileOutputEnabled(true);

// 配置日志文件
LogConfig::getInstance()->setLogFilePath("/tmp/charger_gui.log");
LogConfig::getInstance()->setMaxFileSize(1024 * 1024); // 1MB
LogConfig::getInstance()->setMaxBackupFiles(5);

// 配置日志格式
LogConfig::getInstance()->setFunctionNameEnabled(true);
LogConfig::getInstance()->setLineNumberEnabled(true);
LogConfig::getInstance()->setThreadIdEnabled(true);

// 使用配置初始化日志管理器
LogManager::getInstance()->initialize(LogConfig::getInstance());
```

### 2. 记录日志

```cpp
// 使用简化的日志宏
LOG_D("这是一条调试日志");
LOG_I("这是一条信息日志");
LOG_W("这是一条警告日志");
LOG_E("这是一条错误日志");
LOG_F("这是一条致命错误日志");

// 使用带模块名的日志宏
LOG_DEBUG("business", "业务模块的调试日志");
LOG_INFO("ui", "UI模块的信息日志");
LOG_WARNING("communication", "通信模块的警告日志");
LOG_ERROR("system", "系统模块的错误日志");
LOG_FATAL("security", "安全模块的致命错误日志");

// 带格式化参数的日志
LOG_INFO("default", "用户 %s 登录成功，ID: %d", username, userId);
```

### 3. 模块级日志控制

```cpp
// 设置特定模块的日志级别
LogConfig::getInstance()->setModuleLogLevel("business", LogLevel::INFO);
LogConfig::getInstance()->setModuleLogLevel("ui", LogLevel::WARNING);

// 模块级控制效果：
// 以下日志不会输出，因为business模块级别设置为INFO
LOG_DEBUG("business", "这条调试日志不会显示");

// 以下日志会输出，因为达到了INFO级别
LOG_INFO("business", "这条信息日志会显示");

// 以下日志不会输出，因为ui模块级别设置为WARNING
LOG_INFO("ui", "这条信息日志不会显示");

// 以下日志会输出，因为达到了WARNING级别
LOG_WARNING("ui", "这条警告日志会显示");
```

### 4. 动态修改日志配置

```cpp
// 动态修改全局日志级别
LogConfig::getInstance()->setGlobalLogLevel(LogLevel::WARNING);

// 动态修改输出设置
LogConfig::getInstance()->setConsoleOutputEnabled(false);
LogConfig::getInstance()->setFileOutputEnabled(true);

// 动态修改日志格式
LogConfig::getInstance()->setFunctionNameEnabled(true);
LogConfig::getInstance()->setLineNumberEnabled(true);
LogConfig::getInstance()->setThreadIdEnabled(true);
```

### 5. Qt环境下的使用

在Qt环境下，可以使用Qt特有的日志宏：

```cpp
// Qt特有的日志宏
QT_LOG_D("这是Qt环境下的调试日志");
QT_LOG_I("这是Qt环境下的信息日志");
QT_LOG_W("这是Qt环境下的警告日志");
QT_LOG_E("这是Qt环境下的错误日志");
QT_LOG_F("这是Qt环境下的致命错误日志");

// 使用带模块名的Qt日志宏
QT_LOG_INFO("ui", "这是UI模块的Qt信息日志");

// Qt字符串格式化示例
QString deviceName = "充电枪1";
int statusCode = 200;
QT_LOG_INFO("business", QString("设备 %1 状态码: %2").arg(deviceName).arg(statusCode));
```

### 6. 清理日志系统

```cpp
// 程序结束前关闭日志系统
LogManager::getInstance()->shutdown();
```

## 日志文件配置详解

```cpp
// 设置日志文件路径
LogConfig::getInstance()->setLogFilePath("/tmp/charger_gui.log");

// 设置日志文件大小限制（单位：字节）
LogConfig::getInstance()->setMaxFileSize(1024 * 1024); // 1MB

// 设置备份文件数量
LogConfig::getInstance()->setMaxBackupFiles(5);
```

## 日志格式配置详解

```cpp
// 启用/禁用函数名显示
LogConfig::getInstance()->setFunctionNameEnabled(true);

// 启用/禁用行号显示
LogConfig::getInstance()->setLineNumberEnabled(true);

// 启用/禁用线程ID显示
LogConfig::getInstance()->setThreadIdEnabled(true);
```

## 完整使用示例

以下是一个完整的日志系统使用示例：

```cpp
#include "logmanager.h"
#include "logconfig.h"
#include "logmacros.h"

int main() {
    // 初始化日志系统
    LogConfig::getInstance()->initializeDefaultConfig();
    LogConfig::getInstance()->setGlobalLogLevel(LogLevel::DEBUG);
    LogConfig::getInstance()->setConsoleOutputEnabled(true);
    LogConfig::getInstance()->setFileOutputEnabled(true);
    LogConfig::getInstance()->setLogFilePath("/tmp/charger_gui.log");
    LogManager::getInstance()->initialize(LogConfig::getInstance());
    
    // 记录不同级别的日志
    LOG_D("系统启动");
    LOG_I("初始化完成");
    
    // 使用模块级日志
    const char* MODULE_BUSINESS = "business";
    const char* MODULE_UI = "ui";
    
    LogConfig::getInstance()->setModuleLogLevel(MODULE_BUSINESS, LogLevel::INFO);
    LogConfig::getInstance()->setModuleLogLevel(MODULE_UI, LogLevel::WARNING);
    
    LOG_DEBUG(MODULE_BUSINESS, "这条调试日志不会显示");
    LOG_INFO(MODULE_BUSINESS, "业务模块初始化完成");
    LOG_WARNING(MODULE_UI, "UI模块资源不足");
    
    // 动态调整日志级别
    LogConfig::getInstance()->setGlobalLogLevel(LogLevel::WARNING);
    LOG_INFO("default", "这条信息日志不会显示");
    LOG_WARNING("default", "系统即将关闭");
    
    // 关闭日志系统
    LogManager::getInstance()->shutdown();
    
    return 0;
}
```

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

本文档中已包含完整的日志系统使用示例代码。