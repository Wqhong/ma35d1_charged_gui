#include "logmanager.h"
#include "logconfig.h"
#include "logmacros.h"
#include <iostream>

/**
 * @brief 日志系统示例程序
 * 
 * 此示例程序演示了如何初始化、配置和使用新的日志系统，包括：
 * 1. 基本日志系统初始化
 * 2. 配置日志级别、输出格式和目标
 * 3. 使用日志宏输出不同级别的日志
 * 4. 模块级日志控制
 * 5. 动态修改日志配置
 */

// 测试模块名
const char* MODULE_BUSINESS = "business";
const char* MODULE_UI = "ui";
const char* MODULE_COMM = "communication";

int main() {
    std::cout << "高级日志系统示例" << std::endl;
    std::cout << "================" << std::endl;
    
    // 方法1：使用默认配置初始化日志系统
    // LogManager::getInstance()->initialize();
    
    // 方法2：使用自定义配置初始化日志系统
    LogConfig config;
    
    // 设置全局日志级别为DEBUG
    config.setGlobalLogLevel(LogLevel::DEBUG);
    
    // 设置模块级日志级别
    config.setModuleLogLevel(MODULE_BUSINESS, LogLevel::INFO);
    config.setModuleLogLevel(MODULE_UI, LogLevel::WARNING);
    
    // 配置日志格式
    config.enableConsoleOutput(true);
    config.enableFileOutput(true);
    config.setLogFilePath("/tmp/charger_gui_example.log");
    config.setMaxLogFileSize(1024 * 1024); // 1MB
    config.setMaxLogFiles(5);
    config.setFunctionNameEnabled(true);
    config.setLineNumberEnabled(true);
    config.setThreadIdEnabled(true);
    
    // 初始化日志管理器
    if (!LogManager::getInstance()->initialize(&config)) {
        std::cerr << "Failed to initialize log system!" << std::endl;
        return -1;
    }
    
    std::cout << "Log system initialized successfully." << std::endl;
    
    // 使用日志宏输出日志
    LOG_D("This is a debug log message using simplified macro");
    LOG_I("This is an info log message using simplified macro");
    LOG_W("This is a warning log message using simplified macro");
    LOG_E("This is an error log message using simplified macro");
    LOG_F("This is a fatal log message using simplified macro");
    
    // 使用带模块名的日志宏
    LOG_DEBUG("default", "This is a debug log message for default module");
    LOG_INFO(MODULE_BUSINESS, "This is an info log message for business module");
    
    // 测试模块级日志级别控制
    // 由于MODULE_BUSINESS的级别设置为INFO，所以DEBUG级别的日志不会输出
    LOG_DEBUG(MODULE_BUSINESS, "This debug log should not be shown for business module");
    
    // 由于MODULE_UI的级别设置为WARNING，所以INFO级别的日志不会输出
    LOG_INFO(MODULE_UI, "This info log should not be shown for UI module");
    LOG_WARNING(MODULE_UI, "This warning log should be shown for UI module");
    
    // 测试带格式化参数的日志
    int testValue = 42;
    double pi = 3.14159;
    LOG_INFO("default", "Testing formatted log with int: %d, double: %.2f", testValue, pi);
    
    // 测试异常情况
    try {
        // 模拟某个操作
        bool operationSuccess = false;
        if (!operationSuccess) {
            LOG_ERROR(MODULE_COMM, "Operation failed with error code: %d", 500);
        }
    } catch (...) {
        LOG_FATAL("default", "Unexpected exception occurred");
    }
    
    // 动态修改日志配置
    LogConfig::getInstance()->setGlobalLogLevel(LogLevel::WARNING);
    std::cout << "\nAfter changing global log level to WARNING:\n";
    
    // 这些低级别日志不会再输出
    LOG_DEBUG("default", "This debug log should not be shown after changing level");
    LOG_INFO("default", "This info log should not be shown after changing level");
    
    // 这些高级别日志仍然会输出
    LOG_WARNING("default", "This warning log is still shown");
    LOG_ERROR("default", "This error log is still shown");
    
    // 测试禁用函数名和行号
    LogConfig::getInstance()->enableFunctionName(false);
    LogConfig::getInstance()->enableLineNumber(false);
    LOG_WARNING("default", "This log without function name and line number");
    
    // 清理日志系统
    LogManager::getInstance()->shutdown();
    
    std::cout << "\nLog example completed. Check log file: /tmp/charger_gui_example.log" << std::endl;
    
    return 0;
}

#ifdef QT_CORE_LIB
/**
 * @brief Qt环境下的日志使用示例
 * 
 * 这个函数在Qt环境下可用，展示了如何使用Qt特有的日志功能
 */
void demonstrateQtLogging() {
    qDebug() << "=== Qt环境下的日志使用示例 ===";
    
    // 初始化日志系统（如果尚未初始化）
    if (!LogManager::getInstance()->isInitialized()) {
        LogConfig config;
        config.setGlobalLogLevel(LogLevel::DEBUG);
        config.setConsoleOutputEnabled(true);
        config.setFileOutputEnabled(true);
        config.setFunctionNameEnabled(true);
        config.setLineNumberEnabled(true);
        config.setThreadIdEnabled(true);
        LogManager::getInstance()->initialize(&config);
    }
    
    // 使用Qt特有的日志宏
    QT_LOG_D("This is a Qt debug log message");
    QT_LOG_I("This is a Qt info log message");
    QT_LOG_W("This is a Qt warning log message");
    QT_LOG_E("This is a Qt error log message");
    QT_LOG_F("This is a Qt fatal log message");
    
    // 使用带模块名的Qt日志宏
    QT_LOG_INFO(MODULE_UI, "This is a Qt info log for UI module");
    
    // Qt字符串格式化示例
    QString deviceName = "充电枪1";
    int statusCode = 200;
    QT_LOG_INFO(MODULE_BUSINESS, QString("设备 %1 状态码: %2").arg(deviceName).arg(statusCode));
}
#endif // QT_CORE_LIB