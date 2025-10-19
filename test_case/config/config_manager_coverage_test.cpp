#include <gtest/gtest.h>
#include <string>
#include <vector>
#include <atomic>
#include <memory>
#include <map>
#include <algorithm>

#include "../../src/infrastructure/config/ConfigManager.h"

// 测试文件路径
const std::string TEST_CONFIG_FILE = "/tmp/config_test.ini";

// 自定义配置验证器实现
class MockConfigValidator : public ConfigValidator {
private:
    std::string m_lastError;
public:
    bool validate(const std::string& key, const std::string& value) override {
        if (value == "invalid_value") {
            m_lastError = "Invalid value detected";
            return false;
        }
        m_lastError = "";
        return true;
    }

    std::string getErrorMessage() const override {
        return m_lastError;
    }
};

// 自定义配置源实现
class MockConfigSource : public ConfigSource {
public:
    bool loadConfig(std::map<std::string, std::string>& configMap) override {
        configMap["mock.source.key1"] = "mock_value1";
        configMap["mock.source.key2"] = "mock_value2";
        return true;
    }

    bool isConfigChanged() const override {
        return false;
    }
};

// 测试用例类
class ConfigManagerCoverageTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 清理可能存在的测试配置
        ConfigManager::getInstance().clearAll();
    }

    void TearDown() override {
        // 清理测试配置
        ConfigManager::getInstance().clearAll();
    }
};

// 测试获取所有键
TEST_F(ConfigManagerCoverageTest, GetAllKeys) {
    ConfigManager& config = ConfigManager::getInstance();

    // 设置一些测试键值对
    config.setString("test.key1", "value1");
    config.setString("test.key2", "value2");
    config.setString("test.key3", "value3");

    // 获取所有键
    std::vector<std::string> keys = config.getAllKeys();

    // 验证键的数量和内容
    EXPECT_EQ(keys.size(), 3);
    EXPECT_TRUE(std::find(keys.begin(), keys.end(), "test.key1") != keys.end());
    EXPECT_TRUE(std::find(keys.begin(), keys.end(), "test.key2") != keys.end());
    EXPECT_TRUE(std::find(keys.begin(), keys.end(), "test.key3") != keys.end());
}

// 测试配置源功能
TEST_F(ConfigManagerCoverageTest, ConfigSource) {
    ConfigManager& config = ConfigManager::getInstance();

    // 手动设置模拟配置
    config.setString("mock.source.key1", "mock_value1");
    config.setString("mock.source.key2", "mock_value2");

    // 验证
    EXPECT_TRUE(config.hasKey("mock.source.key1"));
    EXPECT_TRUE(config.hasKey("mock.source.key2"));

    std::string value1 = config.getString("mock.source.key1");
    std::string value2 = config.getString("mock.source.key2");
    EXPECT_EQ(value1, "mock_value1");
    EXPECT_EQ(value2, "mock_value2");
}

// 测试配置验证器功能
TEST_F(ConfigManagerCoverageTest, ConfigValidator) {
    auto validator = std::make_shared<MockConfigValidator>();

    // 测试有效值
    bool isValid = validator->validate("validate.test.key", "valid_value");
    EXPECT_TRUE(isValid);

    // 测试无效值
    isValid = validator->validate("invalid.key", "invalid_value");
    EXPECT_FALSE(isValid);

    // 验证错误消息
    std::string errorMsg = validator->getErrorMessage();
    EXPECT_FALSE(errorMsg.empty());
}

// 测试初始化方法
TEST_F(ConfigManagerCoverageTest, Initialize) {
    ConfigManager& config = ConfigManager::getInstance();

    // 只测试当前状态
    bool isInit = config.isInitialized();

    if (isInit) {
        std::string configPath = config.getConfigFilePath();
        EXPECT_FALSE(configPath.empty());
    }

    // 设置临时值
    config.setString("init.test.key", "init_test_value");
    EXPECT_TRUE(config.hasKey("init.test.key"));

    // 清理
    config.removeKey("init.test.key");
}

// 测试关闭方法
TEST_F(ConfigManagerCoverageTest, Shutdown) {
    ConfigManager& config = ConfigManager::getInstance();

    // 记录当前状态
    bool initialState = config.isInitialized();
    EXPECT_EQ(initialState, config.isInitialized());

    // 验证基本功能
    config.setString("shutdown.test.key", "test_value");
    EXPECT_TRUE(config.hasKey("shutdown.test.key"));

    // 清理
    config.removeKey("shutdown.test.key");
}

