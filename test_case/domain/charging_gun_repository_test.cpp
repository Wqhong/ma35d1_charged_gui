#include <gtest/gtest.h>
#include "../mocks/mock_charging_gun.h"
#include "../mocks/mock_logger.h"
#include <memory>
#include <mutex>
#include <map>

// 直接在测试中定义仓储接口，避免依赖实际实现
class ChargingGunRepository {
public:
    using ChargingGunPtr = std::shared_ptr<ChargingGun>;
    
    virtual ~ChargingGunRepository() = default;
    
    // 根据ID获取充电枪
    virtual ChargingGunPtr getGunById(int id) = 0;
    
    // 获取所有充电枪
    virtual std::vector<ChargingGunPtr> getAllGuns() = 0;
    
    // 保存充电枪
    virtual bool saveGun(ChargingGunPtr gun) = 0;
    
    // 删除充电枪
    virtual bool deleteGun(int id) = 0;
};

// 内存实现的充电枪仓储
class MemoryChargingGunRepository : public ChargingGunRepository {
public:
    using ChargingGunPtr = std::shared_ptr<ChargingGun>;
    
    MemoryChargingGunRepository() : m_initialized(false) {}
    
    ~MemoryChargingGunRepository() override {
        if (m_initialized) {
            close();
        }
    }
    
    // 初始化仓储，创建一些测试数据
    void initialize() {
        if (m_initialized) {
            return;
        }
        
        std::lock_guard<std::mutex> lock(m_mutex);
        
        // 创建两个充电枪用于测试
        m_guns[1] = std::make_shared<ChargingGun>(1);
        m_guns[2] = std::make_shared<ChargingGun>(2);
        
        m_initialized = true;
        LOG_INFO_STREAM() << "MemoryChargingGunRepository initialized.";
    }
    
    // 关闭仓储
    void close() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_guns.clear();
        m_initialized = false;
        LOG_INFO_STREAM() << "MemoryChargingGunRepository closed.";
    }
    
    // 根据ID获取充电枪
    ChargingGunPtr getGunById(int id) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        auto it = m_guns.find(id);
        if (it != m_guns.end()) {
            return it->second;
        }
        
        LOG_WARNING_STREAM() << "Gun with ID " << id << " not found.";
        return nullptr;
    }
    
    // 获取所有充电枪
    std::vector<ChargingGunPtr> getAllGuns() override {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        std::vector<ChargingGunPtr> result;
        result.reserve(m_guns.size());
        
        for (const auto& pair : m_guns) {
            result.push_back(pair.second);
        }
        
        return result;
    }
    
    // 保存充电枪
    bool saveGun(ChargingGunPtr gun) override {
        if (!gun) {
            LOG_ERROR("Cannot save null gun.");
            return false;
        }
        
        std::lock_guard<std::mutex> lock(m_mutex);
        m_guns[gun->getId()] = gun;
        LOG_INFO_STREAM() << "Saved gun with ID " << gun->getId();
        return true;
    }
    
    // 删除充电枪
    bool deleteGun(int id) override {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        auto it = m_guns.find(id);
        if (it != m_guns.end()) {
            m_guns.erase(it);
            LOG_INFO_STREAM() << "Deleted gun with ID " << id;
            return true;
        }
        
        LOG_WARNING_STREAM() << "Failed to delete gun with ID " << id << " - not found.";
        return false;
    }
    
private:
    std::mutex m_mutex; // 用于线程安全
    std::map<int, ChargingGunPtr> m_guns; // 存储充电枪的容器
    bool m_initialized; // 初始化标志
};

/**
 * @brief 充电枪仓储接口测试
 */
class ChargingGunRepositoryTest : public ::testing::Test {
protected:
    std::shared_ptr<ChargingGunRepository> repository;
    
    void SetUp() override {
        // 使用内存实现进行测试
        repository = std::make_shared<MemoryChargingGunRepository>();
        auto memRepo = std::dynamic_pointer_cast<MemoryChargingGunRepository>(repository);
        if (memRepo) {
            memRepo->initialize();
        }
    }
    
    void TearDown() override {
        auto memRepo = std::dynamic_pointer_cast<MemoryChargingGunRepository>(repository);
        if (memRepo) {
            memRepo->close();
        }
        repository.reset();
    }
};

/**
 * @brief 测试获取现有充电枪
 */
TEST_F(ChargingGunRepositoryTest, GetExistingGun) {
    // 获取ID为1的充电枪
    auto gun = repository->getGunById(1);
    
    // 验证充电枪不为空且ID正确
    EXPECT_TRUE(gun != nullptr);
    EXPECT_EQ(gun->getId(), 1);
}

