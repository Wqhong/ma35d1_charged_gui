#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <thread>

/**
 * @brief 测试工具类和函数集合
 * 
 * 这个文件包含了一些常用的测试工具函数和宏定义，
 * 用于简化测试代码的编写
 */

// 字符串化宏
#define STRINGIFY(x) #x
#define TOSTRING(x) STRINGIFY(x)

/**
 * @brief 等待指定的毫秒数
 * @param milliseconds 要等待的毫秒数
 */
inline void sleepMilliseconds(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

/**
 * @brief 等待指定的秒数
 * @param seconds 要等待的秒数
 */
inline void sleepSeconds(int seconds) {
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
}

/**
 * @brief 检查文件是否存在
 * @param path 文件路径
 * @return 文件是否存在
 */
bool fileExists(const std::string& path);

/**
 * @brief 读取文件内容
 * @param path 文件路径
 * @return 文件内容
 */
std::string readFileContent(const std::string& path);

/**
 * @brief 写入内容到文件
 * @param path 文件路径
 * @param content 要写入的内容
 * @return 是否写入成功
 */
bool writeFileContent(const std::string& path, const std::string& content);

/**
 * @brief 清除文件内容
 * @param path 文件路径
 * @return 是否清除成功
 */
bool clearFileContent(const std::string& path);

/**
 * @brief 获取文件大小
 * @param path 文件路径
 * @return 文件大小（字节），如果文件不存在则返回-1
 */
off_t getFileSize(const std::string& path);

/**
 * @brief 检查字符串是否以指定的后缀结束
 * @param str 原始字符串
 * @param suffix 后缀字符串
 * @return 是否以指定后缀结束
 */
bool endsWith(const std::string& str, const std::string& suffix);

/**
 * @brief 检查字符串是否以指定的前缀开始
 * @param str 原始字符串
 * @param prefix 前缀字符串
 * @return 是否以指定前缀开始
 */
bool startsWith(const std::string& str, const std::string& prefix);

/**
 * @brief 将字符串分割成多个子字符串
 * @param str 原始字符串
 * @param delimiter 分隔符
 * @return 分割后的子字符串列表
 */
std::vector<std::string> splitString(const std::string& str, const std::string& delimiter);

/**
 * @brief 修剪字符串两端的空白字符
 * @param str 原始字符串
 * @return 修剪后的字符串
 */
std::string trimString(const std::string& str);

/**
 * @brief 生成随机字符串
 * @param length 字符串长度
 * @return 随机生成的字符串
 */
std::string generateRandomString(size_t length);

/**
 * @brief 测试定时器类
 * 
 * 用于测量代码执行时间
 */
class TestTimer {
public:
    /**
     * @brief 构造函数，开始计时
     */
    TestTimer() : start_time_(std::chrono::high_resolution_clock::now()) {
    }
    
    /**
     * @brief 获取从构造函数调用以来经过的毫秒数
     * @return 经过的毫秒数
     */
    double getElapsedMilliseconds() const {
        auto now = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(now - start_time_);
        return duration.count() / 1000.0;
    }
    
    /**
     * @brief 获取从构造函数调用以来经过的秒数
     * @return 经过的秒数
     */
    double getElapsedSeconds() const {
        return getElapsedMilliseconds() / 1000.0;
    }
    
    /**
     * @brief 重置定时器，重新开始计时
     */
    void reset() {
        start_time_ = std::chrono::high_resolution_clock::now();
    }
    
private:
    std::chrono::high_resolution_clock::time_point start_time_;
};

/**
 * @brief 测试资源管理器类
 * 
 * 用于在测试中管理资源，确保资源在测试结束时被正确释放
 */
template<typename Resource, typename Deleter = std::default_delete<Resource>>
class TestResourceManager {
public:
    /**
     * @brief 构造函数
     * @param resource 要管理的资源指针
     * @param deleter 资源释放函数
     */
    TestResourceManager(Resource* resource = nullptr, Deleter deleter = Deleter())
        : resource_(resource), deleter_(deleter) {
    }
    
    /**
     * @brief 禁止拷贝构造
     */
    TestResourceManager(const TestResourceManager&) = delete;
    
    /**
     * @brief 禁止拷贝赋值
     */
    TestResourceManager& operator=(const TestResourceManager&) = delete;
    
    /**
     * @brief 允许移动构造
     */
    TestResourceManager(TestResourceManager&& other) noexcept
        : resource_(other.resource_), deleter_(std::move(other.deleter_)) {
        other.resource_ = nullptr;
    }
    
    /**
     * @brief 允许移动赋值
     */
    TestResourceManager& operator=(TestResourceManager&& other) noexcept {
        if (this != &other) {
            if (resource_) {
                deleter_(resource_);
            }
            resource_ = other.resource_;
            deleter_ = std::move(other.deleter_);
            other.resource_ = nullptr;
        }
        return *this;
    }
    
    /**
     * @brief 析构函数，释放资源
     */
    ~TestResourceManager() {
        if (resource_) {
            deleter_(resource_);
        }
    }
    
    /**
     * @brief 获取资源指针
     * @return 资源指针
     */
    Resource* get() const {
        return resource_;
    }
    
    /**
     * @brief 检查资源是否有效
     * @return 资源是否有效
     */
    explicit operator bool() const {
        return resource_ != nullptr;
    }
    
    /**
     * @brief 释放当前资源并设置新资源
     * @param new_resource 新的资源指针
     */
    void reset(Resource* new_resource = nullptr) {
        if (resource_ != new_resource) {
            if (resource_) {
                deleter_(resource_);
            }
            resource_ = new_resource;
        }
    }
    
    /**
     * @brief 交换两个资源管理器
     * @param other 另一个资源管理器
     */
    void swap(TestResourceManager& other) noexcept {
        std::swap(resource_, other.resource_);
        std::swap(deleter_, other.deleter_);
    }
    
private:
    Resource* resource_;
    Deleter deleter_;
};

#endif // TEST_UTILS_H