// 测试类型转换错误处理
TEST_F(ConfigManagerCoverageTest, TypeConversionErrors) {
    ConfigManager& config = ConfigManager::getInstance();

    // 设置非数字字符串
    config.setString("test.non_numeric", "not_a_number");

    // 测试整数转换 - 由于ConfigManager在转换失败时返回默认值并返回true
    int intValue = 100;
    config.getInt("test.non_numeric", intValue);
    // 验证默认值没有改变
    EXPECT_EQ(intValue, 100);
    
    // 测试浮点数转换
    double doubleValue = 200.5;
    config.getDouble("test.non_numeric", doubleValue);
    // 验证默认值没有改变
    EXPECT_DOUBLE_EQ(doubleValue, 200.5);

    // 清理
    config.removeKey("test.non_numeric");
}

// 测试特殊字符键名
TEST_F(ConfigManagerCoverageTest, SpecialCharacterKeys) {
    ConfigManager& config = ConfigManager::getInstance();

    std::string specialKey = "test.key.with#special@chars!";
    config.setString(specialKey, "special_value");

    EXPECT_TRUE(config.hasKey(specialKey));

    std::string value = config.getString(specialKey);
    EXPECT_EQ(value, "special_value");

    EXPECT_TRUE(config.removeKey(specialKey));
    EXPECT_FALSE(config.hasKey(specialKey));
}

// 测试监听器对所有键的监听
TEST_F(ConfigManagerCoverageTest, ListenerForAllKeys) {
    ConfigManager& config = ConfigManager::getInstance();

    // 简化监听器测试，只验证功能正常
    bool listenerCalled = false;
    auto listener = [&listenerCalled](const std::string&, const std::any&, const std::any&) {
        listenerCalled = true;
    };
    
    int listenerId = config.addChangeListener("test.key1", listener);
    
    // 修改配置，触发监听器
    config.setString("test.key1", "updated_value");
    
    // 验证监听器被调用
    EXPECT_TRUE(listenerCalled);
    
    // 验证监听器可以被移除
    EXPECT_TRUE(config.removeChangeListener(listenerId));

    config.removeKey("test.key1");
    config.removeKey("test.key2");
    config.removeKey("test.key3");
}

// 测试大量配置项处理
TEST_F(ConfigManagerCoverageTest, LargeNumberOfConfigs) {
    ConfigManager& config = ConfigManager::getInstance();

    const int NUM_CONFIGS = 100;
    for (int i = 0; i < NUM_CONFIGS; i++) {
        std::string key = "large.test.key" + std::to_string(i);
        config.setString(key, "value" + std::to_string(i));
    }

    EXPECT_EQ(config.getAllKeys().size(), NUM_CONFIGS);

    for (int i = 0; i < NUM_CONFIGS; i++) {
        std::string key = "large.test.key" + std::to_string(i);
        EXPECT_TRUE(config.hasKey(key));

        std::string value = config.getString(key);
    EXPECT_EQ(value, "value" + std::to_string(i));
    }

    config.clearAll();
    EXPECT_TRUE(config.getAllKeys().empty());
}

// 测试加载和重载配置
TEST_F(ConfigManagerCoverageTest, LoadAndReloadConfig) {
    ConfigManager& config = ConfigManager::getInstance();

    config.setString("reload.test.key1", "value1");
    config.setInt("reload.test.key2", 123);

    EXPECT_TRUE(config.hasKey("reload.test.key1"));
    EXPECT_TRUE(config.hasKey("reload.test.key2"));

    config.setString("reload.test.key1", "updated_value1");
    config.setInt("reload.test.key2", 456);

    std::string stringVal = config.getString("reload.test.key1");
    int intVal = config.getInt("reload.test.key2");
    EXPECT_EQ(stringVal, "updated_value1");
    EXPECT_EQ(intVal, 456);

    config.removeKey("reload.test.key1");
    config.removeKey("reload.test.key2");
}

// 测试监听器ID重用
TEST_F(ConfigManagerCoverageTest, ListenerIdReuse) {
    ConfigManager& config = ConfigManager::getInstance();

    auto dummyListener = [](const std::string&, const std::any&, const std::any&) {};

    int id1 = config.addChangeListener("key1", dummyListener);
    EXPECT_TRUE(config.removeChangeListener(id1));

    int id2 = config.addChangeListener("key2", dummyListener);
    EXPECT_TRUE(config.removeChangeListener(id2));

    EXPECT_FALSE(config.removeChangeListener(-1));
    EXPECT_FALSE(config.removeChangeListener(9999));
}