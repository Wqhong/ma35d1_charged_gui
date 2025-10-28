#include "memorycharginggunrepository.h"
#include "../../domain/models/charginggun.h"

#ifdef USE_LOGMANAGER_MOCK
// 简单的日志宏实现
#define LOG_INFO(format, ...) LogManager::getInstance()->info(format, ##__VA_ARGS__)
#define LOG_DEBUG(format, ...) LogManager::getInstance()->debug(format, ##__VA_ARGS__)
#define LOG_WARNING(format, ...) LogManager::getInstance()->warning(format, ##__VA_ARGS__)
#define LOG_ERROR(format, ...) LogManager::getInstance()->error(format, ##__VA_ARGS__)
#else
#include "infrastructure/logging/logmanager.h"
#endif

#include <stdexcept>

MemoryChargingGunRepository::MemoryChargingGunRepository()
{
    LOG_INFO("创建内存充电枪仓储");
}

MemoryChargingGunRepository::~MemoryChargingGunRepository()
{
    close();
    LOG_INFO("销毁内存充电枪仓储");
}

ChargingGunPtr MemoryChargingGunRepository::getGunById(int gunId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_guns.find(gunId);
    if (it != m_guns.end()) {
        LOG_DEBUG("获取充电枪成功: ID=%d", gunId);
        return it->second;
    }
    
    LOG_WARNING("未找到充电枪: ID=%d", gunId);
    return nullptr;
}

std::vector<ChargingGunPtr> MemoryChargingGunRepository::getAllGuns()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<ChargingGunPtr> result;
    
    for (const auto &gunPair : m_guns) {
        result.push_back(gunPair.second);
    }
    
    LOG_DEBUG("获取所有充电枪: 总数=%zu", result.size());
    return result;
}

bool MemoryChargingGunRepository::saveGun(const ChargingGunPtr &gun)
{
    if (!gun) {
        LOG_ERROR("无法保存充电枪: 无效的充电枪指针");
        return false;
    }
    
    std::lock_guard<std::mutex> lock(m_mutex);
    
    try {
        int gunId = gun->getId();
        m_guns[gunId] = gun;
        LOG_INFO("保存充电枪成功: ID=%d", gunId);
        return true;
    } catch (const std::exception &e) {
        LOG_ERROR("保存充电枪失败: %s", e.what());
        return false;
    }
}

bool MemoryChargingGunRepository::deleteGun(int gunId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    try {
        auto it = m_guns.find(gunId);
        if (it != m_guns.end()) {
            m_guns.erase(it);
            LOG_INFO("删除充电枪成功: ID=%d", gunId);
            return true;
        }
        LOG_WARNING("删除充电枪失败: 未找到ID=%d的充电枪", gunId);
        return false;
    } catch (const std::exception &e) {
        LOG_ERROR("删除充电枪失败: %s", e.what());
        return false;
    }
}

bool MemoryChargingGunRepository::initialize()
{
    try {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        // 清理现有数据
        m_guns.clear();
        
        // 预创建两个充电枪（假设系统有两个充电枪）
        for (int i = 1; i <= 2; ++i) {
            auto gun = std::make_shared<ChargingGun>(i);
            m_guns[i] = gun;
            LOG_DEBUG("初始化创建充电枪: ID=%d", i);
        }
        
        LOG_INFO("内存充电枪仓储初始化成功: 创建了 %zu 个充电枪", m_guns.size());
        return true;
    } catch (const std::exception &e) {
        LOG_ERROR("内存充电枪仓储初始化失败: %s", e.what());
        return false;
    }
}

bool MemoryChargingGunRepository::close()
{
    try {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_guns.clear();
        LOG_INFO("内存充电枪仓储已关闭");
        return true;
    } catch (const std::exception &e) {
        LOG_ERROR("关闭内存充电枪仓储失败: %s", e.what());
        return false;
    }
}