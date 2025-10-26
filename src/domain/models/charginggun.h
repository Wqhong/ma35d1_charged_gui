#ifndef CHARGINGGUN_H
#define CHARGINGGUN_H

#include <string>
#include <memory>
// 使用相对路径引用根目录对外API
#include "../../../api/interfacedefinitions.h"
#include "../../../api/appstates.h"

/**
 * @brief 充电枪实体类
 * 
 * 代表充电桩中的一个充电枪，包含充电枪的状态、标识和操作方法
 */
class ChargingGun {
public:
    /**
     * @brief 创建充电枪实例
     * 
     * @param id 充电枪唯一标识符
     */
    explicit ChargingGun(int id);
    
    /**
     * @brief 获取充电枪ID
     * 
     * @return 充电枪唯一标识符
     */
    int getId() const;
    
    /**
     * @brief 获取充电枪当前状态
     * 
     * @return 充电枪状态枚举
     */
    ChargerDataTypes::GunState getState() const;
    
    /**
     * @brief 设置充电枪状态
     * 
     * @param newState 新的充电枪状态
     */
    void setState(ChargerDataTypes::GunState newState);
    
    /**
     * @brief 获取充电枪当前应用状态
     * 
     * @return 应用状态枚举
     */
    AppState getAppState() const;
    
    /**
     * @brief 设置充电枪应用状态
     * 
     * @param newAppState 新的应用状态
     */
    void setAppState(AppState newAppState);
    
    /**
     * @brief 检查充电枪是否处于可用状态
     * 
     * @return 充电枪是否可用
     */
    bool isAvailable() const;
    
    /**
     * @brief 检查充电枪是否正在充电
     * 
     * @return 充电枪是否在充电中
     */
    bool isCharging() const;
    
    /**
     * @brief 开始充电
     * 
     * @return 操作是否成功
     */
    bool startCharging();
    
    /**
     * @brief 停止充电
     * 
     * @return 操作是否成功
     */
    bool stopCharging();
    
    /**
     * @brief 重置充电枪状态
     * 
     * 将会话和连接状态重置为初始值
     */
    void reset();
    
private:
    int m_id;                                // 充电枪唯一标识符
    ChargerDataTypes::GunState m_state;      // 充电枪连接状态
    AppState m_appState;                     // 充电枪应用状态
    bool m_isInUse;                          // 是否正在使用中
};

// 智能指针类型定义
using ChargingGunPtr = std::shared_ptr<ChargingGun>;

#endif // CHARGINGGUN_H