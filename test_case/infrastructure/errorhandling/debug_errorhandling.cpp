#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include "../../src/infrastructure/errorhandling/ErrorHandlerManager.h"
#include "../../src/infrastructure/errorhandling/StdErrorHandler.h"

// 简单的输出捕获类
class SimpleCaptureStdOut {
public:
    SimpleCaptureStdOut() {
        old_stdout = std::cout.rdbuf();
        old_stderr = std::cerr.rdbuf();
        std::cout.rdbuf(out_ss.rdbuf());
        std::cerr.rdbuf(err_ss.rdbuf());
    }

    ~SimpleCaptureStdOut() {
        std::cout.rdbuf(old_stdout);
        std::cerr.rdbuf(old_stderr);
    }

    std::string getStdOut() const { return out_ss.str(); }
    std::string getStdErr() const { return err_ss.str(); }

private:
    std::stringstream out_ss;
    std::stringstream err_ss;
    std::streambuf* old_stdout;
    std::streambuf* old_stderr;
};

int main() {
    // 测试错误处理系统
    
    // 获取错误处理器管理器实例
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    manager.clearHandlers();
    
    // 创建标准错误处理器
    auto handler = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    handler->setMinLevel(Infrastructure::ErrorHandling::ErrorLevel::INFO);
    
    // 添加处理器到管理器
    manager.addErrorHandler(handler);
    
    // 测试错误处理
    SimpleCaptureStdOut capture;
    
    // 直接测试处理器的handleError方法
    handler->handleError(
        100, "Direct test debug message", 
        Infrastructure::ErrorHandling::ErrorLevel::DEBUG, "DirectTestModule");
    
    handler->handleError(
        200, "Direct test info message", 
        Infrastructure::ErrorHandling::ErrorLevel::INFO, "DirectTestModule");
    
    // 测试通过管理器处理错误
    manager.handleError(
        100, "Test debug message", 
        Infrastructure::ErrorHandling::ErrorLevel::DEBUG, "TestModule");
    
    manager.handleError(
        200, "Test info message", 
        Infrastructure::ErrorHandling::ErrorLevel::INFO, "TestModule");
    
    manager.handleError(
        300, "Test warning message", 
        Infrastructure::ErrorHandling::ErrorLevel::WARNING, "TestModule");
    
    manager.handleError(
        400, "Test error message", 
        Infrastructure::ErrorHandling::ErrorLevel::ERROR, "TestModule");
    
    manager.handleError(
        500, "Test critical message", 
        Infrastructure::ErrorHandling::ErrorLevel::CRITICAL, "TestModule");
    
    return 0;
}