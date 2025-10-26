#ifndef IBUSINESSLOGIC_H
#define IBUSINESSLOGIC_H

#include "appstates.h"
#include "uistatedata.h"

/**
 * @brief 业务逻辑接口
 * 
 * 定义充电桩应用的核心业务逻辑接口
 */
class IBusinessLogic {
public:
    virtual ~IBusinessLogic() = default;
    
    // 初始化业务逻辑
    virtual bool initialize() = 0;
    
    // 关闭业务逻辑
    virtual void shutdown() = 0;
    
    // 处理充电开始
    virtual bool startCharging(int gunId) = 0;
    
    // 处理充电停止
    virtual bool stopCharging(int gunId) = 0;
    
    // 切换充电枪
    virtual bool switchGun(int gunId) = 0;
    
    // 获取当前UI状态数据
    virtual UIStateData getCurrentUIState(int gunId) = 0;
    
    // 处理错误
    virtual void handleError(int errorCode, const QString& errorMessage) = 0;
    
    // 重置系统
    virtual bool reset() = 0;
};

#endif // IBUSINESSLOGIC_H