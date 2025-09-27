# 充电控制测试模块指导书

## 1. 概述

本指导书提供了充电控制测试模块的功能划分和使用说明，旨在帮助后续业务开发人员能够直接继承现有代码，仅需去掉主函数即可快速实现新的业务逻辑。

## 2. 功能模块划分

根据现有的`chargercontroltest.cpp`文件，我们可以将其划分为以下几个核心功能模块：

### 2.1 数据结构定义模块

测试进程使用API目录中定义的枚举和结构体，通过引用API头文件来确保与GUI进程的一致性。

状态消息结构体定义如下：

```cpp
// 定义状态消息结构体 - 与GUI端进行通信的消息格式
typedef struct {
    int gunId;              // 充电枪ID
    AppState state;         // 充电状态（使用api中定义的AppState枚举）
    float batteryLevel;     // 电池电量百分比
    float current;          // 充电电流(A)
    float voltage;          // 充电电压(V)
    int chargingTime;       // 充电时间(分钟)
} StatusMessage;
```

此模块定义了与界面进程通信的数据结构，包含了充电过程中的关键参数。

### 2.2 充电模拟模块

```cpp
// 模拟充电过程
void simulateCharging(int socket_fd) {
    StatusMessage status;
    status.gunId = 1;
    status.current = 0.0f;
    status.voltage = 0.0f;
    status.chargingTime = 0;

    // 1. 待机状态
    status.state = 0;  // 待机状态
    status.soc = 20.0f;
    send(socket_fd, &status, sizeof(status), 0);
    std::cout << "发送待机状态数据：SOC=" << status.soc << "%" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 2. 启动中状态
    status.state = 1;  // 启动中状态
    send(socket_fd, &status, sizeof(status), 0);
    std::cout << "发送启动中状态数据" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // 3. 充电中状态 - 逐步增加SOC
    status.state = 2;  // 充电中状态 (GunState::CHARGING)
    status.current = 15.8f;
    status.voltage = 388.0f;

    for (float soc = 21.0f; soc <= 100.0f; soc += 1.0f) {
        status.soc = soc;
        status.chargingTime += 2;
        send(socket_fd, &status, sizeof(status), 0);
        std::cout << "发送充电中状态数据：SOC=" << status.soc << "%，电流=" << status.current << "A，电压=" << status.voltage << "V，充电时间=" << status.chargingTime << "分钟" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    // 4. 充电完成状态
    status.state = 3;  // 充电完成状态 (GunState::CHARGED)
    status.current = 0.0f;
    send(socket_fd, &status, sizeof(status), 0);
    std::cout << "发送充电完成状态数据" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 5. 未归位状态
    status.state = 4;  // 未归位状态 (GunState::UNRETURNED)
    send(socket_fd, &status, sizeof(status), 0);
    std::cout << "发送未归位状态数据" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // 6. 回到待机状态
    status.state = 0;  // 待机状态
    status.soc = 95.0f;  // 略微降低SOC表示有少量耗电
    send(socket_fd, &status, sizeof(status), 0);
    std::cout << "发送待机状态数据：SOC=" << status.soc << "%" << std::endl;
}
```

此模块实现了完整的充电过程模拟，包括从待机到充电完成再回到待机的完整状态循环。

### 2.3 通信模块

```cpp
// 创建UNIX域套接字
int createServerSocket(const char* socketPath) {
    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd == -1) {
        std::cerr << "Failed to create socket: " << strerror(errno) << std::endl;
        return -1;
    }

    // 设置套接字地址
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, socketPath, sizeof(addr.sun_path) - 1);

    // 移除已存在的套接字文件
    unlink(addr.sun_path);

    // 绑定套接字
    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        std::cerr << "Failed to bind socket: " << strerror(errno) << std::endl;
        close(server_fd);
        return -1;
    }

    // 监听连接
    if (listen(server_fd, 1) == -1) {
        std::cerr << "Failed to listen on socket: " << strerror(errno) << std::endl;
        close(server_fd);
        return -1;
    }

    return server_fd;
}

// 接受客户端连接
int acceptClientConnection(int server_fd) {
    std::cout << "Waiting for GUI connection..." << std::endl;
    int client_fd = accept(server_fd, nullptr, nullptr);
    if (client_fd == -1) {
        std::cerr << "Failed to accept connection: " << strerror(errno) << std::endl;
        return -1;
    }
    std::cout << "GUI connected successfully" << std::endl;
    return client_fd;
}

// 清理套接字资源
void cleanupSocket(int server_fd, int client_fd, const char* socketPath) {
    if (client_fd != -1) {
        close(client_fd);
    }
    if (server_fd != -1) {
        close(server_fd);
    }
    if (socketPath) {
        unlink(socketPath);
    }
}
```

此模块封装了UNIX域套接字通信的相关功能，包括创建服务器套接字、接受客户端连接和清理套接字资源。

## 3. 代码重构说明

为了便于业务开发人员直接继承代码，我们已经完成了如下重构：

### 3.1 充电控制基类头文件（charger_control_base.h）

