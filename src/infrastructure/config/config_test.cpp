#include "ConfigManager.h"
#include "ConfigSource.h"
#include "ConfigValidator.h"
#include <iostream>
#include <cassert>
#include <string>
#include <fstream>
#include <filesystem>

/**
 * @brief 配置管理器基本功能测试
 */
void testConfigManagerBasic() {
    std::cout << "=== 开始配置管理器基本功能测试 ===" << std::endl;
    
    // 获取配置管理器实例
    ConfigManager& configManager = ConfigManager::getInstance();
    
    // 设置测试配置文件路径
    std::string testConfigFile = "/tmp/test_config.ini";
    
    // 初始化配置管理器
    bool initialized = configManager.initialize(testConfigFile);
    std::cout << "初始化配置管理器: " << (initialized ? "成功" : "失败") << std::endl;
    assert(initialized);
    
    // 测试设置配置项
    std::cout << "测试设置配置项..." << std::endl;
    configManager.setString("app.name", "ChargerDemo");
    configManager.setInt("app.version", 100);
    configManager.setDouble("app.scale", 1.5);
    configManager.setBool("app.debug", true);
    
    // 测试获取配置项
    std::cout << "测试获取配置项..." << std::endl;
    assert(configManager.getString("app.name") == "ChargerDemo");
    assert(configManager.getInt("app.version") == 100);
    assert(configManager.getDouble("app.scale") == 1.5);
    assert(configManager.getBool("app.debug") == true);
    
    // 测试默认值
    std::cout << "测试默认值..." << std::endl;
    assert(configManager.getString("app.unknown", "default") == "default");
    assert(configManager.getInt("app.unknown", 42) == 42);
    assert(configManager.getDouble("app.unknown", 3.14) == 3.14);
    assert(configManager.getBool("app.unknown", false) == false);
    
    // 测试hasKey方法
    std::cout << "测试hasKey方法..." << std::endl;
    assert(configManager.hasKey("app.name"));
    assert(!configManager.hasKey("app.unknown"));
    
    // 测试保存配置
    std::cout << "测试保存配置..." << std::endl;
    bool saved = configManager.saveConfig();
    std::cout << "保存配置: " << (saved ? "成功" : "失败") << std::endl;
    assert(saved);
    
    // 测试移除配置项
    std::cout << "测试移除配置项..." << std::endl;
    configManager.removeKey("app.version");
    assert(!configManager.hasKey("app.version"));
    
    // 测试字符串列表
    std::cout << "测试字符串列表..." << std::endl;
    std::vector<std::string> features = {"charging", "payment", "monitoring"};
    configManager.setStringList("app.features", features);
    auto retrievedFeatures = configManager.getStringList("app.features");
    assert(retrievedFeatures.size() == features.size());
    
    // 测试配置变更监听器
    std::cout << "测试配置变更监听器..." << std::endl;
    int changeCount = 0;
    std::string changedKey;
    
    int listenerId = configManager.addChangeListener("app.name", 
        [&](const std::string& key, const std::any& oldValue, const std::any& newValue) {
            changeCount++;
            changedKey = key;
            std::cout << "监听器触发: 键=" << key 
                      << ", 旧值=" << (oldValue.has_value() ? std::any_cast<std::string>(oldValue) : "(无)")
                      << ", 新值=" << std::any_cast<std::string>(newValue) << std::endl;
        });
    
    // 修改配置触发监听器
    configManager.setString("app.name", "NewChargerDemo");
    assert(changeCount == 1);
    assert(changedKey == "app.name");
    
    // 移除监听器
    bool removed = configManager.removeChangeListener(listenerId);
    std::cout << "移除监听器: " << (removed ? "成功" : "失败") << std::endl;
    assert(removed);
    
    // 再次修改配置，不应触发监听器
    changeCount = 0;
    configManager.setString("app.name", "FinalChargerDemo");
    assert(changeCount == 0);
    
    // 测试重载配置
    std::cout << "测试重载配置..." << std::endl;
    bool reloaded = configManager.reloadConfig();
    std::cout << "重载配置: " << (reloaded ? "成功" : "失败") << std::endl;
    
    // 清理资源
    configManager.shutdown();
    
    std::cout << "=== 配置管理器基本功能测试通过 ===" << std::endl;
}

/**
 * @brief 主测试函数
 */
int main() {
    try {
        testConfigManagerBasic();
        
        // 测试配置源和验证器集成
        std::cout << "测试配置源和验证器集成..." << std::endl;
        {
            // 创建临时测试配置文件
            const std::string testConfigFile = "/tmp/integration_test_config.ini";
            std::ofstream testFile(testConfigFile);
            testFile << "test.int.value=50\n";
            testFile << "test.invalid.int=150\n";
            testFile << "test.ip.address=192.168.1.1\n";
            testFile << "test.invalid.ip=not-an-ip\n";
            testFile.close();
            
            // 重新初始化配置管理器
            ConfigManager::getInstance().shutdown();
            ConfigManager::getInstance().initialize(testConfigFile);
            
            // 添加范围验证器
            ConfigManager::getInstance().addConfigValidator(std::make_shared<RangeValidator<int>>(1, 100, "test.int.value"));
            
            // 添加正则表达式验证器
            ConfigManager::getInstance().addConfigValidator(std::make_shared<RegexValidator>(
                R"(^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$)", "test.ip.address"));
            
            // 重载配置并验证
            ConfigManager::getInstance().reloadConfig();
            
            // 验证有效的配置项应该存在
            assert(ConfigManager::getInstance().hasKey("test.int.value"));
            assert(ConfigManager::getInstance().hasKey("test.ip.address"));
            
            // 验证无效的配置项应该被过滤掉
            assert(!ConfigManager::getInstance().hasKey("test.invalid.int"));
            assert(!ConfigManager::getInstance().hasKey("test.invalid.ip"));
            
            // 验证值的正确性
            assert(ConfigManager::getInstance().getInt("test.int.value", 0) == 50);
            assert(ConfigManager::getInstance().getString("test.ip.address", "") == "192.168.1.1");
            
            // 清理临时文件
            std::filesystem::remove(testConfigFile);
            std::cout << "配置源和验证器集成测试通过" << std::endl;
        }
        
        std::cout << "所有测试通过!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "测试失败: " << e.what() << std::endl;
        return 1;
    }
}