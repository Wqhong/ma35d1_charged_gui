#ifndef UISTATEDATA_H
#define UISTATEDATA_H

#include <string>
#include <vector>
#include "interfacedefinitions.h"
#include "appstates.h"

/**
 * @brief 界面状态数据定义
 *
 * 定义业务进程与界面进程之间交互的所有数据结构和接口
 * 包含所有需要数据交互的界面的数据定义
 *
 * 此头文件是业务进程和测试进程使用的公共接口
 */

/**
 * @brief 状态消息结构体
 * 
 * 定义UI进程和测试进程之间通信的消息格式
 * 注意：此结构体是系统级共享的通信数据格式，用于模拟测试与GUI进程间的IPC通信
 * 所有相关组件应统一使用此定义，避免重复定义导致的兼容性问题
 */
typedef struct {
    int gunId;              // 充电枪ID (1或2)
    AppState state;         // 充电状态 (使用AppState枚举，来自对外API)
    int gunState;           // 充电枪连接状态（使用int类型避免二进制传输问题，对应ChargerDataTypes::GunState枚举）
    float batteryLevel;     // 电池电量百分比 (0.0-100.0)
    float current;          // 充电电流(A)
    float voltage;          // 充电电压(V)
    int chargingTime;       // 充电时间(分钟)
} StatusMessage;

// 定义该结构体的大小，用于二进制传输验证
static constexpr size_t STATUS_MESSAGE_SIZE = sizeof(StatusMessage);

/**
 * @brief 充电枪信息
 */
struct GunInfo {
    std::string gunId;        // 充电枪ID
    ChargerDataTypes::GunState state;           // 充电枪状态
    int batteryLevel;         // 电池电量(0-100)
    float current;            // 充电电流(A)
    float voltage;            // 充电电压(V)
};

/**
 * @brief 充电参数数据
 *
 * 用于充电中界面的数据显示
 */
struct ChargingParams {
    int soc;                  // 电池SOC值(0-100)
    float current;            // 充电电流(A)
    float voltage;            // 充电电压(V)
    int remainingTime;        // 剩余充电时间(分钟)
};

/**
 * @brief 充电完成信息
 *
 * 用于充电完成界面的数据显示
 */
struct ChargedInfo {
    double chargedEnergy;     // 充电电量(kWh)
    double chargedAmount;     // 充电金额(元)
    std::string startTime;    // 充电开始时间
    int chargingTime;         // 充电时长(分钟)
    int startSoc;             // 起始SOC值(0-100)
    std::string endReason;    // 结束原因
};

/**
 * @brief 启动界面数据
 *
 * 用于启动界面的数据显示
 */
struct StartingData {
    int progress;             // 启动进度(0-100)
    std::string qrCodeData;   // 二维码数据
    std::string gunId;        // 当前操作的充电枪ID
};

/**
 * @brief 维护界面数据
 *
 * 用于维护界面的数据显示
 */
struct MaintenanceData {
    std::string info;         // 维护信息文本
    int progress;             // 维护进度(0-100)
    bool isAutoCompleteEnabled; // 是否启用自动完成
    int remainingAutoCompleteTime; // 自动完成剩余时间(秒)
};

/**
 * @brief 待机界面数据
 *
 * 用于待机界面的数据显示
 */
struct StandbyData {
    std::vector<GunInfo> gunInfos; // 所有充电枪的状态信息
    std::string deviceStatus;      // 设备状态信息
};

/**
 * @brief 通用状态更新数据
 *
 * 包含所有界面可能需要的状态数据
 */
struct UIStateData {
    std::string gunId;            // 当前操作的充电枪ID
    ChargingParams chargingParams; // 充电参数
    ChargedInfo chargedInfo;      // 充电完成信息
    StartingData startingData;    // 启动界面数据
    MaintenanceData maintenanceData; // 维护界面数据
    StandbyData standbyData;      // 待机界面数据
    std::string commonMessage;    // 通用消息
};

/**
 * @brief UI状态数据结构体
 *
 * 包含UI层需要显示的状态数据，供内部使用
 */
struct InternalUIStateData {
    AppState currentState;                        // 当前应用状态
    ChargerDataTypes::GunState gunState;          // 充电枪连接状态
    int gunId;                                    // 充电枪ID
    float batteryLevel;                           // 电池电量百分比
    float current;                                // 充电电流(A)
    float voltage;                                // 充电电压(V)
    float power;                                  // 充电功率(kW)
    float energy;                                 // 充电能量(kWh)
    int chargingTime;                             // 充电时间(分钟)
    std::string message;                          // 状态消息
    std::string errorMessage;                     // 错误消息(如有)
    bool isConnected;                             // 是否连接到服务器

    // 构造函数，初始化默认值
    InternalUIStateData() :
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

#endif // UISTATEDATA_H