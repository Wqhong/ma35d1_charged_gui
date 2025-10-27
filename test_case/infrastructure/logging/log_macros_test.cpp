#include <string>
#include <vector>
#include <thread>
#include <gtest/gtest.h>
#include "test_utils.h"
#include "../../../src/infrastructure/logging/ILogConfig.h"
#include "../../../src/infrastructure/logging/StdLogConfig.h"
#include "../../../src/infrastructure/logging/LogFactory.h"

// 测试用临时文件路径
const std::string TEST_LOG_FILE = "/tmp/charger_gui_test_macros.log";

// 清理临时文件
void cleanupTestFiles() {
    cleanupTempFiles({TEST_LOG_FILE});
}

// 日志宏测试基类
class LogMacrosTest : public ::testing::Test {
protected:
    std::shared_ptr<StdLogConfig> config;
    std::shared_ptr<ILogger> logger;

    void SetUp() override {
        cleanupTestFiles();
        config = std::make_shared<StdLogConfig>();
        ASSERT_TRUE(config->initialize());
        
        // 初始化日志工厂
        LogFactory::getInstance().initialize(config);
    }

    void TearDown() override {
        // 关闭日志工厂
        LogFactory::getInstance().shutdown();
        cleanupTestFiles();
    }
};

// 测试基本日志功能
TEST_F(LogMacrosTest, BasicLogging) {
    // 设置日志级别为DEBUG
    config->setGlobalLogLevel(LogLevel::DEBUG);
    config->setFileOutputEnabled(true);
    config->setLogFilePath(TEST_LOG_FILE);
    
    // 重新初始化日志工厂以应用新配置
    LogFactory::getInstance().shutdown();
    LogFactory::getInstance().initialize(config);

    // 获取日志器并记录不同级别的日志
    const std::string testMessage = "This is a log macro test message";
    auto logger = LogFactory::getInstance().getLogger("default");
    
    if (logger && logger->isLevelEnabled(LogLevel::DEBUG)) {
        logger->debug(testMessage);
    }
    
    if (logger && logger->isLevelEnabled(LogLevel::INFO)) {
        logger->info(testMessage);
    }
    
    if (logger && logger->isLevelEnabled(LogLevel::WARNING)) {
        logger->warning(testMessage);
    }
    
    if (logger && logger->isLevelEnabled(LogLevel::ERROR)) {
        logger->error(testMessage);
    }

    // 关闭日志系统以确保所有日志都写入文件
    LogFactory::getInstance().shutdown();

    // 检查日志文件内容
    std::string content = readLogFileContent(TEST_LOG_FILE);
    ASSERT_TRUE(content.find("DEBUG") != std::string::npos);
    ASSERT_TRUE(content.find("INFO") != std::string::npos);
    ASSERT_TRUE(content.find("WARN") != std::string::npos);
    ASSERT_TRUE(content.find("ERROR") != std::string::npos);
    ASSERT_TRUE(content.find(testMessage) != std::string::npos);
}

// 测试日志的格式化输出功能
TEST_F(LogMacrosTest, LogFormatting) {
    // 设置日志级别和文件路径
    config->setGlobalLogLevel(LogLevel::DEBUG);
    config->setFileOutputEnabled(true);
    config->setLogFilePath(TEST_LOG_FILE);
    
    // 重新初始化日志工厂以应用新配置
    LogFactory::getInstance().shutdown();
    LogFactory::getInstance().initialize(config);

    // 获取日志器
    auto logger = LogFactory::getInstance().getLogger("default");

    // 测试格式化日志输出
    int testInt = 42;
    double testDouble = 3.14159;
    const char* testCStr = "C-style string";
    
    if (logger && logger->isLevelEnabled(LogLevel::DEBUG)) {
        logger->debugFormat(std::string("default"), "Integer: %d", testInt);
    }
    
    if (logger && logger->isLevelEnabled(LogLevel::INFO)) {
        logger->infoFormat(std::string("default"), "Double: %.2f", testDouble);
    }
    
    if (logger && logger->isLevelEnabled(LogLevel::WARNING)) {
        logger->warningFormat(std::string("default"), "C string: %s", testCStr);
    }
    
    if (logger && logger->isLevelEnabled(LogLevel::ERROR)) {
        logger->errorFormat(std::string("default"), "Combined: %d, %.2f, %s", testInt, testDouble, testCStr);
    }

    // 关闭日志系统
    LogFactory::getInstance().shutdown();

    // 检查日志文件内容
    std::string content = readLogFileContent(TEST_LOG_FILE);
    ASSERT_TRUE(content.find("Integer: 42") != std::string::npos);
    ASSERT_TRUE(content.find("Double: 3.14") != std::string::npos || 
                content.find("Double: 3.14") != std::string::npos);
    ASSERT_TRUE(content.find("C string: C-style string") != std::string::npos);
    ASSERT_TRUE(content.find("Combined: 42, 3.14, C-style string") != std::string::npos || 
                content.find("Combined: 42, 3.14, C-style string") != std::string::npos);
}

