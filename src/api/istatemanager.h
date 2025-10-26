#ifndef ISTATEMANAGER_H
#define ISTATEMANAGER_H

#include "appstates.h"
#include "uistatedata.h"
#include "businessinterface.h"
#include <functional>

/**
 * @brief 状态管理器接口
 * 
 * 定义状态管理和UI数据更新的核心接口
 */
class IStateManager {
public:
    virtual ~IStateManager() = default;
    
    // 初始化状态管理器
    virtual bool initialize() = 0;
    
    // 更新UI状态
    virtual void updateUIState(int gunId, const UIStateData& data) = 0;
    
    // 获取UI状态
    virtual UIStateData getUIState(int gunId) const = 0;
    
    // 注册状态变化回调
    using StateChangeCallback = std::function<void(int, const UIStateData&)>;
    virtual void registerStateChangeCallback(int gunId, const StateChangeCallback& callback) = 0;
    
    // 触发状态变化通知
    virtual void notifyStateChanged(int gunId, const UIStateData& data) = 0;
    
    // 设置错误信息
    virtual void setErrorMessage(int gunId, const QString& errorMessage) = 0;
    
    // 清除错误信息
    virtual void clearErrorMessage(int gunId) = 0;
    
    // 重置状态
    virtual void reset() = 0;
};

#endif // ISTATEMANAGER_H