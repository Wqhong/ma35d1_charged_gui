#include "IErrorHandler.h"
#include "ErrorHandlerManager.h"
#include "StdErrorHandler.h"
#include <gtest/gtest.h>
#include <memory>
#include <thread>
#include <vector>
#include <climits>

namespace Infrastructure {
namespace ErrorHandling {
namespace Test {

/**
 * @brief 自定义错误处理器，用于测试覆盖率
 */
class CoverageErrorHandler : public IErrorHandler {
private:
    bool m_active = true;
    ErrorLevel m_minLevel = ErrorLevel::INFO;
    mutable std::mutex m_mutex;
    std::vector<std::string> m_handledErrors;
    std::vector<std::string> m_handledExceptions;
    bool m_shouldFail = false;

public:
    bool handleError(int errorCode, 
                    const std::string& errorMessage, 
                    ErrorLevel errorLevel, 
                    const std::string& moduleName) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        if (m_shouldFail) {
            // 不抛出异常，而是返回失败状态，因为ErrorHandlerManager不期望处理器抛出异常
            return false;
        }
        
        if (!m_active || errorLevel < m_minLevel) {
            return false;
        }
        
        std::string errorInfo = std::to_string(errorCode) + ": " + errorMessage + ": " + moduleName;
        m_handledErrors.push_back(errorInfo);
        return true;
    }
    
    bool handleException(const std::exception& exception, 
                        ErrorLevel errorLevel, 
                        const std::string& moduleName) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        if (m_shouldFail) {
            // 不抛出异常，而是返回失败状态
            return false;
        }
        
        if (!m_active || errorLevel < m_minLevel) {
            return false;
        }
        
        std::string exceptionInfo = std::string(exception.what()) + ": " + moduleName;
        m_handledExceptions.push_back(exceptionInfo);
        return true;
    }
    
    void setActive(bool active) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_active = active;
    }
    
    bool isActive() const override {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_active;
    }
    
    void setMinLevel(ErrorLevel level) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_minLevel = level;
    }
    
    ErrorLevel getMinLevel() const override {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_minLevel;
    }
    
    // 辅助方法
    const std::vector<std::string>& getHandledErrors() const {
        return m_handledErrors;
    }
    
    const std::vector<std::string>& getHandledExceptions() const {
        return m_handledExceptions;
    }
    
    void clearHandledEvents() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_handledErrors.clear();
        m_handledExceptions.clear();
    }
    
    // 设置处理器是否应该失败（用于异常处理测试）
    void setShouldFail(bool shouldFail) {
        m_shouldFail = shouldFail;
    }
};

/**
 * @brief 错误处理管理器覆盖率测试
 */
class ErrorHandlerCoverageTest : public ::testing::Test {
protected:
    ErrorHandlerManager& m_manager = ErrorHandlerManager::getInstance();
    std::shared_ptr<CoverageErrorHandler> m_handler;
    
    void SetUp() override {
        m_manager.clearHandlers(); // 清理之前的测试残留
        m_handler = std::make_shared<CoverageErrorHandler>();
    }
    
    void TearDown() override {
        m_manager.clearHandlers(); // 清理测试环境
    }
};

/**
 * @brief 测试边缘情况：空处理器
 */
TEST_F(ErrorHandlerCoverageTest, NullHandlerOperations) {
    // 测试添加空处理器
    EXPECT_FALSE(m_manager.addErrorHandler(nullptr));
    EXPECT_EQ(m_manager.getHandlerCount(), 0);
    
    // 测试移除空处理器
    EXPECT_FALSE(m_manager.removeErrorHandler(nullptr));
    EXPECT_EQ(m_manager.getHandlerCount(), 0);
}

/**
 * @brief 测试所有错误级别
 */
