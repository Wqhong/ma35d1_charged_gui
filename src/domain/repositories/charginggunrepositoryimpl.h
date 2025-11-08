#ifndef CHARGINGGUNREPOSITORYIMPL_H
#define CHARGINGGUNREPOSITORYIMPL_H

#include "./charginggunrepository.h"
#include "./memorycharginggunrepository.h"
#include <mutex>
#include <memory>
#ifdef USE_LOGMANAGER_MOCK
#include "../../test_case/mocks/logmanager_mock.h"
#else
#include "../../infrastructure/logging/logmanager.h"
#endif

/**
 * @brief 充电枪仓储标准实现
 * 
 * 作为ChargingGunRepository接口的标准实现，集成了内存仓储的功能，并可以扩展为持久化存储
 */
class ChargingGunRepositoryImpl : public ChargingGunRepository {
public:
    /**
     * @brief 构造函数
     */
    ChargingGunRepositoryImpl();
    
    /**
     * @brief 析构函数
     */
    ~ChargingGunRepositoryImpl() override;
    
    /**
     * @brief 根据ID获取充电枪
     * 
     * @param gunId 充电枪ID
     * @return 充电枪对象，如果不存在返回nullptr
     */
    ChargingGunPtr getGunById(int gunId) override;
    
    /**
     * @brief 获取所有充电枪
     * 
     * @return 所有充电枪对象的列表
     */
    std::vector<ChargingGunPtr> getAllGuns() override;
    
    /**
     * @brief 保存充电枪
     * 
     * @param gun 充电枪对象
     * @return 是否保存成功
     */
    bool saveGun(const ChargingGunPtr &gun) override;
    
    /**
     * @brief 删除充电枪
     * 
     * @param gunId 充电枪ID
     * @return 是否删除成功
     */
    bool deleteGun(int gunId) override;
    
    /**
     * @brief 初始化仓储
     * 
     * 初始化内部的内存仓储并准备数据
     * @return 是否初始化成功
     */
    bool initialize() override;
    
    /**
     * @brief 关闭仓储
     * 
     * 清理资源
     * @return 是否关闭成功
     */
    bool close() override;
    
    /**
     * @brief 批量保存充电枪
     * 
     * 一次性保存多个充电枪
     * @param guns 充电枪列表
     * @return 是否全部保存成功
     */
    bool saveGuns(const std::vector<ChargingGunPtr> &guns) override;
    
    /**
     * @brief 根据状态获取充电枪
     * 
     * 获取处于特定状态的所有充电枪
     * @param state 充电枪状态
     * @return 符合条件的充电枪列表
     */
    std::vector<ChargingGunPtr> getGunsByState(ChargerDataTypes::GunState state) override;
    
    /**
     * @brief 批量删除充电枪
     * 
     * 一次性删除多个充电枪
     * @param gunIds 充电枪ID列表
     * @return 删除的充电枪数量
     */
    int deleteGuns(const std::vector<int> &gunIds) override;
    
    /**
     * @brief 检查充电枪是否存在
     * 
     * @param gunId 充电枪ID
     * @return 是否存在
     */
    bool exists(int gunId) override;
    
    /**
     * @brief 获取充电枪总数
     * 
     * @return 充电枪总数
     */
    size_t getCount() const override;
    
    /**
     * @brief 清空所有充电枪数据
     * 
     * @return 是否清空成功
     */
    bool clear() override;
    
    /**
     * @brief 刷新数据（从持久化存储重新加载，如果有的话）
     * 
     * @return 是否刷新成功
     */
    bool refresh();
    
    /**
     * @brief 持久化数据（将内存中的数据保存到持久化存储，如果有的话）
     * 
     * @return 是否持久化成功
     */
    bool persist();

private:
    std::shared_ptr<MemoryChargingGunRepository> m_memoryRepository; // 内部使用的内存仓储
    mutable std::mutex m_mutex;                                    // 用于线程安全的互斥锁
    bool m_isInitialized;                                          // 是否已初始化
};

#endif // CHARGINGGUNREPOSITORYIMPL_H