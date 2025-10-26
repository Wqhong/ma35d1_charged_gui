#ifndef BUSINESSINTERFACEIMPL_H
#define BUSINESSINTERFACEIMPL_H

#include "../../../api/appstates.h"
#include "../../../api/interfacedefinitions.h"
#include "../../../api/businessinterface.h"
#include <map>
#include <functional>

/**
 * @brief 业务接口实现类
 * 
 * 实现BusinessInterface定义的所有接口方法
 */
class BusinessInterfaceImpl : public BusinessInterface {
    Q_OBJECT

public:
    /**
     * @brief 业务操作处理函数类型
     * @param gunId 充电枪ID
     * @param param 操作参数
     * @return 操作是否成功
     */
    using BusinessOperationHandler = std::function<bool(int, const QString&)>;
    explicit BusinessInterfaceImpl(QObject *parent = nullptr);
    ~BusinessInterfaceImpl() override;

    // 实现接口方法
    bool initialize() override;
    void shutdown() override;
    bool startCharging(int gunId) override;
    bool stopCharging(int gunId) override;
    bool selectGun(int gunId) override;
    void updateBusinessData(const BusinessData &data) override;
    BusinessData getCurrentData(int gunId) const override;
    void handleError(int errorCode, const std::string &errorMessage) override;
    void registerStateChangeHandler(AppState state, const StateChangeHandler &handler) override;
    void triggerStateChange(AppState state, const BusinessData &data = BusinessData()) override;
    void registerBusinessOperation(const std::string &operation, const BusinessOperationHandler &handler);
    bool executeBusinessOperation(const std::string &operation, int gunId = 0, const std::string &param = "") override;
    AppState getCurrentState() const override;
    const BusinessData& getCurrentBusinessData() const override;

private:
    AppState m_currentState = AppState::Maintenance;
    BusinessData m_currentData;
    std::map<AppState, BusinessInterface::StateChangeHandler> m_stateHandlers;
    std::map<std::string, BusinessOperationHandler> m_operationHandlers;
};

#endif // BUSINESSINTERFACEIMPL_H