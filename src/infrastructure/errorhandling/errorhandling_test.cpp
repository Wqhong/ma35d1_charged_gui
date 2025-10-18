#include "IErrorHandler.h"
#include "ErrorHandlerManager.h"
#include "StdErrorHandler.h"
#include <gtest/gtest.h>
#include <string>
#include <sstream>
#include <vector>
#include <thread>

namespace Infrastructure {
namespace ErrorHandling {
namespace Test {

// 自定义错误处理器，用于测试
class MockErrorHandler : public IErrorHandler {
private:
    bool m_active;
    ErrorLevel m_minLevel;
    std::vector<std::string> m_handledErrors;
    mutable std::mutex m_mutex;

public:
    MockErrorHandler() : m_active(true), m_minLevel(ErrorLevel::DEBUG) {}

    bool handleError(int errorCode, 
                    const std::string& errorMessage, 
                    ErrorLevel errorLevel, 
                    const std::string& moduleName) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_active || errorLevel < m_minLevel) {
            return false;
        }
        
        std::stringstream ss;
        ss << errorLevelToString(errorLevel) << "-" << errorCode << "-" << errorMessage << "-" << moduleName;
        m_handledErrors.push_back(ss.str());
        return true;
    }

    bool handleException(const std::exception& exception, 
                        ErrorLevel errorLevel, 
                        const std::string& moduleName) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_active || errorLevel < m_minLevel) {
            return false;
        }
        
        std::stringstream ss;
        ss << "EXCEPTION-" << errorLevelToString(errorLevel) << "-" << exception.what() << "-" << moduleName;
        m_handledErrors.push_back(ss.str());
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

    const std::vector<std::string>& getHandledErrors() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_handledErrors;
    }

    void clearHandledErrors() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_handledErrors.clear();
    }
};

// 错误处理器管理器测试
class ErrorHandlerManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 清空管理器中的处理器，避免测试间的相互影响
        ERROR_HANDLER.clearHandlers();
    }

    void TearDown() override {
        // 清空管理器
        ERROR_HANDLER.clearHandlers();
    }
};

// 测试添加和移除错误处理器
TEST_F(ErrorHandlerManagerTest, AddAndRemoveHandlers) {
    auto handler1 = std::make_shared<StdErrorHandler>();
    auto handler2 = std::make_shared<StdErrorHandler>();

    // 测试添加处理器
    EXPECT_TRUE(ERROR_HANDLER.addErrorHandler(handler1));
    EXPECT_TRUE(ERROR_HANDLER.addErrorHandler(handler2));
    EXPECT_EQ(ERROR_HANDLER.getHandlerCount(), 2);

    // 测试添加空处理器
    EXPECT_FALSE(ERROR_HANDLER.addErrorHandler(nullptr));
    EXPECT_EQ(ERROR_HANDLER.getHandlerCount(), 2);

    // 测试添加重复处理器
    EXPECT_FALSE(ERROR_HANDLER.addErrorHandler(handler1));
    EXPECT_EQ(ERROR_HANDLER.getHandlerCount(), 2);

    // 测试移除处理器
    EXPECT_TRUE(ERROR_HANDLER.removeErrorHandler(handler1));
    EXPECT_EQ(ERROR_HANDLER.getHandlerCount(), 1);

    // 测试移除不存在的处理器
    EXPECT_FALSE(ERROR_HANDLER.removeErrorHandler(nullptr));
    EXPECT_EQ(ERROR_HANDLER.getHandlerCount(), 1);

    // 测试清空处理器
    ERROR_HANDLER.clearHandlers();
    EXPECT_EQ(ERROR_HANDLER.getHandlerCount(), 0);
}

// 测试错误处理
TEST_F(ErrorHandlerManagerTest, HandleError) {
    auto mockHandler = std::make_shared<MockErrorHandler>();
    ERROR_HANDLER.addErrorHandler(mockHandler);

    // 测试处理错误
    EXPECT_TRUE(ERROR_HANDLER.handleError(404, "Not Found", ErrorLevel::ERROR, "WebServer"));
    EXPECT_EQ(mockHandler->getHandledErrors().size(), 1);
    EXPECT_TRUE(mockHandler->getHandledErrors()[0].find("ERROR-404-Not Found-WebServer") != std::string::npos);

    // 测试不同级别的错误
    mockHandler->clearHandledErrors();
    mockHandler->setMinLevel(ErrorLevel::WARNING);

    EXPECT_FALSE(ERROR_HANDLER.handleError(100, "Info Message", ErrorLevel::INFO, "System"));
    EXPECT_EQ(mockHandler->getHandledErrors().size(), 0);

    EXPECT_TRUE(ERROR_HANDLER.handleError(200, "Warning Message", ErrorLevel::WARNING, "System"));
    EXPECT_EQ(mockHandler->getHandledErrors().size(), 1);

    // 测试禁用处理器
    mockHandler->clearHandledErrors();
    mockHandler->setActive(false);

    EXPECT_FALSE(ERROR_HANDLER.handleError(500, "Critical Error", ErrorLevel::CRITICAL, "System"));
    EXPECT_EQ(mockHandler->getHandledErrors().size(), 0);
}

