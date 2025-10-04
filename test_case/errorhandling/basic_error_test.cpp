#include <gtest/gtest.h>
#include "../../src/infrastructure/errorhandling/ErrorHandlerManager.h"
#include "../../src/infrastructure/errorhandling/StdErrorHandler.h"

// 最基本的错误处理功能测试
TEST(BasicErrorTest, ManagerInitialization) {
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    manager.clearHandlers();
    
    // 验证初始状态
    EXPECT_EQ(manager.getHandlerCount(), 0);
}

TEST(BasicErrorTest, AddRemoveHandler) {
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    manager.clearHandlers();
    
    auto handler = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    
    // 测试添加处理器
    EXPECT_TRUE(manager.addErrorHandler(handler));
    EXPECT_EQ(manager.getHandlerCount(), 1);
    
    // 测试移除处理器
    EXPECT_TRUE(manager.removeErrorHandler(handler));
    EXPECT_EQ(manager.getHandlerCount(), 0);
}

TEST(BasicErrorTest, HandleErrorBasic) {
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    manager.clearHandlers();
    
    auto handler = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();
    manager.addErrorHandler(handler);
    
    // 不验证输出，只测试handleError函数的返回值
    EXPECT_TRUE(manager.handleError(100, "Test error message", 
                                  Infrastructure::ErrorHandling::ErrorLevel::ERROR, "TestModule"));
}

TEST(BasicErrorTest, NoHandlers) {
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();
    manager.clearHandlers();
    
    // 没有处理器时，handleError应该返回false
    EXPECT_FALSE(manager.handleError(100, "No handlers", 
                                   Infrastructure::ErrorHandling::ErrorLevel::ERROR, "TestModule"));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}