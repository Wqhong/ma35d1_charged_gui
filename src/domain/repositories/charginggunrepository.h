#ifndef CHARGINGGUNREPOSITORY_H
#define CHARGINGGUNREPOSITORY_H

#include "../../domain/models/charginggun.h"
#include <vector>
#include <memory>

// 前向声明
class ChargingGun;

// 智能指针类型定义
typedef std::shared_ptr<ChargingGun> ChargingGunPtr;

/**
 * @brief 充电枪仓储接口
 * 
 * 定义充电枪数据持久化的操作规范，遵循领域驱动设计(DDD)的仓储模式
 */
class ChargingGunRepository {
public:
    virtual ~ChargingGunRepository() = default;
    
    /**
     * @brief 根据ID获取充电枪
     * 
     * @param gunId 充电枪ID
     * @return 充电枪对象，如果不存在返回nullptr
     */
    virtual ChargingGunPtr getGunById(int gunId) = 0;
    
    /**
     * @brief 获取所有充电枪
     * 
     * @return 所有充电枪对象的列表
     */
    virtual std::vector<ChargingGunPtr> getAllGuns() = 0;
    
    /**
     * @brief 保存充电枪
     * 
     * @param gun 充电枪对象
     * @return 是否保存成功
     */
    virtual bool saveGun(const ChargingGunPtr &gun) = 0;
    
    /**
     * @brief 删除充电枪
     * 
     * @param gunId 充电枪ID
     * @return 是否删除成功
     */
    virtual bool deleteGun(int gunId) = 0;
    
    /**
     * @brief 批量保存充电枪
     * 
     * 一次性保存多个充电枪
     * @param guns 充电枪列表
     * @return 是否全部保存成功
     */
    virtual bool saveGuns(const std::vector<ChargingGunPtr> &guns) = 0;
    
    /**
     * @brief 根据状态获取充电枪
     * 
     * 获取处于特定状态的所有充电枪
     * @param state 充电枪状态
     * @return 符合条件的充电枪列表
     */
    virtual std::vector<ChargingGunPtr> getGunsByState(ChargerDataTypes::GunState state) = 0;
    
    /**
     * @brief 批量删除充电枪
     * 
     * 一次性删除多个充电枪
     * @param gunIds 充电枪ID列表
     * @return 删除的充电枪数量
     */
    virtual int deleteGuns(const std::vector<int> &gunIds) = 0;
    
    /**
     * @brief 检查充电枪是否存在
     * 
     * @param gunId 充电枪ID
     * @return 是否存在
     */
    virtual bool exists(int gunId) = 0;
    
    /**
     * @brief 获取充电枪总数
     * 
     * @return 充电枪总数
     */
    virtual size_t getCount() const = 0;
    
    /**
     * @brief 清空所有充电枪数据
     * 
     * @return 是否清空成功
     */
    virtual bool clear() = 0;
    
    /**
     * @brief 初始化仓储
     * 
     * 初始化内部资源并准备数据
     * @return 是否初始化成功
     */
    virtual bool initialize() = 0;
    
    /**
     * @brief 关闭仓储
     * 
     * 清理资源
     * @return 是否关闭成功
     */
    virtual bool close() = 0;
};

#endif // CHARGINGGUNREPOSITORY_H