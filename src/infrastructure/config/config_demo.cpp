#include "ConfigManager.h"
#include <iostream>
#include <thread>
#include <chrono>

/**
 * @brief 配置管理系统演示程序
 */
int main() {
    std::cout << "=== ConfigManager Demo ===" << std::endl;

    // 获取配置管理器实例
    ConfigManager& configManager = ConfigManager::getInstance();
    std::string configFile = "./config_demo.ini";

    // 初始化配置管理器
    std::cout << "Initializing ConfigManager with file: " << configFile << std::endl;
    bool initialized = configManager.initialize(configFile);
    if (!initialized) {
        std::cerr << "Failed to initialize ConfigManager!" << std::endl;
        return 1;
    }

    std::cout << "ConfigManager initialized successfully." << std::endl;

    // 添加配置变更监听器
    std::cout << "\nAdding config change listeners..." << std::endl;
    int generalListenerId = configManager.addChangeListener("", [](const std::string& key, const std::any& oldValue, const std::any& newValue) {
        std::cout << "[General Listener] Config changed: " << key << ", Old value: " << 
            (oldValue.has_value() ? "has value" : "no value") << ", New value: " << 
            (newValue.has_value() ? "has value" : "no value") << std::endl;
    });

    int specificListenerId = configManager.addChangeListener("app.name", [](const std::string& key, const std::any& oldValue, const std::any& newValue) {
        std::cout << "[Specific Listener] App name changed from '";
        if (oldValue.has_value() && oldValue.type() == typeid(std::string)) {
            std::cout << std::any_cast<std::string>(oldValue);
        } else {
            std::cout << "(none)";
        }
        std::cout << "' to '";
        if (newValue.has_value() && newValue.type() == typeid(std::string)) {
            std::cout << std::any_cast<std::string>(newValue);
        } else {
            std::cout << "(none)";
        }
        std::cout << "'" << std::endl;
    });

    std::cout << "Added general listener with ID: " << generalListenerId << std::endl;
    std::cout << "Added specific listener with ID: " << specificListenerId << std::endl;

    // 设置不同类型的配置项
    std::cout << "\nSetting various types of config values..." << std::endl;
    configManager.setString("app.name", "ConfigDemoApp");
    configManager.setInt("app.version.major", 1);
    configManager.setInt("app.version.minor", 0);
    configManager.setInt("app.version.patch", 0);
    configManager.setBool("app.debug", true);
    configManager.setDouble("app.timeout", 30.5);
    
    std::vector<std::string> features = {"logging", "events", "configuration"};
    configManager.setStringList("app.features", features);

    // 读取和显示配置项
    std::cout << "\nReading and displaying config values..." << std::endl;
    std::cout << "App name: " << configManager.getString("app.name") << std::endl;
    std::cout << "App version: " << configManager.getInt("app.version.major") << "." << 
        configManager.getInt("app.version.minor") << "." << 
        configManager.getInt("app.version.patch") << std::endl;
    std::cout << "Debug mode: " << (configManager.getBool("app.debug") ? "true" : "false") << std::endl;
    std::cout << "Timeout: " << configManager.getDouble("app.timeout") << " seconds" << std::endl;
    
    std::vector<std::string> readFeatures = configManager.getStringList("app.features");
    std::cout << "Features: ";
    for (size_t i = 0; i < readFeatures.size(); i++) {
        std::cout << readFeatures[i];
        if (i < readFeatures.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << std::endl;

    // 测试配置项是否存在
    std::cout << "\nTesting existence of config keys..." << std::endl;
    std::cout << "'app.name' exists: " << (configManager.hasKey("app.name") ? "true" : "false") << std::endl;
    std::cout << "'app.nonexistent' exists: " << (configManager.hasKey("app.nonexistent") ? "true" : "false") << std::endl;

    // 测试默认值
    std::cout << "\nTesting default values..." << std::endl;
    std::cout << "Existing key with default: " << configManager.getString("app.name", "DefaultApp") << std::endl;
    std::cout << "Non-existent key with default: " << configManager.getString("app.nonexistent", "DefaultValue") << std::endl;
    std::cout << "Non-existent int with default: " << configManager.getInt("app.nonexistent", 42) << std::endl;

    // 保存配置到文件
    std::cout << "\nSaving config to file..." << std::endl;
    bool saved = configManager.saveConfig();
    std::cout << "Config saved: " << (saved ? "success" : "failed") << std::endl;

    // 修改一些配置项
    std::cout << "\nModifying some config values..." << std::endl;
    configManager.setString("app.name", "ModifiedConfigDemo");
    configManager.setBool("app.debug", false);
    
    // 重新加载配置
    std::cout << "\nReloading config from file..." << std::endl;
    bool reloaded = configManager.reloadConfig();
    std::cout << "Config reloaded: " << (reloaded ? "success" : "failed") << std::endl;
    
    // 检查重新加载后的配置
    std::cout << "\nChecking config after reload..." << std::endl;
    std::cout << "App name after reload: " << configManager.getString("app.name") << std::endl;
    std::cout << "Debug mode after reload: " << (configManager.getBool("app.debug") ? "true" : "false") << std::endl;

    // 测试移除配置项
    std::cout << "\nTesting removal of config keys..." << std::endl;
    bool removed = configManager.removeKey("app.timeout");
    std::cout << "Remove 'app.timeout': " << (removed ? "success" : "failed") << std::endl;
    std::cout << "'app.timeout' exists after removal: " << (configManager.hasKey("app.timeout") ? "true" : "false") << std::endl;

    // 获取所有配置项的键名
    std::cout << "\nListing all config keys..." << std::endl;
    std::vector<std::string> allKeys = configManager.getAllKeys();
    for (const std::string& key : allKeys) {
        std::cout << "- " << key << std::endl;
    }

    // 移除配置变更监听器
    std::cout << "\nRemoving config change listeners..." << std::endl;
    bool generalRemoved = configManager.removeChangeListener(generalListenerId);
    bool specificRemoved = configManager.removeChangeListener(specificListenerId);
    std::cout << "Remove general listener: " << (generalRemoved ? "success" : "failed") << std::endl;
    std::cout << "Remove specific listener: " << (specificRemoved ? "success" : "failed") << std::endl;

    // 测试线程安全
    std::cout << "\nTesting thread safety..." << std::endl;
    std::thread thread1([&]() {
        for (int i = 0; i < 5; i++) {
            std::string key = "thread1.value";
            configManager.setInt(key, i);
            std::cout << "Thread 1 set " << key << " = " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    });

    std::thread thread2([&]() {
        for (int i = 0; i < 5; i++) {
            std::string key = "thread2.value";
            configManager.setString(key, "value_" + std::to_string(i));
            std::cout << "Thread 2 set " << key << " = value_" << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    });

    // 等待线程完成
    thread1.join();
    thread2.join();

    // 显示线程设置的配置
    std::cout << "\nDisplaying thread-set config values..." << std::endl;
    std::cout << "thread1.value: " << configManager.getInt("thread1.value") << std::endl;
    std::cout << "thread2.value: " << configManager.getString("thread2.value") << std::endl;

    // 清理
    std::cout << "\nCleaning up..." << std::endl;
    configManager.shutdown();

    std::cout << "\nConfigManager demo completed successfully!" << std::endl;
    return 0;
}