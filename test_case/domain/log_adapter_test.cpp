#include <gtest/gtest.h>
#include <fstream>
#include <string>
#include <cstdio>
#include "../include/test_utils.h"
#include "../../src/infrastructure/logging/new_logmacros.h"
#include "../../src/infrastructure/logging/log_adapter.h"
#include "../../src/infrastructure/logging/logutils.h"

// 测试日志文件路径
const std::string TEST_LOG_FILE = "/tmp/test_log_adapter.log";

/**
 * @brief 清理测试日志文件
 */
void cleanupTestLogFile() {
    std::remove(TEST_LOG_FILE.c_str());
}

/**
 * @brief 检查日志文件中是否包含特定内容
 * @param content 要检查的内容
 * @return 是否包含
 */
bool checkLogContains(const std::string& content) {
    std::ifstream logFile(TEST_LOG_FILE);
    if (!logFile.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(logFile, line)) {
        if (line.find(content) != std::string::npos) {
            logFile.close();
            return true;
        }
    }
    
    logFile.close();
    return false;
}

/**
 * @brief 日志适配器测试类
 */
class LogAdapterTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 清理测试日志文件
        cleanupTestLogFile();
        
        // 初始化日志系统
        LogManagerAdapter::getInstance()->initialize(LogLevel::DEBUG, TEST_LOG_FILE, 1024 * 1024);
    }
    
    void TearDown() override {
        // 关闭日志系统
        LogManagerAdapter::getInstance()->shutdown();
    }
};

/**
 * @brief 测试LogManagerAdapter的基本日志功能
 */
TEST_F(LogAdapterTest, BasicLogging) {
    // 测试不同级别的日志
    LogManagerAdapter::getInstance()->debug("This is a debug message");
    LogManagerAdapter::getInstance()->info("This is an info message");
    LogManagerAdapter::getInstance()->warning("This is a warning message");
    LogManagerAdapter::getInstance()->error("This is an error message");
    LogManagerAdapter::getInstance()->fatal("This is a fatal message");
    
    // 刷新日志缓冲区
    LogManagerAdapter::getInstance()->shutdown();
    
    // 检查日志文件中是否包含所有日志
    EXPECT_TRUE(checkLogContains("This is a debug message"));
    EXPECT_TRUE(checkLogContains("This is an info message"));
    EXPECT_TRUE(checkLogContains("This is a warning message"));
    EXPECT_TRUE(checkLogContains("This is an error message"));
    EXPECT_TRUE(checkLogContains("This is a fatal message"));
}

/**
 * @brief 测试LogManagerAdapter的格式化日志功能
 */
TEST_F(LogAdapterTest, FormattedLogging) {
    // 测试格式化日志
    LogManagerAdapter::getInstance()->debug("Debug: %d + %d = %d", 1, 2, 3);
    LogManagerAdapter::getInstance()->info("Info: %s is %d years old", "John", 30);
    
    // 刷新日志缓冲区
    LogManagerAdapter::getInstance()->shutdown();
    
    // 检查日志文件中是否包含格式化后的内容
    EXPECT_TRUE(checkLogContains("Debug: 1 + 2 = 3"));
    EXPECT_TRUE(checkLogContains("Info: John is 30 years old"));
}

/**
 * @brief 测试LogManagerAdapter的日志级别控制
 */
TEST_F(LogAdapterTest, LogLevelControl) {
    // 设置日志级别为WARNING
    LogManagerAdapter::getInstance()->setLogLevel(LogLevel::WARNING);
    
    // 尝试输出不同级别的日志
    LogManagerAdapter::getInstance()->debug("This debug message should not appear");
    LogManagerAdapter::getInstance()->info("This info message should not appear");
    LogManagerAdapter::getInstance()->warning("This warning message should appear");
    LogManagerAdapter::getInstance()->error("This error message should appear");
    
    // 刷新日志缓冲区
    LogManagerAdapter::getInstance()->shutdown();
    
    // 检查日志文件内容
    EXPECT_FALSE(checkLogContains("This debug message should not appear"));
    EXPECT_FALSE(checkLogContains("This info message should not appear"));
    EXPECT_TRUE(checkLogContains("This warning message should appear"));
    EXPECT_TRUE(checkLogContains("This error message should appear"));
}

/**
 * @brief 测试LogConfigAdapter的功能
 */
