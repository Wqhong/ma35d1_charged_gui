# 基础设施模块

基础设施模块（Infrastructure）是项目的核心支持模块，提供各种基础功能，包括日志记录、事件总线、配置管理和错误处理等。这些功能被设计为独立的子模块，可以被项目中的其他模块复用。

## 模块结构

基础设施模块包含以下子模块：

- **logging**: 日志记录系统，提供统一的日志记录接口和多种日志输出方式
- **eventbus**: 事件总线系统，用于模块间通信和事件驱动编程
- **config**: 配置管理系统，负责配置文件的加载、保存和配置项的管理
- **errorhandling**: 错误处理系统，提供统一的错误和异常处理机制

## 各子模块说明

### 1. 日志模块 (logging)

日志模块提供了灵活的日志记录功能，支持多种日志级别和输出方式。

**主要类**: 
- `Logger`: 日志记录器接口，定义了日志记录的基本方法
- `StdLogger`: 标准日志记录器实现，支持控制台和文件输出
- `LogFactory`: 日志工厂，负责创建和管理日志记录器实例
- `LogLevel`: 定义日志级别（DEBUG, INFO, WARNING, ERROR, CRITICAL）

**使用示例**: 
```cpp
// 获取日志记录器
auto logger = Infrastructure::Logging::LogFactory::getLogger("MyModule");

// 记录不同级别的日志
logger->debug("This is a debug message");
logger->info("This is an info message");
logger->warning("This is a warning message");
logger->error("This is an error message");
logger->critical("This is a critical message");
```

### 2. 事件总线模块 (eventbus)

事件总线模块实现了发布-订阅模式，用于模块间的松耦合通信。

**主要类**: 
- `IEvent`: 事件接口，所有事件的基类
- `BaseEvent`: 基础事件实现，提供通用的事件功能
- `IEventBus`: 事件总线接口，定义了事件的发布和订阅方法
- `EventBus`: 事件总线实现，支持多线程环境下的事件处理

**使用示例**: 
```cpp
// 获取事件总线实例
auto& eventBus = Infrastructure::EventBus::EventBus::getInstance();

// 订阅事件
Infrastructure::EventBus::SubscriptionId id = eventBus.subscribe<CustomEvent>(
    [](const CustomEvent& event) {
        // 处理事件
        std::cout << "Received custom event: " << event.getEventName() << std::endl;
    }
);

// 发布事件
CustomEvent event;
eventBus.publish(event);

// 取消订阅
eventBus.unsubscribe(id);
```

### 3. 配置管理模块 (config)

配置管理模块负责配置文件的加载、保存和配置项的管理，支持多种数据类型。

**主要类**: 
- `IConfigManager`: 配置管理器接口，定义了配置管理的基本方法
- `ConfigManager`: 配置管理器实现，支持配置文件的读写和配置项的管理

**使用示例**: 
```cpp
// 获取配置管理器实例
auto& configManager = Infrastructure::Config::ConfigManager::getInstance();

// 初始化配置管理器
configManager.initialize("config.ini");

// 设置配置项
configManager.setString("app.name", "MyApp");
configManager.setInt("app.version", 1);
configManager.setBool("app.debug", true);

// 获取配置项
std::string appName = configManager.getString("app.name");
int appVersion = configManager.getInt("app.version");
bool debugMode = configManager.getBool("app.debug");

// 保存配置
configManager.saveConfig();
```

### 4. 错误处理模块 (errorhandling)

错误处理模块提供了统一的错误和异常处理机制，支持多处理器管理和级别过滤。

**主要类**: 
- `IErrorHandler`: 错误处理器接口，定义了错误处理的基本方法
- `StdErrorHandler`: 标准错误处理器实现，提供基本的错误和异常处理
- `ErrorHandlerManager`: 错误处理器管理器，负责管理多个错误处理器

**使用示例**: 
```cpp
// 获取错误处理器管理器实例
auto& errorManager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();

// 创建并添加错误处理器
auto handler = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
errorManager.addErrorHandler(handler);

// 处理错误
errorManager.handleError(404, "Resource not found", 
                       Infrastructure::ErrorHandling::ErrorLevel::ERROR, "WebModule");

// 处理异常
try {
    // 可能抛出异常的代码
} catch (const std::exception& e) {
    errorManager.handleException(e, Infrastructure::ErrorHandling::ErrorLevel::ERROR, "AppModule");
}
```

## 统一入口

基础设施模块提供了一个统一的入口头文件 `infrastructure.h`，包含了所有子模块的公共头文件，可以通过包含这个头文件来使用所有基础设施功能。

```cpp
#include "infrastructure.h"
```

## 编译和集成

基础设施模块使用CMake进行构建，每个子模块都有自己的CMakeLists.txt文件，总的CMakeLists.txt文件位于infrastructure目录下。

要在项目中使用基础设施模块，只需在主CMakeLists.txt文件中添加：

```cmake
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/infrastructure)
```

然后链接所需的子模块：

```cmake
target_link_libraries(your_target PRIVATE
    logging
    eventbus
    config
    errorhandling
)
```

## 演示程序

每个子模块都提供了相应的演示程序，用于展示其功能和使用方法。演示程序可以通过设置相应的CMake选项来构建：

- `BUILD_LOG_DEMO`: 构建日志模块演示程序
- `BUILD_EVENTBUS_DEMO`: 构建事件总线模块演示程序
- `BUILD_CONFIG_DEMO`: 构建配置管理模块演示程序
- `BUILD_ERROR_DEMO`: 构建错误处理模块演示程序

例如，要构建日志模块演示程序，可以在运行CMake时设置：

```bash
cmake -DBUILD_LOG_DEMO=ON ..
```

## 注意事项

1. 所有基础设施模块都设计为线程安全的，可以在多线程环境下使用
2. 各子模块之间可以相互依赖，但应尽量保持低耦合
3. 在使用前，确保正确初始化相应的管理器类
4. 对于演示程序，运行前确保设置了正确的路径和权限