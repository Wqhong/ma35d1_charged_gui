#ifndef APPLICATIONEVENTS_H
#define APPLICATIONEVENTS_H

#include <QtCore/QMetaType>
#include <QtCore/QString>
#include "eventbus.h"
#include "../../../api/appstates.h" // 包含AppState类型定义
#include "../../../api/interfacedefinitions.h" // 包含ChargerDataTypes命名空间定义
#include "../../../api/businessinterface.h" // 包含BusinessData类型定义

// 定义向Qt元对象系统注册类型的宏
#define declare_meta_type_and_ptr(type) \
    Q_DECLARE_METATYPE(type) \
    Q_DECLARE_METATYPE(std::shared_ptr<type>)

// 状态变化事件 - 当应用程序状态发生变化时触发
class StateChangedEvent : public Event {
public:
    // 默认构造函数 - 仅供Qt元类型系统内部使用，外部代码应使用带参数的构造函数
    StateChangedEvent() : state(AppState::Standby), data() {}
    
    StateChangedEvent(AppState state, const BusinessData& data)
        : state(state), data(data) {}
        
    AppState state;
    BusinessData data;
};

// 向Qt元对象系统注册StateChangedEvent类型
declare_meta_type_and_ptr(StateChangedEvent);

// 用户操作事件 - 当用户进行操作时触发
class UserActionEvent : public Event {
public:
    enum Action {
        ScanCodeCharging,     // 扫码充电
        ContinueCharging,     // 继续充电
        ReturnToStandby,      // 返回待机
        ResetIPCConnection,   // 重置IPC连接
        ToggleFullScreen      // 切换全屏/窗口模式
    };
    
    // 默认构造函数 - 仅供Qt元类型系统内部使用，外部代码应使用带参数的构造函数
    UserActionEvent() : action(ReturnToStandby), gunId(-1) {}
    
    UserActionEvent(Action action, int gunId = -1)
        : action(action), gunId(gunId) {}
        
    Action action;
    int gunId; // -1 表示不针对特定充电枪
};

// 向Qt元对象系统注册UserActionEvent类型
declare_meta_type_and_ptr(UserActionEvent);

// IPC连接状态变化事件 - 当IPC连接状态发生变化时触发
class IPCConnectionChangedEvent : public Event {
public:
    enum ConnectionState {
        Connected,      // 已连接
        Disconnected,   // 断开连接
        Connecting,     // 连接中
        Error           // 连接错误
    };
    
    // 默认构造函数 - 仅供Qt元类型系统内部使用，外部代码应使用带参数的构造函数
    IPCConnectionChangedEvent() : state(Disconnected), message("") {}
    
    IPCConnectionChangedEvent(ConnectionState state, const QString& message = "")
        : state(state), message(message) {}
        
    ConnectionState state;
    QString message;
};

// 向Qt元对象系统注册IPCConnectionChangedEvent类型
declare_meta_type_and_ptr(IPCConnectionChangedEvent);

// 系统消息事件 - 用于发送系统消息通知
class SystemMessageEvent : public Event {
public:
    enum MessageType {
        Info,       // 信息
        Warning,    // 警告
        Error,      // 错误
        Success     // 成功
    };
    
    // 默认构造函数 - 仅供Qt元类型系统内部使用，外部代码应使用带参数的构造函数
    SystemMessageEvent() : type(Info), title(""), message("") {}
    
    // 定义带参数的构造函数
    SystemMessageEvent(MessageType type, const QString& title, const QString& message)
        : type(type), title(title), message(message) {}
        
    MessageType type;
    QString title;
    QString message;
};

// 向Qt元对象系统注册SystemMessageEvent类型
declare_meta_type_and_ptr(SystemMessageEvent);

// 充电参数更新事件 - 当充电参数发生变化时触发
class ChargingParamsUpdatedEvent : public Event {
public:
    // 默认构造函数 - 仅供Qt元类型系统内部使用，外部代码应使用带参数的构造函数
    ChargingParamsUpdatedEvent() : gunId(-1), soc(0.0), current(0.0), voltage(0.0), chargingTime(0) {}
    
    ChargingParamsUpdatedEvent(int gunId, double soc, double current, double voltage, int chargingTime)
        : gunId(gunId), soc(soc), current(current), voltage(voltage), chargingTime(chargingTime) {}
        
    int gunId;
    double soc;        // 电池电量百分比
    double current;    // 电流
    double voltage;    // 电压
    int chargingTime;  // 充电时间（秒）
};

// 向Qt元对象系统注册ChargingParamsUpdatedEvent类型
declare_meta_type_and_ptr(ChargingParamsUpdatedEvent);

#endif // APPLICATIONEVENTS_H