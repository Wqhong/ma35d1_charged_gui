#include <gtest/gtest.h>
#include "ishared_memory.h"
#include "ma35_shm.h"
#include <memory>
#include <thread>
#include <chrono>

// 测试ISharedMemory接口的基本功能
class SharedMemoryInterfaceTest : public ::testing::Test {
protected:
    std::unique_ptr<ISharedMemory> shmInterface;
    
    void SetUp() override {
        // 创建SharedMemoryManager实例作为ISharedMemory接口的实现
        shmInterface = std::make_unique<SharedMemoryManager>();
        ASSERT_TRUE(shmInterface->initialize(SHM_DEFAULT_SIZE));
    }
    
    void TearDown() override {
        // 清理共享内存资源
        shmInterface->cleanup();
    }
};

// 测试初始化功能
TEST_F(SharedMemoryInterfaceTest, InitializeTest) {
    EXPECT_TRUE(shmInterface->isInitialized());
}

// 测试数据写入和读取功能
TEST_F(SharedMemoryInterfaceTest, WriteReadTest) {
    // 准备测试数据
    struct TestData {
        int id;
        float value;
        char name[20];
    };
    
    TestData testData = {42, 3.14f, "Test Data"};
    TestData readData;
    
    // 写入数据
    EXPECT_TRUE(shmInterface->writeData(&testData, sizeof(TestData)));
    
    // 读取数据
    EXPECT_TRUE(shmInterface->readData(&readData, sizeof(TestData)));
    
    // 验证数据一致性
    EXPECT_EQ(readData.id, testData.id);
    EXPECT_FLOAT_EQ(readData.value, testData.value);
    EXPECT_STREQ(readData.name, testData.name);
}

// 测试时间戳和新数据检测功能
TEST_F(SharedMemoryInterfaceTest, TimestampAndNewDataTest) {
    int testValue1 = 100;
    int testValue2 = 200;
    
    // 写入第一组数据
    EXPECT_TRUE(shmInterface->writeData(&testValue1, sizeof(int)));
    uint64_t timestamp1 = shmInterface->getCurrentTimestamp();
    
    // 等待一段时间
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    
    // 验证没有新数据
    EXPECT_FALSE(shmInterface->hasNewData(timestamp1));
    
    // 写入第二组数据
    EXPECT_TRUE(shmInterface->writeData(&testValue2, sizeof(int)));
    uint64_t timestamp2 = shmInterface->getCurrentTimestamp();
    
    // 验证有新数据
    EXPECT_TRUE(shmInterface->hasNewData(timestamp1));
    EXPECT_FALSE(shmInterface->hasNewData(timestamp2));
    
    // 验证时间戳递增
    EXPECT_LT(timestamp1, timestamp2);
}

// 测试校验和功能
TEST_F(SharedMemoryInterfaceTest, ChecksumTest) {
    int testValue = 12345;
    
    // 写入数据并获取校验和
    EXPECT_TRUE(shmInterface->writeData(&testValue, sizeof(int)));
    uint8_t checksum1 = shmInterface->getChecksum();
    
    // 重新读取数据并验证校验和
    int readValue;
    EXPECT_TRUE(shmInterface->readData(&readValue, sizeof(int)));
    uint8_t checksum2 = shmInterface->getChecksum();
    
    // 校验和应该保持一致
    EXPECT_EQ(checksum1, checksum2);
}

// 测试接口的扩展性 - 通过接口创建新实例
TEST_F(SharedMemoryInterfaceTest, InterfaceExtensibilityTest) {
    // 通过接口创建另一个共享内存实例
    std::unique_ptr<ISharedMemory> anotherInterface = std::make_unique<SharedMemoryManager>();
    ASSERT_TRUE(anotherInterface->initialize(SHM_DEFAULT_SIZE));
    
    // 验证两个实例可以正确通信
    int testValue = 98765;
    EXPECT_TRUE(anotherInterface->writeData(&testValue, sizeof(int)));
    
    // 通过第一个接口读取第二个接口写入的数据
    int readValue;
    EXPECT_TRUE(shmInterface->readData(&readValue, sizeof(int)));
    EXPECT_EQ(readValue, testValue);
    
    // 清理资源
    anotherInterface->cleanup();
}