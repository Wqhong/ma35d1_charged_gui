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
#include <string>
#include <vector>

/**
 * 充电桩测试进程
 * 
 * 本测试进程用于模拟充电桩的状态变化过程，并通过UNIX域套接字将状态通知给UI进程。
 * 主要目的是指导业务开发者如何按照页面功能划分数据结构，并正确地将数据传递给GUI。
 * 
 * 特点：
 * 1. 纯C++实现，不依赖Qt框架，可在ARM平台运行
 * 2. 按照页面功能划分数据发送函数
 * 3. 使用公共接口中定义的数据结构进行通信
 * 4. 模拟完整的充电流程
 */

// 引入公共接口文件 - 使用已定义的数据结构和接口
#include "../include/appstates.h"
#include "../include/uistatedata.h"
#include "../include/interfacedefinitions.h"

// 定义UNIX域套接字路径
/**
 * @brief UNIX域套接字文件路径定义
 * 
 * 该宏定义了业务进程与UI进程之间进行进程间通信的UNIX域套接字文件路径。
 * UNIX域套接字是一种用于同一主机上不同进程间通信的机制，比网络套接字更高效。
 * 
 * 在本项目中，测试进程作为服务器端，监听此套接字路径；
 * UI进程作为客户端，通过连接此套接字路径与测试进程建立通信。
 * 
 * 路径说明：
 * - "/tmp/": Linux系统中的临时目录，适合存储进程间通信的套接字文件
 * - "charger_status_socket": 套接字文件名称，表明其用途是传输充电桩状态信息
 */
#define SOCKET_PATH "/tmp/charger_status_socket"

/**
 * @brief 发送维护界面数据
 * 
 * 用于向UI进程发送维护界面相关的数据
 * 业务开发者应在此类函数中封装所有维护界面所需的数据
 * 
 * @param socketFd UNIX域套接字文件描述符
 * @param stateData UI状态数据结构体引用
 * @param info 维护信息文本
 * @param progress 维护进度(0-100)
 */
void sendMaintenanceData(int socketFd, UIStateData& stateData, const std::string& info, int progress) {
    // 填充维护界面专用数据结构
    stateData.maintenanceData.info = info;
    stateData.maintenanceData.progress = progress;
    stateData.maintenanceData.isAutoCompleteEnabled = true;
    stateData.maintenanceData.remainingAutoCompleteTime = 180; // 3分钟
    
    // 发送完整的UI状态数据到UI进程
    send(socketFd, &stateData, sizeof(stateData), 0);
    
    std::cout << "已发送维护界面数据：" << info << " (进度: " << progress << "%)\n";
}

/**
 * @brief 发送待机界面数据
 * 
 * 用于向UI进程发送待机界面相关的数据
 * 业务开发者应在此类函数中封装所有待机界面所需的数据，包括所有充电枪信息
 * 
 * @param socketFd UNIX域套接字文件描述符
 * @param stateData UI状态数据结构体引用
 * @param deviceStatus 设备状态信息
 * @param gunInfos 所有充电枪的状态信息列表
 */
void sendStandbyData(int socketFd, UIStateData& stateData, const std::string& deviceStatus, const std::vector<GunInfo>& gunInfos) {
    // 填充待机界面专用数据结构
    stateData.standbyData.deviceStatus = deviceStatus;
    stateData.standbyData.gunInfos = gunInfos;
    
    // 发送完整的UI状态数据到UI进程
    send(socketFd, &stateData, sizeof(stateData), 0);
    
    std::cout << "已发送待机界面数据：" << deviceStatus << ", 充电枪数量: " << gunInfos.size() << "\n";
}

/**
 * @brief 发送启动界面数据
 * 
 * 用于向UI进程发送启动界面相关的数据
 * 业务开发者应在此类函数中封装所有启动界面所需的数据
 * 
 * @param socketFd UNIX域套接字文件描述符
 * @param stateData UI状态数据结构体引用
 * @param progress 启动进度(0-100)
 * @param gunId 当前操作的充电枪ID
 */
void sendStartingData(int socketFd, UIStateData& stateData, int progress, const std::string& gunId) {
    // 更新当前操作的充电枪ID
    stateData.gunId = gunId;
    
    // 填充启动界面专用数据结构
    stateData.startingData.progress = progress;
    stateData.startingData.gunId = gunId;
    stateData.startingData.qrCodeData = "https://example.com/charge?gunId=" + gunId; // 模拟二维码数据
    
    // 发送完整的UI状态数据到UI进程
    send(socketFd, &stateData, sizeof(stateData), 0);
    
    std::cout << "已发送启动界面数据：充电枪ID=" << gunId << " (进度: " << progress << "%)\n";
}

