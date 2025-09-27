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
    if (unlink(addr.sun_path) != 0 && errno != ENOENT) {
        std::cerr << "Warning: Failed to unlink existing socket file: " << strerror(errno) << std::endl;
        // 即使移除失败也继续，因为可能文件不存在或有其他原因
    }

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

    std::cout << "Charger control initialized successfully, listening on socket: " << m_socketPath << std::endl;
    return true;
}

void ChargerControlBase::run() {
    std::cout << "Charger Control Process Started" << std::endl;

    if (m_serverFd == -1) {
        std::cerr << "Server socket not initialized. Call initialize() first." << std::endl;
        return;
    }

    m_isRunning = true;

    // 外层循环：控制整体运行状态
    while (m_isRunning) {
        // 接受连接
        std::cout << "Waiting for GUI connection..." << std::endl;
        m_clientFd = accept(m_serverFd, nullptr, nullptr);
        if (m_clientFd == -1) {
            // 检查是否是因为运行状态变化导致的错误
            if (!m_isRunning) {
                std::cout << "Server is shutting down, stopping accept loop" << std::endl;
                break;
            }

            // 记录错误但继续尝试
            std::cerr << "Failed to accept connection: " << strerror(errno) << std::endl;

            // 短暂休眠后重试
            std::this_thread::sleep_for(std::chrono::seconds(1));
            continue;
        }

        std::cout << "GUI connected successfully" << std::endl;

        // 内层循环：处理当前连接下的充电模拟
        while (m_isRunning && m_clientFd != -1) {
            simulateCharging();

            // 检查是否需要退出
            if (!m_isRunning || m_clientFd == -1) {
                break;
            }

            std::cout << "完成一个充电周期，准备开始下一个周期..." << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }

        // 如果客户端连接断开，清理资源
        if (m_clientFd != -1) {
            close(m_clientFd);
            m_clientFd = -1;
            std::cout << "GUI connection closed, waiting for new connection..." << std::endl;
        }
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

        // 连接断开，关闭客户端套接字
        if (m_clientFd != -1) {
            close(m_clientFd);
            m_clientFd = -1;
            std::cout << "Client connection closed, waiting for new connection..." << std::endl;
        }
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

    // 等待一段时间，让GUI进程有机会设置初始状态
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // 1. 待机状态 - 保持当前状态（由GUI初始化）
    status.state = AppState::Standby;  // 待机状态
    status.batteryLevel = 20.0f;
    // 不设置gunState，保持GUI设置的初始状态
    sendStatus(status);
    std::cout << "发送待机状态数据：电量=" << status.batteryLevel << "%" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(3)); // 减少等待时间，因为前面已经等待了2秒

    // 2. 启动中状态 - 先未连接，然后切换到已连接
    if (!m_isRunning) return;
    status.state = AppState::Starting;  // 启动中状态
    status.gunState = static_cast<int>(ChargerDataTypes::GunState::DISCONNECTED);  // 初始为未连接，转换为int类型
    sendStatus(status);
    std::cout << "发送启动中状态数据：充电枪状态：未连接" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));  // 短暂延时，确保能观察到状态切换

    if (!m_isRunning) return;
    status.gunState = static_cast<int>(ChargerDataTypes::GunState::CONNECTED);  // 切换到已连接，转换为int类型
    sendStatus(status);
    std::cout << "发送启动中状态数据：充电枪状态：已连接" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // 3. 充电中状态 - 始终为已连接
    if (!m_isRunning) return;
    status.state = AppState::Charging;  // 充电中状态
    status.current = 15.8f;
    status.voltage = 388.0f;
    status.gunState = static_cast<int>(ChargerDataTypes::GunState::CONNECTED);  // 充电枪已连接，转换为int类型

    for (float level = 20.0f; level <= 100.0f && m_isRunning; level += 1.0f) {
        status.batteryLevel = level;
        status.chargingTime += 10;
        sendStatus(status);
        std::cout << "发送充电中状态数据：电量=" << status.batteryLevel << "%，电流=" << status.current << "A，电压=" << status.voltage << "V，充电时间=" << status.chargingTime << "分钟" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    // 4. 充电完成状态 - 先已连接，然后切换到未归位，最后回到未连接
    if (m_isRunning) {
        status.state = AppState::Charged;  // 充电完成状态
        status.current = 0.0f;
        status.gunState = static_cast<int>(ChargerDataTypes::GunState::CONNECTED);  // 初始为已连接，转换为int类型
        sendStatus(status);
        std::cout << "发送充电完成状态数据：充电枪状态：已连接" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }

    if (m_isRunning) {
        status.gunState = static_cast<int>(ChargerDataTypes::GunState::UNRETURNED);  // 切换到未归位状态，转换为int类型
        sendStatus(status);
        std::cout << "发送充电完成状态数据：充电枪状态：未归位" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
    }

    // 5. 维护中状态
    if (m_isRunning) {
        status.state = AppState::Maintenance;  // 维护中状态
        status.gunState = static_cast<int>(ChargerDataTypes::GunState::DISCONNECTED);  // 维护状态下充电枪未连接，转换为int类型
        sendStatus(status);
        std::cout << "发送维护中状态数据：充电枪状态：未连接" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
    }

    // 6. 回到待机状态 - 充电枪未连接
    if (m_isRunning) {
        status.state = AppState::Standby;  // 待机状态
        status.batteryLevel = 95.0f;  // 略微降低电量表示有少量耗电
        status.gunState = static_cast<int>(ChargerDataTypes::GunState::DISCONNECTED);  // 充电枪未连接，转换为int类型
        sendStatus(status);
        std::cout << "发送待机状态数据：电量=" << status.batteryLevel << "%，充电枪状态：未连接" << std::endl;
    }
}