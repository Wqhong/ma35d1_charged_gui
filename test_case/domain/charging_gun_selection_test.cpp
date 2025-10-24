#include <gtest/gtest.h>
#include <memory>
#include <string>

// 简单的模拟类，不依赖Qt
class SimpleMainWindow {
public:
    SimpleMainWindow() : currentGunId(1), setCurrentGunIdCalled(false), lastSetGunId(-1) {}
    
    void setCurrentGunId(int gunId) {
        setCurrentGunIdCalled = true;
        lastSetGunId = gunId;
        currentGunId = gunId;
    }
    
    int getCurrentGunId() const {
        return currentGunId;
    }
    
    void updateGunStatus(int gunId, const std::string& status) {
        lastUpdatedGunId = gunId;
        lastUpdatedStatus = status;
    }
    
    // 用于测试的数据
    int currentGunId;
    bool setCurrentGunIdCalled;
    int lastSetGunId;
    int lastUpdatedGunId = -1;
    std::string lastUpdatedStatus;
};

// 模拟的业务数据结构
struct BusinessData {
    int gunId;
    double voltage;
    double current;
    double capacity;
    double remainingCapacityPercent;
    std::string gunState;
};

// 模拟的事件结构
struct StateChangedEvent {
    int state; // 0=Maintenance, 1=Standby, 2=Starting, 3=Charging, 4=Charged
    BusinessData data;
};

// 简化版的UI状态管理器，只实现测试需要的功能
class SimpleUIStateManager {
public:
    SimpleUIStateManager() : mainWindow(nullptr), currentState(0) {
        gunStates[0] = 0; // 充电枪1默认状态
        gunStates[1] = 0; // 充电枪2默认状态
    }
    
    void setMainWindow(SimpleMainWindow* window) {
        mainWindow = window;
        if (mainWindow) {
            mainWindow->setCurrentGunId(1); // 默认显示充电枪1
        }
    }
    
    void updateUIData(const BusinessData& data) {
        // 验证充电枪ID
        if (data.gunId < 1 || data.gunId > 2) {
            return;
        }
        
        // 获取当前用户选择的充电枪
        int currentSelectedGun = mainWindow ? mainWindow->getCurrentGunId() : 1;
        
        // 对于非当前选择的充电枪，只更新状态信息而不切换UI显示
        if (data.gunId != currentSelectedGun) {
            if (mainWindow) {
                mainWindow->updateGunStatus(data.gunId, data.gunState);
            }
            return;
        }
        
        // 更新当前选择的充电枪的数据（在真实实现中会更新UI组件）
        // 这里简化处理，只记录日志或状态
    }
    
    void handleStateChangedEvent(const StateChangedEvent& event) {
        // 验证充电枪ID
        if (event.data.gunId < 1 || event.data.gunId > 2) {
            return;
        }
        
        // 始终更新充电枪的状态数据
        gunStates[event.data.gunId - 1] = event.state;
        
        // 检查当前用户选择的充电枪
        int currentSelectedGun = mainWindow ? mainWindow->getCurrentGunId() : 1;
        
        if (event.data.gunId == currentSelectedGun) {
            // 对于当前选择的充电枪，可以更新UI状态
            // 但不应该调用setCurrentGunId切换充电枪
        } else {
            // 对于非当前选择的充电枪，只更新数据但不切换UI显示
            if (mainWindow) {
                mainWindow->updateGunStatus(event.data.gunId, event.data.gunState);
            }
        }
    }
    
private:
    SimpleMainWindow* mainWindow;
    int currentState;
    int gunStates[2]; // 存储两个充电枪的状态
};

class ChargingGunSelectionTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 创建测试对象
        uiStateManager = std::make_unique<SimpleUIStateManager>();
        mainWindow = std::make_unique<SimpleMainWindow>();
        
        // 设置主窗口
        uiStateManager->setMainWindow(mainWindow.get());
    }
    
    std::unique_ptr<SimpleUIStateManager> uiStateManager;
    std::unique_ptr<SimpleMainWindow> mainWindow;
};

// 测试用例1：当更新非当前选择的充电枪数据时，不应该切换充电枪
TEST_F(ChargingGunSelectionTest, ShouldNotSwitchGunWhenUpdatingChargingData) {
    // 模拟当前选择充电枪B（ID=2）
    mainWindow->setCurrentGunId(2);
    mainWindow->setCurrentGunIdCalled = false; // 重置标记
    
    // 准备充电枪A的数据更新
    BusinessData data;
    data.gunId = 1;  // 充电枪A
    data.voltage = 220.0;
    data.current = 10.0;
    data.capacity = 50.0;
    data.remainingCapacityPercent = 80.0;
    data.gunState = "充电中";
    
    // 调用要测试的方法
    uiStateManager->updateUIData(data);
    
    // 验证当前充电枪仍然是B
    EXPECT_EQ(mainWindow->getCurrentGunId(), 2);
    // 验证没有调用setCurrentGunId
    EXPECT_FALSE(mainWindow->setCurrentGunIdCalled);
}

// 测试用例2：手动切换充电枪后，应该保持用户的选择
TEST_F(ChargingGunSelectionTest, ShouldMaintainUserSelectedGunAfterManualSwitch) {
    // 模拟用户手动切换到充电枪B
    mainWindow->setCurrentGunId(2);
    mainWindow->setCurrentGunIdCalled = false; // 重置标记
    
    // 验证切换成功
    EXPECT_EQ(mainWindow->getCurrentGunId(), 2);
    
    // 准备充电枪A的状态更新
    BusinessData data;
    data.gunId = 1;
    data.voltage = 220.0;
    data.current = 10.0;
    data.capacity = 50.0;
    data.remainingCapacityPercent = 85.0;  // 电量变化
    data.gunState = "充电中";
    
    // 调用要测试的方法
    uiStateManager->updateUIData(data);
    
    // 验证仍然保持充电枪B的选择
    EXPECT_EQ(mainWindow->getCurrentGunId(), 2);
    // 验证没有调用setCurrentGunId
    EXPECT_FALSE(mainWindow->setCurrentGunIdCalled);
}

// 测试用例3：当其他充电枪状态变化时，不应该切换当前充电枪
TEST_F(ChargingGunSelectionTest, ShouldNotSwitchGunWhenOtherGunStateChanges) {
    // 模拟当前选择充电枪B（ID=2）
    mainWindow->setCurrentGunId(2);
    mainWindow->setCurrentGunIdCalled = false; // 重置标记
    
    // 准备充电枪A的状态变化事件
    StateChangedEvent event;
    event.state = 3; // Charging状态
    event.data.gunId = 1;  // 充电枪A
    event.data.voltage = 220.0;
    event.data.current = 10.0;
    event.data.capacity = 50.0;
    event.data.remainingCapacityPercent = 80.0;
    event.data.gunState = "充电中";
    
    // 调用要测试的方法
    uiStateManager->handleStateChangedEvent(event);
    
    // 验证当前充电枪仍然是B
    EXPECT_EQ(mainWindow->getCurrentGunId(), 2);
    // 验证没有调用setCurrentGunId
    EXPECT_FALSE(mainWindow->setCurrentGunIdCalled);
}