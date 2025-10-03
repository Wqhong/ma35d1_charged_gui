#include <gtest/gtest.h>
#include "log/logmanager.h"
#include "log/logconfig.h"
#include <fstream>
#include <filesystem>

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

// 测试LogConfig配置管理
TEST(LogConfigTest, ConfigManagement) {
    LogConfig* config = LogConfig::getInstance();
    ASSERT_TRUE(config != nullptr);
    
    // 测试默认配置
    ASSERT_EQ(config->getGlobalLogLevel(), LogLevel::INFO);
    ASSERT_FALSE(config->isConsoleOutputEnabled());
    ASSERT_TRUE(config->isFileOutputEnabled());
    ASSERT_EQ(config->getLogFilePath(), std::string("/tmp/charger_gui.log"));
    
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

// 测试LogConfig文件操作
TEST(LogConfigTest, FileOperations) {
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
    ASSERT_EQ(config->getLogFilePath(), std::string("/tmp/test_file.log"));
    ASSERT_EQ(config->getModuleLogLevel("module1"), LogLevel::ERROR);
    
    // 清理测试文件
    if (std::filesystem::exists(testConfigFile)) {
        std::filesystem::remove(testConfigFile);
    }
}

// 测试主函数
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}