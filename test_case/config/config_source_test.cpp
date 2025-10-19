#include "ConfigSource.h"
#include <iostream>
#include <fstream>
#include <cassert>
#include <string>
#include <map>
#include <filesystem>
#include <thread>
#include <chrono>

// 测试配置源的功能
int main() {
    std::cout << "开始配置源测试..." << std::endl;
    
    // 创建临时测试配置文件
    const std::string testConfigFile = "/tmp/test_config.ini";
    std::ofstream testFile(testConfigFile);
    testFile << "# 测试配置文件\n";
    testFile << "app.name=TestApp\n";
    testFile << "app.version=1.0.0\n";
    testFile << "app.debug=true\n";
    testFile << "server.port=8080\n";
    testFile << "server.ip=192.168.1.1\n";
    testFile.close();
    
    // 测试文件配置源
    std::cout << "测试 FileConfigSource..." << std::endl;
    {
        FileConfigSource fileSource(testConfigFile);
        std::map<std::string, std::string> configMap;
        
        // 测试加载配置
        bool loadResult = fileSource.loadConfig(configMap);
        assert(loadResult == true);
        assert(configMap.size() == 5);
        assert(configMap["app.name"] == "TestApp");
        assert(configMap["app.version"] == "1.0.0");
        assert(configMap["app.debug"] == "true");
        assert(configMap["server.port"] == "8080");
        assert(configMap["server.ip"] == "192.168.1.1");
        
        std::cout << "配置加载测试通过" << std::endl;
        
        // 测试获取文件路径
        assert(fileSource.getFilePath() == testConfigFile);
        std::cout << "获取文件路径测试通过" << std::endl;
        
        // 测试设置文件路径
        fileSource.setFilePath("/tmp/new_config.ini");
        assert(fileSource.getFilePath() == "/tmp/new_config.ini");
        std::cout << "设置文件路径测试通过" << std::endl;
        
        // 测试配置文件是否变更（此时应该没有变更）
        assert(fileSource.isConfigChanged() == false);
        std::cout << "配置未变更测试通过" << std::endl;
        
        // 修改配置文件内容，测试配置变更检测
        std::ofstream updateFile(testConfigFile);
        updateFile << "# 更新后的测试配置文件\n";
        updateFile << "app.name=UpdatedApp\n";
        updateFile.close();
        
        // 恢复文件路径以便测试变更检测
        fileSource.setFilePath(testConfigFile);
        
        // 等待一小段时间确保文件时间戳有变化
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        
        // 测试配置文件是否变更（此时应该已变更）
        assert(fileSource.isConfigChanged() == true);
        std::cout << "配置变更检测测试通过" << std::endl;
        
        // 重新加载配置并验证
        configMap.clear();
        loadResult = fileSource.loadConfig(configMap);
        assert(loadResult == true);
        assert(configMap["app.name"] == "UpdatedApp");
        std::cout << "更新后配置加载测试通过" << std::endl;
        
        // 再次检查，此时应该没有变更
        assert(fileSource.isConfigChanged() == false);
        std::cout << "变更后重置状态测试通过" << std::endl;
    }
    
    // 测试不存在的配置文件
    std::cout << "测试不存在的配置文件..." << std::endl;
    {
        FileConfigSource invalidSource("/tmp/nonexistent_config.ini");
        std::map<std::string, std::string> configMap;
        bool loadResult = invalidSource.loadConfig(configMap);
        assert(loadResult == false);
        assert(configMap.empty());
        
        std::cout << "不存在配置文件测试通过" << std::endl;
    }
    
    // 清理临时文件
    std::filesystem::remove(testConfigFile);
    std::filesystem::remove("/tmp/new_config.ini");
    
    std::cout << "所有配置源测试通过！" << std::endl;
    return 0;
}