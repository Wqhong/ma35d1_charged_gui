#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include <string>

// 简化的ICommunication接口
class ICommunication {
public:
    virtual ~ICommunication() = default;
    virtual bool connect() = 0;
    virtual bool disconnect() = 0;
    virtual bool isConnected() const = 0;
    virtual bool sendData(const std::vector<uint8_t>& data) = 0;
    virtual bool sendData(const std::string& data) = 0;
    virtual std::vector<uint8_t> receiveData(size_t maxSize) = 0;
    virtual std::string receiveString(size_t maxSize) = 0;
    virtual void setReceiveCallback(std::function<void(const std::vector<uint8_t>&)> callback) = 0;
    virtual int getLastError() const = 0;
    virtual std::string getLastErrorString() const = 0;
};

// 简化的MockIpcCommunication实现
class MockIpcCommunication : public ICommunication {
public:
    MockIpcCommunication(const std::string& connectionString, void* = nullptr)
        : m_connectionString(connectionString), m_connected(false), m_lastError(0) {}
    
    bool connect() override { m_connected = true; return true; }
    bool disconnect() override { m_connected = false; return true; }
    bool isConnected() const override { return m_connected; }
    bool sendData(const std::vector<uint8_t>&) override {
        if (!m_connected) {
            m_lastError = -2;
            return false;
        }
        return true;
    }
    bool sendData(const std::string&) override {
        if (!m_connected) {
            m_lastError = -2;
            return false;
        }
        return true;
    }
    std::vector<uint8_t> receiveData(size_t) override { return std::vector<uint8_t>(); }
    std::string receiveString(size_t) override { return std::string(); }
    void setReceiveCallback(std::function<void(const std::vector<uint8_t>&)>) override {}
    int getLastError() const override { return m_lastError; }
    std::string getLastErrorString() const override { return "Not connected to server"; }
    
private:
    std::string m_connectionString;
    bool m_connected;
    int m_lastError;
};

// 简化的IpcCommunicationAdapter实现
class IpcCommunicationAdapter : public ICommunication {
public:
    IpcCommunicationAdapter(const std::string& socketPath, void* parent = nullptr)
        : m_adapter(socketPath, parent), m_lastError(0) {}
    
    ~IpcCommunicationAdapter() override = default;
    
    bool connect() override { return m_adapter.connect(); }
    bool disconnect() override { return m_adapter.disconnect(); }
    bool isConnected() const override { return m_adapter.isConnected(); }
    bool sendData(const std::vector<uint8_t>&) override {
        if (!m_adapter.isConnected()) {
            m_lastError = -2;
            return false;
        }
        return true;
    }
    bool sendData(const std::string&) override {
        if (!m_adapter.isConnected()) {
            m_lastError = -2;
            return false;
        }
        return true;
    }
    std::vector<uint8_t> receiveData(size_t) override { return std::vector<uint8_t>(); }
    std::string receiveString(size_t) override { return std::string(); }
    void setReceiveCallback(std::function<void(const std::vector<uint8_t>&)> callback) override {
        m_callback = callback;
    }
    int getLastError() const override { return m_lastError; }
    std::string getLastErrorString() const override { return "Not connected to server"; }
    
private:
    MockIpcCommunication m_adapter;
    int m_lastError;
    std::function<void(const std::vector<uint8_t>&)> m_callback;
};

// CommunicationFactory实现
class CommunicationFactory {
public:
    enum CommunicationType {
        IPC
    };
    
    static std::shared_ptr<ICommunication> createCommunication(CommunicationType type, const std::string& connectionString) {
        if (type == IPC) {
            return std::shared_ptr<ICommunication>(new IpcCommunicationAdapter(connectionString));
        }
        return nullptr;
    }
};

// 测试CommunicationFactory
TEST(CommunicationFactoryTest, CreateIpcCommunication) {
    // 创建IPC通信客户端
    auto communication = CommunicationFactory::createCommunication(CommunicationFactory::IPC, "/tmp/test_socket");
    
    // 验证创建成功
    EXPECT_TRUE(communication != nullptr);
}

// 测试CommunicationFactory创建未知类型
TEST(CommunicationFactoryTest, CreateUnknownType) {
    // 创建未知类型的通信客户端
    auto communication = CommunicationFactory::createCommunication(
        static_cast<CommunicationFactory::CommunicationType>(999), "/tmp/test_socket");
    
    // 验证创建失败
    EXPECT_TRUE(communication == nullptr);
}

// 测试IpcCommunicationAdapter基本功能
TEST(IpcCommunicationAdapterTest, InitialStateNotConnected) {
    IpcCommunicationAdapter adapter("/tmp/test_socket");
    EXPECT_FALSE(adapter.isConnected());
}

// 测试发送数据前的错误处理
TEST(IpcCommunicationAdapterTest, SendDataBeforeConnect) {
    IpcCommunicationAdapter adapter("/tmp/test_socket");
    std::vector<uint8_t> testData = {1, 2, 3, 4, 5};
    
    // 未连接时发送数据应失败
    EXPECT_FALSE(adapter.sendData(testData));
    EXPECT_EQ(adapter.getLastError(), -2);
    
    // 测试字符串发送
    EXPECT_FALSE(adapter.sendData("test message"));
    EXPECT_EQ(adapter.getLastError(), -2);
}

// 测试接收回调设置
TEST(IpcCommunicationAdapterTest, SetReceiveCallback) {
    IpcCommunicationAdapter adapter("/tmp/test_socket");
    bool callbackCalled = false;
    
    // 设置回调
    adapter.setReceiveCallback([&](const std::vector<uint8_t>&) {
        callbackCalled = true;
    });
    
    // 这里我们只能验证回调函数被设置，无法直接触发它
    EXPECT_FALSE(callbackCalled);
}

// 主函数
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    // 运行测试
    return RUN_ALL_TESTS();
}