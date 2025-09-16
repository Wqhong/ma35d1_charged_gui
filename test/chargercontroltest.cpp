#include <thread>
#include <chrono>
#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>

/**
 * 充电桩测试进程
 *
 * 本测试进程用于模拟充电桩的状态变化过程，并通过UNIX域套接字将状态通知给UI进程。
 */

// 定义UNIX域套接字路径
#define SOCKET_PATH "/tmp/charger_status_socket"

// 定义充电状态枚举，与UI进程保持一致
enum class ChargeState {
    MAINTENANCE,
    STANDBY,
    STARTING,
    CHARGING,
    CHARGED
};

// 定义简单的状态消息结构体，与UI进程保持一致
struct StatusMessage {
    int gunId;             // 充电枪ID
    ChargeState state;     // 充电状态
    float batteryLevel;    // 电池电量(0-100)
    float current;         // 充电电流(A)
    float voltage;         // 充电电压(V)
    int chargingTime;      // 充电时间或剩余时间(分钟)
};

/**
 * @brief 初始化UNIX域套接字服务器
 *
 * 创建、绑定和监听UNIX域套接字，用于与UI进程通信
 *
 * @param serverFd 服务器套接字文件描述符引用
 * @return int 成功返回0，失败返回-1
 */
int initSocketServer(int& serverFd) {
    struct sockaddr_un serverAddr;

    // 移除已存在的套接字文件
    unlink(SOCKET_PATH);

    // 创建UNIX域套接字
    if ((serverFd = socket(AF_UNIX, SOCK_STREAM, 0)) < 0) {
        std::cerr << "创建套接字失败: " << strerror(errno) << std::endl;
        return -1;
    }

    // 设置套接字地址
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sun_family = AF_UNIX;
    strncpy(serverAddr.sun_path, SOCKET_PATH, sizeof(serverAddr.sun_path) - 1);

    // 绑定套接字
    if (bind(serverFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        std::cerr << "绑定套接字失败: " << strerror(errno) << std::endl;
        close(serverFd);
        return -1;
    }

    // 监听连接
    if (listen(serverFd, 5) < 0) {
        std::cerr << "监听失败: " << strerror(errno) << std::endl;
        close(serverFd);
        return -1;
    }

    std::cout << "UNIX域套接字服务器已启动，路径: " << SOCKET_PATH << "\n";
    return 0;
}

/**
 * @brief 发送状态消息到UI进程
 *
 * @param socketFd 套接字文件描述符
 * @param message 要发送的状态消息
 */
void sendStatusMessage(int socketFd, const StatusMessage& message) {
    send(socketFd, &message, sizeof(message), 0);
}

/**
 * @brief 模拟充电过程的函数 - 支持无限循环
 *
 * 按照页面功能顺序模拟完整的充电流程
 * 1. 维护中 -> 2. 待机 -> 3. 启动中 -> 4. 充电中 -> 5. 充电完成
 *
 * @param socketFd UNIX域套接字文件描述符
 * @param cycleCount 当前循环周期数
 */
void simulateCharging(int socketFd, int cycleCount) {
    std::cout << "\n[周期 " << cycleCount << "] 开始模拟完整充电流程...\n";

    StatusMessage statusMessage;
    statusMessage.gunId = 1;  // 默认操作充电枪ID为1
    statusMessage.batteryLevel = 20.0f;  // 初始电量20%
    statusMessage.current = 0.0f;
    statusMessage.voltage = 0.0f;
    statusMessage.chargingTime = 0;

    // 1. 模拟维护中状态
    statusMessage.state = ChargeState::MAINTENANCE;
    sendStatusMessage(socketFd, statusMessage);
    std::cout << "已发送维护界面数据：设备启动初始化中...\n";
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // 2. 模拟待机状态
    statusMessage.state = ChargeState::STANDBY;
    sendStatusMessage(socketFd, statusMessage);
    std::cout << "已发送待机界面数据：正常运行中，请插入充电枪开始充电\n";
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 3. 模拟启动状态
    statusMessage.state = ChargeState::STARTING;
    sendStatusMessage(socketFd, statusMessage);
    std::cout << "已发送启动界面数据：充电枪ID=1\n";
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // 4. 模拟充电中状态 (模拟10分钟充电过程，加速循环)
    statusMessage.state = ChargeState::CHARGING;
    int chargingTime = 0;
    float startSoc = statusMessage.batteryLevel;

    for (int i = 0; i < 10; i++) {
        float current = 15.0f + (rand() % 10) / 10.0f;  // 15.0-15.9A
        float voltage = 380.0f + (rand() % 40);        // 380-419V
        float batteryLevel = statusMessage.batteryLevel + 8.0f;   // 每模拟1分钟增加约8%电量
        chargingTime = i + 1;

        if (batteryLevel >= 100.0f) {
            batteryLevel = 100.0f;
        }

        // 更新状态消息
        statusMessage.current = current;
        statusMessage.voltage = voltage;
        statusMessage.batteryLevel = batteryLevel;
        statusMessage.chargingTime = (100 - static_cast<int>(batteryLevel)) / 8;  // 剩余时间

        // 发送充电中数据
        sendStatusMessage(socketFd, statusMessage);

        std::cout << "已发送充电中界面数据：充电枪ID=1，电量: " << batteryLevel << "%，电流: " << current
                  << "A，电压: " << voltage << "V，剩余时间: " << statusMessage.chargingTime << "分钟\n";

        std::this_thread::sleep_for(std::chrono::seconds(1));  // 模拟1分钟

        if (batteryLevel >= 100.0f) {
            break;
        }
    }

    // 5. 模拟充电完成状态
    statusMessage.state = ChargeState::CHARGED;
    statusMessage.current = 0.0f;
    statusMessage.voltage = 0.0f;
    statusMessage.chargingTime = chargingTime;

    sendStatusMessage(socketFd, statusMessage);
    std::cout << "已发送充电完成界面数据：充电枪ID=1，充电电量: " << ((statusMessage.batteryLevel - startSoc) / 100.0f * 10.0f) << "kWh\n";
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 回到待机状态，准备下一周期
    statusMessage.state = ChargeState::STANDBY;
    statusMessage.batteryLevel = 20.0f;  // 重置电量到初始值
    statusMessage.current = 0.0f;
    statusMessage.voltage = 0.0f;
    statusMessage.chargingTime = 0;

    sendStatusMessage(socketFd, statusMessage);
    std::cout << "已发送待机界面数据：充电完成，请移除充电枪\n";
    std::this_thread::sleep_for(std::chrono::seconds(2));

    std::cout << "[周期 " << cycleCount << "] 充电流程模拟完成\n";
}

/**
 * @brief 主函数 - 纯C++实现，不依赖Qt框架，支持ARM平台
 *
 * 1. 初始化UNIX域套接字服务器
 * 2. 等待UI进程连接
 * 3. 无限循环模拟完整的充电流程
 *
 * @return int 程序退出码
 */
int main() {
    int serverFd, clientFd;
    struct sockaddr_un clientAddr;
    socklen_t clientLen = sizeof(clientAddr);

    // 初始化随机数种子
    srand(static_cast<unsigned int>(time(nullptr)));

    // 初始化UNIX域套接字服务器
    if (initSocketServer(serverFd) < 0) {
        return 1;
    }

    std::cout << "测试进程已启动，等待UI进程连接...\n";
    std::cout << "提示: 本测试进程用于模拟充电桩的状态变化过程，并通过UNIX域套接字将状态通知给UI进程\n";

    // 接受连接
    if ((clientFd = accept(serverFd, (struct sockaddr*)&clientAddr, &clientLen)) < 0) {
        std::cerr << "接受连接失败: " << strerror(errno) << std::endl;
        close(serverFd);
        return 1;
    }

    std::cout << "UI进程已连接，开始模拟充电过程...\n";
    std::cout << "\n使用说明：\n";
    std::cout << "1. 测试进程会无限循环模拟完整的充电流程\n";
    std::cout << "2. 按照维护中 -> 待机 -> 启动中 -> 充电中 -> 充电完成的顺序切换状态\n";
    std::cout << "3. 按Ctrl+C可以终止程序\n";

    // 一直循环切换状态
    int cycleCount = 1;
    while (true) {
        simulateCharging(clientFd, cycleCount);
        std::cout << "[周期 " << cycleCount << "] 完成，准备开始下一周期...\n";
        cycleCount++;
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }

    // 注意：由于上面是无限循环，下面的代码实际上不会执行
    close(clientFd);
    close(serverFd);
    unlink(SOCKET_PATH);

    std::cout << "测试进程已完成\n";

    return 0;
}