#ifndef COMMUNICATIONINTERFACE_H
#define COMMUNICATIONINTERFACE_H

#include "appstates.h"
#include "interfacedefinitions.h"

/**
 * @brief 状态消息结构体
 * 
 * 定义UI进程和测试进程之间通信的消息格式
 */
typedef struct {
    int gunId;              // 充电枪ID
    AppState state;         // 充电状态
    int gunState;           // 充电枪连接状态（使用int类型避免二进制传输问题）
    float batteryLevel;     // 电池电量百分比
    float current;          // 充电电流(A)
    float voltage;          // 充电电压(V)
    int chargingTime;       // 充电时间(分钟)
} StatusMessage;

/**
 * @brief 通信接口类
 * 
 * 定义UI和业务逻辑进程之间的通信接口
 */
class ICommunication {
public:
    virtual ~ICommunication() = default;
    
    // 连接到服务器/业务逻辑进程
    virtual bool connect() = 0;
    
    // 断开连接
    virtual void disconnect() = 0;
    
    // 发送消息
    virtual bool send(const StatusMessage& message) = 0;
    
    // 接收消息
    virtual bool receive(StatusMessage& message) = 0;
    
    // 获取连接状态
    virtual bool isConnected() const = 0;
};

#endif // COMMUNICATIONINTERFACE_H