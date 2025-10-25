#include "memorysessionrepository.h"
#include "../../infrastructure/logging/logmanager.h"
#include <stdexcept>

MemorySessionRepository::MemorySessionRepository()
{
    LOG_INFO("创建内存会话仓储");
}

MemorySessionRepository::~MemorySessionRepository()
{
    close();
    LOG_INFO("销毁内存会话仓储");
}

bool MemorySessionRepository::saveSession(const ChargingSessionPtr &session)
{
    if (!session) {
        LOG_ERROR("无法保存会话: 无效的会话指针");
        return false;
    }
    
    std::lock_guard<std::mutex> lock(m_mutex);
    
    try {
        std::string sessionId = session->getSessionId();
        m_sessions[sessionId] = session;
        LOG_INFO("保存会话成功: ID=%s", sessionId.c_str());
        return true;
    } catch (const std::exception &e) {
        LOG_ERROR("保存会话失败: %s", e.what());
        return false;
    }
}

ChargingSessionPtr MemorySessionRepository::getSession(const std::string &sessionId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_sessions.find(sessionId);
    if (it != m_sessions.end()) {
        LOG_DEBUG("获取会话成功: ID=%s", sessionId.c_str());
        return it->second;
    }
    
    LOG_WARNING("未找到会话: ID=%s", sessionId.c_str());
    return nullptr;
}

std::vector<ChargingSessionPtr> MemorySessionRepository::getSessionsByGun(int gunId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<ChargingSessionPtr> result;
    
    for (const auto &sessionPair : m_sessions) {
        const auto &session = sessionPair.second;
        if (session->getGunId() == gunId) {
            result.push_back(session);
        }
    }
    
    LOG_DEBUG("获取充电枪 %d 的会话: 找到 %zu 个会话", gunId, result.size());
    return result;
}

std::vector<ChargingSessionPtr> MemorySessionRepository::getSessionsByTimeRange(
    const QDateTime &startTime, const QDateTime &endTime)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<ChargingSessionPtr> result;
    
    // 内存实现中，我们假设会话的开始时间可以通过某种方式获取
    // 由于我们的ChargingSession类没有直接暴露时间信息，这里做个简化处理
    // 在实际实现中，应该从会话对象中获取准确的时间信息进行比较
    
    // 为了简化，这里返回所有会话
    for (const auto &sessionPair : m_sessions) {
        // 实际项目中应该添加时间比较逻辑
        const auto &session = sessionPair.second;
        result.push_back(session);
    }
    
    LOG_DEBUG("获取时间范围内的会话: 找到 %zu 个会话", result.size());
    return result;
}

std::vector<ChargingSessionPtr> MemorySessionRepository::getAllSessions()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<ChargingSessionPtr> result;
    
    for (const auto &sessionPair : m_sessions) {
        const auto &session = sessionPair.second;
        result.push_back(session);
    }
    
    LOG_DEBUG("获取所有会话: 总数=%zu", result.size());
    return result;
}

bool MemorySessionRepository::deleteSession(const std::string &sessionId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_sessions.find(sessionId);
    if (it != m_sessions.end()) {
        m_sessions.erase(it);
        LOG_INFO("删除会话成功: ID=%s", sessionId.c_str());
        return true;
    }
    
    LOG_WARNING("删除会话失败: 未找到会话ID=%s", sessionId.c_str());
    return false;
}

int MemorySessionRepository::deleteSessionsByTimeRange(
    const QDateTime &startTime, const QDateTime &endTime)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    int deletedCount = 0;
    
    // 同样，这里做简化处理
    // 在实际实现中，应该基于会话的时间信息进行过滤
    
    // 为了简化，这里不做实际的时间过滤，直接返回0
    LOG_DEBUG("删除时间范围内的会话: 删除 %d 个会话", deletedCount);
    return deletedCount;
}

int MemorySessionRepository::getSessionCount()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    int count = static_cast<int>(m_sessions.size());
    LOG_DEBUG("获取会话总数: %d", count);
    return count;
}

float MemorySessionRepository::getTotalEnergy(const QDateTime &startTime, const QDateTime &endTime)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    float totalEnergy = 0.0f;
    
    // 同样，这里做简化处理
    // 在实际实现中，应该基于会话的时间信息进行过滤
    
    for (const auto &sessionPair : m_sessions) {
        const auto &session = sessionPair.second;
        totalEnergy += session->getEnergy();
    }
    
    LOG_DEBUG("获取时间范围内的总能量: %.2f kWh", totalEnergy);
    return totalEnergy;
}

float MemorySessionRepository::getTotalRevenue(const QDateTime &startTime, const QDateTime &endTime)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    float totalRevenue = 0.0f;
    
    // 同样，这里做简化处理
    // 在实际实现中，应该基于会话的时间信息进行过滤
    
    for (const auto &sessionPair : m_sessions) {
        const auto &session = sessionPair.second;
        totalRevenue += session->getChargedAmount();
    }
    
    LOG_DEBUG("获取时间范围内的总收入: %.2f 元", totalRevenue);
    return totalRevenue;
}

bool MemorySessionRepository::initialize()
{
    LOG_INFO("初始化内存会话仓储");
    // 内存仓储不需要复杂的初始化过程
    return true;
}

bool MemorySessionRepository::close()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    m_sessions.clear();
    LOG_INFO("关闭内存会话仓储");
    return true;
}