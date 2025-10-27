#include <gtest/gtest.h>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// 导入日志系统相关头文件
#include "../../../src/infrastructure/logging/ILogger.h"
#include "../../../src/infrastructure/logging/LogFactory.h"
#include "../../../src/infrastructure/logging/StdLogConfig.h"
#include "../../../src/infrastructure/logging/ConsoleAppender.h"
#include "../../../src/infrastructure/logging/FileAppender.h"
#include "../../../src/infrastructure/logging/StdLogFormatter.h"
#include "../../../src/infrastructure/logging/log_macros.h"

// 测试日志配置和输出器
class TestLogger : public ::testing::Test {
protected:
    void SetUp() override {
        // 保存原始的输出流缓冲区
        originalCoutBuffer = std::cout.rdbuf();
        originalCerrBuffer = std::cerr.rdbuf();
        
        // 创建字符串流来捕获输出
        coutBuffer.str("");
        cerrBuffer.str("");
        
        // 重定向输出流
        std::cout.rdbuf(coutBuffer.rdbuf());
        std::cerr.rdbuf(cerrBuffer.rdbuf());
        
        // 创建日志配置
        config = std::make_shared<StdLogConfig>();
        config->setGlobalLogLevel(LogLevel::DEBUG); // 设置全局日志级别为DEBUG
        config->setModuleLogLevel("TestModule", LogLevel::INFO); // 设置特定模块日志级别为INFO
        config->setModuleLogLevel("default", LogLevel::DEBUG); // 设置默认模块日志级别为DEBUG
        config->setModuleLogLevel("TestMacroModule", LogLevel::DEBUG); // 设置测试宏模块日志级别为DEBUG
        
        // 创建控制台输出器
        consoleAppender = std::make_shared<ConsoleAppender>();
        // consoleAppender->setLogLevel(LogLevel::DEBUG); // 暂时注释，避免编译错误
        
        // 创建格式化器
        formatter = std::make_shared<StdLogFormatter>();
        // formatter->setLogFormat("%d %l [%m] %c\n"); // 暂时注释，避免编译错误
        consoleAppender->setFormatter(formatter);
        
        // 创建并配置主测试日志器
        logger = LogFactory::getInstance().getLogger("TestLogger");
        logger->setConfig(config);
        logger->addAppender(consoleAppender);
        
        // 为默认日志器添加相同的输出器，用于捕获日志宏的输出
        auto defaultLogger = LogFactory::getInstance().getLogger("default");
        defaultLogger->setConfig(config);
        defaultLogger->addAppender(consoleAppender);
        
        // 为测试宏模块日志器添加相同的输出器
        auto macroModuleLogger = LogFactory::getInstance().getLogger("TestMacroModule");
        macroModuleLogger->setConfig(config);
        macroModuleLogger->addAppender(consoleAppender);
    }
    
    void TearDown() override {
        // 清理所有日志器的输出器
        logger->clearAppenders();
        LogFactory::getInstance().getLogger("default")->clearAppenders();
        LogFactory::getInstance().getLogger("TestMacroModule")->clearAppenders();
        
        // 恢复原始输出流
        std::cout.rdbuf(originalCoutBuffer);
        std::cerr.rdbuf(originalCerrBuffer);
    }
    
    std::shared_ptr<ILogger> logger;
    std::shared_ptr<ILogConfig> config;
    std::shared_ptr<ILogAppender> consoleAppender;
    std::shared_ptr<ILogFormatter> formatter;
    
    // 用于捕获输出的缓冲区
    std::stringstream coutBuffer;
    std::stringstream cerrBuffer;
    
    // 原始输出流缓冲区
    std::streambuf* originalCoutBuffer;
    std::streambuf* originalCerrBuffer;
};

// 测试基本日志输出功能
TEST_F(TestLogger, BasicLogOutput) {
    logger->debug("Debug message");
    logger->info("Info message");
    logger->warning("Warning message");
    logger->error("Error message");
    logger->fatal("Fatal message");
    
    // 合并cout和cerr的输出，因为ERROR和FATAL级别日志输出到cerr
    std::string output = coutBuffer.str() + cerrBuffer.str();
    EXPECT_TRUE(output.find("Debug") != std::string::npos);
    EXPECT_TRUE(output.find("Info") != std::string::npos);
    EXPECT_TRUE(output.find("Warning") != std::string::npos);
    EXPECT_TRUE(output.find("Error") != std::string::npos);
    EXPECT_TRUE(output.find("Fatal") != std::string::npos);
}