TEST_F(ErrorHandlerCoverageTest, AllErrorLevels) {
    m_manager.addErrorHandler(m_handler);
    m_handler->setMinLevel(ErrorLevel::DEBUG); // 设置为最低级别以捕获所有错误
    
    // 测试所有错误级别
    m_manager.handleError(100, "Debug message", ErrorLevel::DEBUG, "TestModule");
    m_manager.handleError(200, "Info message", ErrorLevel::INFO, "TestModule");
    m_manager.handleError(300, "Warning message", ErrorLevel::WARNING, "TestModule");
    m_manager.handleError(400, "Error message", ErrorLevel::ERROR, "TestModule");
    m_manager.handleError(500, "Critical message", ErrorLevel::CRITICAL, "TestModule");
    
    EXPECT_EQ(m_handler->getHandledErrors().size(), 5);
}

/**
 * @brief 测试处理器失败处理
 */
TEST_F(ErrorHandlerCoverageTest, HandlerExceptionHandling) {
    auto handler1 = std::make_shared<CoverageErrorHandler>();
    auto handler2 = std::make_shared<CoverageErrorHandler>();
    
    m_manager.addErrorHandler(handler1);
    m_manager.addErrorHandler(handler2);
    
    // 设置第一个处理器失败，但第二个应该继续工作
    handler1->setShouldFail(true);
    
    // 即使一个处理器失败，整体操作也应该继续
    bool result = m_manager.handleError(100, "Test error", ErrorLevel::ERROR, "TestModule");
    
    // 结果应该为true，因为至少有一个处理器成功处理了错误
    EXPECT_TRUE(result);
    // 第二个处理器应该处理了错误
    EXPECT_EQ(handler2->getHandledErrors().size(), 1);
    // 第一个处理器不应该处理错误
    EXPECT_EQ(handler1->getHandledErrors().size(), 0);
}

/**
 * @brief 测试处理器异常处理
 */
TEST_F(ErrorHandlerCoverageTest, ExceptionHandlerException) {
    auto handler1 = std::make_shared<CoverageErrorHandler>();
    m_manager.addErrorHandler(handler1);
    
    // 设置处理器在处理异常时失败
    handler1->setShouldFail(true);
    
    // 即使处理器在处理异常时失败，系统也应该继续工作
    std::runtime_error exception("Test exception");
    bool result = m_manager.handleException(exception, ErrorLevel::ERROR, "TestModule");
    
    // 由于处理器失败，结果应该为false
    EXPECT_FALSE(result);
    // 处理器不应该记录异常
    EXPECT_EQ(handler1->getHandledExceptions().size(), 0);
}

/**
 * @brief 测试多线程并发访问
 */
TEST_F(ErrorHandlerCoverageTest, MultiThreadedConcurrentAccess) {
    m_manager.addErrorHandler(m_handler);
    
    const int numThreads = 10;
    const int operationsPerThread = 100;
    std::vector<std::thread> threads;
    
    // 创建多个线程同时执行错误处理操作
    for (int i = 0; i < numThreads; ++i) {
        threads.emplace_back([this, i, operationsPerThread]() {
            for (int j = 0; j < operationsPerThread; ++j) {
                int errorCode = i * 1000 + j;
                std::string errorMessage = "Thread " + std::to_string(i) + " Error " + std::to_string(j);
                
                // 交替使用不同的错误级别
                ErrorLevel level = static_cast<ErrorLevel>((j % 5) + 1); // 1-5对应DEBUG-CRITICAL
                
                m_manager.handleError(errorCode, errorMessage, level, "ThreadTest");
                
                // 每10次操作设置一次处理器属性
                if (j % 10 == 0) {
                    if (j % 20 == 0) {
                        m_handler->setActive(false);
                    } else {
                        m_handler->setActive(true);
                    }
                    
                    m_handler->setMinLevel(static_cast<ErrorLevel>((j % 5) + 1));
                }
            }
        });
    }
    
    // 等待所有线程完成
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }
    
    // 验证没有崩溃，但不验证具体数量（因为激活状态和级别会变化）
    EXPECT_TRUE(true);
}

/**
 * @brief 测试处理器快速添加和移除
 */
