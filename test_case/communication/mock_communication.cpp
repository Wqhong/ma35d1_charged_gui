#include <vector>
#include <string>
#include <functional>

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

// 简化的模拟实现
class MockIpcCommunication : public ICommunication {
public:
    MockIpcCommunication(const std::string& connectionString, void*) 
        : m_connectionString(connectionString), m_connected(false), m_lastError(0) {}
    
    bool connect() override { m_connected = true; return true; }
    bool disconnect() override { m_connected = false; return true; }
    bool isConnected() const override { return m_connected; }
    bool sendData(const std::vector<uint8_t>&) override { return m_connected; }
    bool sendData(const std::string&) override { return m_connected; }
    std::vector<uint8_t> receiveData(size_t) override { return std::vector<uint8_t>(); }
    std::string receiveString(size_t) override { return std::string(); }
    void setReceiveCallback(std::function<void(const std::vector<uint8_t>&)> callback) override {
        m_callback = callback;
    }
    int getLastError() const override { return m_lastError; }
    std::string getLastErrorString() const override { return m_lastErrorString; }
    
private:
    std::string m_connectionString;
    bool m_connected;
    int m_lastError;
    std::string m_lastErrorString;
    std::function<void(const std::vector<uint8_t>&)> m_callback;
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
    std::string getLastErrorString() const override { return std::string(); }
    
    // 模拟getIPCClient方法
    void* getIPCClient() { return nullptr; }
    
private:
    MockIpcCommunication m_adapter;
    int m_lastError;
    std::function<void(const std::vector<uint8_t>&)> m_callback;
};