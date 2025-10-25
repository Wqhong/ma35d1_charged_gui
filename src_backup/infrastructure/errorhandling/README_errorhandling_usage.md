# 错误处理系统使用说明

## 1. 概述

错误处理系统是一个灵活、可扩展的错误和异常处理框架，用于统一管理应用程序中的错误处理流程。该系统采用观察者模式，允许动态注册和管理多个错误处理器，支持不同级别的错误处理，并提供线程安全的操作。

## 2. 架构设计

### 2.1 核心组件

- **IErrorHandler**：错误处理器接口，定义了错误处理的基本方法
- **ErrorHandlerManager**：错误处理器管理器，单例模式，负责管理所有错误处理器
- **StdErrorHandler**：标准错误处理器实现，提供基本的错误输出功能

### 2.2 错误级别

系统定义了5个错误级别，从低到高依次为：

- **DEBUG**：调试信息
- **INFO**：一般信息
- **WARNING**：警告信息
- **ERROR**：错误信息
- **CRITICAL**：严重错误信息

## 3. 快速开始

### 3.1 基本使用

```cpp
#include "ErrorHandlerManager.h"
#include "StdErrorHandler.h"

// 获取错误处理器管理器实例
auto& errorManager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();

// 创建并添加标准错误处理器
auto stdHandler = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
errorManager.addErrorHandler(stdHandler);

// 处理错误
errorManager.handleError(404, "Resource not found", 
                       Infrastructure::ErrorHandling::ErrorLevel::ERROR, 
                       "WebServer");

// 处理异常
try {
    throw std::runtime_error("Operation failed");
} catch (const std::exception& e) {
    errorManager.handleException(e, 
                               Infrastructure::ErrorHandling::ErrorLevel::CRITICAL, 
                               "DataProcessor");
}
```

### 3.2 配置错误处理器

```cpp
// 设置最小处理级别
stdHandler->setMinLevel(Infrastructure::ErrorHandling::ErrorLevel::WARNING);

// 启用/禁用处理器
stdHandler->setActive(false);  // 禁用处理器
stdHandler->setActive(true);   // 重新启用处理器
```

### 3.3 管理多个处理器

```cpp
// 添加多个处理器
auto handler1 = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
auto handler2 = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
errorManager.addErrorHandler(handler1);
errorManager.addErrorHandler(handler2);

// 批量设置所有处理器的属性
errorManager.setAllHandlersActive(true);
errorManager.setAllHandlersMinLevel(Infrastructure::ErrorHandling::ErrorLevel::INFO);

// 获取处理器数量
size_t count = errorManager.getHandlerCount();

// 移除处理器
errorManager.removeErrorHandler(handler1);

// 清空所有处理器
errorManager.clearHandlers();
```

## 4. 自定义错误处理器

要创建自定义错误处理器，只需实现`IErrorHandler`接口：

```cpp
class CustomErrorHandler : public Infrastructure::ErrorHandling::IErrorHandler {
private:
    bool m_active = true;
    Infrastructure::ErrorHandling::ErrorLevel m_minLevel = Infrastructure::ErrorHandling::ErrorLevel::INFO;
    std::mutex m_mutex;
    std::vector<std::string> m_handledErrors; // 存储处理过的错误

public:
    bool handleError(int errorCode, 
                    const std::string& errorMessage, 
                    Infrastructure::ErrorHandling::ErrorLevel errorLevel, 
                    const std::string& moduleName) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        if (!m_active || errorLevel < m_minLevel) {
            return false;
        }
        
        // 自定义错误处理逻辑
        std::string errorInfo = "Custom: " + std::to_string(errorCode) + ": " + errorMessage;
        m_handledErrors.push_back(errorInfo);
        
        // 可以将错误写入文件、数据库等
        return true;
    }
    
    bool handleException(const std::exception& exception, 
                        Infrastructure::ErrorHandling::ErrorLevel errorLevel, 
                        const std::string& moduleName) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        if (!m_active || errorLevel < m_minLevel) {
            return false;
        }
        
        // 自定义异常处理逻辑
        std::string exceptionInfo = "Custom Exception: " + std::string(exception.what());
        m_handledErrors.push_back(exceptionInfo);
        
        return true;
    }
    
    void setActive(bool active) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_active = active;
    }
    
    bool isActive() const override {
        return m_active;
    }
    
    void setMinLevel(Infrastructure::ErrorHandling::ErrorLevel level) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_minLevel = level;
    }
    
    Infrastructure::ErrorHandling::ErrorLevel getMinLevel() const override {
        return m_minLevel;
    }
    
    // 自定义方法：获取处理过的错误列表
    const std::vector<std::string>& getHandledErrors() const {
        return m_handledErrors;
    }
    
    // 清空处理过的错误列表
    void clearHandledErrors() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_handledErrors.clear();
    }
};
```

## 5. 线程安全性

错误处理系统是线程安全的，所有方法都使用互斥锁保护，确保在多线程环境下安全运行。系统支持多线程同时调用错误处理方法，不会导致数据竞争或死锁。

## 6. 最佳实践

1. **尽早初始化**：在应用程序启动时初始化错误处理系统
2. **合理设置错误级别**：根据错误的严重程度设置适当的错误级别
3. **提供详细信息**：在错误消息中包含足够的上下文信息，便于调试
4. **使用模块名称**：始终指定模块名称，便于追踪错误来源
5. **异常处理**：在适当的位置捕获异常并通过错误处理系统处理
6. **定期清理**：对于长时间运行的应用，考虑定期清理不再使用的处理器

## 7. 性能考虑

- 错误处理操作可能会影响性能，特别是在高频率错误场景下
- 对于性能敏感的代码，考虑使用较低的错误输出频率或设置更高的最小错误级别
- 避免在错误处理程序中执行耗时操作

## 8. 版本兼容性

本错误处理系统设计遵循向后兼容原则，可以与旧版系统共存。在重构过程中，保留了关键的接口和功能，确保现有代码可以平稳过渡。