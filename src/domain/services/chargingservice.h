#ifndef CHARGINGSERVICE_H
#define CHARGINGSERVICE_H

#include <QObject>
#include <memory>
#include "../models/charginggun.h"
#include "../models/chargingsession.h"
#include "../models/errorcodes.h"
// 移除对已删除文件的引用
#include "../repositories/charginggunrepository.h"
#include "../repositories/sessionrepository.h"
#include "../../api/appstates.h"
#include "../../api/interfacedefinitions.h"
#include "../../infrastructure/communication/ipcclient.h"
#include "../../api/businessinterface.h"
#include "../../infrastructure/errorhandling/IErrorHandler.h"

using namespace Infrastructure::ErrorHandling;

/**
 * @brief 充电服务类
 * 
 * 负责协调充电枪和充电会话，实现充电相关的业务规则和流程
 */
class ChargingService : public QObject {
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * 
     * @param gunRepository 充电枪仓储接口
     * @param sessionRepository 会话仓储接口
     * @param parent 父对象
     */
    explicit ChargingService(std::shared_ptr<ChargingGunRepository> gunRepository,
                           std::shared_ptr<SessionRepository> sessionRepository,
                           IErrorHandlerPtr errorHandler = nullptr,
                           QObject *parent = nullptr);
    ~ChargingService();
    
    /**
     * @brief 初始化充电服务
     * 
     * @param gunCount 充电枪数量
     * @return 是否初始化成功
     */
    bool initialize(int gunCount = 2);
    
    /**
     * @brief 启动充电服务
     */
    void start();
    
    /**
     * @brief 停止充电服务
     */
    void stop();
    
    /**
     * @brief 获取指定ID的充电枪
     * 
     * @param gunId 充电枪ID
     * @return 充电枪智能指针，如果不存在返回nullptr
     */
    ChargingGunPtr getGun(int gunId) const;
    
    /**
     * @brief 获取所有充电枪
     * 
     * @return 所有充电枪的列表
     */
    std::vector<ChargingGunPtr> getAllGuns() const;
    
    /**
     * @brief 获取指定ID的充电会话
     * 
     * @param gunId 充电枪ID
     * @return 充电会话智能指针，如果不存在返回nullptr
     */
    ChargingSessionPtr getSession(int gunId) const;
    
    /**
     * @brief 处理状态消息更新
     * 
     * @param status 状态消息
     */
    void processStatusUpdate(const StatusMessage &status);
    
    /**
     * @brief 尝试启动充电
     * 
     * @param gunId 充电枪ID
     * @return 操作结果状态码
     */
    int attemptStartCharging(int gunId);
    
    /**
     * @brief 尝试停止充电
     * 
     * @param gunId 充电枪ID
     * @return 操作结果状态码
     */
    int attemptStopCharging(int gunId);
    
    /**
     * @brief 获取充电枪状态
     * 
     * @param gunId 充电枪ID
     * @param state 输出参数，用于存储充电枪状态
     * @return 操作结果状态码
     */
    int getGunState(int gunId, ChargerDataTypes::GunState& state);
    
    /**
     * @brief 设置充电枪状态
     * 
     * @param gunId 充电枪ID
     * @param newState 新状态
     * @return 操作结果状态码
     */
    int setGunState(int gunId, ChargerDataTypes::GunState newState);
    
    /**
     * @brief 重置所有充电枪和会话
     */
    void resetAll();
    
    /**
     * @brief 设置错误处理器
     * 
     * @param errorHandler 错误处理器指针
     */
    void setErrorHandler(IErrorHandlerPtr errorHandler);
    
signals:
    /**
     * @brief 状态变化信号
     * 
     * @param state 应用状态
     * @param data 业务数据
     */
    void stateChanged(AppState state, const BusinessData &data);
    
    /**
     * @brief 充电枪状态变化信号
     * 
     * @param gunId 充电枪ID
     * @param state 充电枪状态
     */
    void gunStateChanged(int gunId, ChargerDataTypes::GunState state);
    
private:
    /**
     * @brief 创建新的充电会话
     * 
     * @param gun 充电枪指针
     * @return 充电会话智能指针
     */
    ChargingSessionPtr createSession(ChargingGunPtr gun);
    
    /**
     * @brief 将会话数据转换为业务数据
     * 
     * @param session 充电会话
     * @return 业务数据
     */
    BusinessData convertToBusinessData(const ChargingSessionPtr &session) const;
    
    /**
     * @brief 更新应用状态
     * 
     * @param gunId 充电枪ID
     * @param newState 新的应用状态
     */
    void updateAppState(int gunId, AppState newState);
    
private:
    bool m_isRunning;                      // 服务运行状态
    std::shared_ptr<ChargingGunRepository> m_gunRepository; // 充电枪仓储
    std::shared_ptr<SessionRepository> m_sessionRepository; // 会话仓储
    std::map<int, ChargingSessionPtr> m_activeSessions; // 活跃会话
    IErrorHandlerPtr m_errorHandler; // 错误处理器
};

#endif // CHARGINGSERVICE_H