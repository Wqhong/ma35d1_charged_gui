#ifndef IBUSINESSLOGIC_H
#define IBUSINESSLOGIC_H

#include <string>
#include "../../api/appstates.h"
#include "../../api/uistatedata.h"

/**
 * @brief 业务逻辑接口
 * 
 * 定义充电桩应用的核心业务逻辑接口
 * 作为系统各模块与具体业务实现之间的抽象层
 * 
 * 主要职责：
 * 1. 封装充电桩业务的核心逻辑流程
 * 2. 提供统一的充电操作接口
 * 3. 管理和获取UI所需的状态数据
 * 4. 处理系统错误和异常情况
 * 5. 提供系统重置功能
 */
class IBusinessLogic {
public:
    /**
     * @brief 析构函数
     * 
     * 虚析构函数，确保派生类的资源能够被正确释放
     */
    virtual ~IBusinessLogic() = default;
    
    /**
     * @brief 初始化业务逻辑
     * @return 初始化是否成功
     * @note 在应用启动时调用此方法初始化业务逻辑模块
     */
    virtual bool initialize() = 0;
    
    /**
     * @brief 关闭业务逻辑
     * @note 在应用关闭前调用此方法清理资源
     */
    virtual void shutdown() = 0;
    
    /**
     * @brief 处理充电开始
     * @param gunId 充电枪ID
     * @return 充电开始是否成功
     * @note 触发充电流程，准备设备进行充电
     */
    virtual bool startCharging(int gunId) = 0;
    
    /**
     * @brief 处理充电停止
     * @param gunId 充电枪ID
     * @return 充电停止是否成功
     * @note 结束当前充电过程，保存充电记录
     */
    virtual bool stopCharging(int gunId) = 0;
    
    /**
     * @brief 切换充电枪
     * @param gunId 目标充电枪ID
     * @return 切换是否成功
     * @note 切换当前活动的充电枪
     */
    virtual bool switchGun(int gunId) = 0;
    
    /**
     * @brief 获取当前UI状态数据
     * @param gunId 充电枪ID
     * @return UI所需的状态数据
     * @note 提供当前状态下UI显示所需的所有数据
     */
    virtual UIStateData getCurrentUIState(int gunId) = 0;
    
    /**
     * @brief 处理错误
     * @param errorCode 错误代码
     * @param errorMessage 错误描述信息
     * @note 处理系统运行过程中出现的各种错误
     */
    virtual void handleError(int errorCode, const std::string& errorMessage) = 0;
    
    /**
     * @brief 重置系统
     * @return 重置是否成功
     * @note 将系统恢复到初始状态，清理所有临时数据
     */
    virtual bool reset() = 0;
};

#endif // IBUSINESSLOGIC_H