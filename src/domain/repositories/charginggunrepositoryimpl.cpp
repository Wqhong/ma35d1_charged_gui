#include "charginggunrepositoryimpl.h"

#ifdef USE_LOGMANAGER_MOCK
// 简单的日志宏实现
#define LOG_INFO(format, ...) LogManager::getInstance()->info(format, ##__VA_ARGS__)
#define LOG_DEBUG(format, ...) LogManager::getInstance()->debug(format, ##__VA_ARGS__)
#define LOG_WARNING(format, ...) LogManager::getInstance()->warning(format, ##__VA_ARGS__)
#define LOG_ERROR(format, ...) LogManager::getInstance()->error(format, ##__VA_ARGS__)
#else
#include "infrastructure/logging/logmanager.h"
#endif

#include <algorithm>

ChargingGunRepositoryImpl::ChargingGunRepositoryImpl() 
    : m_memoryRepository(std::make_shared<MemoryChargingGunRepository>()),
      m_isInitialized(false)
{
    LOG_INFO("创建充电枪仓储标准实现");
}

ChargingGunRepositoryImpl::~ChargingGunRepositoryImpl()
{
    close();
    LOG_INFO("销毁充电枪仓储标准实现");
}

bool ChargingGunRepositoryImpl::initialize()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_isInitialized) {
        LOG_WARNING("充电枪仓储已经初始化过了");
        return true;
    }
    
    try {
        if (m_memoryRepository) {
            bool success = m_memoryRepository->initialize();
            m_isInitialized = success;
            LOG_INFO("充电枪仓储标准实现初始化%s: 创建了 %zu 个充电枪", 
                    success ? "成功" : "失败", 
                    m_memoryRepository->getAllGuns().size());
            return success;
        }
        LOG_ERROR("内部内存仓储未初始化");
        return false;
    } catch (const std::exception &e) {
        LOG_ERROR("充电枪仓储初始化失败: %s", e.what());
        return false;
    }
}

bool ChargingGunRepositoryImpl::close()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized) {
        return true;
    }
    
    try {
        if (m_memoryRepository) {
            bool success = m_memoryRepository->close();
            m_isInitialized = false;
            LOG_INFO("充电枪仓储标准实现关闭%s", success ? "成功" : "失败");
            return success;
        }
        return false;
    } catch (const std::exception &e) {
        LOG_ERROR("充电枪仓储关闭失败: %s", e.what());
        return false;
    }
}

ChargingGunPtr ChargingGunRepositoryImpl::getGunById(int gunId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_memoryRepository) {
        LOG_ERROR("仓储未初始化或内部仓储无效");
        return nullptr;
    }
    
    return m_memoryRepository->getGunById(gunId);
}

std::vector<ChargingGunPtr> ChargingGunRepositoryImpl::getAllGuns()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_memoryRepository) {
        LOG_ERROR("仓储未初始化或内部仓储无效");
        return {};
    }
    
    return m_memoryRepository->getAllGuns();
}

bool ChargingGunRepositoryImpl::saveGun(const ChargingGunPtr &gun)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_memoryRepository) {
        LOG_ERROR("仓储未初始化或内部仓储无效");
        return false;
    }
    
    bool success = m_memoryRepository->saveGun(gun);
    if (success) {
        // 这里可以添加持久化逻辑，如果需要的话
        // persist();
    }
    return success;
}

bool ChargingGunRepositoryImpl::deleteGun(int gunId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_memoryRepository) {
        LOG_ERROR("仓储未初始化或内部仓储无效");
        return false;
    }
    
    bool success = m_memoryRepository->deleteGun(gunId);
    if (success) {
        // 这里可以添加持久化逻辑，如果需要的话
        // persist();
    }
    return success;
}