/**
 * @brief 发送充电中界面数据
 * 
 * 用于向UI进程发送充电中界面相关的数据
 * 业务开发者应在此类函数中封装所有充电中界面所需的数据，并更新待机界面中的充电枪信息
 * 
 * @param socketFd UNIX域套接字文件描述符
 * @param stateData UI状态数据结构体引用
 * @param gunInfo 充电枪信息
 * @param remainingTime 剩余充电时间(分钟)
 */
void sendChargingData(int socketFd, UIStateData& stateData, GunInfo& gunInfo, int remainingTime) {
    // 更新当前操作的充电枪ID
    stateData.gunId = gunInfo.gunId;
    
    // 填充充电中界面专用数据结构
    stateData.chargingParams.soc = gunInfo.batteryLevel;
    stateData.chargingParams.current = gunInfo.current;
    stateData.chargingParams.voltage = gunInfo.voltage;
    stateData.chargingParams.remainingTime = remainingTime;
    
    // 同时更新待机界面中的充电枪信息
    // 这确保在切换到待机界面时能显示最新的充电枪状态
    for (auto& gun : stateData.standbyData.gunInfos) {
        if (gun.gunId == gunInfo.gunId) {
            gun = gunInfo;
            break;
        }
    }
    
    // 发送完整的UI状态数据到UI进程
    send(socketFd, &stateData, sizeof(stateData), 0);
    
    std::cout << "已发送充电中界面数据：充电枪ID=" << gunInfo.gunId
              << "，电量: " << gunInfo.batteryLevel << "%，电流: " << gunInfo.current
              << "A，电压: " << gunInfo.voltage << "V，剩余时间: " << remainingTime << "分钟\n";
}

/**
 * @brief 发送充电完成界面数据
 * 
 * 用于向UI进程发送充电完成界面相关的数据
 * 业务开发者应在此类函数中封装所有充电完成界面所需的数据
 * 
 * @param socketFd UNIX域套接字文件描述符
 * @param stateData UI状态数据结构体引用
 * @param gunInfo 充电枪信息
 * @param chargedEnergy 充电电量(kWh)
 * @param chargingTime 充电时长(分钟)
 * @param startSoc 起始SOC值(0-100)
 * @param endReason 结束原因
 */
void sendChargedData(int socketFd, UIStateData& stateData, GunInfo& gunInfo, 
                     double chargedEnergy, int chargingTime, int startSoc, const std::string& endReason) {
    // 更新当前操作的充电枪ID
    stateData.gunId = gunInfo.gunId;
    
    // 填充充电完成界面专用数据结构
    stateData.chargedInfo.chargedEnergy = chargedEnergy;
    stateData.chargedInfo.chargedAmount = chargedEnergy * 1.5; // 假设每度电1.5元
    stateData.chargedInfo.chargingTime = chargingTime;
    stateData.chargedInfo.startSoc = startSoc;
    stateData.chargedInfo.endReason = endReason;
    
    // 获取当前时间作为充电结束时间
    time_t now = time(nullptr);
    char timeString[20];
    strftime(timeString, sizeof(timeString), "%Y-%m-%d %H:%M:%S", localtime(&now));
    stateData.chargedInfo.startTime = std::string(timeString);
    
    // 同时更新待机界面中的充电枪信息
    for (auto& gun : stateData.standbyData.gunInfos) {
        if (gun.gunId == gunInfo.gunId) {
            gun = gunInfo;
            break;
        }
    }
    
    // 发送完整的UI状态数据到UI进程
    send(socketFd, &stateData, sizeof(stateData), 0);
    
    std::cout << "已发送充电完成界面数据：充电枪ID=" << gunInfo.gunId
              << "，充电电量: " << chargedEnergy << "kWh，充电费用: " << stateData.chargedInfo.chargedAmount << "元\n";
}

/**
 * @brief 模拟充电过程的函数 - 支持无限循环
 * 
 * 按照页面功能顺序模拟完整的充电流程
 * 1. 维护中 -> 2. 待机 -> 3. 启动中 -> 4. 充电中 -> 5. 充电完成
 * 
 * 业务开发者应参考此函数实现完整的充电桩状态管理和UI数据更新
 * 
 * @param socketFd UNIX域套接字文件描述符
 * @param cycleCount 当前循环周期数
 */
