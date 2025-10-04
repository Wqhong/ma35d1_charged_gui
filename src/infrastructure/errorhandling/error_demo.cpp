#include "ErrorHandlerManager.h"
#include "StdErrorHandler.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <stdexcept>

/**
 * @brief 错误处理系统演示程序
 */
int main() {
    std::cout << "=== ErrorHandling Demo ===" << std::endl;

    // 获取错误处理器管理器实例
    auto& errorManager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();

    // 创建并添加标准错误处理器
    std::cout << "\nAdding standard error handlers..." << std::endl;
    auto stdHandler1 = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    auto stdHandler2 = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    
    // 设置不同的最小处理级别
    stdHandler1->setMinLevel(Infrastructure::ErrorHandling::ErrorLevel::INFO);
    stdHandler2->setMinLevel(Infrastructure::ErrorHandling::ErrorLevel::WARNING);
    
    // 添加处理器到管理器
    bool added1 = errorManager.addErrorHandler(stdHandler1);
    bool added2 = errorManager.addErrorHandler(stdHandler2);
    
    std::cout << "Added first handler: " << (added1 ? "success" : "failed") << std::endl;
    std::cout << "Added second handler: " << (added2 ? "success" : "failed") << std::endl;
    std::cout << "Total handlers: " << errorManager.getHandlerCount() << std::endl;

    // 处理不同级别的错误
    std::cout << "\nHandling errors of different levels..." << std::endl;
    
    // DEBUG级别错误 - 只有stdHandler1会处理（因为stdHandler2的最小级别是WARNING）
    std::cout << "\n--- Debug Error ---" << std::endl;
    errorManager.handleError(100, "This is a debug message", 
                           Infrastructure::ErrorHandling::ErrorLevel::DEBUG, "DemoModule");
    
    // INFO级别错误 - 只有stdHandler1会处理
    std::cout << "\n--- Info Error ---" << std::endl;
    errorManager.handleError(200, "This is an info message", 
                           Infrastructure::ErrorHandling::ErrorLevel::INFO, "DemoModule");
    
    // WARNING级别错误 - 两个处理器都会处理
    std::cout << "\n--- Warning Error ---" << std::endl;
    errorManager.handleError(300, "This is a warning message", 
                           Infrastructure::ErrorHandling::ErrorLevel::WARNING, "DemoModule");
    
    // ERROR级别错误 - 两个处理器都会处理
    std::cout << "\n--- Error Error ---" << std::endl;
    errorManager.handleError(400, "This is an error message", 
                           Infrastructure::ErrorHandling::ErrorLevel::ERROR, "DemoModule");
    
    // CRITICAL级别错误 - 两个处理器都会处理
    std::cout << "\n--- Critical Error ---" << std::endl;
    errorManager.handleError(500, "This is a critical error message", 
                           Infrastructure::ErrorHandling::ErrorLevel::CRITICAL, "DemoModule");

    // 测试异常处理
    std::cout << "\nTesting exception handling..." << std::endl;
    try {
        throw std::runtime_error("This is a runtime exception");
    } catch (const std::exception& e) {
        errorManager.handleException(e, Infrastructure::ErrorHandling::ErrorLevel::ERROR, "DemoModule");
    }

    // 测试移除处理器
    std::cout << "\nTesting handler removal..." << std::endl;
    bool removed = errorManager.removeErrorHandler(stdHandler1);
    std::cout << "Removed first handler: " << (removed ? "success" : "failed") << std::endl;
    std::cout << "Total handlers after removal: " << errorManager.getHandlerCount() << std::endl;
    
    // 再次处理错误，验证处理器已移除
    std::cout << "\nHandling error after handler removal..." << std::endl;
    errorManager.handleError(200, "This info message should only be processed by the second handler", 
                           Infrastructure::ErrorHandling::ErrorLevel::INFO, "DemoModule");

    // 测试设置所有处理器的激活状态
    std::cout << "\nTesting activation/deactivation of handlers..." << std::endl;
    std::cout << "Deactivating all handlers..." << std::endl;
    errorManager.setAllHandlersActive(false);
    
    // 尝试处理错误，应该不会有输出
    std::cout << "Attempting to handle error (should have no output):" << std::endl;
    errorManager.handleError(400, "This error should not be displayed", 
                           Infrastructure::ErrorHandling::ErrorLevel::ERROR, "DemoModule");
    std::cout << "(No output expected)" << std::endl;
    
    // 重新激活所有处理器
    std::cout << "\nReactivating all handlers..." << std::endl;
    errorManager.setAllHandlersActive(true);
    
    // 再次处理错误，验证处理器已重新激活
    errorManager.handleError(400, "This error should be displayed again", 
                           Infrastructure::ErrorHandling::ErrorLevel::ERROR, "DemoModule");

    // 测试设置所有处理器的最小处理级别
    std::cout << "\nTesting changing minimum error level..." << std::endl;
    std::cout << "Setting all handlers to handle only CRITICAL errors..." << std::endl;
    errorManager.setAllHandlersMinLevel(Infrastructure::ErrorHandling::ErrorLevel::CRITICAL);
    
    // 尝试处理不同级别的错误，只有CRITICAL会被处理
    std::cout << "\nAttempting to handle WARNING error (should have no output):" << std::endl;
    errorManager.handleError(300, "This warning should not be displayed", 
                           Infrastructure::ErrorHandling::ErrorLevel::WARNING, "DemoModule");
    std::cout << "(No output expected)" << std::endl;
    
    std::cout << "\nHandling CRITICAL error (should be displayed):" << std::endl;
    errorManager.handleError(500, "This critical error should be displayed", 
                           Infrastructure::ErrorHandling::ErrorLevel::CRITICAL, "DemoModule");

    // 测试线程安全性
    std::cout << "\nTesting thread safety..." << std::endl;
    std::thread thread1([&]() {
        for (int i = 0; i < 3; i++) {
            errorManager.handleError(1000 + i, "Thread 1 error message", 
                                   Infrastructure::ErrorHandling::ErrorLevel::ERROR, "Thread1Module");
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    });

    std::thread thread2([&]() {
        for (int i = 0; i < 3; i++) {
            errorManager.handleError(2000 + i, "Thread 2 error message", 
                                   Infrastructure::ErrorHandling::ErrorLevel::WARNING, "Thread2Module");
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    });

    // 等待线程完成
    thread1.join();
    thread2.join();

    // 测试清空所有处理器
    std::cout << "\nTesting clearing all handlers..." << std::endl;
    errorManager.clearHandlers();
    std::cout << "Total handlers after clearing: " << errorManager.getHandlerCount() << std::endl;
    
    // 尝试处理错误，应该不会有输出
    std::cout << "\nAttempting to handle error with no handlers (should have no output):" << std::endl;
    bool handled = errorManager.handleError(999, "This error has no handlers", 
                                         Infrastructure::ErrorHandling::ErrorLevel::ERROR, "DemoModule");
    std::cout << "Error handled: " << (handled ? "yes" : "no") << std::endl;

    std::cout << "\nErrorHandling demo completed successfully!" << std::endl;
    return 0;
}