bool ChargingGunRepositoryImpl::saveGuns(const std::vector<ChargingGunPtr> &guns)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_memoryRepository) {
        LOG_ERROR("仓储未初始化或内部仓储无效");
        return false;
    }
    
    bool allSuccess = true;
    for (const auto &gun : guns) {
        if (!m_memoryRepository->saveGun(gun)) {
            allSuccess = false;
        }
    }
    
    if (allSuccess) {
        // 这里可以添加批量持久化逻辑，如果需要的话
        // persist();
    }
    
    LOG_INFO("批量保存充电枪完成: 总数=%zu, 结果=%s", guns.size(), allSuccess ? "成功" : "部分失败");
    return allSuccess;
}

std::vector<ChargingGunPtr> ChargingGunRepositoryImpl::getGunsByState(ChargerDataTypes::GunState state)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_memoryRepository) {
        LOG_ERROR("仓储未初始化或内部仓储无效");
        return {};
    }
    
    std::vector<ChargingGunPtr> result;
    auto allGuns = m_memoryRepository->getAllGuns();
    
    std::copy_if(allGuns.begin(), allGuns.end(), std::back_inserter(result),
                [state](const ChargingGunPtr &gun) {
                    return gun && gun->getState() == state;
                });
    
    LOG_DEBUG("根据状态获取充电枪: 状态=%d, 找到=%zu个", static_cast<int>(state), result.size());
    return result;
}

int ChargingGunRepositoryImpl::deleteGuns(const std::vector<int> &gunIds)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_memoryRepository) {
        LOG_ERROR("仓储未初始化或内部仓储无效");
        return 0;
    }
    
    int deletedCount = 0;
    for (int gunId : gunIds) {
        if (m_memoryRepository->deleteGun(gunId)) {
            deletedCount++;
        }
    }
    
    if (deletedCount > 0) {
        // 这里可以添加持久化逻辑，如果需要的话
        // persist();
    }
    
    LOG_INFO("批量删除充电枪完成: 总请求=%zu, 成功删除=%d个", gunIds.size(), deletedCount);
    return deletedCount;
}

bool ChargingGunRepositoryImpl::exists(int gunId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_memoryRepository) {
        LOG_ERROR("仓储未初始化或内部仓储无效");
        return false;
    }
    
    return m_memoryRepository->getGunById(gunId) != nullptr;
}

size_t ChargingGunRepositoryImpl::getCount() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_memoryRepository) {
        LOG_ERROR("仓储未初始化或内部仓储无效");
        return 0;
    }
    
    return m_memoryRepository->getAllGuns().size();
}

bool ChargingGunRepositoryImpl::clear()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_memoryRepository) {
        LOG_ERROR("仓储未初始化或内部仓储无效");
        return false;
    }
    
    try {
        // 清空所有充电枪
        auto allGuns = m_memoryRepository->getAllGuns();
        std::vector<int> gunIds;
        for (const auto &gun : allGuns) {
            if (gun) {
                gunIds.push_back(gun->getId());
            }
        }
        
        deleteGuns(gunIds);
        LOG_INFO("清空所有充电枪数据完成");
        return true;
    } catch (const std::exception &e) {
        LOG_ERROR("清空充电枪数据失败: %s", e.what());
        return false;
    }
}

bool ChargingGunRepositoryImpl::refresh()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized || !m_memoryRepository) {
        LOG_ERROR("仓储未初始化或内部仓储无效");
        return false;
    }
    
    try {
        // 当前版本只使用内存仓储，所以refresh只需要重新初始化
        close();
        bool success = initialize();
        LOG_INFO("刷新充电枪数据%s", success ? "成功" : "失败");
        return success;
    } catch (const std::exception &e) {
        LOG_ERROR("刷新充电枪数据失败: %s", e.what());
        return false;
    }
}

bool ChargingGunRepositoryImpl::persist()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (!m_isInitialized) {
        LOG_ERROR("仓储未初始化");
        return false;
    }
    
    try {
        // 当前版本只使用内存仓储，没有持久化存储
        // 这里可以扩展为保存到文件、数据库等
        LOG_DEBUG("持久化充电枪数据（当前版本仅记录日志）");
        return true;
    } catch (const std::exception &e) {
        LOG_ERROR("持久化充电枪数据失败: %s", e.what());
        return false;
    }
}