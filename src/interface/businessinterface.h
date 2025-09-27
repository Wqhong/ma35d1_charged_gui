#ifndef BUSINESSINTERFACE_H
#define BUSINESSINTERFACE_H

#include <QObject>
#include <functional>
#include <map>
#include "../../api/appstates.h"
#include "../../api/uistatedata.h"
#include "../../api/interfacedefinitions.h"

/**
 * @brief 业务数据结构体
 *
 * 包含UI需要显示的业务数据
 */
struct BusinessData {
    double soc = 0;           // 充电状态(%))
    double current = 0;       // 电流(A)
    double voltage = 0;       // 电压(V)
    double power = 0;         // 功率(kW)
    double energy = 0;        // 能量(kWh)
    int chargingTime = 0;     // 充电时间(分钟)
    double chargedAmount = 0; // 充电金额(元)
    int gunId = 1;            // 充电枪ID
    ChargerDataTypes::GunState gunState = ChargerDataTypes::GunState::DISCONNECTED; // 充电枪连接状态，默认为未连接
    QString message;          // 提示消息
};

// 声明为Qt元类型，使其可以在信号槽中使用
Q_DECLARE_METATYPE(BusinessData);

/**
 * @brief 业务接口类
 *
 * 抽象的中间业务层，用于连接业务逻辑层和UI层
 * 实现业务与UI的彻底解耦
 */
class BusinessInterface : public QObject
{
    Q_OBJECT
public:
    explicit BusinessInterface(QObject *parent = nullptr);
    virtual ~BusinessInterface();

    // 状态变化回调函数类型
    using StateChangeHandler = std::function<void(AppState, const BusinessData&)>;

    // 注册状态变化处理函数
    void registerStateChangeHandler(AppState state, const StateChangeHandler &handler);

    // 触发状态变化
    void triggerStateChange(AppState state, const BusinessData &data = BusinessData());

    // 注册业务操作处理函数
    using BusinessOperationHandler = std::function<void(int, const QString&)>;
    void registerBusinessOperation(const QString &operation, const BusinessOperationHandler &handler);

    // 执行业务操作
    bool executeBusinessOperation(const QString &operation, int gunId = 0, const QString &param = "");

    // 获取当前状态
    AppState getCurrentState() const;

    // 获取当前业务数据
    const BusinessData& getCurrentBusinessData() const;

signals:
    // 状态变化信号（供UI层连接）
    void stateChanged(AppState state, const BusinessData &data);

    // 业务数据更新信号
    void businessDataUpdated(const BusinessData &data);

    // 业务操作信号（供真实业务层连接）
    void operationRequested(const QString &operation, int gunId, const QString &param);

private:
    AppState m_currentState;
    BusinessData m_currentData;
    std::map<AppState, StateChangeHandler> m_stateHandlers;
    std::map<QString, BusinessOperationHandler> m_operationHandlers;
};

#endif // BUSINESSINTERFACE_H