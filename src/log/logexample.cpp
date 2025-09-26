#include "logmanager.h"
#include <iostream>

/**
 * @brief 日志模块使用示例
 * 
 * 这个示例展示了如何在项目中使用LogManager类进行日志记录。
 * 包括初始化日志系统、设置日志级别、输出不同级别的日志消息，
 * 以及如何在Qt环境和非Qt环境下使用。
 */

// 示例函数：演示基本日志功能
void demonstrateBasicLogging() {
    std::cout << "=== 演示基本日志功能 ===" << std::endl;
    
    // 输出不同级别的日志
    LOG_DEBUG("这是一条调试日志消息，包含整数: %d，浮点数: %.2f", 42, 3.14);
    LOG_INFO("这是一条信息日志消息");
    LOG_WARNING("这是一条警告日志消息");
    LOG_ERROR("这是一条错误日志消息");
    LOG_FATAL("这是一条致命错误日志消息");
}

// 示例函数：演示日志级别的切换
void demonstrateLogLevelSwitching() {
    std::cout << "\n=== 演示日志级别切换 ===" << std::endl;
    
    // 获取日志管理器实例
    LogManager* logger = LogManager::getInstance();
    
    // 输出当前日志级别
    std::cout << "当前日志级别: 可以输出 WARNING 及以上级别的日志" << std::endl;
    
    // 输出不同级别的日志，此时 DEBUG 和 INFO 级别的日志不会显示
    LOG_DEBUG("这条调试日志不会显示");
    LOG_INFO("这条信息日志不会显示");
    LOG_WARNING("这条警告日志会显示");
    LOG_ERROR("这条错误日志会显示");
    
    // 切换到最低日志级别
    logger->setLogLevel(LogLevel::DEBUG);
    std::cout << "\n切换到 DEBUG 级别后:" << std::endl;
    
    // 再次输出不同级别的日志，此时所有级别的日志都会显示
    LOG_DEBUG("这条调试日志现在会显示");
    LOG_INFO("这条信息日志现在会显示");
    LOG_WARNING("这条警告日志会显示");
    LOG_ERROR("这条错误日志会显示");
}

// 示例函数：演示如何在文件中记录日志
void demonstrateFileLogging() {
    std::cout << "\n=== 演示文件日志记录 ===" << std::endl;
    
    // 获取日志管理器实例
    LogManager* logger = LogManager::getInstance();
    
    // 关闭当前日志系统
    logger->shutdown();
    
    // 重新初始化，指定日志文件
    std::string logFilePath = "/tmp/charger_gui.log";
    if (logger->initialize(LogLevel::INFO, logFilePath)) {
        std::cout << "日志系统已重新初始化，日志将保存到: " << logFilePath << std::endl;
        
        // 输出一些日志到文件
        LOG_INFO("这是一条保存到文件的信息日志");
        LOG_WARNING("这是一条保存到文件的警告日志");
        LOG_ERROR("这是一条保存到文件的错误日志");
        
        std::cout << "日志已写入文件，请检查文件内容" << std::endl;
    } else {
        std::cerr << "重新初始化日志系统失败" << std::endl;
    }
}

// 示例函数：在多线程环境中使用日志（简单示例）
#ifdef _WIN32
    #include <windows.h>
    typedef DWORD(WINAPI* ThreadFunc)(LPVOID);
#else
    #include <pthread.h>
    typedef void*(*ThreadFunc)(void*);
#endif

void demonstrateThreadSafety() {
    std::cout << "\n=== 演示线程安全 ===" << std::endl;
    
    // 注意：这个函数只提供了框架，实际使用时需要实现线程函数
    std::cout << "在多线程环境中，LogManager 会自动保证日志的线程安全，不需要额外的同步措施" << std::endl;
    std::cout << "每个线程可以直接使用 LOG_DEBUG, LOG_INFO 等宏记录日志" << std::endl;
}

// 主函数：展示日志模块的完整使用流程
int main() {
    std::cout << "LogManager 使用示例" << std::endl;
    std::cout << "================" << std::endl;
    
    // 1. 获取日志管理器实例
    LogManager* logger = LogManager::getInstance();
    
    // 2. 初始化日志系统，设置日志级别为 WARNING
    logger->initialize(LogLevel::WARNING);
    
    // 3. 演示基本日志功能
    demonstrateBasicLogging();
    
    // 4. 演示日志级别切换
    demonstrateLogLevelSwitching();
    
    // 5. 演示文件日志记录
    demonstrateFileLogging();
    
    // 6. 演示线程安全
    demonstrateThreadSafety();
    
    // 7. 关闭日志系统
    logger->shutdown();
    
    std::cout << "\n日志示例演示完毕" << std::endl;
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
    
    // 使用Qt特有的日志方法
    LOG_QDEBUG("这是一条Qt调试日志");
    LOG_QINFO("这是一条Qt信息日志");
    LOG_QWARNING("这是一条Qt警告日志");
    LOG_QERROR("这是一条Qt错误日志");
    
    // 也可以混合使用标准的日志方法
    LOG_INFO("这是一条标准信息日志，在Qt环境下也能正常工作");
    
    // Qt字符串格式化示例
    QString deviceName = "充电枪1";
    int statusCode = 200;
    LOG_QINFO(QString("设备 %1 状态码: %2").arg(deviceName).arg(statusCode));
}
#endif // QT_CORE_LIB