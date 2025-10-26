#include <gtest/gtest.h>
// 引用根目录api中的定义，避免重复定义
#include "../../api/interfacedefinitions.h"
#include "../../api/appstates.h"
#include "charginggun.h"
#include <memory>

// 测试ChargingGun类的基本功能
class ChargingGunTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 创建测试对象
        gunId = 1;
        chargingGun = std::make_shared<ChargingGun>(gunId);
    }

    void TearDown() override {
        // 清理资源
        chargingGun.reset();
    }

    int gunId;
    std::shared_ptr<ChargingGun> chargingGun;
};

// 测试构造函数是否正确初始化
TEST_F(ChargingGunTest, ConstructorInitializesCorrectly) {
    EXPECT_EQ(chargingGun->getId(), gunId);
    EXPECT_EQ(chargingGun->getState(), ChargerDataTypes::GunState::OFFLINE);
    EXPECT_EQ(chargingGun->getAppState(), AppState::Maintenance);
}

// 测试getId()方法是否正确返回ID
TEST_F(ChargingGunTest, GetIdReturnsCorrectId) {
    EXPECT_EQ(chargingGun->getId(), gunId);
    
    // 测试不同ID的情况
    auto anotherGun = std::make_shared<ChargingGun>(2);
    EXPECT_EQ(anotherGun->getId(), 2);
}

// 测试setState()和getState()方法是否正确工作
TEST_F(ChargingGunTest, StateCanBeSetAndRetrieved) {
    // 测试离线状态
    chargingGun->setState(ChargerDataTypes::GunState::OFFLINE);
    EXPECT_EQ(chargingGun->getState(), ChargerDataTypes::GunState::OFFLINE);
    
    // 测试断开连接状态
    chargingGun->setState(ChargerDataTypes::GunState::DISCONNECTED);
    EXPECT_EQ(chargingGun->getState(), ChargerDataTypes::GunState::DISCONNECTED);
    
    // 测试连接状态
    chargingGun->setState(ChargerDataTypes::GunState::CONNECTED);
    EXPECT_EQ(chargingGun->getState(), ChargerDataTypes::GunState::CONNECTED);
    
    // 测试充电状态
    chargingGun->setState(ChargerDataTypes::GunState::CHARGING);
    EXPECT_EQ(chargingGun->getState(), ChargerDataTypes::GunState::CHARGING);
    
    // 测试充电完成状态
    chargingGun->setState(ChargerDataTypes::GunState::CHARGED);
    EXPECT_EQ(chargingGun->getState(), ChargerDataTypes::GunState::CHARGED);
    
    // 测试未归还状态
    chargingGun->setState(ChargerDataTypes::GunState::UNRETURNED);
    EXPECT_EQ(chargingGun->getState(), ChargerDataTypes::GunState::UNRETURNED);
}

// 测试isAvailable方法是否正确工作
TEST_F(ChargingGunTest, IsAvailableReturnsCorrectValue) {
    // 设置不同状态并验证isAvailable的返回值
    chargingGun->setState(ChargerDataTypes::GunState::OFFLINE);
    EXPECT_TRUE(chargingGun->isAvailable());
    
    chargingGun->setState(ChargerDataTypes::GunState::DISCONNECTED);
    EXPECT_TRUE(chargingGun->isAvailable());
    
    chargingGun->setState(ChargerDataTypes::GunState::CONNECTED);
    EXPECT_FALSE(chargingGun->isAvailable());
    
    chargingGun->setState(ChargerDataTypes::GunState::CHARGING);
    EXPECT_FALSE(chargingGun->isAvailable());
    
    chargingGun->setState(ChargerDataTypes::GunState::CHARGED);
    EXPECT_TRUE(chargingGun->isAvailable());
    
    chargingGun->setState(ChargerDataTypes::GunState::UNRETURNED);
    EXPECT_FALSE(chargingGun->isAvailable());
}

// 测试应用状态管理
TEST_F(ChargingGunTest, AppStateCanBeSetAndRetrieved) {
    // 测试待机状态
    chargingGun->setAppState(AppState::Standby);
    EXPECT_EQ(chargingGun->getAppState(), AppState::Standby);
    
    // 测试维护状态
    chargingGun->setAppState(AppState::Maintenance);
    EXPECT_EQ(chargingGun->getAppState(), AppState::Maintenance);
    
    // 测试充电状态
    chargingGun->setAppState(AppState::Charging);
    EXPECT_EQ(chargingGun->getAppState(), AppState::Charging);
    
    // 测试充电完成状态
    chargingGun->setAppState(AppState::Charged);
    EXPECT_EQ(chargingGun->getAppState(), AppState::Charged);
    
    // Error状态已移至InternalAppState命名空间，此处不再测试
}

// 测试多个充电枪实例的独立状态管理
TEST_F(ChargingGunTest, MultipleGunsMaintainIndependentStates) {
    auto gun1 = std::make_shared<ChargingGun>(1);
    auto gun2 = std::make_shared<ChargingGun>(2);
    
    // 设置不同的状态
    gun1->setState(ChargerDataTypes::GunState::CHARGING);
    gun2->setState(ChargerDataTypes::GunState::DISCONNECTED);
    
    // 验证状态是独立的
    EXPECT_EQ(gun1->getState(), ChargerDataTypes::GunState::CHARGING);
    EXPECT_EQ(gun2->getState(), ChargerDataTypes::GunState::DISCONNECTED);
    EXPECT_NE(gun1->getState(), gun2->getState());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}