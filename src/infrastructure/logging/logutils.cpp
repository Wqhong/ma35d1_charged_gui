#include "logutils.h"
#include "logmanager.h"
#include "logconfig.h"

/**
 * @brief 获取日志管理器实例的辅助函数
 * 用于避免在头文件中直接调用LogManager::getInstance()导致的循环依赖问题
 * @return LogManager* 日志管理器实例指针
 */
LogManager* getLogManagerInstance() {
    return LogManager::getInstance();
}

/**
 * @brief 获取日志配置实例的辅助函数
 * 用于避免在头文件中直接调用LogConfig::getInstance()导致的循环依赖问题
 * @return LogConfig* 日志配置实例指针
 */
LogConfig* getLogConfigInstance() {
    return LogConfig::getInstance();
}