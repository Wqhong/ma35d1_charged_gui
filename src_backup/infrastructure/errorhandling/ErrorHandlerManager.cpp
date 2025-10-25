#include "ErrorHandlerManager.h"
#include <algorithm>

namespace Infrastructure {
namespace ErrorHandling {

ErrorHandlerManager::ErrorHandlerManager() {
    // 默认构造函数，私有
}

ErrorHandlerManager& ErrorHandlerManager::getInstance() {
    // 静态局部变量确保线程安全的单例模式（C++11及以上）
    static ErrorHandlerManager instance;
    return instance;
}

bool ErrorHandlerManager::addErrorHandler(const IErrorHandlerPtr& handler) {
    if (!handler) {
        return false;
    }
    
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 检查处理器是否已存在
    auto it = std::find(m_handlers.begin(), m_handlers.end(), handler);
    if (it != m_handlers.end()) {
        return false; // 处理器已存在
    }
    
    // 添加处理器
    m_handlers.push_back(handler);
    return true;
}

bool ErrorHandlerManager::removeErrorHandler(const IErrorHandlerPtr& handler) {
    if (!handler) {
        return false;
    }
    
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 查找并移除处理器
    auto it = std::find(m_handlers.begin(), m_handlers.end(), handler);
    if (it == m_handlers.end()) {
        return false; // 处理器不存在
    }
    
    m_handlers.erase(it);
    return true;
}

bool ErrorHandlerManager::handleError(int errorCode, 
                                     const std::string& errorMessage, 
                                     ErrorLevel errorLevel, 
                                     const std::string& moduleName) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    bool anyHandled = false;
    
    // 遍历所有处理器并处理错误
    for (const auto& handler : m_handlers) {
        if (handler && handler->handleError(errorCode, errorMessage, errorLevel, moduleName)) {
            anyHandled = true;
        }
    }
    
    return anyHandled;
}

bool ErrorHandlerManager::handleException(const std::exception& exception, 
                                         ErrorLevel errorLevel, 
                                         const std::string& moduleName) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    bool anyHandled = false;
    
    // 遍历所有处理器并处理异常
    for (const auto& handler : m_handlers) {
        if (handler && handler->handleException(exception, errorLevel, moduleName)) {
            anyHandled = true;
        }
    }
    
    return anyHandled;
}

void ErrorHandlerManager::setAllHandlersActive(bool active) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 设置所有处理器的激活状态
    for (const auto& handler : m_handlers) {
        if (handler) {
            handler->setActive(active);
        }
    }
}

void ErrorHandlerManager::setAllHandlersMinLevel(ErrorLevel level) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // 设置所有处理器的最小处理级别
    for (const auto& handler : m_handlers) {
        if (handler) {
            handler->setMinLevel(level);
        }
    }
}

size_t ErrorHandlerManager::getHandlerCount() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_handlers.size();
}

void ErrorHandlerManager::clearHandlers() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_handlers.clear();
}

} // namespace ErrorHandling
} // namespace Infrastructure