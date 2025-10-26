#ifndef CHARGER_CONTROL_BASE_H
#define CHARGER_CONTROL_BASE_H

#include <string>
// 直接引用根目录api中的定义，确保与GUI进程使用相同的通信数据结构
#include "../api/appstates.h"
#include "../api/interfacedefinitions.h"
#include "../api/uistatedata.h" // 包含StatusMessage定义

// 确保与API定义保持同步，避免依赖Qt框架

// 充电控制基类
class ChargerControlBase {
public:
    ChargerControlBase();
    virtual ~ChargerControlBase();

    // 初始化函数 - 与GUI端使用相同的默认套接字路径
    bool initialize(const std::string& socketPath = "/tmp/charger_status_socket");

    // 运行函数
    virtual void run();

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