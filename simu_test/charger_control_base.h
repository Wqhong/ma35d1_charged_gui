#ifndef CHARGER_CONTROL_BASE_H
#define CHARGER_CONTROL_BASE_H

#include <string>

// 充电状态枚举 - 与GUI端保持完全一致
enum class ChargeState {
    MAINTENANCE,      // 维护状态 (0)
    STANDBY,          // 待机状态 (1)
    STARTING,         // 启动状态 (2)
    CHARGING,         // 充电中状态 (3)
    CHARGED           // 充电完成状态 (4)
};

// 定义状态消息结构体 - 与GUI端保持完全一致
typedef struct {
    int gunId;              // 充电枪ID
    ChargeState state;      // 充电状态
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