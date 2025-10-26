#ifndef BUSINESSINTERFACE_H
#define BUSINESSINTERFACE_H

#include <QObject>
#include <functional>
#include <map>
#include "appstates.h"
#include "uistatedata.h"
#include "interfacedefinitions.h"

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
    ChargerDataTypes::GunState gunState = ChargerDataTypes::GunState::OFFLINE; // 充电枪连接状态，默认为离线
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
    explicit BusinessInterface(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~BusinessInterface() = default;

    // 初始化业务逻辑
    virtual bool initialize() = 0;

    // 关闭业务逻辑
    virtual void shutdown() = 0;

    // 处理充电开始
    virtual bool startCharging(int gunId) = 0;

    // 处理充电停止
    virtual bool stopCharging(int gunId) = 0;

    // 处理充电枪选择
    virtual bool selectGun(int gunId) = 0;

    // 更新业务数据
    virtual void updateBusinessData(const BusinessData &data) = 0;

    // 获取当前业务数据
    virtual BusinessData getCurrentData(int gunId) const = 0;

    // 处理错误
    virtual void handleError(int errorCode, const QString &errorMessage) = 0;

    // 状态变化回调函数类型
    using StateChangeHandler = std::function<void(AppState, const BusinessData&)>;

    // 注册状态变化处理函数
    virtual void registerStateChangeHandler(AppState state, const StateChangeHandler &handler) = 0;

    // 触发状态变化
    virtual void triggerStateChange(AppState state, const BusinessData &data = BusinessData()) = 0;

    // 注册业务操作处理函数
    using BusinessOperationHandler = std::function<void(int, const QString&)>;
    virtual void registerBusinessOperation(const QString &operation, const BusinessOperationHandler &handler) = 0;

    // 执行业务操作
    virtual bool executeBusinessOperation(const QString &operation, int gunId = 0, const QString &param = "") = 0;

    // 获取当前状态
    virtual AppState getCurrentState() const = 0;

    // 获取当前业务数据
    virtual const BusinessData& getCurrentBusinessData() const = 0;

signals:
    // 状态变化信号（供UI层连接）
    void stateChanged(AppState state, const BusinessData &data);

    // 业务数据更新信号
    void businessDataUpdated(const BusinessData &data);

    // 业务操作信号（供真实业务层连接）
    void operationRequested(const QString &operation, int gunId, const QString &param);

    // 业务状态更新信号
    void businessStateChanged(const BusinessData &data);

    // 错误信号
    void errorOccurred(int errorCode, const QString &errorMessage);
};

#endif // BUSINESSINTERFACE_H