#include "test_utils.h"
#include <fstream>
#include <cstdio>
#include <cstring>
#include <random>
#include <algorithm>
#include <sstream>
#include <unistd.h>

/**
 * @brief 检查文件是否存在
 * @param path 文件路径
 * @return 文件是否存在
 */
bool fileExists(const std::string& path) {
    std::ifstream file(path);
    return file.good();
}

/**
 * @brief 读取文件内容
 * @param path 文件路径
 * @return 文件内容
 */
std::string readFileContent(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return "";
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

/**
 * @brief 写入内容到文件
 * @param path 文件路径
 * @param content 要写入的内容
 * @return 是否写入成功
 */
bool writeFileContent(const std::string& path, const std::string& content) {
    std::ofstream file(path);
    if (!file.is_open()) {
        return false;
    }
    
    file << content;
    file.close();
    return true;
}

/**
 * @brief 清除文件内容
 * @param path 文件路径
 * @return 是否清除成功
 */
bool clearFileContent(const std::string& path) {
    std::ofstream file(path, std::ios::trunc);
    if (!file.is_open()) {
        return false;
    }
    
    file.close();
    return true;
}

/**
 * @brief 获取文件大小
 * @param path 文件路径
 * @return 文件大小（字节），如果文件不存在则返回-1
 */
off_t getFileSize(const std::string& path) {
    std::ifstream file(path, std::ios::ate | std::ios::binary);
    if (!file.is_open()) {
        return -1;
    }
    
    off_t size = file.tellg();
    file.close();
    return size;
}

/**
 * @brief 检查字符串是否以指定的后缀结束
 * @param str 原始字符串
 * @param suffix 后缀字符串
 * @return 是否以指定后缀结束
 */
bool endsWith(const std::string& str, const std::string& suffix) {
    if (str.length() < suffix.length()) {
        return false;
    }
    return str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0;
}

/**
 * @brief 检查字符串是否以指定的前缀开始
 * @param str 原始字符串
 * @param prefix 前缀字符串
 * @return 是否以指定前缀开始
 */
bool startsWith(const std::string& str, const std::string& prefix) {
    if (str.length() < prefix.length()) {
        return false;
    }
    return str.compare(0, prefix.length(), prefix) == 0;
}

/**
 * @brief 将字符串分割成多个子字符串
 * @param str 原始字符串
 * @param delimiter 分隔符
 * @return 分割后的子字符串列表
 */
std::vector<std::string> splitString(const std::string& str, const std::string& delimiter) {
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string token;
    
    std::string s = str;
    while ((pos = s.find(delimiter)) != std::string::npos) {
        token = s.substr(0, pos);
        tokens.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    
    // 添加最后一个token（如果有的话）
    if (!s.empty()) {
        tokens.push_back(s);
    }
    
    return tokens;
}

/**
 * @brief 修剪字符串两端的空白字符
 * @param str 原始字符串
 * @return 修剪后的字符串
 */
std::string trimString(const std::string& str) {
    const std::string whitespace = " \t\n\r\f\v";
    
    // 查找第一个非空白字符的位置
    size_t start = str.find_first_not_of(whitespace);
    if (start == std::string::npos) {
        return "";
    }
    
    // 查找最后一个非空白字符的位置
    size_t end = str.find_last_not_of(whitespace);
    
    // 返回修剪后的子字符串
    return str.substr(start, end - start + 1);
}

/**
 * @brief 生成随机字符串
 * @param length 字符串长度
 * @return 随机生成的字符串
 */
std::string generateRandomString(size_t length) {
    // 定义可用于随机字符串的字符集
    const std::string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    
    // 使用随机设备作为种子
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<> distribution(0, charset.size() - 1);
    
    // 生成随机字符串
    std::string result;
    result.reserve(length);
    
    for (size_t i = 0; i < length; ++i) {
        result += charset[distribution(generator)];
    }
    
    return result;
}