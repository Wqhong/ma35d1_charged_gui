#include <iostream>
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

// 引入公共接口文件 - 使用已定义的数据结构和接口
#include "../include/appstates.h"
#include "../include/uistatedata.h"
#include "../include/interfacedefinitions.h"

// 定义UNIX域套接字路径
#define SOCKET_PATH "/tmp/charger_status_socket"

// 模拟充电过程的函数 - 支持无限循环
void simulateCharging(int socketFd, int cycleCount) {
    // 使用已定义的UIStateData结构体，而不是自行定义
    UIStateData stateData;
    stateData.gunId = "1";
    
    // 初始化充电枪信息
    GunInfo gunInfo;
    gunInfo.gunId = "1";
    gunInfo.batteryLevel = 20;  // 初始电量20%
    gunInfo.current = 0.0;
    gunInfo.voltage = 0.0;
    
    // 初始化为充电枪未连接状态
    gunInfo.state = GunState::DISCONNECTED;
    
    // 初始化充电参数
    ChargingParams& chargingParams = stateData.chargingParams;
    chargingParams.soc = 20;
    chargingParams.current = 0.0;
    chargingParams.voltage = 0.0;
    chargingParams.remainingTime = 0;

    // 模拟状态变化过程
    // 1. 初始状态: 维护中
    std::cout << "[周期 " << cycleCount << "] 状态: 维护中\n";
    stateData.maintenanceData.info = "设备启动初始化中...";
    stateData.maintenanceData.progress = 0;
    send(socketFd, &stateData, sizeof(stateData), 0);
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 2. 待机状态
    std::cout << "[周期 " << cycleCount << "] 状态: 待机，电池电量: " << gunInfo.batteryLevel << "%\n";
    stateData.standbyData.deviceStatus = "正常运行中";
    stateData.standbyData.gunInfos.clear();
    stateData.standbyData.gunInfos.push_back(gunInfo);
    send(socketFd, &stateData, sizeof(stateData), 0);
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 3. 启动状态
    std::cout << "[周期 " << cycleCount << "] 状态: 启动中...\n";
    stateData.startingData.progress = 50;
    stateData.startingData.gunId = "1";
    send(socketFd, &stateData, sizeof(stateData), 0);
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // 4. 充电中状态 (模拟10分钟充电过程，加速循环)
    gunInfo.state = GunState::CHARGING;
    int chargingTime = 0;
    
    for (int i = 0; i < 10; i++) {
        float current = 15.0 + (rand() % 10) / 10.0;  // 15.0-15.9A
        float voltage = 380.0 + (rand() % 40);        // 380-419V
        int batteryLevel = gunInfo.batteryLevel + 8;   // 每模拟1分钟增加约8%电量
        chargingTime = i + 1;

        if (batteryLevel >= 100) {
            batteryLevel = 100;
        }

        // 更新充电参数
        gunInfo.current = current;
        gunInfo.voltage = voltage;
        gunInfo.batteryLevel = batteryLevel;
        
        chargingParams.soc = batteryLevel;
        chargingParams.current = current;
        chargingParams.voltage = voltage;
        chargingParams.remainingTime = (100 - batteryLevel) / 8;
        
        // 更新待机数据中的充电枪信息
        stateData.standbyData.gunInfos[0] = gunInfo;
        
        send(socketFd, &stateData, sizeof(stateData), 0);
        std::cout << "[周期 " << cycleCount << "] 状态: 充电中，电流: " << current
                  << "A，电压: " << voltage
                  << "V，电量: " << batteryLevel << "%，时间: " << chargingTime << "分钟\n";

        std::this_thread::sleep_for(std::chrono::seconds(1));  // 模拟1分钟

        if (batteryLevel >= 100) {
            break;
        }
    }

    // 5. 充电完成状态
    std::cout << "[周期 " << cycleCount << "] 状态: 充电完成，电池电量: " << gunInfo.batteryLevel << "%，总充电时间: " << chargingTime << "分钟\n";
    gunInfo.state = GunState::CHARGED;
    gunInfo.current = 0.0;
    gunInfo.voltage = 0.0;
    
    // 更新充电完成信息
    stateData.chargedInfo.chargedEnergy = chargingParams.current * chargingParams.voltage * chargingTime / 60.0 / 1000.0; // kWh
    stateData.chargedInfo.chargedAmount = stateData.chargedInfo.chargedEnergy * 1.5; // 假设每度电1.5元
    stateData.chargedInfo.chargingTime = chargingTime;
    stateData.chargedInfo.startSoc = 20;
    stateData.chargedInfo.endReason = "充电完成";
    
    // 更新待机数据中的充电枪信息
    stateData.standbyData.gunInfos[0] = gunInfo;
    
    send(socketFd, &stateData, sizeof(stateData), 0);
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