TEST_F(LogAdapterTest, LogConfigAdapter) {
    auto config = LogConfigAdapter::getInstance();
    
    // 测试获取和设置全局日志级别
    EXPECT_EQ(config->getGlobalLogLevel(), LogLevel::DEBUG);
    config->setGlobalLogLevel(LogLevel::INFO);
    EXPECT_EQ(config->getGlobalLogLevel(), LogLevel::INFO);
    
    // 测试获取和设置日志文件路径
    EXPECT_EQ(config->getLogFilePath(), TEST_LOG_FILE);
    config->setLogFilePath("/tmp/new_test_log.log");
    EXPECT_EQ(config->getLogFilePath(), "/tmp/new_test_log.log");
    
    // 测试获取和设置最大文件大小
    size_t originalSize = config->getMaxFileSize();
    config->setMaxFileSize(2 * 1024 * 1024);
    EXPECT_EQ(config->getMaxFileSize(), 2 * 1024 * 1024);
    
    // 恢复原始设置
    config->setLogFilePath(TEST_LOG_FILE);
    config->setMaxFileSize(originalSize);
}

/**
 * @brief 测试新日志宏的功能
 */
TEST_F(LogAdapterTest, NewLogMacros) {
    // 测试标准日志函数
    logDebug("This is a debug log using function");
    logInfo("This is an info log using function");
    logWarning("This is a warning log using function");
    logError("This is an error log using function");
    logFatal("This is a fatal log using function");
    
    // 测试带模块名的日志函数
    logDebugModule("TestModule", "This is a debug log with module name");
    logInfoModule("TestModule", "This is an info log with module name");
    
    // 刷新日志缓冲区
    LogManagerAdapter::getInstance()->shutdown();
    
    // 检查日志文件内容
    EXPECT_TRUE(checkLogContains("This is a debug log using function"));
    EXPECT_TRUE(checkLogContains("This is an info log using function"));
    EXPECT_TRUE(checkLogContains("This is a warning log using function"));
    EXPECT_TRUE(checkLogContains("This is an error log using function"));
    EXPECT_TRUE(checkLogContains("This is a fatal log using function"));
    EXPECT_TRUE(checkLogContains("This is a debug log with module name"));
    EXPECT_TRUE(checkLogContains("This is an info log with module name"));
    EXPECT_TRUE(checkLogContains("[TestModule]"));
    EXPECT_TRUE(checkLogContains("This is a debug log with module name"));
    EXPECT_TRUE(checkLogContains("This is an info log with module name"));
}

/**
 * @brief 测试日志级别检查宏
 */
TEST_F(LogAdapterTest, LogLevelCheckMacros) {
    // 默认日志级别是DEBUG，所以所有级别都应该启用
    EXPECT_TRUE(IS_DEBUG_ENABLED);
    EXPECT_TRUE(IS_INFO_ENABLED);
    EXPECT_TRUE(IS_WARNING_ENABLED);
    EXPECT_TRUE(IS_ERROR_ENABLED);
    EXPECT_TRUE(IS_FATAL_ENABLED);
    
    // 测试带模块名的日志级别检查宏
    EXPECT_TRUE(IS_LOG_DEBUG_ENABLED("TestModule"));
    
    // 设置日志级别为WARNING
    LogManagerAdapter::getInstance()->setLogLevel(LogLevel::WARNING);
    
    // 检查日志级别
    EXPECT_FALSE(IS_DEBUG_ENABLED);
    EXPECT_FALSE(IS_INFO_ENABLED);
    EXPECT_TRUE(IS_WARNING_ENABLED);
    EXPECT_TRUE(IS_ERROR_ENABLED);
    EXPECT_TRUE(IS_FATAL_ENABLED);
}

/**
 * @brief 测试辅助函数
 */
TEST_F(LogAdapterTest, HelperFunctions) {
    // 测试获取LogManager实例的辅助函数
    EXPECT_NE(getLogManagerInstance(), nullptr);
    
    // 测试获取LogConfig实例的辅助函数
    EXPECT_NE(getLogConfigInstance(), nullptr);
    
    // 清理并测试initializeLogging和shutdownLogging函数
    cleanupTestLogFile();
    LogManagerAdapter::getInstance()->shutdown();
    
    EXPECT_TRUE(initializeLogging(LogLevel::DEBUG, TEST_LOG_FILE, 1024 * 1024));
    
    // 写入一条日志以验证初始化成功
    LogManagerAdapter::getInstance()->info("Test log after initializeLogging");
    shutdownLogging();
    
    EXPECT_TRUE(checkLogContains("Test log after initializeLogging"));
}

// 主函数
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}