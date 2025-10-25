# 配置管理器(ConfigManager)使用说明

本文档介绍了配置管理器的主要功能和使用方法，替代了原有的config_test.cpp和config_demo.cpp文件。

## 主要功能

1. **单例模式**：通过`ConfigManager::getInstance()`获取全局唯一实例
2. **多类型配置支持**：支持字符串、整数、浮点数、布尔值和字符串列表
3. **配置持久化**：支持从文件加载和保存配置
4. **配置变更监听**：支持添加和移除配置变更监听器
5. **键存在性检查**：支持检查配置键是否存在
6. **默认值机制**：获取不存在的配置时可返回默认值
7. **配置验证**：支持添加自定义验证器验证配置有效性
8. **线程安全**：支持多线程环境下的安全访问

## 使用示例

### 1. 初始化配置管理器

```cpp
// 获取配置管理器实例
ConfigManager& configManager = ConfigManager::getInstance();

// 初始化配置管理器
std::string configFile = "./config.ini";
bool initialized = configManager.initialize(configFile);
if (!initialized) {
    // 处理初始化失败
}
```

### 2. 设置不同类型的配置

```cpp
// 设置字符串
configManager.setString("app.name", "ChargerApp");

// 设置整数
configManager.setInt("app.version", 100);

// 设置浮点数
configManager.setDouble("app.timeout", 30.5);

// 设置布尔值
configManager.setBool("app.debug", true);

// 设置字符串列表
std::vector<std::string> features = {"charging", "payment", "monitoring"};
configManager.setStringList("app.features", features);
```

### 3. 获取配置值

```cpp
// 获取字符串
std::string appName = configManager.getString("app.name");

// 获取带默认值的字符串
std::string unknownValue = configManager.getString("app.unknown", "default");

// 获取整数
int version = configManager.getInt("app.version");

// 获取浮点数
double timeout = configManager.getDouble("app.timeout");

// 获取布尔值
bool debugMode = configManager.getBool("app.debug");

// 获取字符串列表
std::vector<std::string> loadedFeatures = configManager.getStringList("app.features");
```

### 4. 检查配置键是否存在

```cpp
if (configManager.hasKey("app.name")) {
    // 键存在
}
```

### 5. 添加配置变更监听器

```cpp
// 添加特定键的监听器
int listenerId = configManager.addChangeListener("app.name", 
    [](const std::string& key, const std::any& oldValue, const std::any& newValue) {
        // 处理配置变更
        std::cout << "配置变更: " << key << std::endl;
    });

// 添加全局监听器（监听所有配置变更）
int globalListenerId = configManager.addChangeListener("", 
    [](const std::string& key, const std::any& oldValue, const std::any& newValue) {
        // 处理所有配置变更
    });
```

### 6. 移除配置变更监听器

```cpp
configManager.removeChangeListener(listenerId);
```

### 7. 保存和重载配置

```cpp
// 保存配置到文件
bool saved = configManager.saveConfig();

// 从文件重载配置
bool reloaded = configManager.reloadConfig();
```

### 8. 移除配置项

```cpp
bool removed = configManager.removeKey("app.debug");
```

### 9. 获取所有配置键

```cpp
std::vector<std::string> allKeys = configManager.getAllKeys();
for (const auto& key : allKeys) {
    std::cout << "配置键: " << key << std::endl;
}
```

### 10. 清理资源

```cpp
configManager.shutdown();
```

## 配置验证

配置管理器支持添加自定义验证器来验证配置的有效性：

```cpp
// 添加范围验证器
configManager.addConfigValidator(std::make_shared<RangeValidator<int>>(1, 100, "test.int.value"));

// 添加正则表达式验证器
configManager.addConfigValidator(std::make_shared<RegexValidator>(
    R"(^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$)", "test.ip.address"));
```

## 线程安全使用

配置管理器支持多线程环境下的并发访问，可以在多个线程中同时读写配置：

```cpp
// 在不同线程中设置配置
std::thread thread1([&]() {
    configManager.setInt("thread1.value", 42);
});

std::thread thread2([&]() {
    configManager.setString("thread2.value", "test");
});

thread1.join();
thread2.join();
```

## 注意事项

1. 配置管理器采用单例模式，确保全局只有一个实例
2. 记得在程序结束时调用`shutdown()`方法清理资源
3. 在多线程环境中使用时无需额外加锁，内部已保证线程安全
4. 配置验证失败的项将不会被添加到配置管理器中