#include "../../src/infrastructure/logging/logmanager.h"
#include "../../src/infrastructure/logging/logconfig.h"
#include <gtest/gtest.h>
#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>
#include <vector>

// 日志系统集成测试套件
class LogSystemIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 清理日志系统
        LogManager::getInstance()->shutdown();
        
        // 确保测试开始前日志文件不存在
        m_testLogFilePath = "/tmp/test_infra_log.log";
        std::remove(m_testLogFilePath.c_str());
        
        // 初始化日志配置
        LogConfig* config = LogConfig::getInstance();
        config->initializeDefaultConfig();
        config->setFileOutputEnabled(true);
        config->setLogFilePath(m_testLogFilePath);
        config->setGlobalLogLevel(LogLevel::DEBUG);
        
        // 初始化日志系统
        LogManager::getInstance()->initialize(config);
        
        // 确保日志系统已初始化
        ASSERT_TRUE(LogManager::getInstance()->isConsoleOutputEnabled() || 
                    LogManager::getInstance()->getLogLevel() == LogLevel::DEBUG);
    }
    
    void TearDown() override {
        // 强制刷新并关闭日志系统
        LogManager::getInstance()->shutdown();
        
        // 删除测试日志文件
        std::remove(m_testLogFilePath.c_str());
    }
    
    std::string m_testLogFilePath;
    
    // 辅助函数：检查日志文件是否包含特定内容
    bool checkLogContains(const std::string& content) {
        // 额外等待确保文件写入完成
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        
        std::ifstream logFile(m_testLogFilePath);
        if (!logFile.is_open()) {
            std::cerr << "Failed to open log file: " << m_testLogFilePath << std::endl;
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
    
    // 辅助函数：获取日志文件中的条目数量
    int getLogEntryCount() {
        // 额外等待确保文件写入完成
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        
        std::ifstream logFile(m_testLogFilePath);
        if (!logFile.is_open()) {
            std::cerr << "Failed to open log file: " << m_testLogFilePath << std::endl;
            return 0;
        }
        
        int count = 0;
        std::string line;
        while (std::getline(logFile, line)) {
            count++;
        }
        
        logFile.close();
        return count;
    }
};

// 测试基本日志记录功能
TEST_F(LogSystemIntegrationTest, BasicLogging) {
    // 记录各级别日志
    LogManager::getInstance()->debug("This is a debug message");
    LogManager::getInstance()->info("This is an info message");
    LogManager::getInstance()->warning("This is a warning message");
    LogManager::getInstance()->error("This is an error message");
    
    // 等待日志写入完成
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    
    // 检查日志文件是否包含所有日志消息
    EXPECT_TRUE(checkLogContains("DEBUG"));
    EXPECT_TRUE(checkLogContains("INFO"));
    EXPECT_TRUE(checkLogContains("WARNING"));
    EXPECT_TRUE(checkLogContains("ERROR"));
    
    // 检查日志条目数量
    int entryCount = getLogEntryCount();
    std::cout << "BasicLogging: Expected at least 4 entries, got " << entryCount << std::endl;
    EXPECT_GE(entryCount, 4); // 至少有4条日志
}

// 测试日志级别过滤
TEST_F(LogSystemIntegrationTest, LogLevelFiltering) {
    // 设置日志级别为WARNING
    LogManager::getInstance()->setLogLevel(LogLevel::WARNING);
    
    // 记录各级别日志
    LogManager::getInstance()->debug("This debug message should not be logged");
    LogManager::getInstance()->info("This info message should not be logged");
    LogManager::getInstance()->warning("This warning message should be logged");
    LogManager::getInstance()->error("This error message should be logged");
    
    // 等待日志写入完成
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    
    // 检查日志文件内容
    EXPECT_FALSE(checkLogContains("DEBUG"));
    EXPECT_FALSE(checkLogContains("INFO"));
    EXPECT_TRUE(checkLogContains("WARNING"));
    EXPECT_TRUE(checkLogContains("ERROR"));
    
    // 恢复默认日志级别
    LogManager::getInstance()->setLogLevel(LogLevel::DEBUG);
}

// 测试日志配置功能
TEST_F(LogSystemIntegrationTest, LogConfiguration) {
    // 修改日志配置
    std::string newLogFilePath = "/tmp/test_infra_log_config.log";
    std::remove(newLogFilePath.c_str()); // 确保新文件不存在
    
    // 关闭当前日志系统
    LogManager::getInstance()->shutdown();
    
    // 修改配置
    LogConfig* config = LogConfig::getInstance();
    config->setLogFilePath(newLogFilePath);
    config->setMaxFileSize(1024 * 10); // 10KB
    config->setGlobalLogLevel(LogLevel::INFO);
    
    // 重新初始化日志管理器使配置生效
    LogManager::getInstance()->initialize(config);
    
    // 记录日志
    LogManager::getInstance()->debug("This debug message should not be logged");
    LogManager::getInstance()->info("This info message should be logged in new file");
    
    // 等待日志写入完成
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    
    // 检查新日志文件是否存在并包含相应内容
    std::ifstream newLogFile(newLogFilePath);
    EXPECT_TRUE(newLogFile.is_open());
    
    bool containsInfoMessage = false;
    bool containsDebugMessage = false;
    std::string line;
    while (std::getline(newLogFile, line)) {
        if (line.find("INFO") != std::string::npos && 
            line.find("logged in new file") != std::string::npos) {
            containsInfoMessage = true;
        }
        if (line.find("DEBUG") != std::string::npos) {
            containsDebugMessage = true;
        }
    }
    
    newLogFile.close();
    EXPECT_TRUE(containsInfoMessage);
    EXPECT_FALSE(containsDebugMessage);
    
    // 清理
    std::remove(newLogFilePath.c_str());
}

// 测试多线程环境下的日志记录
TEST_F(LogSystemIntegrationTest, MultiThreadedLogging) {
    const int threadCount = 5;
    const int logsPerThread = 50;
    
    // 创建多个线程同时记录日志
    std::vector<std::thread> threads;
    for (int i = 0; i < threadCount; i++) {
        threads.push_back(std::thread([i, logsPerThread]() {
            for (int j = 0; j < logsPerThread; j++) {
                char buffer[100];
                snprintf(buffer, sizeof(buffer), "Thread %d log %d", i, j);
                LogManager::getInstance()->info(buffer);
            }
        }));
    }
    
    // 等待所有线程完成
    for (auto& thread : threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    
    // 等待日志写入完成
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    // 检查日志条目数量是否符合预期
    int entryCount = getLogEntryCount();
    std::cout << "MultiThreadedLogging: Expected at least " << threadCount * logsPerThread 
              << " entries, got " << entryCount << std::endl;
    EXPECT_GE(entryCount, threadCount * logsPerThread);
}

// 测试性能和压力
TEST_F(LogSystemIntegrationTest, PerformanceAndStress) {
    const int logCount = 1000;
    
    // 记录开始时间
    auto startTime = std::chrono::high_resolution_clock::now();
    
    // 记录大量日志
    for (int i = 0; i < logCount; i++) {
        char buffer[100];
        snprintf(buffer, sizeof(buffer), "Performance test log entry %d", i);
        LogManager::getInstance()->info(buffer);
    }
    
    // 等待日志写入完成
    std::this_thread::sleep_for(std::chrono::milliseconds(800));
    
    // 计算执行时间
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
    
    std::cout << "Logged " << logCount << " entries in " << duration.count() << " ms" << std::endl;
    
    // 检查日志文件是否包含预期数量的条目
    int entryCount = getLogEntryCount();
    std::cout << "PerformanceAndStress: Expected at least " << logCount 
              << " entries, got " << entryCount << std::endl;
    EXPECT_GE(entryCount, logCount);
}

// 外部函数，用于在主入口中调用
int runLogSystemIntegrationTests(int argc, char** argv) {
    // 初始化Google Test
    testing::InitGoogleTest(&argc, argv);
    
    // 运行所有测试
    std::cout << "Running Log System Integration Tests..." << std::endl;
    int result = RUN_ALL_TESTS();
    
    return result;
}