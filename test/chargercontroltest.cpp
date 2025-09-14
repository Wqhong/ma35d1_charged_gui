#include <iostream>
#include <thread>
#include <chrono>
#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

// 定义状态枚举
enum class ChargeState {
    MAINTENANCE,      // 维护状态
    STANDBY,          // 待机状态
    STARTING,         // 启动状态
    CHARGING,         // 充电中状态
    CHARGED           // 充电完成状态
};

// 定义UNIX域套接字路径
#define SOCKET_PATH "/tmp/charger_status_socket"

// 定义状态消息结构体
typedef struct {
    int gunId;              // 充电枪ID
    ChargeState state;      // 充电状态
    float batteryLevel;     // 电池电量百分比
    float current;          // 充电电流(A)
    float voltage;          // 充电电压(V)
    int chargingTime;       // 充电时间(分钟)
} StatusMessage;

// 模拟充电过程的函数 - 支持无限循环
void simulateCharging(int socketFd, int cycleCount) {
    StatusMessage message;
    message.gunId = 1;  // 假设使用充电枪1
    message.batteryLevel = 20.0;  // 初始电量20%
    message.current = 0.0;
    message.voltage = 0.0;
    message.chargingTime = 0;

    // 模拟状态变化过程
    // 1. 初始状态: 维护中
    message.state = ChargeState::MAINTENANCE;
    send(socketFd, &message, sizeof(message), 0);
    std::cout << "[周期 " << cycleCount << "] 状态: 维护中\n";
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 2. 待机状态
    message.state = ChargeState::STANDBY;
    send(socketFd, &message, sizeof(message), 0);
    std::cout << "[周期 " << cycleCount << "] 状态: 待机，电池电量: " << message.batteryLevel << "%\n";
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 3. 启动状态
    message.state = ChargeState::STARTING;
    send(socketFd, &message, sizeof(message), 0);
    std::cout << "[周期 " << cycleCount << "] 状态: 启动中...\n";
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // 4. 充电中状态 (模拟10分钟充电过程，加速循环)
    message.state = ChargeState::CHARGING;
    for (int i = 0; i < 10; i++) {
        message.current = 15.0 + (rand() % 10) / 10.0;  // 15.0-15.9A
        message.voltage = 380.0 + (rand() % 40);        // 380-419V
        message.batteryLevel += 8.0;  // 每模拟1分钟增加约8%电量
        message.chargingTime = i + 1;

        if (message.batteryLevel >= 100.0) {
            message.batteryLevel = 100.0;
        }

        send(socketFd, &message, sizeof(message), 0);
        std::cout << "[周期 " << cycleCount << "] 状态: 充电中，电流: " << message.current
                  << "A，电压: " << message.voltage
                  << "V，电量: " << message.batteryLevel << "%，时间: " << message.chargingTime << "分钟\n";

        std::this_thread::sleep_for(std::chrono::seconds(1));  // 模拟1分钟

        if (message.batteryLevel >= 100.0) {
            break;
        }
    }

    // 5. 充电完成状态
    message.state = ChargeState::CHARGED;
    message.current = 0.0;
    message.voltage = 0.0;
    send(socketFd, &message, sizeof(message), 0);
    std::cout << "[周期 " << cycleCount << "] 状态: 充电完成，电池电量: " << message.batteryLevel << "%，总充电时间: " << message.chargingTime << "分钟\n";
    std::this_thread::sleep_for(std::chrono::seconds(5));
}

/**
 * @brief 主函数 - 纯C++实现，不依赖Qt框架，支持ARM平台
 *
 * 模拟充电桩的状态变化过程，并通过UNIX域套接字将状态通知给UI进程。
 * 适用于测试界面进程的业务逻辑模块功能。
 *
 * @return int 程序退出码
 */
int main() {
    int serverFd, clientFd;
    struct sockaddr_un serverAddr, clientAddr;
    socklen_t clientLen = sizeof(clientAddr);

    // 初始化随机数种子
    srand(static_cast<unsigned int>(time(nullptr)));

    // 移除已存在的套接字文件
    unlink(SOCKET_PATH);

    // 创建UNIX域套接字
    if ((serverFd = socket(AF_UNIX, SOCK_STREAM, 0)) < 0) {
        std::cerr << "创建套接字失败: " << strerror(errno) << std::endl;
        return 1;
    }

    // 设置套接字地址
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sun_family = AF_UNIX;
    strncpy(serverAddr.sun_path, SOCKET_PATH, sizeof(serverAddr.sun_path) - 1);

    // 绑定套接字
    if (bind(serverFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        std::cerr << "绑定套接字失败: " << strerror(errno) << std::endl;
        close(serverFd);
        return 1;
    }

    // 监听连接
    if (listen(serverFd, 5) < 0) {
        std::cerr << "监听失败: " << strerror(errno) << std::endl;
        close(serverFd);
        return 1;
    }

    std::cout << "测试进程已启动，等待UI进程连接...\n";

    // 接受连接
    if ((clientFd = accept(serverFd, (struct sockaddr*)&clientAddr, &clientLen)) < 0) {
        std::cerr << "接受连接失败: " << strerror(errno) << std::endl;
        close(serverFd);
        return 1;
    }

    std::cout << "UI进程已连接，开始模拟充电过程...\n";
    std::cout << "提示: 程序将无限循环模拟充电桩状态变化\n";
    std::cout << "      按Ctrl+C可以终止程序\n";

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