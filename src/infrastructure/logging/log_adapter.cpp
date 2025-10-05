#include "log_adapter.h"

// 由于LogManagerAdapter和LogConfigAdapter主要是适配器模式，
// 其大部分功能已经在头文件中通过内联函数实现了
// 这里主要实现一些可能需要的非内联函数或辅助功能

/**
 * @brief 辅助函数：获取LogManagerAdapter实例
 * 
 * 这个函数用于获取LogManagerAdapter的单例实例
 * @return LogManagerAdapter实例
 */
LogManagerAdapter* getLogManagerAdapterInstance() {
    return LogManagerAdapter::getInstance();
}

/**
 * @brief 辅助函数：获取LogConfigAdapter实例
 * 
 * 这个函数用于获取LogConfigAdapter的单例实例
 * @return LogConfigAdapter实例
 */
LogConfigAdapter* getLogConfigAdapterInstance() {
    return LogConfigAdapter::getInstance();
}

/**
 * @brief 初始化日志系统
 * 
 * 这个函数提供了一个便捷的方式来初始化整个日志系统
 * @param level 日志级别
 * @param logFilePath 日志文件路径
 * @param maxFileSize 最大文件大小
 * @return 是否初始化成功
 */
bool initializeLogging(LogLevel level, const std::string& logFilePath, size_t maxFileSize) {
    return LogManagerAdapter::getInstance()->initialize(level, logFilePath, maxFileSize);
}

/**
 * @brief 关闭日志系统
 * 
 * 这个函数用于在程序退出前关闭日志系统，释放资源
 */
void shutdownLogging() {
    LogManagerAdapter::getInstance()->shutdown();
}