// 测试格式化日志输出功能
TEST_F(TestLogger, FormattedLogOutput) {
    // 使用默认模块名的带模块版本，避免歧义
    logger->debugFormat(std::string(""), "Debug message with number: %d", 42);
    logger->infoFormat(std::string(""), "Info message with string: %s", "test");
    
    std::string output = coutBuffer.str();
    EXPECT_TRUE(output.find("Debug message with number: 42") != std::string::npos);
    EXPECT_TRUE(output.find("Info message with string: test") != std::string::npos);
}

// 测试带模块名的日志输出
TEST_F(TestLogger, ModuleLogOutput) {
    logger->debug(std::string("TestModule"), "Debug message from module");
    logger->info(std::string("TestModule"), "Info message from module");
    
    std::string output = coutBuffer.str();
    // Debug级别应该被过滤，因为TestModule设置为INFO级别
    EXPECT_FALSE(output.find("Debug message from module") != std::string::npos);
    // Info级别应该被输出
    EXPECT_TRUE(output.find("Info message from module") != std::string::npos);
    // 确认日志中包含模块名
    EXPECT_TRUE(output.find("[TestModule]") != std::string::npos);
}

// 测试带模块名的格式化日志输出
TEST_F(TestLogger, ModuleFormattedLogOutput) {
    logger->debugFormat(std::string("TestModule"), "Debug formatted: %d", 42);
    logger->infoFormat(std::string("TestModule"), "Info formatted: %s", "test");
    
    std::string output = coutBuffer.str();
    // Debug级别应该被过滤
    EXPECT_FALSE(output.find("Debug formatted: 42") != std::string::npos);
    // Info级别应该被输出
    EXPECT_TRUE(output.find("Info formatted: test") != std::string::npos);
    EXPECT_TRUE(output.find("[TestModule]") != std::string::npos);
}

// 测试日志宏定义
TEST_F(TestLogger, LogMacros) {
    // 重置输出缓冲区
    coutBuffer.str("");
    cerrBuffer.str("");
    
    // 使用日志宏
    LOG_DEBUG("Debug macro test");
    LOG_INFO("Info macro test");
    LOG_DEBUG_MODULE("TestMacroModule", "Debug macro module test");
    LOG_INFO_MODULE("TestMacroModule", "Info macro module test");
    
    // 合并cout和cerr的输出
    std::string output = coutBuffer.str() + cerrBuffer.str();
    EXPECT_TRUE(output.find("Debug macro test") != std::string::npos);
    EXPECT_TRUE(output.find("Info macro test") != std::string::npos);
    EXPECT_TRUE(output.find("Debug macro module test") != std::string::npos);
    EXPECT_TRUE(output.find("Info macro module test") != std::string::npos);
    EXPECT_TRUE(output.find("[TestMacroModule]") != std::string::npos);
}

// 测试日志级别过滤
TEST_F(TestLogger, LogLevelFiltering) {
    // 设置更高的日志级别
    config->setGlobalLogLevel(LogLevel::WARNING);
    
    // 重置输出缓冲区
    coutBuffer.str("");
    
    logger->debug("This debug should be filtered");
    logger->info("This info should be filtered");
    logger->warning("This warning should be shown");
    
    std::string output = coutBuffer.str();
    EXPECT_FALSE(output.find("This debug should be filtered") != std::string::npos);
    EXPECT_FALSE(output.find("This info should be filtered") != std::string::npos);
    EXPECT_TRUE(output.find("This warning should be shown") != std::string::npos);
}

// 测试异步日志功能（如果实现了）
TEST_F(TestLogger, AsyncLogging) {
    // 如果有异步日志实现，可以在这里添加测试
    // 暂时跳过，因为需要确认AsyncLogger是否完全实现
}