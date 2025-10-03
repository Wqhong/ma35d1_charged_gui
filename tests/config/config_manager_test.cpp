#include <gtest/gtest.h>
#include "configmanager.h"
#include <fstream>
#include <vector>
#include <thread>
#include <atomic>
#include <string>
#include <algorithm>

// 测试临时配置文件路径
const std::string TEST_CONFIG_FILE = "/tmp/charger_gui_test_config.ini";

// 清除测试配置文件
void cleanupTestConfigFile() {
    // 使用C++14兼容的文件存在检查
    std::ifstream file(TEST_CONFIG_FILE);
    bool exists = file.good();
    file.close();
    
    if (exists) {
        // 使用C++14兼容的文件删除方法
        std::remove(TEST_CONFIG_FILE.c_str());
    }
}

// 测试ConfigManager单例获取
TEST(ConfigManagerTest, Singleton) {
    ConfigManager* config1 = ConfigManager::getInstance();
    ConfigManager* config2 = ConfigManager::getInstance();
    
    ASSERT_TRUE(config1 != nullptr);
    ASSERT_TRUE(config2 != nullptr);
    ASSERT_EQ(config1, config2);
}

// 测试默认配置初始化
TEST(ConfigManagerTest, DefaultConfig) {
    ConfigManager* config = ConfigManager::getInstance();
    config->initializeDefaultConfig();
    
    // 检查默认配置项
    ASSERT_EQ(config->getValue("application.name"), "ChargerGUI");
    ASSERT_EQ(config->getValue("application.version"), "1.0.0");
    ASSERT_FALSE(config->getBoolValue("application.debug_mode"));
    ASSERT_EQ(config->getValue("ipc.socket_path"), "/tmp/charger_gui.sock");
    ASSERT_EQ(config->getIntValue("ipc.timeout_ms"), 5000);
    ASSERT_EQ(config->getDoubleValue("charging.max_current"), 32.0);
    ASSERT_TRUE(config->getBoolValue("ui.fullscreen"));
}

// 测试字符串类型配置
TEST(ConfigManagerTest, StringConfig) {
    ConfigManager* config = ConfigManager::getInstance();
    
    // 设置字符串配置
    const std::string testKey = "test.string_key";
    const std::string testValue = "test_string_value";
    config->setValue(testKey, testValue);
    
    // 验证配置值
    ASSERT_EQ(config->getValue(testKey), testValue);
    ASSERT_EQ(config->getValue("non_existent_key", "default_value"), "default_value");
    ASSERT_FALSE(config->hasKey("non_existent_key"));
}

// 测试整数类型配置
TEST(ConfigManagerTest, IntConfig) {
    ConfigManager* config = ConfigManager::getInstance();
    
    // 设置整数配置
    const std::string testKey = "test.int_key";
    const int testValue = 42;
    config->setIntValue(testKey, testValue);
    
    // 验证配置值
    ASSERT_EQ(config->getIntValue(testKey), testValue);
    ASSERT_EQ(config->getIntValue("non_existent_int_key", 100), 100);
    
    // 测试类型转换
    ASSERT_EQ(config->getValue(testKey), "42");
}

// 测试浮点数类型配置
TEST(ConfigManagerTest, DoubleConfig) {
    ConfigManager* config = ConfigManager::getInstance();
    
    // 设置浮点数配置
    const std::string testKey = "test.double_key";
    const double testValue = 3.14159;
    config->setDoubleValue(testKey, testValue);
    
    // 验证配置值
    ASSERT_DOUBLE_EQ(config->getDoubleValue(testKey), testValue);
    ASSERT_DOUBLE_EQ(config->getDoubleValue("non_existent_double_key", 2.71828), 2.71828);
    
    // 测试类型转换
    ASSERT_TRUE(config->getValue(testKey).find("3.14159") != std::string::npos);
}

// 测试布尔类型配置
TEST(ConfigManagerTest, BoolConfig) {
    ConfigManager* config = ConfigManager::getInstance();
    
    // 设置布尔配置
    const std::string testKeyTrue = "test.bool_key_true";
    const std::string testKeyFalse = "test.bool_key_false";
    config->setBoolValue(testKeyTrue, true);
    config->setBoolValue(testKeyFalse, false);
    
    // 验证配置值
    ASSERT_TRUE(config->getBoolValue(testKeyTrue));
    ASSERT_FALSE(config->getBoolValue(testKeyFalse));
    ASSERT_TRUE(config->getBoolValue("non_existent_bool_key", true));
    
    // 测试类型转换
    ASSERT_EQ(config->getValue(testKeyTrue), "true");
    ASSERT_EQ(config->getValue(testKeyFalse), "false");
}

