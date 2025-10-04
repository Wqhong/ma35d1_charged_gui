#include <gtest/gtest.h>
#include "../../src/infrastructure/errorhandling/ErrorHandlerManager.h"
#include "../../src/infrastructure/errorhandling/StdErrorHandler.h"
#include <thread>
#include <vector>
#include <atomic>

// 测试ErrorHandlerManager的初始化和单例模式
TEST(ErrorHandlerManagerTest, SingletonInstance) {
    auto& manager1 = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    auto& manager2 = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    
    // 验证单例模式
    EXPECT_EQ(&manager1, &manager2);
    
    // 清空所有处理器，准备后续测试
    manager1.clearHandlers();
    EXPECT_EQ(manager1.getHandlerCount(), 0);
}

// 测试添加和移除错误处理器
TEST(ErrorHandlerManagerTest, AddRemoveHandlers) {
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    manager.clearHandlers();
    
    auto handler1 = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    auto handler2 = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    
    // 测试添加处理器
    EXPECT_TRUE(manager.addErrorHandler(handler1));
    EXPECT_EQ(manager.getHandlerCount(), 1);
    
    EXPECT_TRUE(manager.addErrorHandler(handler2));
    EXPECT_EQ(manager.getHandlerCount(), 2);
    
    // 测试添加相同的处理器
    EXPECT_FALSE(manager.addErrorHandler(handler1));
    EXPECT_EQ(manager.getHandlerCount(), 2);
    
    // 测试移除处理器
    EXPECT_TRUE(manager.removeErrorHandler(handler1));
    EXPECT_EQ(manager.getHandlerCount(), 1);
    
    EXPECT_TRUE(manager.removeErrorHandler(handler2));
    EXPECT_EQ(manager.getHandlerCount(), 0);
    
    // 测试移除不存在的处理器
    EXPECT_FALSE(manager.removeErrorHandler(handler1));
    
    // 测试空指针处理器
    EXPECT_FALSE(manager.addErrorHandler(nullptr));
    EXPECT_FALSE(manager.removeErrorHandler(nullptr));
    
    // 测试清空所有处理器
    manager.addErrorHandler(handler1);
    manager.addErrorHandler(handler2);
    EXPECT_EQ(manager.getHandlerCount(), 2);
    
    manager.clearHandlers();
    EXPECT_EQ(manager.getHandlerCount(), 0);
}

// 测试错误处理功能
TEST(ErrorHandlerManagerTest, ErrorHandling) {
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    manager.clearHandlers();
    
    auto handler = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    handler->setMinLevel(Infrastructure::ErrorHandling::ErrorLevel::INFO);
    manager.addErrorHandler(handler);
    
    // 测试处理不同级别的错误
    // DEBUG级别低于INFO，不应该被处理
    EXPECT_FALSE(manager.handleError(100, "Test debug message", 
                                   Infrastructure::ErrorHandling::ErrorLevel::DEBUG, "TestModule"));
    
    // INFO级别及以上应该被处理
    EXPECT_TRUE(manager.handleError(200, "Test info message", 
                                  Infrastructure::ErrorHandling::ErrorLevel::INFO, "TestModule"));
    
    EXPECT_TRUE(manager.handleError(300, "Test warning message", 
                                  Infrastructure::ErrorHandling::ErrorLevel::WARNING, "TestModule"));
    
    EXPECT_TRUE(manager.handleError(400, "Test error message", 
                                  Infrastructure::ErrorHandling::ErrorLevel::ERROR, "TestModule"));
    
    EXPECT_TRUE(manager.handleError(500, "Test critical message", 
                                  Infrastructure::ErrorHandling::ErrorLevel::CRITICAL, "TestModule"));
}

// 测试处理器激活/停用功能 (不验证输出)
TEST(ErrorHandlerManagerTest, ActivationDeactivation) {
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    manager.clearHandlers();
    
    auto handler = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    manager.addErrorHandler(handler);
    
    // 测试激活状态下的错误处理
    handler->setActive(true);
    EXPECT_TRUE(manager.handleError(100, "This should be processed", 
                                  Infrastructure::ErrorHandling::ErrorLevel::ERROR, "TestModule"));
    
    // 测试停用状态下的错误处理
    handler->setActive(false);
    EXPECT_FALSE(manager.handleError(100, "This should not be processed", 
                                   Infrastructure::ErrorHandling::ErrorLevel::ERROR, "TestModule"));
    
    // 测试批量设置所有处理器的激活状态
    handler->setActive(true);
    auto handler2 = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    manager.addErrorHandler(handler2);
    
    manager.setAllHandlersActive(false);
    EXPECT_FALSE(manager.handleError(100, "This should not be processed", 
                                   Infrastructure::ErrorHandling::ErrorLevel::ERROR, "TestModule"));
    
    manager.setAllHandlersActive(true);
}

