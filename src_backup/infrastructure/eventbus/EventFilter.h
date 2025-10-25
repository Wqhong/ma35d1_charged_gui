#ifndef EVENTFILTER_H
#define EVENTFILTER_H

#include "IEvent.h"

/**
 * @brief 事件过滤器接口
 * 
 * 用于过滤不需要处理的事件，实现事件的选择性处理
 */
class EventFilter {
public:
    virtual ~EventFilter() = default;
    
    /**
     * @brief 决定是否处理指定的事件
     * @param event 待处理的事件
     * @return 如果应该处理该事件则返回true，否则返回false
     */
    virtual bool shouldProcess(const IEvent& event) = 0;
};

/**
 * @brief 基于事件类型的过滤器
 * 
 * 允许指定的事件类型通过过滤
 */
template<typename EventType>
class EventTypeFilter : public EventFilter {
public:
    bool shouldProcess(const IEvent& event) override {
        return dynamic_cast<const EventType*>(&event) != nullptr;
    }
};

/**
 * @brief 基于事件源的过滤器
 * 
 * 允许来自特定源的事件通过过滤
 */
class EventSourceFilter : public EventFilter {
public:
    explicit EventSourceFilter(const void* source) : m_source(source) {}
    
    bool shouldProcess(const IEvent& event) override {
        return event.getSource() == m_source;
    }
    
private:
    const void* m_source;
};

/**
 * @brief 组合过滤器
 * 
 * 将多个过滤器组合起来，只有当所有过滤器都返回true时才处理事件
 */
class CompositeEventFilter : public EventFilter {
public:
    void addFilter(std::shared_ptr<EventFilter> filter) {
        m_filters.push_back(filter);
    }
    
    bool shouldProcess(const IEvent& event) override {
        for (const auto& filter : m_filters) {
            if (!filter->shouldProcess(event)) {
                return false;
            }
        }
        return true;
    }
    
private:
    std::vector<std::shared_ptr<EventFilter>> m_filters;
};

#endif // EVENTFILTER_H