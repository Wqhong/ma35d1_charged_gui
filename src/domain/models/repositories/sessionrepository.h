#ifndef SESSIONREPOSITORY_H
#define SESSIONREPOSITORY_H

#include <memory>
#include <vector>
#include <QDateTime>
#include "../models/chargingsession.h"

/**
 * @brief 会话仓储接口
 * 
 * 定义充电会话数据持久化的操作规范，遵循领域驱动设计(DDD)的仓储模式
 */
class SessionRepository {
public:
    virtual ~SessionRepository() = default;
    
    /**
     * @brief 保存充电会话
     * 
     * @param session 充电会话对象
     * @return 是否保存成功
     */
    virtual bool saveSession(const ChargingSessionPtr &session) = 0;
    
    /**
     * @brief 根据ID获取充电会话
     * 
     * @param sessionId 会话ID
     * @return 充电会话对象，如果不存在返回nullptr
     */
    virtual ChargingSessionPtr getSession(const std::string &sessionId) = 0;
    
    /**
     * @brief 获取指定充电枪的所有会话
     * 
     * @param gunId 充电枪ID
     * @return 充电会话列表
     */
    virtual std::vector<ChargingSessionPtr> getSessionsByGun(int gunId) = 0;
    
    /**
     * @brief 获取指定时间范围内的所有会话
     * 
     * @param startTime 开始时间
     * @param endTime 结束时间
     * @return 充电会话列表
     */
    virtual std::vector<ChargingSessionPtr> getSessionsByTimeRange(
        const QDateTime &startTime, const QDateTime &endTime) = 0;
    
    /**
     * @brief 获取所有会话
     * 
     * @return 充电会话列表
     */
    virtual std::vector<ChargingSessionPtr> getAllSessions() = 0;
    
    /**
     * @brief 删除指定会话
     * 
     * @param sessionId 会话ID
     * @return 是否删除成功
     */
    virtual bool deleteSession(const std::string &sessionId) = 0;
    
    /**
     * @brief 删除指定时间范围内的所有会话
     * 
     * @param startTime 开始时间
     * @param endTime 结束时间
     * @return 删除的会话数量
     */
    virtual int deleteSessionsByTimeRange(
        const QDateTime &startTime, const QDateTime &endTime) = 0;
    
    /**
     * @brief 获取会话总数
     * 
     * @return 会话总数
     */
    virtual int getSessionCount() = 0;
    
    /**
     * @brief 获取指定时间范围内的总充电能量
     * 
     * @param startTime 开始时间
     * @param endTime 结束时间
     * @return 总充电能量(kWh)
     */
    virtual float getTotalEnergy(const QDateTime &startTime, const QDateTime &endTime) = 0;
    
    /**
     * @brief 获取指定时间范围内的总充电金额
     * 
     * @param startTime 开始时间
     * @param endTime 结束时间
     * @return 总充电金额
     */
    virtual float getTotalRevenue(const QDateTime &startTime, const QDateTime &endTime) = 0;
    
    /**
     * @brief 初始化仓储
     * 
     * @return 是否初始化成功
     */
    virtual bool initialize() = 0;
    
    /**
     * @brief 关闭仓储
     * 
     * @return 是否关闭成功
     */
    virtual bool close() = 0;
};

using SessionRepositoryPtr = std::shared_ptr<SessionRepository>;

#endif // SESSIONREPOSITORY_H