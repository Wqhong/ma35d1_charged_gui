#include <iostream>
#include <gtest/gtest.h>
#include <string>

// 声明集成测试函数
int runEventBusIntegrationTests(int argc, char** argv);
int runLogSystemIntegrationTests(int argc, char** argv);

int main(int argc, char** argv) {
    // 初始化Google Test
    ::testing::InitGoogleTest(&argc, argv);
    
    std::cout << "=== 基础设施层集成测试套件 ===" << std::endl;
    std::cout << "1. 事件总线集成测试" << std::endl;
    std::cout << "2. 日志系统集成测试" << std::endl;
    
    int result = 0;
    
    // 运行事件总线集成测试
    std::cout << "\n===== 运行事件总线集成测试 =====" << std::endl;
    int eventBusResult = runEventBusIntegrationTests(argc, argv);
    result |= eventBusResult;
    
    // 运行日志系统集成测试
    std::cout << "\n===== 运行日志系统集成测试 =====" << std::endl;
    int logSystemResult = runLogSystemIntegrationTests(argc, argv);
    result |= logSystemResult;
    
    if (result == 0) {
        std::cout << "\n✅ 所有基础设施层集成测试通过!" << std::endl;
    } else {
        std::cout << "\n❌ 基础设施层集成测试有失败项!" << std::endl;
    }
    
    return result;
}