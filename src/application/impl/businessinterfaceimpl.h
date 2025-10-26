#ifndef BUSINESSINTERFACEIMPL_H
#define BUSINESSINTERFACEIMPL_H

#include "../../api/businessinterface.h"
#include <map>
#include <functional>

/**
 * @brief 业务接口实现类
 * 
 * 实现业务逻辑接口，管理充电状态，并通过信号通知UI更新
 */
class BusinessInterfaceImpl : public BusinessInterface
{
    Q_OBJECT
public:
    explicit BusinessInterfaceImpl(QObject *parent = nullptr);
    ~BusinessInterfaceImpl() override;

    // 初始化业务逻辑
    bool initialize() override;

    // 关闭业务逻辑
    void shutdown() override;

    // 处理充电开始
    bool startCharging(int gunId) override;

    // 处理充电停止
    bool stopCharging(int gunId) override;

    // 处理充电枪选择
    bool selectGun(int gunId) override;

    // 更新业务数据
    void updateBusinessData(const BusinessData &data) override;

    // 获取当前业务数据
    BusinessData getCurrentData(int gunId) const override;

    // 处理错误
    void handleError(int errorCode, const QString &errorMessage) override;
    
    // 状态变化回调函数类型 - 保持与接口一致
    using StateChangeHandler = std::function<void(AppState, const BusinessData &)>;
    
    // 注册状态变化处理函数
    void registerStateChangeHandler(AppState state, const StateChangeHandler &handler) override;
    
    // 触发状态变化
    void triggerStateChange(AppState state, const BusinessData &data = BusinessData()) override;
    
    // 注册业务操作处理函数
    using BusinessOperationHandler = std::function<void(int, const QString&)>;
    void registerBusinessOperation(const QString &operation, const BusinessOperationHandler &handler) override;
    
    // 执行业务操作
    bool executeBusinessOperation(const QString &operation, int gunId = 0, const QString &param = "") override;
    
    // 获取当前状态
    AppState getCurrentState() const override;
    
    // 获取当前业务数据
    const BusinessData& getCurrentBusinessData() const override;

private:
    AppState m_currentState;
    BusinessData m_currentData;
    std::map<AppState, StateChangeHandler> m_stateHandlers;
    std::map<QString, BusinessOperationHandler> m_operationHandlers;
};

#endif // BUSINESSINTERFACEIMPL_H