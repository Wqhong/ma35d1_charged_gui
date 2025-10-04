#include <iostream>
#include <string>
#include <sstream>
#include "../../src/infrastructure/errorhandling/ErrorHandlerManager.h"
#include "../../src/infrastructure/errorhandling/StdErrorHandler.h"

// 复制测试中的CaptureStdOut类
class CaptureStdOut {
public:
    CaptureStdOut() {
        old_stdout = std::cout.rdbuf();
        old_stderr = std::cerr.rdbuf();
        std::cout.rdbuf(out_ss.rdbuf());
        std::cerr.rdbuf(err_ss.rdbuf());
    }

    ~CaptureStdOut() {
        std::cout.rdbuf(old_stdout);
        std::cerr.rdbuf(old_stderr);
    }

    std::string getStdOut() const { return out_ss.str(); }
    std::string getStdErr() const { return err_ss.str(); }
    void clear() {
        out_ss.str("");
        err_ss.str("");
    }

private:
    std::stringstream out_ss;
    std::stringstream err_ss;
    std::streambuf* old_stdout;
    std::streambuf* old_stderr;
};

int main() {
    std::cout << "Testing CaptureStdOut functionality" << std::endl;
    
    // 测试1: 基本的输出捕获
    std::cout << "\nTest 1: Basic output capture" << std::endl;
    {
        CaptureStdOut capture;
        std::cout << "This is a test message to stdout" << std::endl;
        std::cerr << "This is a test message to stderr" << std::endl;
        
        std::string out = capture.getStdOut();
        std::string err = capture.getStdErr();
        
        std::cout << "Captured stdout length: " << out.length() << std::endl;
        std::cout << "Captured stderr length: " << err.length() << std::endl;
        
        bool hasStdOut = out.find("This is a test message to stdout") != std::string::npos;
        bool hasStdErr = err.find("This is a test message to stderr") != std::string::npos;
        
        std::cout << "Contains stdout message: " << (hasStdOut ? "yes" : "no") << std::endl;
        std::cout << "Contains stderr message: " << (hasStdErr ? "yes" : "no") << std::endl;
    }
    
    // 测试2: 测试错误处理器的输出捕获
    std::cout << "\nTest 2: Error handler output capture" << std::endl;
    {
        auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
        manager.clearHandlers();
        
        auto handler = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
        handler->setMinLevel(Infrastructure::ErrorHandling::ErrorLevel::INFO);
        manager.addErrorHandler(handler);
        
        CaptureStdOut capture;
        
        std::cout << "Handling error..." << std::endl;
        bool result = manager.handleError(
            100, "Test error message", 
            Infrastructure::ErrorHandling::ErrorLevel::ERROR, "TestModule");
        
        std::cout << "Handle error result: " << (result ? "success" : "failed") << std::endl;
        
        std::string output = capture.getStdOut() + capture.getStdErr();
        std::cout << "Captured output length: " << output.length() << std::endl;
        
        bool hasTestModule = output.find("TestModule") != std::string::npos;
        bool hasErrorMessage = output.find("Test error message") != std::string::npos;
        bool hasERROR = output.find("ERROR") != std::string::npos;
        
        std::cout << "Contains TestModule: " << (hasTestModule ? "yes" : "no") << std::endl;
        std::cout << "Contains Test error message: " << (hasErrorMessage ? "yes" : "no") << std::endl;
        std::cout << "Contains ERROR: " << (hasERROR ? "yes" : "no") << std::endl;
        
        // 打印捕获的输出内容（如果有）
        if (output.length() > 0) {
            std::cout << "\nCaptured output content:\n" << output << std::endl;
        }
    }
    
    std::cout << "\nAll tests completed" << std::endl;
    return 0;
}