/**
 * @brief 测试获取不存在的充电枪
 */
TEST_F(ChargingGunRepositoryTest, GetNonExistingGun) {
    // 获取不存在的充电枪
    auto gun = repository->getGunById(999);
    
    // 验证返回空指针
    EXPECT_TRUE(gun == nullptr);
}

/**
 * @brief 测试获取所有充电枪
 */
TEST_F(ChargingGunRepositoryTest, GetAllGuns) {
    // 获取所有充电枪
    auto allGuns = repository->getAllGuns();
    
    // 验证至少有一个充电枪
    EXPECT_FALSE(allGuns.empty());
    
    // 检查返回的充电枪ID是否在合理范围内
    for (const auto& gun : allGuns) {
        EXPECT_TRUE(gun != nullptr);
        EXPECT_TRUE(gun->getId() > 0);
    }
}

/**
 * @brief 测试保存充电枪
 */
TEST_F(ChargingGunRepositoryTest, SaveGun) {
    // 创建新的充电枪
    auto newGun = std::make_shared<ChargingGun>(3);
    
    // 保存充电枪
    bool saveResult = repository->saveGun(newGun);
    
    // 验证保存成功
    EXPECT_TRUE(saveResult);
    
    // 验证能够获取保存的充电枪
    auto retrievedGun = repository->getGunById(3);
    EXPECT_TRUE(retrievedGun != nullptr);
    EXPECT_EQ(retrievedGun->getId(), 3);
}

/**
 * @brief 测试保存空充电枪
 */
TEST_F(ChargingGunRepositoryTest, SaveNullGun) {
    // 尝试保存空指针
    bool saveResult = repository->saveGun(nullptr);
    
    // 验证保存失败
    EXPECT_FALSE(saveResult);
}

/**
 * @brief 测试删除现有充电枪
 */
TEST_F(ChargingGunRepositoryTest, DeleteExistingGun) {
    // 删除ID为1的充电枪
    bool deleteResult = repository->deleteGun(1);
    
    // 验证删除成功
    EXPECT_TRUE(deleteResult);
    
    // 验证充电枪已不存在
    auto deletedGun = repository->getGunById(1);
    EXPECT_TRUE(deletedGun == nullptr);
}

/**
 * @brief 测试删除不存在的充电枪
 */
TEST_F(ChargingGunRepositoryTest, DeleteNonExistingGun) {
    // 尝试删除不存在的充电枪
    bool deleteResult = repository->deleteGun(999);
    
    // 验证删除失败
    EXPECT_FALSE(deleteResult);
}

/**
 * @brief 测试更新现有充电枪
 */
TEST_F(ChargingGunRepositoryTest, UpdateExistingGun) {
    // 获取现有充电枪
    auto gun = repository->getGunById(1);
    ASSERT_TRUE(gun != nullptr);
    
    // 记录原始状态
    auto originalState = gun->getState();
    
    // 更新状态
    gun->setState(ChargerDataTypes::GunState::CONNECTED);
    
    // 保存更新
    bool saveResult = repository->saveGun(gun);
    EXPECT_TRUE(saveResult);
    
    // 重新获取并验证状态已更新
    auto updatedGun = repository->getGunById(1);
    EXPECT_TRUE(updatedGun != nullptr);
    EXPECT_EQ(updatedGun->getState(), ChargerDataTypes::GunState::CONNECTED);
    EXPECT_NE(updatedGun->getState(), originalState);
}

/**
 * @brief 测试批量操作
 */
TEST_F(ChargingGunRepositoryTest, BatchOperations) {
    // 初始状态下获取所有充电枪
    auto initialGuns = repository->getAllGuns();
    size_t initialCount = initialGuns.size();
    
    // 创建并保存多个新充电枪
    for (int i = 10; i < 15; ++i) {
        auto newGun = std::make_shared<ChargingGun>(i);
        EXPECT_TRUE(repository->saveGun(newGun));
    }
    
    // 验证数量增加
    auto afterSaveGuns = repository->getAllGuns();
    EXPECT_EQ(afterSaveGuns.size(), initialCount + 5);
    
    // 删除部分充电枪
    int deleteCount = 0;
    for (int i = 10; i < 13; ++i) {
        if (repository->deleteGun(i)) {
            deleteCount++;
        }
    }
    
    // 验证数量减少
    auto afterDeleteGuns = repository->getAllGuns();
    EXPECT_EQ(afterDeleteGuns.size(), initialCount + 5 - deleteCount);
}