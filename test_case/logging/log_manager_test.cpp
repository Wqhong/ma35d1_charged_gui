#include <gtest/gtest.h>
#include "logmanager.h"
#include "logconfig.h"
#include <fstream>
#include <filesystem>
#include <vector>
#include <thread>
#include <atomic>

// 测试临时日志文件路径
const std::string TEST_LOG_FILE = "/tmp/charger_gui_test.log";

// 清除测试日志文件
void cleanupTestLogFile() {
    if (std::filesystem::exists(TEST_LOG_FILE)) {
        std::filesystem::remove(TEST_LOG_FILE);
    }
}

// 读取日志文件内容
std::string readLogFileContent() {
    std::ifstream logFile(TEST_LOG_FILE);
    if (!logFile.is_open()) {
        return "";
    }
    std::string content((std::istreambuf_iterator<char>(logFile)),
                        std::istreambuf_iterator<char>());
    logFile.close();
    return content;
}

// 测试LogManager初始化
TEST(LogManagerTest, Initialize) {
    cleanupTestLogFile();

    LogManager* logger = LogManager::getInstance();
    ASSERT_TRUE(logger != nullptr);

    // 测试使用默认配置初始化
    bool result = logger->initialize(LogLevel::INFO);
    ASSERT_TRUE(result);
    ASSERT_TRUE(logger->isLevelEnabled(LogLevel::INFO));
    ASSERT_FALSE(logger->isLevelEnabled(LogLevel::DEBUG));

    // 关闭日志系统
    logger->shutdown();
}

// 测试LogManager基本功能
TEST(LogManagerTest, BasicFunctionality) {
    cleanupTestLogFile();

    LogManager* logger = LogManager::getInstance();
    ASSERT_TRUE(logger != nullptr);

    // 使用文件路径初始化
    bool result = logger->initialize(LogLevel::DEBUG, TEST_LOG_FILE);
    ASSERT_TRUE(result);

    // 验证日志级别设置正确
    ASSERT_TRUE(logger->isLevelEnabled(LogLevel::DEBUG));
    ASSERT_TRUE(logger->isLevelEnabled(LogLevel::INFO));
    ASSERT_TRUE(logger->isLevelEnabled(LogLevel::WARNING));
    ASSERT_TRUE(logger->isLevelEnabled(LogLevel::ERROR));
    ASSERT_TRUE(logger->isLevelEnabled(LogLevel::FATAL));

    // 记录一条测试日志
    const std::string testMsg = "Basic functionality test message";
    logger->info("%s", testMsg.c_str());

    // 关闭日志系统
    logger->shutdown();

    // 验证日志文件存在且包含测试消息
    ASSERT_TRUE(std::filesystem::exists(TEST_LOG_FILE));
    std::string content = readLogFileContent();
    ASSERT_TRUE(content.find(testMsg) != std::string::npos);
}

// 测试LogManager日志记录功能
TEST(LogManagerTest, Logging) {
    cleanupTestLogFile();

    LogManager* logger = LogManager::getInstance();
    logger->initialize(LogLevel::DEBUG, TEST_LOG_FILE);

    // 记录不同级别的日志
    const std::string testMessage = "This is a test message";
    logger->debug("%s", testMessage.c_str());
    logger->info("%s", testMessage.c_str());
    logger->warning("%s", testMessage.c_str());
    logger->error("%s", testMessage.c_str());
    logger->fatal("%s", testMessage.c_str());

    // 关闭日志系统以确保所有日志都写入文件
    logger->shutdown();

    // 检查日志文件内容
    std::string content = readLogFileContent();
    ASSERT_TRUE(content.find("DEBUG") != std::string::npos);
    ASSERT_TRUE(content.find("INFO") != std::string::npos);
    ASSERT_TRUE(content.find("WARNING") != std::string::npos);
    ASSERT_TRUE(content.find("ERROR") != std::string::npos);
    ASSERT_TRUE(content.find("FATAL") != std::string::npos);
    ASSERT_TRUE(content.find(testMessage) != std::string::npos);
}

// 测试LogManager日志级别控制
TEST(LogManagerTest, LogLevelControl) {
    cleanupTestLogFile();

    LogManager* logger = LogManager::getInstance();
    logger->initialize(LogLevel::WARNING, TEST_LOG_FILE);

    // 记录不同级别的日志
    logger->debug("This debug message should not be logged");
    logger->info("This info message should not be logged");
    logger->warning("This warning message should be logged");
    logger->error("This error message should be logged");

    // 关闭日志系统
    logger->shutdown();

    // 检查日志文件内容
    std::string content = readLogFileContent();
    ASSERT_TRUE(content.find("debug message") == std::string::npos);
    ASSERT_TRUE(content.find("info message") == std::string::npos);
    ASSERT_TRUE(content.find("warning message") != std::string::npos);
    ASSERT_TRUE(content.find("error message") != std::string::npos);

    // 测试动态调整日志级别
    logger->initialize(LogLevel::DEBUG, TEST_LOG_FILE);
    logger->debug("This debug message should be logged after level change");
    logger->shutdown();

    content = readLogFileContent();
    ASSERT_TRUE(content.find("after level change") != std::string::npos);
}