```cpp
#ifndef CHARGER_CONTROL_BASE_H
#define CHARGER_CONTROL_BASE_H

#include <string>
#include "../api/appstates.h"
#include "../api/interfacedefinitions.h"
#include "../api/uistatedata.h"

// 定义状态消息结构体 - 与GUI端进行通信的消息格式
typedef struct {
    int gunId;              // 充电枪ID
    AppState state;         // 充电状态（使用api中定义的AppState枚举）
    float batteryLevel;     // 电池电量百分比
    float current;          // 充电电流(A)
    float voltage;          // 充电电压(V)
    int chargingTime;       // 充电时间(分钟)
} StatusMessage;

// 充电控制基类
class ChargerControlBase {
public:
    ChargerControlBase();
    virtual ~ChargerControlBase();

    // 初始化函数 - 与GUI端使用相同的默认套接字路径
    bool initialize(const std::string& socketPath = "/tmp/charger_status_socket");

    // 运行函数
    void run();

    // 停止运行
    void stop();

    // 清理资源
    void cleanup();

protected:
    // 子类需要实现的方法 - 处理状态变化
    virtual void processStateChange(const StatusMessage& status) = 0;

    // 发送状态消息
    bool sendStatus(const StatusMessage& status);

    // 模拟充电过程（可以被子类重写）
    virtual void simulateCharging();

    // 套接字文件路径
    std::string m_socketPath;

    // 套接字描述符
    int m_serverFd;
    int m_clientFd;

    // 是否正在运行
    bool m_isRunning;
};

#endif // CHARGER_CONTROL_BASE_H
```

### 3.2 实现基类（charger_control_base.cpp）

```cpp
#include "charger_control_base.h"
#include <thread>
#include <chrono>
#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <iostream>

ChargerControlBase::ChargerControlBase() :
    m_serverFd(-1),
    m_clientFd(-1),
    m_isRunning(false) {
}

ChargerControlBase::~ChargerControlBase() {
    cleanup();
}

bool ChargerControlBase::initialize(const std::string& socketPath) {
    m_socketPath = socketPath;

    // 创建UNIX域套接字
    m_serverFd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (m_serverFd == -1) {
        std::cerr << "Failed to create socket: " << strerror(errno) << std::endl;
        return false;
    }

    // 设置套接字地址
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, m_socketPath.c_str(), sizeof(addr.sun_path) - 1);

    // 移除已存在的套接字文件
    unlink(addr.sun_path);

    // 绑定套接字
    if (bind(m_serverFd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        std::cerr << "Failed to bind socket: " << strerror(errno) << std::endl;
        close(m_serverFd);
        m_serverFd = -1;
        return false;
    }

    // 监听连接
    if (listen(m_serverFd, 1) == -1) {
        std::cerr << "Failed to listen on socket: " << strerror(errno) << std::endl;
        close(m_serverFd);
        m_serverFd = -1;
        return false;
    }

    return true;
}

void ChargerControlBase::run() {
    std::cout << "Charger Control Process Started" << std::endl;

    if (m_serverFd == -1) {
        std::cerr << "Server socket not initialized. Call initialize() first." << std::endl;
        return;
    }

    // 接受连接
    std::cout << "Waiting for GUI connection..." << std::endl;
    m_clientFd = accept(m_serverFd, nullptr, nullptr);
    if (m_clientFd == -1) {
        std::cerr << "Failed to accept connection: " << strerror(errno) << std::endl;
        return;
    }

    std::cout << "GUI connected successfully" << std::endl;
    m_isRunning = true;

    // 循环模拟充电过程
    while (m_isRunning) {
        simulateCharging();

        // 检查是否需要退出
        if (!m_isRunning) {
            break;
        }

        std::cout << "完成一个充电周期，准备开始下一个周期..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }
}

void ChargerControlBase::stop() {
    m_isRunning = false;
}

void ChargerControlBase::cleanup() {
    if (m_clientFd != -1) {
        close(m_clientFd);
        m_clientFd = -1;
    }
    if (m_serverFd != -1) {
        close(m_serverFd);
        m_serverFd = -1;
    }
    if (!m_socketPath.empty()) {
        unlink(m_socketPath.c_str());
    }
    m_isRunning = false;
}

bool ChargerControlBase::sendStatus(const StatusMessage& status) {
    if (m_clientFd == -1) {
        std::cerr << "Client socket not connected." << std::endl;
        return false;
    }

    // 调用子类的状态变化处理函数
    processStateChange(status);

    // 发送状态消息
    int ret = send(m_clientFd, &status, sizeof(status), 0);
    if (ret == -1) {
        std::cerr << "Failed to send status: " << strerror(errno) << std::endl;
        return false;
    }

    return true;
}

void ChargerControlBase::simulateCharging() {
    StatusMessage status;
    status.gunId = 1;
    status.current = 0.0f;
    status.voltage = 0.0f;
    status.chargingTime = 0;

    // 1. 待机状态
    status.state = AppState::Standby;  // 待机状态
    status.batteryLevel = 20.0f;
    sendStatus(status);
    std::cout << "发送待机状态数据：电量=" << status.batteryLevel << "%" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 2. 启动中状态
    if (!m_isRunning) return;
    status.state = AppState::Starting;  // 启动中状态
    sendStatus(status);
    std::cout << "发送启动中状态数据" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // 3. 充电中状态 - 逐步增加电量
    if (!m_isRunning) return;
    status.state = AppState::Charging;  // 充电中状态
    status.current = 15.8f;
    status.voltage = 388.0f;

    for (float level = 21.0f; level <= 100.0f && m_isRunning; level += 1.0f) {
        status.batteryLevel = level;
        status.chargingTime += 2;
        sendStatus(status);
        std::cout << "发送充电中状态数据：电量=" << status.batteryLevel << "%，电流=" << status.current << "A，电压=" << status.voltage << "V，充电时间=" << status.chargingTime << "分钟" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    // 4. 充电完成状态
    if (m_isRunning) {
        status.state = AppState::Charged;  // 充电完成状态
        status.current = 0.0f;
        sendStatus(status);
        std::cout << "发送充电完成状态数据" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    // 5. 维护中状态
    if (m_isRunning) {
        status.state = AppState::Maintenance;  // 维护中状态
        sendStatus(status);
        std::cout << "发送维护中状态数据" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
    }

    // 6. 回到待机状态
    if (m_isRunning) {
        status.state = AppState::Standby;  // 待机状态
        status.batteryLevel = 95.0f;  // 略微降低电量表示有少量耗电
        sendStatus(status);
        std::cout << "发送待机状态数据：电量=" << status.batteryLevel << "%" << std::endl;
    }
}
```

