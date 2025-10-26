#ifndef COMMUNICATIONINTERFACE_H
#define COMMUNICATIONINTERFACE_H

// 引用根目录API定义
#include "../../api/appstates.h"
#include "../../api/interfacedefinitions.h"
#include "../../api/uistatedata.h" // 包含StatusMessage定义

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