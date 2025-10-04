#include <iostream>
#include <memory>
#include "LogFactory.h"
#include "StdLogConfig.h"

/**
 * @brief 日志系统使用示例
 * 
 * 这个示例展示了如何初始化和使用重构后的日志系统
 * 包括创建日志配置、初始化日志工厂、获取日志实例、输出不同级别的日志等
 */

int main() {
    // 创建日志配置对象
    auto logConfig = std::make_shared<StdLogConfig>();
    
    // 配置日志参数
    logConfig->setGlobalLogLevel(LogLevel::DEBUG);  // 设置全局日志级别为DEBUG
    logConfig->setConsoleOutputEnabled(true);       // 启用控制台输出
    logConfig->setFileOutputEnabled(true);          // 启用文件输出
    logConfig->setLogFilePath("/tmp/demo_log.log");  // 设置日志文件路径
    logConfig->setMaxLogFileSize(1024 * 1024);      // 设置日志文件最大大小为1MB
    logConfig->setLogFileBackupCount(3);            // 设置日志文件备份数量为3个
    logConfig->setIncludeDateTime(true);            // 包含日期时间
    logConfig->setIncludeThreadId(true);            // 包含线程ID
    logConfig->setIncludeFileInfo(false);           // 不包含文件信息
    
    // 设置模块级别的日志级别
    logConfig->setModuleLogLevel("ModuleA", LogLevel::INFO);
    logConfig->setModuleLogLevel("ModuleB", LogLevel::WARNING);
    
    // 初始化日志工厂
    auto& logFactory = LogFactory::getInstance();
    if (!logFactory.initialize(logConfig)) {
        std::cerr << "Failed to initialize log factory!" << std::endl;
        return 1;
    }
    
    // 获取默认日志实例
    auto defaultLogger = logFactory.getLogger();
    if (!defaultLogger) {
        std::cerr << "Failed to get default logger!" << std::endl;
        return 1;
    }
    
    // 使用默认日志实例输出不同级别的日志
    defaultLogger->debug("This is a debug message with number: %d", 42);
    defaultLogger->info("This is an info message");
    defaultLogger->warning("This is a warning message");
    defaultLogger->error("This is an error message");
    defaultLogger->fatal("This is a fatal message");
    
    // 获取模块日志实例
    auto moduleALogger = logFactory.getLogger("ModuleA");
    auto moduleBLogger = logFactory.getLogger("ModuleB");
    
    if (moduleALogger) {
        // ModuleA的日志级别是INFO，所以DEBUG级别的日志不会输出
        moduleALogger->debug("This debug message for ModuleA will not be shown");
        moduleALogger->info("This info message for ModuleA will be shown");
        moduleALogger->warning("This warning message for ModuleA will be shown");
    }
    
    if (moduleBLogger) {
        // ModuleB的日志级别是WARNING，所以DEBUG和INFO级别的日志不会输出
        moduleBLogger->debug("This debug message for ModuleB will not be shown");
        moduleBLogger->info("This info message for ModuleB will not be shown");
        moduleBLogger->warning("This warning message for ModuleB will be shown");
        moduleBLogger->error("This error message for ModuleB will be shown");
    }
    
    // 检查日志级别是否启用
    std::cout << "\n--- Log Level Check ---" << std::endl;
    std::cout << "DEBUG enabled: " << (defaultLogger->isLevelEnabled(LogLevel::DEBUG) ? "true" : "false") << std::endl;
    std::cout << "INFO enabled: " << (defaultLogger->isLevelEnabled(LogLevel::INFO) ? "true" : "false") << std::endl;
    std::cout << "ModuleA DEBUG enabled: " << (defaultLogger->isLevelEnabled("ModuleA", LogLevel::DEBUG) ? "true" : "false") << std::endl;
    std::cout << "ModuleB INFO enabled: " << (defaultLogger->isLevelEnabled("ModuleB", LogLevel::INFO) ? "true" : "false") << std::endl;
    
    // 修改日志级别
    std::cout << "\n--- After Changing Log Level ---" << std::endl;
    defaultLogger->setLogLevel(LogLevel::ERROR);
    std::cout << "Default logger level changed to ERROR" << std::endl;
    std::cout << "INFO enabled: " << (defaultLogger->isLevelEnabled(LogLevel::INFO) ? "true" : "false") << std::endl;
    std::cout << "ERROR enabled: " << (defaultLogger->isLevelEnabled(LogLevel::ERROR) ? "true" : "false") << std::endl;
    
    // 尝试输出日志，但由于级别被设置为ERROR，所以INFO级别的日志不会输出
    defaultLogger->info("This info message will not be shown because log level is ERROR");
    defaultLogger->error("This error message will be shown");
    
    // 保存日志配置到文件
    std::string configFilePath = "/tmp/log_config.ini";
    if (logConfig->saveToFile(configFilePath)) {
        std::cout << "\nLog configuration saved to: " << configFilePath << std::endl;
    }
    
    // 关闭日志系统
    logFactory.shutdown();
    
    std::cout << "\nLog system demo completed successfully!" << std::endl;
    return 0;
}