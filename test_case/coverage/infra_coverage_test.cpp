#include <string>
#include <memory>
#include <thread>
#include <chrono>
#include <fstream>
#include <gtest/gtest.h>
#include "../../src/infrastructure/logging/logmanager.h"

// 日志管理器测试套件
class LogManagerTest : public ::testing::Test {
protected:
    LogManager* m_logManager;
    
    void SetUp() override {
        // 初始化日志系统
        m_logManager = LogManager::getInstance();
        m_logManager->initialize(LogLevel::DEBUG, "/tmp/test_log_manager.log");
        m_logManager->setConsoleOutputEnabled(false);
    }
    
    void TearDown() override {
        // 关闭日志系统
        m_logManager->shutdown();
        
        // 删除测试日志文件
        std::remove("/tmp/test_log_manager.log");
    }
};

// 测试LogManager初始化和记录日志
TEST_F(LogManagerTest, InitializeAndLogMessages) {
    // 测试不同级别的日志记录
    m_logManager->debug("This is a debug message");
    m_logManager->info("This is an info message");
    m_logManager->warning("This is a warning message");
    m_logManager->error("This is an error message");
    
    // 由于日志系统可能是异步的，给一点时间让日志写入
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    // 验证日志文件是否创建
    std::ifstream logFile("/tmp/test_log_manager.log");
    EXPECT_TRUE(logFile.good());
    logFile.close();
}

// 主函数，运行所有测试
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}