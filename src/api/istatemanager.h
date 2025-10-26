#ifndef ISTATEMANAGER_H
#define ISTATEMANAGER_H

#include <string>
#include <functional>
#include "../../api/appstates.h"
#include "../../api/uistatedata.h"
#include "businessinterface.h"

/**
 * @brief 状态管理器接口
 * 
 * 定义状态管理和UI数据更新的核心接口
 * 负责管理各设备的UI状态数据，提供状态变更通知机制，
 * 并处理错误信息的设置与清除
 * 
 * 主要职责：
 * 1. 初始化和重置状态管理系统
 * 2. 维护和更新每个设备的UI状态数据
 * 3. 提供状态查询和通知机制
 * 4. 管理错误信息
 */
class IStateManager {
public:
    /**
     * @brief 虚析构函数
     * @note 确保派生类的析构函数能够被正确调用
     */
    virtual ~IStateManager() = default;
    
    /**
     * @brief 初始化状态管理器
     * @return 初始化是否成功
     * @note 应用启动时调用，用于设置初始状态和分配必要资源
     */
    virtual bool initialize() = 0;
    
    /**
     * @brief 更新UI状态
     * @param gunId 设备ID，标识需要更新状态的特定设备
     * @param data 新的UI状态数据
     * @note 更新指定设备的UI状态信息
     */
    virtual void updateUIState(int gunId, const UIStateData& data) = 0;
    
    /**
     * @brief 获取UI状态
     * @param gunId 设备ID，标识需要查询状态的特定设备
     * @return 指定设备的当前UI状态数据
     * @note 查询指定设备的当前UI状态
     */
    virtual UIStateData getUIState(int gunId) const = 0;
    
    /**
     * @brief 状态变化回调函数类型定义
     * @param gunId 设备ID，表示状态发生变化的设备
     * @param data 变化后的新状态数据
     */
    using StateChangeCallback = std::function<void(int, const UIStateData&)>;
    
    /**
     * @brief 注册状态变化回调
     * @param gunId 设备ID，指定需要监听哪个设备的状态变化
     * @param callback 状态变化时要调用的回调函数
     * @note 注册一个回调函数，当指定设备的状态发生变化时自动调用
     */
    virtual void registerStateChangeCallback(int gunId, const StateChangeCallback& callback) = 0;
    
    /**
     * @brief 触发状态变化通知
     * @param gunId 设备ID，表示状态发生变化的设备
     * @param data 变化后的新状态数据
     * @note 通知所有注册了该设备状态变化的回调函数
     */
    virtual void notifyStateChanged(int gunId, const UIStateData& data) = 0;
    
    /**
     * @brief 设置错误信息
     * @param gunId 设备ID，表示发生错误的设备
     * @param errorMessage 错误信息文本
     * @note 为指定设备设置错误信息
     */
    virtual void setErrorMessage(int gunId, const std::string& errorMessage) = 0;
    
    /**
     * @brief 清除错误信息
     * @param gunId 设备ID，表示需要清除错误信息的设备
     * @note 清除指定设备的错误信息
     */
    virtual void clearErrorMessage(int gunId) = 0;
    
    /**
     * @brief 重置状态
     * @note 将所有状态恢复到初始状态，清除所有缓存数据
     */
    virtual void reset() = 0;
};

#endif // ISTATEMANAGER_H