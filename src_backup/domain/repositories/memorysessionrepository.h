#ifndef MEMORYSESSIONREPOSITORY_H
#define MEMORYSESSIONREPOSITORY_H

#include "sessionrepository.h"
#include <mutex>
#include <map>
#include <QDateTime>

/**
 * @brief 内存会话仓储实现
 * 
 * 使用内存中的数据结构实现会话仓储接口，适用于开发和测试阶段
 */
class MemorySessionRepository : public SessionRepository {
public:
    MemorySessionRepository();
    ~MemorySessionRepository() override;
    
    bool saveSession(const ChargingSessionPtr &session) override;
    ChargingSessionPtr getSession(const std::string &sessionId) override;
    std::vector<ChargingSessionPtr> getSessionsByGun(int gunId) override;
    std::vector<ChargingSessionPtr> getSessionsByTimeRange(
        const QDateTime &startTime, const QDateTime &endTime) override;
    std::vector<ChargingSessionPtr> getAllSessions() override;
    bool deleteSession(const std::string &sessionId) override;
    int deleteSessionsByTimeRange(
        const QDateTime &startTime, const QDateTime &endTime) override;
    int getSessionCount() override;
    float getTotalEnergy(const QDateTime &startTime, const QDateTime &endTime) override;
    float getTotalRevenue(const QDateTime &startTime, const QDateTime &endTime) override;
    bool initialize() override;
    bool close() override;
    
private:
    std::map<std::string, ChargingSessionPtr> m_sessions; // 存储所有会话
    mutable std::mutex m_mutex;                           // 用于线程安全的互斥锁
};

#endif // MEMORYSESSIONREPOSITORY_H