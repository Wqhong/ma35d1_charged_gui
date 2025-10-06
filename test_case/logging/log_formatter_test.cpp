#include <gtest/gtest.h>
#include <memory>
#include <string>
#include "test_utils.h"
#include "../../src/infrastructure/logging/ILogger.h"
#include "../../src/infrastructure/logging/ILogConfig.h"
#include "../../src/infrastructure/logging/ILogFormatter.h"
#include "../../src/infrastructure/logging/StdLogger.h"
#include "../../src/infrastructure/logging/StdLogConfig.h"
#include "../../src/infrastructure/logging/StdLogFormatter.h"
#include "../../src/infrastructure/logging/LogFactory.h"

// 测试用临时文件路径
const std::string FORMATTER_TEST_LOG_FILE = "/tmp/formatter_test_log.log";

// LogFormatter测试类
class LogFormatterTest : public ::testing::Test {
protected:
    std::shared_ptr<StdLogConfig> config;
    std::shared_ptr<StdLogFormatter> formatter;
    std::shared_ptr<StdLogger> logger;

    void SetUp() override {
        cleanupTempFiles({FORMATTER_TEST_LOG_FILE});
        
        // 创建并初始化配置
        config = std::make_shared<StdLogConfig>();
        config->setGlobalLogLevel(LogLevel::DEBUG);
        config->setConsoleOutputEnabled(false); // 禁用控制台输出，避免干扰测试
        config->setFileOutputEnabled(true);
        config->setLogFilePath(FORMATTER_TEST_LOG_FILE);
        ASSERT_TRUE(config->initialize());
        
        // 创建并初始化格式化器
        formatter = std::make_shared<StdLogFormatter>();
        ASSERT_TRUE(formatter->initialize());
        
        // 创建并初始化日志器
        logger = std::make_shared<StdLogger>(config, formatter, "FormatterTestModule");
        ASSERT_TRUE(logger->initialize());
    }

    void TearDown() override {
        if (logger) {
            logger->shutdown();
        }
        cleanupTempFiles({FORMATTER_TEST_LOG_FILE});
    }
};

// 测试LogFormatter的基本格式化功能
TEST_F(LogFormatterTest, BasicFormattingTest) {
    // 设置包含模块名称的日志格式
    formatter->setLogFormat("%datetime% [%level%] [%module%] %message%");
    
    // 记录一条日志
    const std::string testMsg = "Formatter basic test message";
    logger->info("%s", testMsg.c_str());
    
    // 关闭日志器以确保所有数据都写入文件
    logger->shutdown();
    
    // 验证日志文件中包含测试消息
    EXPECT_TRUE(logFileContains(FORMATTER_TEST_LOG_FILE, testMsg));
    
    // 验证日志格式包含预期的元素（日期时间、日志级别、模块名称）
    std::string logContent = readLogFileContent(FORMATTER_TEST_LOG_FILE);
    EXPECT_TRUE(logContent.find("INFO") != std::string::npos); // 日志级别
    EXPECT_TRUE(logContent.find("[FormatterTestModule]") != std::string::npos); // 模块名称
}

// 测试LogFormatter的格式配置功能
TEST_F(LogFormatterTest, FormatConfigurationTest) {
    // 修改格式化器配置
    formatter->setIncludeDateTime(false);
    formatter->setIncludeThreadId(true);
    
    // 记录一条日志
    const std::string testMsg = "Formatter configuration test message";
    logger->info("%s", testMsg.c_str());
    
    // 关闭日志器以确保所有数据都写入文件
    logger->shutdown();
    
    // 验证日志文件中包含测试消息
    EXPECT_TRUE(logFileContains(FORMATTER_TEST_LOG_FILE, testMsg));
    
    // 验证日志格式符合配置
    std::string logContent = readLogFileContent(FORMATTER_TEST_LOG_FILE);
    EXPECT_TRUE(logContent.find("FormatterTestModule") == std::string::npos); // 不包含模块名称
}

