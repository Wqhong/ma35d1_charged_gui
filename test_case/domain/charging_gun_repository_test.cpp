#include <gtest/gtest.h>
#include "../../src/domain/repositories/charginggunrepositoryimpl.h"
#include "../../src/domain/models/charginggun.h"
#include "../../api/interfacedefinitions.h"
#include "../../api/appstates.h"

class ChargingGunRepositoryTest : public ::testing::Test {
protected:
    std::shared_ptr<ChargingGunRepositoryImpl> repository;

    void SetUp() override {
        repository = std::make_shared<ChargingGunRepositoryImpl>();
        ASSERT_TRUE(repository->initialize()) << "Repository initialization failed";
    }

    void TearDown() override {
        repository->close();
    }
};

// 测试初始化
TEST_F(ChargingGunRepositoryTest, InitializeTest) {
    EXPECT_TRUE(repository->getCount() > 0) << "Repository should have guns after initialization";
}

// 测试获取充电枪
TEST_F(ChargingGunRepositoryTest, GetGunByIdTest) {
    // 测试获取有效ID的充电枪
    auto gun = repository->getGunById(1);
    EXPECT_TRUE(gun != nullptr) << "Should be able to get gun with ID 1";
    if (gun) {
        EXPECT_EQ(gun->getId(), 1) << "Gun ID should be 1";
    }

    // 测试获取无效ID的充电枪
    gun = repository->getGunById(999);
    EXPECT_TRUE(gun == nullptr) << "Should return nullptr for non-existent gun ID";
}

// 测试获取所有充电枪
TEST_F(ChargingGunRepositoryTest, GetAllGunsTest) {
    auto allGuns = repository->getAllGuns();
    EXPECT_TRUE(allGuns.size() >= 2) << "Repository should have at least 2 guns";
    EXPECT_EQ(allGuns.size(), repository->getCount()) << "getAllGuns() should return same count as getCount()";
}

// 测试保存充电枪
TEST_F(ChargingGunRepositoryTest, SaveGunTest) {
    // 创建新的充电枪
    auto newGun = std::make_shared<ChargingGun>(10);
    newGun->setState(ChargerDataTypes::GunState::DISCONNECTED);
    newGun->setAppState(AppState::Standby);

    // 保存充电枪
    bool saved = repository->saveGun(newGun);
    EXPECT_TRUE(saved) << "Should be able to save a new gun";

    // 验证保存成功
    auto retrievedGun = repository->getGunById(10);
    EXPECT_TRUE(retrievedGun != nullptr) << "Should be able to retrieve the saved gun";
    if (retrievedGun) {
        EXPECT_EQ(retrievedGun->getState(), ChargerDataTypes::GunState::DISCONNECTED) << "Gun state should be preserved";
        EXPECT_EQ(retrievedGun->getAppState(), AppState::Standby) << "Gun app state should be preserved";
    }

    // 更新充电枪
    retrievedGun->setState(ChargerDataTypes::GunState::CONNECTED);
    saved = repository->saveGun(retrievedGun);
    EXPECT_TRUE(saved) << "Should be able to update an existing gun";

    // 验证更新成功
    auto updatedGun = repository->getGunById(10);
    EXPECT_TRUE(updatedGun != nullptr) << "Should be able to retrieve the updated gun";
    if (updatedGun) {
        EXPECT_EQ(updatedGun->getState(), ChargerDataTypes::GunState::CONNECTED) << "Gun state should be updated";
    }
}

// 测试删除充电枪
TEST_F(ChargingGunRepositoryTest, DeleteGunTest) {
    // 创建并保存一个新的充电枪用于删除测试
    auto newGun = std::make_shared<ChargingGun>(20);
    repository->saveGun(newGun);

    // 验证保存成功
    EXPECT_TRUE(repository->exists(20)) << "New gun should exist before deletion";

    // 删除充电枪
    bool deleted = repository->deleteGun(20);
    EXPECT_TRUE(deleted) << "Should be able to delete the gun";

    // 验证删除成功
    EXPECT_FALSE(repository->exists(20)) << "Gun should not exist after deletion";
    EXPECT_TRUE(repository->getGunById(20) == nullptr) << "getGunById should return nullptr after deletion";

    // 尝试删除不存在的充电枪
    deleted = repository->deleteGun(999);
    EXPECT_FALSE(deleted) << "Deleting non-existent gun should fail";
}

