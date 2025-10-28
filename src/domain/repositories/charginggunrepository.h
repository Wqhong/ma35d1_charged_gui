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
};

#endif // CHARGINGGUNREPOSITORY_H