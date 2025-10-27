#include <iostream>
#include "../../src/infrastructure/errorhandling/ErrorHandlerManager.h"
#include "../../src/infrastructure/errorhandling/StdErrorHandler.h"

int main() {
    // 获取错误处理器管理器实例
    auto& manager = Infrastructure::ErrorHandling::ErrorHandlerManager::getInstance();

    // 清空所有处理器
    manager.clearHandlers();

    // 创建标准错误处理器
    auto handler = std::make_shared<Infrastructure::ErrorHandling::StdErrorHandler>();

    // 添加处理器到管理器
    manager.addErrorHandler(handler);

    // 测试直接调用handleError
    handler->handleError(
        100, "Direct test message",
        Infrastructure::ErrorHandling::ErrorLevel::ERROR, "DirectTestModule");

    // 测试通过管理器调用handleError
    manager.handleError(
        200, "Manager test message",
        Infrastructure::ErrorHandling::ErrorLevel::ERROR, "ManagerTestModule");

    return 0;
}