void simulateCharging(int socketFd, int cycleCount) {
    std::cout << "\n[周期 " << cycleCount << "] 开始模拟完整充电流程...\n";
    
    // 使用已定义的UIStateData结构体，作为所有界面数据的容器
    UIStateData stateData;
    stateData.gunId = "1";  // 默认操作充电枪ID为1
    
    // 初始化充电枪信息
    GunInfo gunInfo;
    gunInfo.gunId = "1";
    gunInfo.batteryLevel = 20;  // 初始电量20%
    gunInfo.current = 0.0;
    gunInfo.voltage = 0.0;
    gunInfo.state = GunState::DISCONNECTED;  // 初始化为未连接状态
    
    // 准备充电枪信息列表
    std::vector<GunInfo> gunInfos;
    gunInfos.push_back(gunInfo);
    
    // 1. 模拟维护中状态
    sendMaintenanceData(socketFd, stateData, "设备启动初始化中...", 0);
    std::this_thread::sleep_for(std::chrono::seconds(3));
    
    // 更新维护进度
    sendMaintenanceData(socketFd, stateData, "系统自检完成，准备进入待机状态", 100);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    // 2. 模拟待机状态
    sendStandbyData(socketFd, stateData, "正常运行中，请插入充电枪开始充电", gunInfos);
    std::this_thread::sleep_for(std::chrono::seconds(5));
    
    // 3. 模拟启动状态
    sendStartingData(socketFd, stateData, 50, "1");
    std::this_thread::sleep_for(std::chrono::seconds(3));
    
    // 完成启动过程
    sendStartingData(socketFd, stateData, 100, "1");
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    // 4. 模拟充电中状态 (模拟10分钟充电过程，加速循环)
    gunInfo.state = GunState::CHARGING;
    int chargingTime = 0;
    int startSoc = gunInfo.batteryLevel;
    
    for (int i = 0; i < 10; i++) {
        float current = 15.0 + (rand() % 10) / 10.0;  // 15.0-15.9A
        float voltage = 380.0 + (rand() % 40);        // 380-419V
        int batteryLevel = gunInfo.batteryLevel + 8;   // 每模拟1分钟增加约8%电量
        chargingTime = i + 1;

        if (batteryLevel >= 100) {
            batteryLevel = 100;
        }

        // 更新充电枪信息
        gunInfo.current = current;
        gunInfo.voltage = voltage;
        gunInfo.batteryLevel = batteryLevel;
        
        // 计算剩余时间
        int remainingTime = (100 - batteryLevel) / 8;
        
        // 发送充电中数据
        sendChargingData(socketFd, stateData, gunInfo, remainingTime);
        
        std::this_thread::sleep_for(std::chrono::seconds(1));  // 模拟1分钟

        if (batteryLevel >= 100) {
            break;
        }
    }

    // 5. 模拟充电完成状态
    gunInfo.state = GunState::CHARGED;
    gunInfo.current = 0.0;
    gunInfo.voltage = 0.0;
    
    // 计算充电电量 (kWh)
    double avgPower = (15.0 * 395.0) / 1000.0; // 估算平均功率
    double chargedEnergy = avgPower * chargingTime / 60.0;
    
    // 发送充电完成数据
    sendChargedData(socketFd, stateData, gunInfo, chargedEnergy, chargingTime, startSoc, "充电完成");
    std::this_thread::sleep_for(std::chrono::seconds(5));
    
    // 回到待机状态，准备下一周期
    gunInfo.state = GunState::DISCONNECTED;
    gunInfo.batteryLevel = 20;  // 重置电量到初始值
    gunInfo.current = 0.0;
    gunInfo.voltage = 0.0;
    
    gunInfos[0] = gunInfo;
    sendStandbyData(socketFd, stateData, "充电完成，请移除充电枪", gunInfos);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    std::cout << "[周期 " << cycleCount << "] 充电流程模拟完成\n";
}

/**
 * @brief 初始化UNIX域套接字服务器
 * 
 * 创建、绑定和监听UNIX域套接字，用于与UI进程通信
 * 业务开发者应参考此函数实现与UI进程的通信建立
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
 * @brief 主函数 - 纯C++实现，不依赖Qt框架，支持ARM平台
 *
 * 1. 初始化UNIX域套接字服务器
 * 2. 等待UI进程连接
 * 3. 无限循环模拟完整的充电流程
 * 
 * 业务开发者应参考此函数实现完整的业务进程框架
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
    std::cout << "提示: 本测试进程用于指导业务开发者如何按照页面功能划分数据结构并传递给GUI\n";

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
    std::cout << "3. 按页面功能划分数据发送函数，包括：\n";
    std::cout << "   - sendMaintenanceData: 发送维护界面数据\n";
    std::cout << "   - sendStandbyData: 发送待机界面数据\n";
    std::cout << "   - sendStartingData: 发送启动界面数据\n";
    std::cout << "   - sendChargingData: 发送充电中界面数据\n";
    std::cout << "   - sendChargedData: 发送充电完成界面数据\n";
    std::cout << "4. 按Ctrl+C可以终止程序\n";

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