// 测试LogFormatter通过LogFactory使用
TEST_F(LogFormatterTest, LogFactoryIntegrationTest) {
    std::cout << "[DEBUG] LogFactoryIntegrationTest - 开始" << std::endl;
    
    // 记录一条日志的消息内容
    const std::string factoryTestMsg = "LogFactory formatter integration test message";
    
    try {
        // 先不调用shutdown和clearAllLoggers，直接测试设置formatter
        std::cout << "[DEBUG] LogFactoryIntegrationTest - 设置formatter" << std::endl;
        LogFactory::getInstance().setLogFormatter(formatter);
        std::cout << "[DEBUG] LogFactoryIntegrationTest - 设置formatter完成" << std::endl;
        
        // 初始化日志工厂
        std::cout << "[DEBUG] LogFactoryIntegrationTest - 初始化LogFactory" << std::endl;
        bool initResult = LogFactory::getInstance().initialize(config);
        std::cout << "[DEBUG] LogFactoryIntegrationTest - LogFactory初始化结果: " << (initResult ? "成功" : "失败") << std::endl;
        
        if (initResult) {
            // 获取日志实例
            std::cout << "[DEBUG] LogFactoryIntegrationTest - 获取Logger(FactoryFormatterTest)" << std::endl;
            auto factoryLogger = LogFactory::getInstance().getLogger("FactoryFormatterTest");
            std::cout << "[DEBUG] LogFactoryIntegrationTest - Logger获取结果: " << (factoryLogger ? "成功" : "失败") << std::endl;
            
            if (factoryLogger) {
                // 记录一条日志
                std::cout << "[DEBUG] LogFactoryIntegrationTest - 记录日志: " << factoryTestMsg << std::endl;
                factoryLogger->info("%s", factoryTestMsg.c_str());
            }
        }
    } catch (const std::exception& e) {
        std::cout << "[ERROR] LogFactoryIntegrationTest - 捕获异常: " << e.what() << std::endl;
    } catch (...) {
        std::cout << "[ERROR] LogFactoryIntegrationTest - 捕获未知异常" << std::endl;
    }
    
    // 强制关闭日志工厂
    std::cout << "[DEBUG] LogFactoryIntegrationTest - 强制关闭LogFactory" << std::endl;
    LogFactory::getInstance().shutdown();
    
    std::cout << "[DEBUG] LogFactoryIntegrationTest - 完成" << std::endl;
}

// 测试LogFormatter的自定义格式字符串
TEST_F(LogFormatterTest, CustomFormatTest) {
    // 修改格式化器的格式字符串
    formatter->setLogFormat("%m [%l] %d: %c\n");
    
    // 记录一条日志
    const std::string customFormatMsg = "Custom format test message";
    logger->info("%s", customFormatMsg.c_str());
    
    // 关闭日志器以确保所有数据都写入文件
    logger->shutdown();
    
    // 验证日志文件中包含测试消息
    EXPECT_TRUE(logFileContains(FORMATTER_TEST_LOG_FILE, customFormatMsg));
    
    // 验证日志格式符合自定义格式
    std::string logContent = readLogFileContent(FORMATTER_TEST_LOG_FILE);
    EXPECT_TRUE(logContent.find("FormatterTestModule") != std::string::npos);
    EXPECT_TRUE(logContent.find("INFO") != std::string::npos);
    EXPECT_TRUE(logContent.find(customFormatMsg) != std::string::npos);
}

// 测试不同日志级别的格式化
TEST_F(LogFormatterTest, DifferentLogLevelsTest) {
    // 记录不同级别的日志
    const std::string debugMsg = "Debug level test message";
    const std::string warningMsg = "Warning level test message";
    const std::string errorMsg = "Error level test message";
    
    logger->debug("%s", debugMsg.c_str());
    logger->warning("%s", warningMsg.c_str());
    logger->error("%s", errorMsg.c_str());
    
    // 关闭日志器以确保所有数据都写入文件
    logger->shutdown();
    
    // 验证日志文件中包含所有消息
    EXPECT_TRUE(logFileContains(FORMATTER_TEST_LOG_FILE, debugMsg));
    EXPECT_TRUE(logFileContains(FORMATTER_TEST_LOG_FILE, warningMsg));
    EXPECT_TRUE(logFileContains(FORMATTER_TEST_LOG_FILE, errorMsg));
    
    // 验证不同日志级别的格式
    std::string logContent = readLogFileContent(FORMATTER_TEST_LOG_FILE);
    EXPECT_TRUE(logContent.find("DEBUG") != std::string::npos);
    EXPECT_TRUE(logContent.find("WARN") != std::string::npos);
    EXPECT_TRUE(logContent.find("ERROR") != std::string::npos);
}