#include "BaseEvent.h"
#include <chrono>

/**
 * @brief 构造函数
 * @param eventName 事件名称
 * @param priority 事件优先级
 */
BaseEvent::BaseEvent(const std::string& eventName, EventPriority priority) 
    : m_eventName(eventName),
      m_source(nullptr),
      m_isCanceled(false),
      m_priority(priority) {
    // 获取当前时间戳（毫秒）
    auto now = std::chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    m_timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
}

/**
 * @brief 析构函数
 */
BaseEvent::~BaseEvent() {
    // 析构函数中不需要特别处理
}

/**
 * @brief 获取事件类型ID
 * @return 事件类型ID
 */
std::type_index BaseEvent::getEventType() const {
    return std::type_index(typeid(*this));
}

/**
 * @brief 获取事件名称
 * @return 事件名称
 */
std::string BaseEvent::getEventName() const {
    return m_eventName;
}

/**
 * @brief 获取事件时间戳
 * @return 事件时间戳（毫秒）
 */
uint64_t BaseEvent::getTimestamp() const {
    return m_timestamp;
}

/**
 * @brief 设置事件源
 * @param source 事件源对象
 */
void BaseEvent::setSource(const void* source) {
    m_source = source;
}

/**
 * @brief 获取事件源
 * @return 事件源对象
 */
const void* BaseEvent::getSource() const {
    return m_source;
}

/**
 * @brief 获取事件优先级
 * @return 事件优先级
 */
EventPriority BaseEvent::getPriority() const {
    return m_priority;
}

/**
 * @brief 设置事件优先级
 * @param priority 事件优先级
 */
void BaseEvent::setPriority(EventPriority priority) {
    m_priority = priority;
}

/**
 * @brief 检查事件是否已被取消
 * @return 事件是否已被取消
 */
bool BaseEvent::isCanceled() const {
    return m_isCanceled;
}

/**
 * @brief 取消事件
 */
void BaseEvent::cancel() {
    m_isCanceled = true;
}

/**
 * @brief 检查事件是否包含指定的数据
 * @param key 数据键
 * @return 是否包含指定的数据
 */
bool BaseEvent::hasData(const std::string& key) const {
    return m_data.find(key) != m_data.end();
}

/**
 * @brief 清除指定的事件数据
 * @param key 数据键
 */
void BaseEvent::clearData(const std::string& key) {
    auto it = m_data.find(key);
    if (it != m_data.end()) {
        m_data.erase(it);
    }
}

/**
 * @brief 清除所有事件数据
 */
void BaseEvent::clearAllData() {
    m_data.clear();
}