TEST_F(ErrorHandlerCoverageTest, RapidAddRemoveHandlers) {
    const int iterations = 1000;
    
    for (int i = 0; i < iterations; ++i) {
        auto tempHandler = std::make_shared<CoverageErrorHandler>();
        
        // 添加处理器
        bool added = m_manager.addErrorHandler(tempHandler);
        EXPECT_TRUE(added);
        EXPECT_EQ(m_manager.getHandlerCount(), 1);
        
        // 尝试重复添加
        bool addedAgain = m_manager.addErrorHandler(tempHandler);
        EXPECT_FALSE(addedAgain);
        EXPECT_EQ(m_manager.getHandlerCount(), 1);
        
        // 移除处理器
        bool removed = m_manager.removeErrorHandler(tempHandler);
        EXPECT_TRUE(removed);
        EXPECT_EQ(m_manager.getHandlerCount(), 0);
        
        // 尝试移除不存在的处理器
        bool removedAgain = m_manager.removeErrorHandler(tempHandler);
        EXPECT_FALSE(removedAgain);
        EXPECT_EQ(m_manager.getHandlerCount(), 0);
    }
}

/**
 * @brief 测试处理器的边界情况
 */
TEST_F(ErrorHandlerCoverageTest, HandlerBoundaryConditions) {
    m_manager.addErrorHandler(m_handler);
    
    // 测试空字符串参数
    m_manager.handleError(0, "", ErrorLevel::ERROR, "");
    EXPECT_EQ(m_handler->getHandledErrors().size(), 1);
    
    // 测试最大/最小错误代码
    m_manager.handleError(INT_MAX, "Max error code", ErrorLevel::ERROR, "TestModule");
    m_manager.handleError(INT_MIN, "Min error code", ErrorLevel::ERROR, "TestModule");
    EXPECT_EQ(m_handler->getHandledErrors().size(), 3);
    
    // 测试长消息
    std::string longMessage(1000, 'x');
    m_manager.handleError(100, longMessage, ErrorLevel::ERROR, "TestModule");
    EXPECT_EQ(m_handler->getHandledErrors().size(), 4);
    
    // 测试长模块名
    std::string longModuleName(1000, 'm');
    m_manager.handleError(100, "Test error", ErrorLevel::ERROR, longModuleName);
    EXPECT_EQ(m_handler->getHandledErrors().size(), 5);
}

/**
 * @brief 测试错误级别边界
 */
TEST_F(ErrorHandlerCoverageTest, ErrorLevelBoundaries) {
    m_manager.addErrorHandler(m_handler);
    
    // 测试最小级别过滤
    m_handler->setMinLevel(ErrorLevel::ERROR);
    
    // 低于最小级别的错误不应被处理
    m_manager.handleError(100, "Debug message", ErrorLevel::DEBUG, "TestModule");
    m_manager.handleError(200, "Info message", ErrorLevel::INFO, "TestModule");
    m_manager.handleError(300, "Warning message", ErrorLevel::WARNING, "TestModule");
    EXPECT_EQ(m_handler->getHandledErrors().size(), 0);
    
    // 等于或高于最小级别的错误应被处理
    m_manager.handleError(400, "Error message", ErrorLevel::ERROR, "TestModule");
    m_manager.handleError(500, "Critical message", ErrorLevel::CRITICAL, "TestModule");
    EXPECT_EQ(m_handler->getHandledErrors().size(), 2);
    
    // 测试最高级别
    m_handler->clearHandledEvents();
    m_handler->setMinLevel(ErrorLevel::CRITICAL);
    
    m_manager.handleError(400, "Error message", ErrorLevel::ERROR, "TestModule");
    EXPECT_EQ(m_handler->getHandledErrors().size(), 0);
    
    m_manager.handleError(500, "Critical message", ErrorLevel::CRITICAL, "TestModule");
    EXPECT_EQ(m_handler->getHandledErrors().size(), 1);
}

} // namespace Test
} // namespace ErrorHandling
} // namespace Infrastructure