// 测试批量保存充电枪
TEST_F(ChargingGunRepositoryTest, SaveGunsTest) {
    std::vector<ChargingGunPtr> newGuns;
    newGuns.push_back(std::make_shared<ChargingGun>(30));
    newGuns.push_back(std::make_shared<ChargingGun>(31));
    newGuns.push_back(std::make_shared<ChargingGun>(32));

    // 批量保存
    bool saved = repository->saveGuns(newGuns);
    EXPECT_TRUE(saved) << "Should be able to save multiple guns";

    // 验证保存成功
    for (int i = 30; i <= 32; ++i) {
        EXPECT_TRUE(repository->exists(i)) << "Gun " << i << " should exist after batch save";
    }
}

// 测试根据状态获取充电枪
TEST_F(ChargingGunRepositoryTest, GetGunsByStateTest) {
    // 修改一些充电枪的状态以便测试
    auto gun1 = std::make_shared<ChargingGun>(40);
    gun1->setState(ChargerDataTypes::GunState::CONNECTED);
    repository->saveGun(gun1);

    auto gun2 = std::make_shared<ChargingGun>(41);
    gun2->setState(ChargerDataTypes::GunState::CONNECTED);
    repository->saveGun(gun2);

    // 根据状态获取充电枪
    auto connectedGuns = repository->getGunsByState(ChargerDataTypes::GunState::CONNECTED);
    bool foundGuns = false;
    for (const auto &gun : connectedGuns) {
        if (gun && (gun->getId() == 40 || gun->getId() == 41)) {
            foundGuns = true;
            break;
        }
    }
    EXPECT_TRUE(foundGuns) << "Should find guns with CONNECTED state";

    // 获取不存在的状态
    auto offlineGuns = repository->getGunsByState(ChargerDataTypes::GunState::OFFLINE);
    // 这里不期望是空的，因为初始化时可能就有处于OFFLINE状态的枪
}

// 测试批量删除充电枪
TEST_F(ChargingGunRepositoryTest, DeleteGunsTest) {
    // 创建并保存几个新的充电枪用于删除测试
    std::vector<ChargingGunPtr> gunsToDelete;
    gunsToDelete.push_back(std::make_shared<ChargingGun>(50));
    gunsToDelete.push_back(std::make_shared<ChargingGun>(51));
    gunsToDelete.push_back(std::make_shared<ChargingGun>(52));
    repository->saveGuns(gunsToDelete);

    // 准备删除ID列表
    std::vector<int> gunIds = {50, 51, 52, 999}; // 包含一个不存在的ID

    // 批量删除
    int deletedCount = repository->deleteGuns(gunIds);
    EXPECT_EQ(deletedCount, 3) << "Should delete 3 guns (one ID is invalid)";

    // 验证删除成功
    for (int i = 50; i <= 52; ++i) {
        EXPECT_FALSE(repository->exists(i)) << "Gun " << i << " should not exist after batch deletion";
    }
}

// 测试检查充电枪是否存在
TEST_F(ChargingGunRepositoryTest, ExistsTest) {
    // 检查存在的充电枪
    EXPECT_TRUE(repository->exists(1)) << "Gun with ID 1 should exist";

    // 检查不存在的充电枪
    EXPECT_FALSE(repository->exists(999)) << "Gun with ID 999 should not exist";

    // 创建一个新充电枪后检查
    auto newGun = std::make_shared<ChargingGun>(60);
    repository->saveGun(newGun);
    EXPECT_TRUE(repository->exists(60)) << "Newly created gun should exist";

    // 删除后再检查
    repository->deleteGun(60);
    EXPECT_FALSE(repository->exists(60)) << "Deleted gun should not exist";
}

// 测试清空所有充电枪
TEST_F(ChargingGunRepositoryTest, ClearTest) {
    size_t initialCount = repository->getCount();
    EXPECT_TRUE(initialCount > 0) << "Repository should have guns before clear";

    // 清空所有充电枪
    bool cleared = repository->clear();
    EXPECT_TRUE(cleared) << "Should be able to clear all guns";

    // 验证清空成功
    EXPECT_EQ(repository->getCount(), 0) << "Repository should be empty after clear";
    EXPECT_TRUE(repository->getAllGuns().empty()) << "getAllGuns() should return empty vector after clear";
}

// 测试刷新数据
TEST_F(ChargingGunRepositoryTest, RefreshTest) {
    // 先清空数据
    repository->clear();
    EXPECT_EQ(repository->getCount(), 0) << "Repository should be empty before refresh";

    // 刷新数据
    bool refreshed = repository->refresh();
    EXPECT_TRUE(refreshed) << "Should be able to refresh data";

    // 验证刷新成功
    EXPECT_TRUE(repository->getCount() > 0) << "Repository should have guns after refresh";
}

// 测试持久化数据
TEST_F(ChargingGunRepositoryTest, PersistTest) {
    // 测试持久化方法（当前版本只记录日志）
    bool persisted = repository->persist();
    EXPECT_TRUE(persisted) << "Persist method should return true";
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}