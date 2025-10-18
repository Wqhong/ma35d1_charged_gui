#include "logmanager.h"
#include "logconfig.h"
#include "ILogger.h"
#include "LogFactory.h"
#include "AsyncLogger.h"
#include "ConsoleAppender.h"
#include "FileAppender.h"
#include "StdLogConfig.h"
#include "StdLogFormatter.h"
#include <gtest/gtest.h>
#include <thread>
#include <chrono>
#include <fstream>
#include <filesystem>

// 测试日志管理器的基本功能
TEST(LogManagerTest, BasicFunctionality) {
    LogManager* logger = LogManager::getInstance();
    ASSERT_NE(logger, nullptr);
    
    // 测试初始化
    bool initialized = logger->initialize(LogLevel::DEBUG, "/tmp/log_test.log", 1024);
    EXPECT_TRUE(initialized);
    
    // 测试日志级别设置
    logger->setLogLevel(LogLevel::INFO);
    EXPECT_EQ(logger->getLogLevel(), LogLevel::INFO);
    
    // 测试控制台输出设置
    logger->setConsoleOutputEnabled(true);
    EXPECT_TRUE(logger->isConsoleOutputEnabled());
    
    // 测试日志输出（我们只验证不崩溃）
    logger->debug("This debug log should not appear");
    logger->info("This info log should appear");
    logger->warning("This warning log");
    logger->error("This error log");
    
    // 关闭日志系统
    logger->shutdown();
}

// 测试日志文件输出
TEST(LogManagerTest, FileOutput) {
    const std::string logFilePath = "/tmp/log_file_test.log";
    
    // 清理之前的测试文件
    if (std::filesystem::exists(logFilePath)) {
        std::filesystem::remove(logFilePath);
    }
    
    LogManager* logger = LogManager::getInstance();
    ASSERT_NE(logger, nullptr);
    
    // 初始化日志系统，启用文件输出
    bool initialized = logger->initialize(LogLevel::INFO, logFilePath, 1024);
    EXPECT_TRUE(initialized);
    
    // 写入一些日志
    const std::string testMessage = "TEST_MESSAGE_" + std::to_string(std::time(nullptr));
    logger->info("Test message: %s", testMessage.c_str());
    
    // 刷新并关闭
    logger->shutdown();
    
    // 验证日志文件存在且包含测试消息
    EXPECT_TRUE(std::filesystem::exists(logFilePath));
    
    std::ifstream logFile(logFilePath);
    std::string logContent((std::istreambuf_iterator<char>(logFile)), 
                           std::istreambuf_iterator<char>());
    logFile.close();
    
    EXPECT_TRUE(logContent.find(testMessage) != std::string::npos);
    
    // 清理测试文件
    std::filesystem::remove(logFilePath);
}

// 测试日志配置
TEST(LogConfigTest, ConfigManagement) {
    LogConfig* config = LogConfig::getInstance();
    ASSERT_NE(config, nullptr);
    
    // 测试默认配置初始化
    config->initializeDefaultConfig();
    EXPECT_EQ(config->getGlobalLogLevel(), LogLevel::INFO);
    EXPECT_FALSE(config->isConsoleOutputEnabled());
    
    // 测试配置修改
    config->setGlobalLogLevel(LogLevel::DEBUG);
    config->setConsoleOutputEnabled(true);
    config->setLogFilePath("/tmp/custom_log.log");
    config->setMaxFileSize(2048);
    
    EXPECT_EQ(config->getGlobalLogLevel(), LogLevel::DEBUG);
    EXPECT_TRUE(config->isConsoleOutputEnabled());
    EXPECT_EQ(config->getLogFilePath(), std::string("/tmp/custom_log.log"));
    EXPECT_EQ(config->getMaxFileSize(), 2048);
    
    // 测试模块级别的日志配置
    config->setModuleLogLevel("TEST_MODULE", LogLevel::WARNING);
    EXPECT_EQ(config->getModuleLogLevel("TEST_MODULE"), LogLevel::WARNING);
    EXPECT_EQ(config->getModuleLogLevel("UNKNOWN_MODULE"), LogLevel::DEBUG); // 默认使用全局级别
}

// 测试日志工厂
TEST(LogFactoryTest, FactoryFunctionality) {
    LogFactory& factory = LogFactory::getInstance();
    
    // 创建并设置配置
    auto config = std::make_shared<StdLogConfig>();
    config->setGlobalLogLevel(LogLevel::INFO);
    
    bool initialized = factory.initialize(config);
    EXPECT_TRUE(initialized);
    
    // 获取默认日志实例
    auto defaultLogger = factory.getLogger();
    ASSERT_NE(defaultLogger, nullptr);
    
    // 获取模块日志实例
    auto moduleLogger = factory.getLogger("TEST_MODULE");
    ASSERT_NE(moduleLogger, nullptr);
    
    // 验证日志级别
    EXPECT_EQ(defaultLogger->getLogLevel(), LogLevel::INFO);
    
    // 清理
    factory.shutdown();
}

// 测试线程安全性
TEST(LogManagerTest, ThreadSafety) {
    LogManager* logger = LogManager::getInstance();
    ASSERT_NE(logger, nullptr);
    
    // 初始化日志系统
    bool initialized = logger->initialize(LogLevel::INFO, "/tmp/log_thread_test.log", 1024);
    EXPECT_TRUE(initialized);
    
    // 创建多个线程同时写入日志
    const int threadCount = 5;
    const int logsPerThread = 100;
    std::vector<std::thread> threads;
    
    for (int t = 0; t < threadCount; ++t) {
        threads.emplace_back([logger, t, logsPerThread]() {
            for (int i = 0; i < logsPerThread; ++i) {
                logger->info("Thread %d, log %d", t, i);
                // 短暂休眠以增加并发冲突的可能性
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        });
    }
    
    // 等待所有线程完成
    for (auto& thread : threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    
    // 关闭日志系统
    logger->shutdown();
    
    // 验证日志文件大小合理
    if (std::filesystem::exists("/tmp/log_thread_test.log")) {
        EXPECT_TRUE(std::filesystem::file_size("/tmp/log_thread_test.log") > 0);
        // 清理测试文件
        std::filesystem::remove("/tmp/log_thread_test.log");
    }
}

// 测试异步日志器
TEST(AsyncLoggerTest, BasicFunctionality) {
    // 创建控制台appender作为目标
    auto consoleAppender = std::make_shared<ConsoleAppender>();
    bool consoleInit = consoleAppender->initialize();
    EXPECT_TRUE(consoleInit);
    
    // 创建异步日志器
    auto asyncLogger = std::make_shared<AsyncLogger>(consoleAppender, 1024);
    bool asyncInit = asyncLogger->initialize();
    EXPECT_TRUE(asyncInit);
    
    // 创建日志事件并写入
    LogEvent event(LogLevel::INFO, "TEST", "This is an async log test");
    bool appended = asyncLogger->append(event);
    EXPECT_TRUE(appended);
    
    // 等待异步写入完成
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    // 刷新并关闭
    asyncLogger->flush();
    asyncLogger->close();
}

// 不需要单独的main函数，由测试框架提供