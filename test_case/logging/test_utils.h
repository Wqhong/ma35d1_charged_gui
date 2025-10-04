#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <string>
#include <fstream>
#include <filesystem>
#include <thread>
#include <chrono>

namespace fs = std::filesystem;

/**
 * @brief 清理测试用的临时文件
 * @param filePaths 要清理的文件路径列表
 */
inline void cleanupTempFiles(const std::initializer_list<std::string>& filePaths) {
    for (const auto& filePath : filePaths) {
        if (std::filesystem::exists(filePath)) {
            std::filesystem::remove(filePath);
        }
    }
}

/**
 * @brief 检查文件是否存在
 * @param filePath 文件路径
 * @return 文件是否存在
 */
inline bool fileExists(const std::string& filePath) {
    return fs::exists(filePath);
}

/**
 * @brief 读取日志文件内容
 * @param filePath 日志文件路径
 * @return 文件内容字符串
 */
inline std::string readLogFileContent(const std::string& filePath) {
    std::ifstream logFile(filePath);
    if (!logFile.is_open()) {
        return "";
    }
    std::string content((std::istreambuf_iterator<char>(logFile)),
                        std::istreambuf_iterator<char>());
    logFile.close();
    return content;
}

/**
 * @brief 检查日志文件是否包含特定内容
 * @param filePath 日志文件路径
 * @param content 要检查的内容
 * @return 如果日志文件包含特定内容，返回true，否则返回false
 */
inline bool logFileContains(const std::string& filePath, const std::string& content) {
    std::ifstream logFile(filePath);
    if (!logFile.is_open()) {
        return false;
    }
    
    std::string line;
    while (std::getline(logFile, line)) {
        if (line.find(content) != std::string::npos) {
            return true;
        }
    }
    return false;
}

/**
 * @brief 等待一段时间，用于异步操作的测试
 * @param milliseconds 等待的毫秒数
 */
inline void waitForMilliseconds(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

/**
 * @brief 创建测试配置文件
 * @param configFilePath 配置文件路径
 * @param content 配置文件内容
 * @return 是否创建成功
 */
inline bool createTestConfigFile(const std::string& configFilePath, const std::string& content) {
    std::ofstream configFile(configFilePath);
    if (!configFile.is_open()) {
        return false;
    }
    configFile << content;
    configFile.close();
    return true;
}

#endif // TEST_UTILS_H