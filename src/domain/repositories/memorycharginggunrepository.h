#ifndef MEMORYCHARGINGGUNREPOSITORY_H
#define MEMORYCHARGINGGUNREPOSITORY_H

#include "./charginggunrepository.h"
#include "../../domain/models/charginggun.h"
#include <mutex>
#include <map>
#include <vector>
#include <memory>
#include <string>
#ifdef USE_LOGMANAGER_MOCK
#include "../../test_case/mocks/logmanager_mock.h"
#else
#include "../../infrastructure/logging/logmanager.h"
#endif

/**
 * @brief 内存充电枪仓储实现
 * 
 * 使用内存中的数据结构实现充电枪仓储接口，适用于开发和测试阶段
 */
class MemoryChargingGunRepository : public ChargingGunRepository {
public:
    MemoryChargingGunRepository();
    ~MemoryChargingGunRepository() override;
    
    ChargingGunPtr getGunById(int gunId) override;
    std::vector<ChargingGunPtr> getAllGuns() override;
    bool saveGun(const ChargingGunPtr &gun) override;
    bool deleteGun(int gunId) override;
    
    /**
     * @brief 初始化仓储
     * 
     * 预创建一些默认的充电枪实例
     * @return 是否初始化成功
     */
    bool initialize();
    
    /**
     * @brief 关闭仓储
     * 
     * 清理资源
     * @return 是否关闭成功
     */
    bool close();
    
private:
    std::map<int, ChargingGunPtr> m_guns; // 存储所有充电枪
    mutable std::mutex m_mutex;           // 用于线程安全的互斥锁
};

#endif // MEMORYCHARGINGGUNREPOSITORY_H