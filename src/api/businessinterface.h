#ifndef BUSINESSINTERFACE_H
#define BUSINESSINTERFACE_H

#include <QObject>
#include <QString>
#include <string>
#include <functional>
#include <map>
// 引用API定义
#include "appstates.h"
#include "interfacedefinitions.h"
#include "uistatedata.h"

/**
 * @brief 业务数据结构体
 *
 * 包含UI需要显示的业务数据
 * 该结构体用于业务层与UI层之间的数据传输，携带充电过程中的核心参数
 */
struct BusinessData {
    double soc = 0;           // 充电状态(%) - 电池电量百分比，范围0-100
    double current = 0;       // 电流(A) - 实时充电电流值
    double voltage = 0;       // 电压(V) - 实时充电电压值
    double power = 0;         // 功率(kW) - 实时充电功率，通常为current*voltage/1000
    double energy = 0;        // 能量(kWh) - 累计充电电量
    int chargingTime = 0;     // 充电时间(分钟) - 累计充电时长
    double chargedAmount = 0; // 充电金额(元) - 充电费用
    int gunId = 1;            // 充电枪ID - 1或2
    ChargerDataTypes::GunState gunState = ChargerDataTypes::GunState::OFFLINE; // 充电枪连接状态，默认为离线
    QString message;          // 提示消息 - 向用户展示的操作提示或状态说明
};

// 声明BusinessData为Qt元类型，使其可以在信号槽中传递
Q_DECLARE_METATYPE(BusinessData)

/**
 * @brief 业务接口类
 *
 * 抽象的中间业务层，用于连接业务逻辑层和UI层
 * 实现业务与UI的彻底解耦
 * 
 * 职责：
 * 1. 提供统一的业务操作入口
 * 2. 管理状态转换和事件通知
 * 3. 协调UI与底层业务逻辑的数据交互
 * 4. 错误处理和异常管理
 */
class BusinessInterface : public QObject {
    Q_OBJECT

public:
    explicit BusinessInterface(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~BusinessInterface() = default;

    /**
     * @brief 初始化业务逻辑
     * @return 初始化是否成功
     * @note 调用顺序：应用启动时首先调用此方法初始化业务模块
     */
    virtual bool initialize() = 0;

    /**
     * @brief 关闭业务逻辑
     * @note 调用顺序：应用关闭前调用此方法清理资源
     */
    virtual void shutdown() = 0;

    /**
     * @brief 处理充电开始
     * @param gunId 充电枪ID (1或2)
     * @return 操作是否成功
     * @note 触发条件：用户点击开始充电按钮或系统自动启动充电
     */
    virtual bool startCharging(int gunId) = 0;

    /**
     * @brief 处理充电停止
     * @param gunId 充电枪ID (1或2)
     * @return 操作是否成功
     * @note 触发条件：用户点击停止充电按钮、充电完成自动停止或发生错误强制停止
     */
    virtual bool stopCharging(int gunId) = 0;

    /**
     * @brief 处理充电枪选择
     * @param gunId 充电枪ID (1或2)
     * @return 操作是否成功
     * @note 触发条件：用户切换充电枪
     */
    virtual bool selectGun(int gunId) = 0;

    /**
     * @brief 更新业务数据
     * @param data 业务数据对象
     * @note 数据流向：从业务逻辑层流向UI层的数据更新
     */
    virtual void updateBusinessData(const BusinessData &data) = 0;

    /**
     * @brief 获取当前业务数据
     * @param gunId 充电枪ID (1或2)
     * @return 指定充电枪的业务数据
     * @note 数据流向：UI层获取指定充电枪的最新数据
     */
    virtual BusinessData getCurrentData(int gunId) const = 0;

    /**
     * @brief 执行业务操作
     * @param operation 操作名称
     * @param gunId 充电枪ID（可选，默认为0表示不指定充电枪）
     * @param param 操作参数（可选，默认为空字符串）
     * @return 操作是否成功执行
     * @note 调用时机：UI层请求执行特定业务操作
     */
    virtual bool executeBusinessOperation(const std::string &operation, int gunId = 0, const std::string &param = "") = 0;
    
    /**
     * @brief 状态变化回调函数类型
     * @param state 新的应用状态
     * @param data 对应的业务数据
     */
    using StateChangeHandler = std::function<void(AppState, const BusinessData&)>;
    
    /**
     * @brief 注册状态变化处理函数
     * @param state 要监听的状态
     * @param handler 状态变化时调用的回调函数
     * @note 用途：UI层可以针对特定状态注册处理逻辑
     */
    virtual void registerStateChangeHandler(AppState state, const StateChangeHandler &handler) = 0;
    
    /**
     * @brief 触发状态变化
     * @param state 新的应用状态
     * @param data 对应的业务数据（可选）
     * @note 调用时机：业务逻辑层状态发生变化时调用此方法通知UI层
     */
    virtual void triggerStateChange(AppState state, const BusinessData &data = BusinessData()) = 0;
    
    /**
     * @brief 处理错误
     * @param errorCode 错误代码
     * @param errorMessage 错误描述信息
     * @note 调用时机：当业务逻辑层检测到错误时调用此方法
     */
    virtual void handleError(int errorCode, const std::string &errorMessage) = 0;
    
    /**
     * @brief 获取当前状态
     * @return 应用的当前状态
     * @note 用途：UI层查询系统当前状态
     */
    virtual AppState getCurrentState() const = 0;
    
    /**
     * @brief 获取当前业务数据
     * @return 当前业务数据的常量引用
     * @note 用途：获取当前活动充电枪的业务数据
     */
    virtual const BusinessData& getCurrentBusinessData() const = 0;

signals:
    /**
     * @brief 状态变化信号
     * @param state 新的应用状态
     * @param data 对应的业务数据
     */
    void stateChanged(AppState state, const BusinessData& data);
    
    /**
     * @brief 业务数据更新信号
     * @param data 更新后的业务数据
     */
    void businessDataUpdated(const BusinessData& data);
    
    /**
     * @brief 操作请求信号
     * @param operation 操作名称
     * @param gunId 充电枪ID
     * @param param 操作参数
     */
    void operationRequested(const QString& operation, int gunId, const QString& param);
    
    /**
     * @brief 错误发生信号
     * @param errorCode 错误代码
     * @param errorMessage 错误描述信息
     */
    void errorOccurred(int errorCode, const QString& errorMessage);
    
    /**
     * @brief 业务状态变化信号
     * @param data 更新后的业务数据
     */
    void businessStateChanged(const BusinessData& data);
    
// 回调相关代码已完全移除，以解决编译问题
};

#endif // BUSINESSINTERFACE_H