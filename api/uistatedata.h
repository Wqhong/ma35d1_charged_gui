#ifndef UISTATEDATA_H
#define UISTATEDATA_H

#include <string>
#include <vector>
#include "interfacedefinitions.h"

/**
 * @brief 界面状态数据定义
 * 
 * 定义业务进程与界面进程之间交互的所有数据结构和接口
 * 包含所有需要数据交互的界面的数据定义
 * 
 * 此头文件是业务进程和测试进程使用的公共接口
 */

/**
 * @brief 充电枪状态枚举
 */
enum class GunState {
    DISCONNECTED,    // 未连接
    CONNECTED,       // 已连接
    CHARGING,        // 充电中
    CHARGED,         // 充电完成
    UNRETURNED       // 未归位
};

/**
 * @brief 充电枪信息
 */
struct GunInfo {
    std::string gunId;        // 充电枪ID
    GunState state;           // 充电枪状态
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

#endif // UISTATEDATA_H