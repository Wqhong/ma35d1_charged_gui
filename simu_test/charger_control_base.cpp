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
    status.state = ChargeState::STANDBY;  // 待机状态
    status.batteryLevel = 20.0f;
    sendStatus(status);
    std::cout << "发送待机状态数据：电量=" << status.batteryLevel << "%" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 2. 启动中状态
    if (!m_isRunning) return;
    status.state = ChargeState::STARTING;  // 启动中状态
    sendStatus(status);
    std::cout << "发送启动中状态数据" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // 3. 充电中状态 - 逐步增加电量
    if (!m_isRunning) return;
    status.state = ChargeState::CHARGING;  // 充电中状态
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
        status.state = ChargeState::CHARGED;  // 充电完成状态
        status.current = 0.0f;
        sendStatus(status);
        std::cout << "发送充电完成状态数据" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    // 5. 维护中状态
    if (m_isRunning) {
        status.state = ChargeState::MAINTENANCE;  // 维护中状态
        sendStatus(status);
        std::cout << "发送维护中状态数据" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
    }

    // 6. 回到待机状态
    if (m_isRunning) {
        status.state = ChargeState::STANDBY;  // 待机状态
        status.batteryLevel = 95.0f;  // 略微降低电量表示有少量耗电
        sendStatus(status);
        std::cout << "发送待机状态数据：电量=" << status.batteryLevel << "%" << std::endl;
    }
}