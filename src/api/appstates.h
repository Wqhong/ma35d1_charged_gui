#ifndef APPSTATES_H
#define APPSTATES_H

/**
 * @brief 应用状态枚举
 * 
 * 定义充电桩应用的主要状态
 */
enum class AppState {
    Maintenance,   // 维护状态
    Standby,       // 待机状态
    Starting,      // 启动充电状态
    Charging,      // 充电中状态
    Charged,       // 充电完成状态
    Error          // 错误状态
};

#endif // APPSTATES_H