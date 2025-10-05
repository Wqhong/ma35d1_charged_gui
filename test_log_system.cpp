#include "src/infrastructure/logging/log_adapter.h"
#include "src/infrastructure/logging/new_logmacros.h"

int main() {
    // 初始化日志系统
    initializeLogging(LogLevel::DEBUG, "/tmp/test_log.log", 1024 * 1024);
    
    // 测试各种日志宏
    LOG_INFO("default", "这是一条信息日志");
    LOG_WARNING("default", "这是一条警告日志");
    LOG_DEBUG("default", "这是一条调试日志");
    
    // 测试简化版宏
    LOG_I("这是简化版信息日志");
    LOG_W("这是简化版警告日志");
    LOG_D("这是简化版调试日志");
    
    // 关闭日志系统
    shutdownLogging();
    
    return 0;
}