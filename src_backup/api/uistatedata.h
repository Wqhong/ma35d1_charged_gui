#ifndef UISTATEDATA_H
#define UISTATEDATA_H

#include <QString>
#include "appstates.h"
#include "interfacedefinitions.h"

/**
 * @brief UI状态数据结构体
 * 
 * 包含UI层需要显示的状态数据
 */
struct UIStateData {
    AppState currentState;                        // 当前应用状态
    ChargerDataTypes::GunState gunState;          // 充电枪连接状态
    int gunId;                                    // 充电枪ID
    float batteryLevel;                           // 电池电量百分比
    float current;                                // 充电电流(A)
    float voltage;                                // 充电电压(V)
    float power;                                  // 充电功率(kW)
    float energy;                                 // 充电能量(kWh)
    int chargingTime;                             // 充电时间(分钟)
    QString message;                              // 状态消息
    QString errorMessage;                         // 错误消息(如有)
    bool isConnected;                             // 是否连接到服务器
    
    // 构造函数，初始化默认值
    UIStateData() : 
        currentState(AppState::Maintenance),
        gunState(ChargerDataTypes::GunState::OFFLINE),
        gunId(1),
        batteryLevel(0.0f),
        current(0.0f),
        voltage(0.0f),
        power(0.0f),
        energy(0.0f),
        chargingTime(0),
        message(""),
        errorMessage(""),
        isConnected(false)
    {}
};

// 声明为Qt元类型，使其可以在信号槽中使用
Q_DECLARE_METATYPE(UIStateData);

#endif // UISTATEDATA_H