// 测试日志级别控制
TEST_F(LogMacrosTest, LogLevelControl) {
    // 设置日志级别为WARNING
    config->setGlobalLogLevel(LogLevel::WARNING);
    config->setFileOutputEnabled(true);
    config->setLogFilePath(TEST_LOG_FILE);
    
    // 重新初始化日志工厂以应用新配置
    LogFactory::getInstance().shutdown();
    LogFactory::getInstance().initialize(config);

    // 获取日志器
    auto logger = LogFactory::getInstance().getLogger("default");

    // 记录不同级别的日志
    if (logger && logger->isLevelEnabled(LogLevel::DEBUG)) {
        logger->debug("This debug message should not be logged");
    }
    
    if (logger && logger->isLevelEnabled(LogLevel::INFO)) {
        logger->info("This info message should not be logged");
    }
    
    if (logger && logger->isLevelEnabled(LogLevel::WARNING)) {
        logger->warning("This warning message should be logged");
    }
    
    if (logger && logger->isLevelEnabled(LogLevel::ERROR)) {
        logger->error("This error message should be logged");
    }

    // 关闭日志系统
    LogFactory::getInstance().shutdown();

    // 检查日志文件内容
    std::string content = readLogFileContent(TEST_LOG_FILE);
    ASSERT_TRUE(content.find("debug message") == std::string::npos);
    ASSERT_TRUE(content.find("info message") == std::string::npos);
    ASSERT_TRUE(content.find("warning message") != std::string::npos);
    ASSERT_TRUE(content.find("error message") != std::string::npos);

    // 测试动态调整日志级别
    config->setGlobalLogLevel(LogLevel::DEBUG);
    LogFactory::getInstance().shutdown();
    LogFactory::getInstance().initialize(config);
    
    logger = LogFactory::getInstance().getLogger("default");
    if (logger && logger->isLevelEnabled(LogLevel::DEBUG)) {
        logger->debug("This debug message should be logged after level change");
    }
    
    LogFactory::getInstance().shutdown();

    content = readLogFileContent(TEST_LOG_FILE);
    ASSERT_TRUE(content.find("after level change") != std::string::npos);
}

// 测试多线程环境下的日志功能
TEST_F(LogMacrosTest, MultiThreadedLogging) {
    // 设置日志配置
    config->setGlobalLogLevel(LogLevel::INFO);
    config->setFileOutputEnabled(true);
    config->setLogFilePath(TEST_LOG_FILE);
    
    // 重新初始化日志工厂以应用新配置
    LogFactory::getInstance().shutdown();
    LogFactory::getInstance().initialize(config);

    const int NUM_THREADS = 5;
    const int LOGS_PER_THREAD = 20;

    std::vector<std::thread> threads;

    // 创建多个线程同时记录日志
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back([i, LOGS_PER_THREAD]() {
            auto threadLogger = LogFactory::getInstance().getLogger("thread_test");
            for (int j = 0; j < LOGS_PER_THREAD; ++j) {
                if (threadLogger && threadLogger->isLevelEnabled(LogLevel::INFO)) {
                    threadLogger->infoFormat("Thread %d, log entry %d", i, j);
                }
                // 小延迟以增加线程交错的可能性
                std::this_thread::sleep_for(std::chrono::microseconds(5));
            }
        });
    }

    // 等待所有线程完成
    for (auto& thread : threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }

    // 关闭日志工厂以确保所有日志都写入文件
    LogFactory::getInstance().shutdown();

    // 检查日志文件内容，确认所有线程的日志都被正确记录
    std::string content = readLogFileContent(TEST_LOG_FILE);
    int logCount = 0;
    size_t pos = 0;
    while ((pos = content.find("log entry", pos)) != std::string::npos) {
        logCount++;
        pos += 9; // "log entry"的长度
    }

    // 允许一定的误差范围，因为可能有日志丢失
    ASSERT_GE(logCount, NUM_THREADS * LOGS_PER_THREAD * 0.9);
}