// 测试LogConfig配置管理 - 注意：这里使用独立的实现，不依赖其他文件的测试夹具
TEST(LogConfigStandaloneTest, ConfigManagement) {
    LogConfig* config = LogConfig::getInstance();
    ASSERT_TRUE(config != nullptr);

    // 测试默认配置
    ASSERT_EQ(config->getGlobalLogLevel(), LogLevel::INFO);
    ASSERT_FALSE(config->isConsoleOutputEnabled());
    ASSERT_TRUE(config->isFileOutputEnabled());
    ASSERT_FALSE(config->getLogFilePath().empty());

    // 测试修改配置
    config->setGlobalLogLevel(LogLevel::DEBUG);
    config->setConsoleOutputEnabled(true);
    config->setLogFilePath("/tmp/test_config.log");

    ASSERT_EQ(config->getGlobalLogLevel(), LogLevel::DEBUG);
    ASSERT_TRUE(config->isConsoleOutputEnabled());
    ASSERT_EQ(config->getLogFilePath(), std::string("/tmp/test_config.log"));

    // 测试模块级配置
    const std::string testModule = "test_module";
    config->setModuleLogLevel(testModule, LogLevel::WARNING);
    ASSERT_EQ(config->getModuleLogLevel(testModule), LogLevel::WARNING);

    // 测试重置默认配置
    config->initializeDefaultConfig();
    ASSERT_EQ(config->getGlobalLogLevel(), LogLevel::INFO);
}

// 测试LogConfig文件操作 - 使用独立的测试套件
TEST(LogConfigStandaloneTest, FileOperations) {
    const std::string testConfigFile = "/tmp/charger_gui_test_config.ini";

    // 清理测试文件
    if (std::filesystem::exists(testConfigFile)) {
        std::filesystem::remove(testConfigFile);
    }

    LogConfig* config = LogConfig::getInstance();

    // 修改配置
    config->setGlobalLogLevel(LogLevel::DEBUG);
    config->setConsoleOutputEnabled(true);
    config->setLogFilePath("/tmp/test_file.log");
    config->setModuleLogLevel("module1", LogLevel::ERROR);

    // 保存配置到文件
    bool saveResult = config->saveToFile(testConfigFile);
    ASSERT_TRUE(saveResult);
    ASSERT_TRUE(std::filesystem::exists(testConfigFile));

    // 重置配置
    config->initializeDefaultConfig();

    // 从文件加载配置
    bool loadResult = config->loadFromFile(testConfigFile);
    ASSERT_TRUE(loadResult);

    // 检查加载的配置
    ASSERT_EQ(config->getGlobalLogLevel(), LogLevel::DEBUG);
    ASSERT_TRUE(config->isConsoleOutputEnabled());
    ASSERT_FALSE(config->getLogFilePath().empty());

    // 清理测试文件
    if (std::filesystem::exists(testConfigFile)) {
        std::filesystem::remove(testConfigFile);
    }
}

// 测试LogManager在多线程环境下的日志记录
TEST(LogManagerTest, MultiThreadedLogging) {
    cleanupTestLogFile();

    LogManager* logger = LogManager::getInstance();
    logger->initialize(LogLevel::INFO, TEST_LOG_FILE);

    const int NUM_THREADS = 5;
    const int LOGS_PER_THREAD = 20;

    std::vector<std::thread> threads;

    // 创建多个线程同时记录日志
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back([i, LOGS_PER_THREAD, logger]() {
            for (int j = 0; j < LOGS_PER_THREAD; ++j) {
                logger->info("Thread %d, log entry %d", i, j);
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

    // 关闭日志系统以确保所有日志都写入文件
    logger->shutdown();

    // 检查日志文件内容
    std::string content = readLogFileContent();

    // 验证每个线程的日志都被记录
    for (int i = 0; i < NUM_THREADS; ++i) {
        bool found = false;
        for (int j = 0; j < LOGS_PER_THREAD; ++j) {
            std::string expected = "Thread " + std::to_string(i) + ", log entry " + std::to_string(j);
            if (content.find(expected) != std::string::npos) {
                found = true;
                break;
            }
        }
        ASSERT_TRUE(found) << "Logs from thread " << i << " were not found";
    }
}

// 测试LogManager性能和压力
TEST(LogManagerTest, PerformanceAndStress) {
    cleanupTestLogFile();

    LogManager* logger = LogManager::getInstance();
    logger->initialize(LogLevel::INFO, TEST_LOG_FILE);

    const int NUM_LOG_ENTRIES = 10000;

    // 记录大量日志并测量时间
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < NUM_LOG_ENTRIES; ++i) {
        logger->info("Performance test log entry %d", i);
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    // 关闭日志系统
    logger->shutdown();

    // 验证日志文件存在且有内容
    std::string content = readLogFileContent();
    ASSERT_FALSE(content.empty());

    // 计算日志记录速度
    double logsPerSecond = NUM_LOG_ENTRIES / (duration / 1000.0);

    // 输出性能指标（不会导致测试失败）
    std::cout << "Performance test: " << NUM_LOG_ENTRIES << " logs in " << duration << " ms (" << logsPerSecond << " logs/sec)" << std::endl;
}