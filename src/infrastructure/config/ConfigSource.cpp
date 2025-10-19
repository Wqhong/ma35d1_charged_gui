#include "ConfigSource.h"
#include <fstream>
#include <iostream>
#include <sys/stat.h>

FileConfigSource::FileConfigSource(const std::string& filePath) 
    : m_filePath(filePath), m_lastModifiedTime(0) {
    // 初始化时获取文件的修改时间
    struct stat fileStat;
    if (stat(m_filePath.c_str(), &fileStat) == 0) {
        m_lastModifiedTime = fileStat.st_mtime;
    }
}

bool FileConfigSource::loadConfig(std::map<std::string, std::string>& configMap) {
    std::ifstream file(m_filePath);
    if (!file.is_open()) {
        std::cerr << "Failed to open config file: " << m_filePath << std::endl;
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        // 跳过注释和空行
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        if (line.empty() || line[0] == '#') {
            continue;
        }

        size_t delimiterPos = line.find('=');
        if (delimiterPos != std::string::npos) {
            std::string key = line.substr(0, delimiterPos);
            std::string value = line.substr(delimiterPos + 1);

            // 去除前后空白字符
            key.erase(0, key.find_first_not_of(" \t\r\n"));
            key.erase(key.find_last_not_of(" \t\r\n") + 1);
            value.erase(0, value.find_first_not_of(" \t\r\n"));
            value.erase(value.find_last_not_of(" \t\r\n") + 1);

            // 处理字符串值（移除引号）
            if ((value.front() == '"' && value.back() == '"') || 
                (value.front() == '\'' && value.back() == '\'')) {
                value = value.substr(1, value.size() - 2);
            }

            configMap[key] = value;
        }
    }

    file.close();

    // 更新最后修改时间
    struct stat fileStat;
    if (stat(m_filePath.c_str(), &fileStat) == 0) {
        m_lastModifiedTime = fileStat.st_mtime;
    }

    return true;
}

bool FileConfigSource::isConfigChanged() const {
    struct stat fileStat;
    if (stat(m_filePath.c_str(), &fileStat) != 0) {
        return false; // 文件不存在或无法访问
    }

    return fileStat.st_mtime > m_lastModifiedTime;
}

std::string FileConfigSource::getFilePath() const {
    return m_filePath;
}

void FileConfigSource::setFilePath(const std::string& filePath) {
    m_filePath = filePath;
    // 重新获取文件的修改时间
    struct stat fileStat;
    if (stat(m_filePath.c_str(), &fileStat) == 0) {
        m_lastModifiedTime = fileStat.st_mtime;
    }
}