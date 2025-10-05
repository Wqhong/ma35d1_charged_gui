# 日志系统迁移指南

## 概述

本文档提供了从旧日志系统（基于LogManager）迁移到新日志系统（基于ILogger接口和LogFactory）的详细指南。为了实现无缝迁移，我们提供了一个适配器层，可以在不修改现有代码的情况下，让旧的日志宏自动调用新的日志系统。

## 新日志系统架构

新的日志系统采用了以下架构设计：

1. **接口抽象层**：定义了ILogger和ILogConfig接口，隔离了日志系统的实现细节
2. **具体实现层**：提供了StdLogger和StdLogConfig作为标准实现
3. **工厂模式**：LogFactory负责创建和管理日志实例
4. **适配器层**：LogManagerAdapter和LogConfigAdapter用于兼容旧的日志系统API

## 迁移方式

我们提供了两种迁移方式，可以根据项目需求选择适合的方式：

### 方式一：无缝迁移（推荐）

这种方式不需要修改现有代码，只需替换头文件引用即可。

1. 将旧的日志头文件引用从：
   ```cpp
   #include "logmacros.h"
   ```
   替换为：
   ```cpp
   #include "new_logmacros.h"
   ```

2. 初始化代码无需修改，LogManagerAdapter会自动将调用转发给新的日志系统

### 方式二：完全迁移（推荐用于新项目）

对于新项目或需要完全使用新日志系统功能的模块，可以采用这种方式：

1. 包含新日志系统的头文件：
   ```cpp
   #include "ILogger.h"
   #include "ILogConfig.h"
   #include "LogFactory.h"
   #include "StdLogConfig.h"
   ```

2. 初始化日志系统：
   ```cpp
   // 创建日志配置
   auto config = std::make_shared<StdLogConfig>();
   config->setGlobalLogLevel(LogLevel::INFO);
   config->setConsoleOutputEnabled(true);
   config->setFileOutputEnabled(true);
   config->setLogFilePath("/tmp/app.log");
   
   // 初始化日志工厂
   auto& factory = LogFactory::getInstance();
   factory.initialize(config);
   ```

3. 获取日志实例并使用：
   ```cpp
   // 获取默认日志实例
   auto logger = LogFactory::getInstance().getLogger();
   
   // 获取特定模块的日志实例
   auto moduleLogger = LogFactory::getInstance().getLogger("MyModule");
   
   // 记录日志
   logger->info("Application started");
   moduleLogger->debug("Processing data: %d", count);
   ```

## 适配器层功能说明

适配器层主要包含以下组件：

1. **LogManagerAdapter**：模拟旧的LogManager接口，将调用转发给新的日志系统
2. **LogConfigAdapter**：模拟旧的LogConfig接口，将调用转发给新的日志系统配置
3. **new_logmacros.h**：提供与旧logmacros.h完全兼容的日志宏定义

适配器层实现了以下功能：

- 支持所有旧的日志级别（DEBUG、INFO、WARNING、ERROR、FATAL）
- 支持带模块名和不带模块名的日志宏
- 支持Qt版本的日志宏
- 支持日志级别检查功能
- 支持日志文件配置（路径、大小、滚动策略等）

## 迁移注意事项

1. **初始化顺序**：如果使用适配器层，初始化顺序无需改变
2. **线程安全**：新的日志系统与旧系统一样是线程安全的
3. **配置文件**：如果使用配置文件，新系统支持加载和保存配置
4. **性能优化**：新系统在日志级别的检查上进行了优化，可以减少不必要的字符串格式化
5. **日志格式**：新系统的日志格式与旧系统保持一致，包含时间戳、模块名、日志级别、文件信息等

## 最佳实践

1. 对于现有项目，推荐先使用无缝迁移方式，然后逐步在新代码中使用新的日志API
2. 为不同的模块创建不同的日志实例，可以更好地控制日志级别和格式
3. 使用`isLevelEnabled`方法在输出复杂日志前检查日志级别，提高性能
4. 定期归档和清理日志文件，避免占用过多磁盘空间
5. 在生产环境中，可以将日志级别设置为WARNING或更高级别，减少日志量

## 日志适配器测试

我们提供了完整的测试用例，用于验证日志适配器的功能：

```bash
# 构建日志适配器测试
sudo ./scripts/tests/build_domain_test.sh --linux

# 运行测试
./bin/log_adapter_test
```

## 常见问题解答

### Q: 迁移后日志文件的位置会改变吗？
A: 默认情况下，日志文件的位置保持不变（/tmp/charger_gui.log），可以通过配置修改。

### Q: 新的日志系统是否支持日志滚动？
A: 是的，新的日志系统支持基于大小的日志滚动，可以设置最大文件大小和备份数量。

### Q: 如何在运行时动态调整日志级别？
A: 可以使用`LogManagerAdapter::getInstance()->setLogLevel()`方法或新的API `LogFactory::getInstance().getLogConfig()->setGlobalLogLevel()`

### Q: 适配器层是否会影响性能？
A: 适配器层的性能开销非常小，基本上不会对应用程序性能产生明显影响。

### Q: 可以同时使用旧的和新的日志API吗？
A: 是的，在迁移过程中可以混合使用两种API，但建议在完成迁移后统一使用新的API。

## 总结

通过使用我们提供的适配器层，可以实现从旧的日志系统到新的日志系统的无缝迁移，无需修改现有代码。新的日志系统采用了更灵活的架构设计，支持多种日志实现和更精细的日志控制，为项目的长期发展提供了更好的支持。