#ifndef MA35_FRAME_H
#define MA35_FRAME_H

#include <stdint.h>

// 协议头（精简版）
#pragma pack(push, 1)
struct MA35_Frame {
    uint16_t seq;     // 序列号（用于丢包检测）
    uint8_t  type;    // 数据类型 0x01=温度 0x02=状态 0x03=控制命令 0x04=心跳包
    uint8_t  len;     // 数据长度（最大32字节）
    uint8_t  data[32];// 数据负载
};
#pragma pack(pop)

// 数据类型定义
enum MA35_FrameType {
    FRAME_TYPE_TEMPERATURE = 0x01,  // 温度数据
    FRAME_TYPE_STATUS = 0x02,       // 充电状态数据
    FRAME_TYPE_CONTROL = 0x03,      // 控制命令
    FRAME_TYPE_HEARTBEAT = 0x04,    // 心跳包
    FRAME_TYPE_ERROR = 0x05,        // 错误信息
    FRAME_TYPE_EVENT = 0x06         // 事件通知
};

// 控制命令定义
enum ControlCommand {
    COMMAND_START_CHARGE = 0x01,    // 开始充电
    COMMAND_STOP_CHARGE = 0x02,     // 停止充电
    COMMAND_RESET = 0x03,           // 重置设备
    COMMAND_SET_PARAM = 0x04,       // 设置参数
    COMMAND_QUERY_STATUS = 0x05     // 查询状态
};

// 发送帧的优化函数
inline bool send_frame(int sockfd, const MA35_Frame* frame) {
    if (!frame) return false;
    
    struct iovec iov = { (void*)frame, sizeof(MA35_Frame) };
    struct msghdr msg;
    memset(&msg, 0, sizeof(msg));  // 显式初始化所有字段
    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;
    
    ssize_t sent = sendmsg(sockfd, &msg, MSG_NOSIGNAL);
    return (sent == sizeof(MA35_Frame));
}

// 接收帧的优化函数
inline bool receive_frame(int sockfd, MA35_Frame* frame) {
    if (!frame) return false;
    
    struct iovec iov = { frame, sizeof(MA35_Frame) };
    struct msghdr msg;
    memset(&msg, 0, sizeof(msg));  // 显式初始化所有字段
    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;
    
    ssize_t received = recvmsg(sockfd, &msg, MSG_WAITALL);
    return (received == sizeof(MA35_Frame));
}

// 常量定义
#define MA35D1_DEFAULT_BUFFER_SIZE 4096  // 默认缓冲区大小
#define MA35D1_SOCKET_PATH "/tmp/ma35d1_charger_socket"  // MA35D1专用套接字路径

#endif // MA35_FRAME_H