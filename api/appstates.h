#ifndef APPSTATES_H
#define APPSTATES_H

/**
 * @brief 应用程序状态枚举
 * 
 * 定义了应用程序的所有可能状态，供UI和业务逻辑层共同使用
 * 实现UI与业务逻辑的解耦
 * 
 * 此头文件是业务进程和测试进程使用的公共接口
 */
enum class AppState {
    Maintenance,  // 维护状态
    Standby,      // 待机状态
    Starting,     // 启动状态
    Charging,     // 充电状态
    Charged       // 充电完成状态
};

/**
 * @brief 内部应用状态扩展枚举
 * 
 * 提供额外的内部使用状态，包括错误状态
 */
enum class InternalAppState {
    Error = 5  // 错误状态 - 内部使用的扩展状态
};

#endif // APPSTATES_H