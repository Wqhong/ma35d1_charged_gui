#include <iostream>
#include <thread>
#include <chrono>
#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>

// 定义状态消息结构体
struct StatusMessage {
    int state;          // 状态：0=待机，1=启动中，2=充电中，3=充电完成，4=维护中
    int gunId;          // 充电枪ID
    float soc;          // 电池SOC百分比
    float current;      // 电流（A）
    float voltage;      // 电压（V）
    int chargingTime;   // 充电时间（分钟）
};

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
    status.state = 2;  // 充电中状态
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
    status.state = 3;  // 充电完成状态
    status.current = 0.0f;
    send(socket_fd, &status, sizeof(status), 0);
    std::cout << "发送充电完成状态数据" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 5. 维护中状态
    status.state = 4;  // 维护中状态
    send(socket_fd, &status, sizeof(status), 0);
    std::cout << "发送维护中状态数据" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // 6. 回到待机状态
    status.state = 0;  // 待机状态
    status.soc = 95.0f;  // 略微降低SOC表示有少量耗电
    send(socket_fd, &status, sizeof(status), 0);
    std::cout << "发送待机状态数据：SOC=" << status.soc << "%" << std::endl;
}

int main() {
    std::cout << "Charger Control Test Process Started" << std::endl;

    // 创建UNIX域套接字
    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd == -1) {
        std::cerr << "Failed to create socket: " << strerror(errno) << std::endl;
        return 1;
    }

    // 设置套接字地址
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, "/tmp/charger_comm_socket", sizeof(addr.sun_path) - 1);

    // 移除已存在的套接字文件
    unlink(addr.sun_path);

    // 绑定套接字
    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        std::cerr << "Failed to bind socket: " << strerror(errno) << std::endl;
        close(server_fd);
        return 1;
    }

    // 监听连接
    if (listen(server_fd, 1) == -1) {
        std::cerr << "Failed to listen on socket: " << strerror(errno) << std::endl;
        close(server_fd);
        return 1;
    }

    std::cout << "Waiting for GUI connection..." << std::endl;

    // 接受连接
    int client_fd = accept(server_fd, nullptr, nullptr);
    if (client_fd == -1) {
        std::cerr << "Failed to accept connection: " << strerror(errno) << std::endl;
        close(server_fd);
        return 1;
    }

    std::cout << "GUI connected successfully" << std::endl;

    // 循环模拟充电过程
    while (true) {
        simulateCharging(client_fd);
        std::cout << "完成一个充电周期，准备开始下一个周期..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    // 清理资源
    close(client_fd);
    close(server_fd);
    unlink(addr.sun_path);

    return 0;
}