## 4. 业务开发指南

### 4.1 继承基类实现自定义业务逻辑

业务开发人员只需继承`ChargerControlBase`类，并实现`processStateChange`方法即可快速开发新的业务逻辑模块：

```cpp
#include "charger_control_base.h"
#include <iostream>
#include <signal.h>

// 全局实例指针，用于信号处理
ChargerControlBase* g_chargerControl = nullptr;

// 信号处理函数
void signalHandler(int signal) {
    std::cout << "接收到信号：" << signal << "，正在退出程序..." << std::endl;
    if (g_chargerControl) {
        g_chargerControl->stop();
    }
}

// 自定义业务逻辑类 - 继承基类
class CustomChargerControl : public ChargerControlBase {
protected:
    // 实现状态变化处理方法
    void processStateChange(const StatusMessage& status) override {
        // 在这里添加自定义的业务逻辑处理
        // 例如：记录日志、更新数据库、调用其他接口等
    }
    
    // 可选：重写模拟充电过程方法以实现自定义的充电模拟逻辑
    void simulateCharging() override {
        // 直接调用基类方法，或添加自定义的模拟逻辑
        ChargerControlBase::simulateCharging();
    }
};

// 主函数
int main() {
    // 创建自定义充电控制实例
    CustomChargerControl chargerControl;

    // 设置全局指针，用于信号处理
    g_chargerControl = &chargerControl;

    // 注册信号处理函数
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);

    std::cout << "Charger Control Test Process Started" << std::endl;

    // 初始化
    if (!chargerControl.initialize()) {
        std::cerr << "初始化失败" << std::endl;
        return 1;
    }

    // 运行
    chargerControl.run();

    // 清理
    chargerControl.cleanup();

    return 0;
}
```

### 4.2 编译和运行

测试进程使用CMake构建系统，编译配置文件位于simu_test/CMakeLists.txt。运行构建脚本进行编译：

```bash
./scripts/qmake/test_build.sh all
```

运行构建后的测试程序时，请确保GUI进程已启动：

```bash
cd bin
./LinuxControlTest
```

## 5. 注意事项

1. **线程安全**：本模块使用POSIX线程库，在多线程环境下需要注意线程安全问题。

2. **错误处理**：代码中包含基本的错误处理机制，业务开发人员可以根据实际需求进行扩展。

3. **资源清理**：确保在程序退出时调用`cleanup`方法清理套接字资源，避免资源泄漏。

4. **跨平台兼容性**：本模块基于Linux平台的UNIX域套接字实现，在其他平台上可能需要进行适当调整。

5. **性能优化**：对于大规模数据传输，可以考虑优化数据结构和传输方式。

6. **安全考虑**：在生产环境中，应考虑添加适当的安全机制，如身份验证和数据加密。

## 6. 总结

通过本指导书，业务开发人员可以快速理解和继承现有的充电控制测试模块代码。只需继承`ChargerControlBase`类并实现必要的方法，就可以在保留现有功能的基础上，快速开发满足特定需求的业务逻辑模块。

**重要提示：**
- 所有枚举和结构体定义应通过引用API目录下的头文件来实现，禁止在simu_test目录下重新定义
- 确保与GUI进程使用相同的套接字路径和数据结构格式
- 实现自定义业务逻辑时，避免修改基类的核心功能，以保持系统的稳定性