// 测试异常处理
TEST_F(ErrorHandlerManagerTest, HandleException) {
    auto mockHandler = std::make_shared<MockErrorHandler>();
    ERROR_HANDLER.addErrorHandler(mockHandler);

    // 测试处理异常
    std::runtime_error exception("Test exception");
    EXPECT_TRUE(ERROR_HANDLER.handleException(exception, ErrorLevel::ERROR, "TestModule"));
    EXPECT_EQ(mockHandler->getHandledErrors().size(), 1);
    EXPECT_TRUE(mockHandler->getHandledErrors()[0].find("EXCEPTION-ERROR-Test exception-TestModule") != std::string::npos);
}

// 测试设置所有处理器的属性
TEST_F(ErrorHandlerManagerTest, SetAllHandlersProperties) {
    auto handler1 = std::make_shared<MockErrorHandler>();
    auto handler2 = std::make_shared<MockErrorHandler>();

    ERROR_HANDLER.addErrorHandler(handler1);
    ERROR_HANDLER.addErrorHandler(handler2);

    // 测试设置所有处理器激活状态
    ERROR_HANDLER.setAllHandlersActive(false);
    EXPECT_FALSE(handler1->isActive());
    EXPECT_FALSE(handler2->isActive());

    // 测试设置所有处理器的最小级别
    ERROR_HANDLER.setAllHandlersMinLevel(ErrorLevel::ERROR);
    EXPECT_EQ(handler1->getMinLevel(), ErrorLevel::ERROR);
    EXPECT_EQ(handler2->getMinLevel(), ErrorLevel::ERROR);
}

// 测试标准错误处理器
TEST(StdErrorHandlerTest, BasicFunctionality) {
    StdErrorHandler handler;

    // 测试默认设置
    EXPECT_TRUE(handler.isActive());
    EXPECT_EQ(handler.getMinLevel(), ErrorLevel::INFO);

    // 测试设置属性
    handler.setActive(false);
    EXPECT_FALSE(handler.isActive());
    handler.setActive(true);

    handler.setMinLevel(ErrorLevel::ERROR);
    EXPECT_EQ(handler.getMinLevel(), ErrorLevel::ERROR);

    // 测试错误级别转换
    EXPECT_EQ(handler.errorLevelToString(ErrorLevel::DEBUG), "DEBUG");
    EXPECT_EQ(handler.errorLevelToString(ErrorLevel::INFO), "INFO");
    EXPECT_EQ(handler.errorLevelToString(ErrorLevel::WARNING), "WARNING");
    EXPECT_EQ(handler.errorLevelToString(ErrorLevel::ERROR), "ERROR");
    EXPECT_EQ(handler.errorLevelToString(ErrorLevel::CRITICAL), "CRITICAL");
}

// 测试错误处理的线程安全性
TEST_F(ErrorHandlerManagerTest, ThreadSafety) {
    auto mockHandler = std::make_shared<MockErrorHandler>();
    ERROR_HANDLER.addErrorHandler(mockHandler);

    const int numThreads = 10;
    const int errorsPerThread = 100;
    std::vector<std::thread> threads;

    // 创建多个线程同时处理错误
    for (int i = 0; i < numThreads; ++i) {
        threads.emplace_back([&mockHandler, i, errorsPerThread]() {
            for (int j = 0; j < errorsPerThread; ++j) {
                int errorCode = i * 1000 + j;
                std::string errorMessage = "Thread " + std::to_string(i) + " Error " + std::to_string(j);
                mockHandler->handleError(errorCode, errorMessage, ErrorLevel::INFO, "ThreadTest");
            }
        });
    }

    // 等待所有线程完成
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }

    // 验证所有错误都被处理
    EXPECT_EQ(mockHandler->getHandledErrors().size(), numThreads * errorsPerThread);
}

// 测试多个处理器的协作
TEST_F(ErrorHandlerManagerTest, MultipleHandlers) {
    auto handler1 = std::make_shared<MockErrorHandler>();
    auto handler2 = std::make_shared<MockErrorHandler>();

    ERROR_HANDLER.addErrorHandler(handler1);
    ERROR_HANDLER.addErrorHandler(handler2);

    // 处理错误，两个处理器都应该处理
    EXPECT_TRUE(ERROR_HANDLER.handleError(123, "Test Error", ErrorLevel::ERROR, "TestModule"));
    EXPECT_EQ(handler1->getHandledErrors().size(), 1);
    EXPECT_EQ(handler2->getHandledErrors().size(), 1);

    // 禁用一个处理器后，只有一个处理器应该处理
    handler1->setActive(false);
    handler1->clearHandledErrors();
    handler2->clearHandledErrors();

    EXPECT_TRUE(ERROR_HANDLER.handleError(456, "Another Error", ErrorLevel::ERROR, "TestModule"));
    EXPECT_EQ(handler1->getHandledErrors().size(), 0);
    EXPECT_EQ(handler2->getHandledErrors().size(), 1);
}

} // namespace Test
} // namespace ErrorHandling
} // namespace Infrastructure