// 测试错误级别过滤功能 (不验证输出)
TEST(ErrorHandlerManagerTest, LevelFiltering) {
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    manager.clearHandlers();
    
    auto handler = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    manager.addErrorHandler(handler);
    
    // 设置最小错误级别为WARNING
    handler->setMinLevel(Infrastructure::ErrorHandling::ErrorLevel::WARNING);
    
    // 测试不同级别的错误处理
    EXPECT_FALSE(manager.handleError(100, "Debug message", 
                                   Infrastructure::ErrorHandling::ErrorLevel::DEBUG, "TestModule"));
    
    EXPECT_FALSE(manager.handleError(200, "Info message", 
                                   Infrastructure::ErrorHandling::ErrorLevel::INFO, "TestModule"));
    
    EXPECT_TRUE(manager.handleError(300, "Warning message", 
                                  Infrastructure::ErrorHandling::ErrorLevel::WARNING, "TestModule"));
    
    // 测试批量设置所有处理器的最小级别
    auto handler2 = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    manager.addErrorHandler(handler2);
    
    manager.setAllHandlersMinLevel(Infrastructure::ErrorHandling::ErrorLevel::ERROR);
    
    EXPECT_FALSE(manager.handleError(300, "Warning message", 
                                   Infrastructure::ErrorHandling::ErrorLevel::WARNING, "TestModule"));
    
    EXPECT_TRUE(manager.handleError(400, "Error message", 
                                  Infrastructure::ErrorHandling::ErrorLevel::ERROR, "TestModule"));
}

// 测试错误级别转换
TEST(StdErrorHandlerTest, ErrorLevelToString) {
    // 仅测试错误级别转换功能，不涉及输出验证
    EXPECT_EQ(Infrastructure::ErrorHandling::StdErrorHandler::errorLevelToString(
               Infrastructure::ErrorHandling::ErrorLevel::DEBUG), "DEBUG");
    EXPECT_EQ(Infrastructure::ErrorHandling::StdErrorHandler::errorLevelToString(
               Infrastructure::ErrorHandling::ErrorLevel::INFO), "INFO");
    EXPECT_EQ(Infrastructure::ErrorHandling::StdErrorHandler::errorLevelToString(
               Infrastructure::ErrorHandling::ErrorLevel::WARNING), "WARNING");
    EXPECT_EQ(Infrastructure::ErrorHandling::StdErrorHandler::errorLevelToString(
               Infrastructure::ErrorHandling::ErrorLevel::ERROR), "ERROR");
    EXPECT_EQ(Infrastructure::ErrorHandling::StdErrorHandler::errorLevelToString(
               Infrastructure::ErrorHandling::ErrorLevel::CRITICAL), "CRITICAL");
}

// 测试线程安全性
TEST(ErrorHandlerManagerTest, ThreadSafety) {
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    manager.clearHandlers();
    
    auto handler = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    handler->setMinLevel(Infrastructure::ErrorHandling::ErrorLevel::WARNING);
    manager.addErrorHandler(handler);
    
    const int threadCount = 10;
    const int operationsPerThread = 100;
    std::atomic<int> successCount(0);
    
    std::vector<std::thread> threads;
    
    // 创建多个线程同时进行错误处理操作
    for (int i = 0; i < threadCount; ++i) {
        threads.emplace_back([&, i]() {
            for (int j = 0; j < operationsPerThread; ++j) {
                int errorCode = i * 1000 + j;
                std::string errorMessage = "Thread " + std::to_string(i) + ", operation " + std::to_string(j);
                
                // 交替使用不同的错误级别
                auto level = (j % 2 == 0) ? Infrastructure::ErrorHandling::ErrorLevel::WARNING 
                                         : Infrastructure::ErrorHandling::ErrorLevel::ERROR;
                
                if (manager.handleError(errorCode, errorMessage, level, "ThreadSafetyTest")) {
                    successCount++;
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
    
    // 验证所有应该成功的操作都成功了
    // WARNING和ERROR级别应该被处理
    int expectedSuccess = threadCount * operationsPerThread; // 因为我们只使用了WARNING和ERROR级别
    EXPECT_EQ(successCount, expectedSuccess);
}

// 测试错误处理失败情况
TEST(ErrorHandlerManagerTest, ErrorHandlingFailure) {
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    manager.clearHandlers();
    
    // 没有处理器时，handleError应该返回false
    EXPECT_FALSE(manager.handleError(100, "No handlers", 
                                   Infrastructure::ErrorHandling::ErrorLevel::ERROR, "TestModule"));
    
    // 没有处理器时，handleException应该返回false
    try {
        throw std::runtime_error("No handlers");
    } catch (const std::exception& e) {
        EXPECT_FALSE(manager.handleException(e, 
                                          Infrastructure::ErrorHandling::ErrorLevel::ERROR, 
                                          "TestModule"));
    }
}