// 测试配置文件保存和加载
TEST(ConfigManagerTest, FileOperations) {
    cleanupTestConfigFile();
    
    ConfigManager* config = ConfigManager::getInstance();
    config->initializeDefaultConfig();
    
    // 修改一些配置
    config->setValue("custom.string", "custom_value");
    config->setIntValue("custom.int", 12345);
    config->setDoubleValue("custom.double", 9.8765);
    config->setBoolValue("custom.bool", true);
    
    // 保存配置到文件
    bool saveResult = config->saveToFile(TEST_CONFIG_FILE);
    ASSERT_TRUE(saveResult);
    // 验证配置文件是否存在
    std::ifstream file(TEST_CONFIG_FILE);
    bool exists = file.good();
    file.close();
    ASSERT_TRUE(exists);
    
    // 重置配置
    config->initializeDefaultConfig();
    
    // 从文件加载配置
    bool loadResult = config->loadFromFile(TEST_CONFIG_FILE);
    ASSERT_TRUE(loadResult);
    
    // 验证加载的配置
    ASSERT_EQ(config->getValue("custom.string"), "custom_value");
    ASSERT_EQ(config->getIntValue("custom.int"), 12345);
    ASSERT_DOUBLE_EQ(config->getDoubleValue("custom.double"), 9.8765);
    ASSERT_TRUE(config->getBoolValue("custom.bool"));
    
    // 清理测试文件
    cleanupTestConfigFile();
}

// 测试配置变更监听器
TEST(ConfigManagerTest, ConfigChangeListener) {
    ConfigManager* config = ConfigManager::getInstance();
    
    // 用于测试的标志和值
    std::atomic<bool> listenerCalled(false);
    std::string changedKey;
    std::string changedValueStr;
    
    // 定义监听器函数
    ConfigChangeListener listener = [&](const std::string& key, const Any& value) {
        listenerCalled = true;
        changedKey = key;
        // 由于我们设置的是字符串值，直接通过ConfigManager获取值来验证
    };
    
    // 注册监听器
    const std::string testKey = "test.listen_key";
    int listenerId = config->registerConfigChangeListener(testKey, listener);
    ASSERT_GT(listenerId, 0);
    
    // 更改配置，触发监听器
    const std::string testValue = "test_listen_value";
    config->setValue(testKey, testValue);
    
    // 验证监听器被调用
    ASSERT_TRUE(listenerCalled);
    ASSERT_EQ(changedKey, testKey);
    // 直接通过ConfigManager验证值是否正确设置
    ASSERT_EQ(config->getValue(testKey), testValue);
    
    // 注销监听器
    bool unregisterResult = config->unregisterConfigChangeListener(listenerId);
    ASSERT_TRUE(unregisterResult);
    
    // 重置标志
    listenerCalled = false;
    
    // 再次更改配置，监听器不应被调用
    config->setValue(testKey, "new_value");
    ASSERT_FALSE(listenerCalled);
}

// 测试配置管理的线程安全性
TEST(ConfigManagerTest, ThreadSafety) {
    ConfigManager* config = ConfigManager::getInstance();
    const int NUM_THREADS = 10;
    const int OPERATIONS_PER_THREAD = 100;
    
    // 创建多个线程同时访问配置管理器
    std::vector<std::thread> threads;
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back([config, i, OPERATIONS_PER_THREAD]() {
            for (int j = 0; j < OPERATIONS_PER_THREAD; ++j) {
                std::string key = "thread." + std::to_string(i) + ".key" + std::to_string(j);
                std::string value = "value_" + std::to_string(i) + "_" + std::to_string(j);
                
                // 执行各种操作
                config->setValue(key, value);
                std::string retrieved = config->getValue(key);
                ASSERT_EQ(retrieved, value);
                
                int intValue = i * 1000 + j;
                config->setIntValue(key + ".int", intValue);
                int retrievedInt = config->getIntValue(key + ".int");
                ASSERT_EQ(retrievedInt, intValue);
            }
        });
    }
    
    // 等待所有线程完成
    for (auto& thread : threads) {
        thread.join();
    }
}

// 测试配置删除和清空功能
TEST(ConfigManagerTest, RemoveAndClear) {
    ConfigManager* config = ConfigManager::getInstance();
    config->initializeDefaultConfig();
    
    // 添加一些自定义配置
    const std::string key1 = "test.remove_key1";
    const std::string key2 = "test.remove_key2";
    config->setValue(key1, "value1");
    config->setValue(key2, "value2");
    
    // 验证配置存在
    ASSERT_TRUE(config->hasKey(key1));
    ASSERT_TRUE(config->hasKey(key2));
    
    // 删除单个配置
    bool removeResult = config->removeKey(key1);
    ASSERT_TRUE(removeResult);
    ASSERT_FALSE(config->hasKey(key1));
    ASSERT_TRUE(config->hasKey(key2));
    
    // 清空所有配置
    config->clearAll();
    ASSERT_FALSE(config->hasKey(key1));
    ASSERT_FALSE(config->hasKey(key2));
    ASSERT_FALSE(config->hasKey("application.name")); // 默认配置也应该被清空
    
    // 重新初始化默认配置
    config->initializeDefaultConfig();
    ASSERT_TRUE(config->hasKey("application.name"));
}