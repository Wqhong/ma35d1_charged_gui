#include <gtest/gtest.h>
#include "ma35_shm.h"
#include <thread>
#include <chrono>
#include <atomic>

// 测试共享内存管理器的基本功能
class SharedMemoryManagerTest : public ::testing::Test {
protected:
    SharedMemoryManager shmManager;
    
    void SetUp() override {
        // 初始化共享内存管理器
        ASSERT_TRUE(shmManager.initialize());
    }
    
    void TearDown() override {
        // 清理共享内存资源
        shmManager.cleanup();
    }
};

// 测试初始化功能
TEST_F(SharedMemoryManagerTest, InitializeTest) {
    EXPECT_TRUE(shmManager.isInitialized());
}

// 测试数据写入和读取功能
TEST_F(SharedMemoryManagerTest, WriteReadTest) {
    // 准备测试数据
    struct TestData {
        int id;
        float value;
        char name[20];
    };
    
    TestData testData = {42, 3.14f, "Test Data"};
    TestData readData;
    
    // 写入数据
    EXPECT_TRUE(shmManager.writeData(&testData, sizeof(TestData)));
    
    // 读取数据
    EXPECT_TRUE(shmManager.readData(&readData, sizeof(TestData)));
    
    // 验证数据一致性
    EXPECT_EQ(readData.id, testData.id);
    EXPECT_FLOAT_EQ(readData.value, testData.value);
    EXPECT_STREQ(readData.name, testData.name);
}

// 测试多块数据写入和读取功能（环形缓冲区）
TEST_F(SharedMemoryManagerTest, MultipleBlocksTest) {
    const int NUM_BLOCKS = 5;
    int testValues[NUM_BLOCKS] = {10, 20, 30, 40, 50};
    int readValues[NUM_BLOCKS];
    
    // 写入多个数据块
    for (int i = 0; i < NUM_BLOCKS; ++i) {
        EXPECT_TRUE(shmManager.writeData(&testValues[i], sizeof(int)));
    }
    
    // 读取最新的数据块
    EXPECT_TRUE(shmManager.readData(&readValues[NUM_BLOCKS - 1], sizeof(int)));
    EXPECT_EQ(readValues[NUM_BLOCKS - 1], testValues[NUM_BLOCKS - 1]);
}

// 测试时间戳和新数据检测功能
TEST_F(SharedMemoryManagerTest, TimestampAndNewDataTest) {
    int testValue1 = 100;
    int testValue2 = 200;
    
    // 写入第一组数据
    EXPECT_TRUE(shmManager.writeData(&testValue1, sizeof(int)));
    uint64_t timestamp1 = shmManager.getCurrentTimestamp();
    
    // 等待一段时间
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    
    // 验证没有新数据
    EXPECT_FALSE(shmManager.hasNewData(timestamp1));
    
    // 写入第二组数据
    EXPECT_TRUE(shmManager.writeData(&testValue2, sizeof(int)));
    uint64_t timestamp2 = shmManager.getCurrentTimestamp();
    
    // 验证有新数据
    EXPECT_TRUE(shmManager.hasNewData(timestamp1));
    EXPECT_FALSE(shmManager.hasNewData(timestamp2));
    
    // 验证时间戳递增
    EXPECT_LT(timestamp1, timestamp2);
}

// 测试校验和功能
TEST_F(SharedMemoryManagerTest, ChecksumTest) {
    int testValue = 12345;
    
    // 写入数据并获取校验和
    EXPECT_TRUE(shmManager.writeData(&testValue, sizeof(int)));
    uint8_t checksum1 = shmManager.getChecksum();
    
    // 重新读取数据并验证校验和
    int readValue;
    EXPECT_TRUE(shmManager.readData(&readValue, sizeof(int)));
    uint8_t checksum2 = shmManager.getChecksum();
    
    // 校验和应该保持一致
    EXPECT_EQ(checksum1, checksum2);
}

// 测试多线程环境下的共享内存访问
TEST_F(SharedMemoryManagerTest, MultiThreadedTest) {
    const int NUM_THREADS = 3;
    const int NUM_ITERATIONS = 100;
    std::atomic<int> successCount(0);
    
    // 创建多个线程同时读写共享内存
    std::vector<std::thread> threads;
    for (int t = 0; t < NUM_THREADS; ++t) {
        threads.emplace_back([&]() {
            for (int i = 0; i < NUM_ITERATIONS; ++i) {
                // 每个线程写入不同的数据
                int testValue = t * 1000 + i;
                if (shmManager.writeData(&testValue, sizeof(int))) {
                    // 立即读取并验证
                    int readValue;
                    if (shmManager.readData(&readValue, sizeof(int))) {
                        // 在多线程环境下，我们不能保证读取到的是自己写入的值
                        // 因为可能被其他线程覆盖，所以这里只检查操作是否成功
                        successCount++;
                    }
                }
                
                // 小延迟，增加线程间的交错
                std::this_thread::sleep_for(std::chrono::microseconds(10));
            }
        });
    }
    
    // 等待所有线程完成
    for (auto& thread : threads) {
        thread.join();
    }
    
    // 验证至少有一定数量的操作成功
    EXPECT_GT(successCount, 0);
}