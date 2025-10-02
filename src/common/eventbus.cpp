#include "eventbus.h"
#include <QCoreApplication>
#include <QThread>
#include <QDebug>

// 初始化静态成员变量
EventBus* EventBus::m_instance = nullptr;

EventBus::EventBus(QObject *parent) : QObject(parent) {
}

EventBus* EventBus::instance() {
    if (!m_instance) {
        m_instance = new EventBus(QCoreApplication::instance());
    }
    return m_instance;
}

void EventBus::unsubscribeAll() {
    QMutexLocker locker(&m_mutex);
    m_listeners.clear();
}

void EventBus::handleEventInMainThread(const QVariant& eventVariant, const QString& eventTypeName) {
    // 确保我们在主线程中处理事件
    if (QThread::currentThread() != QCoreApplication::instance()->thread()) {
        qWarning() << "EventBus::handleEventInMainThread called from non-main thread";
        return;
    }
    
    // 遍历所有注册的事件类型
    QMutexLocker locker(&m_mutex);
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        std::string typeName = it.key().name();
        if (QString::fromStdString(typeName).contains(eventTypeName)) {
            // 找到匹配的事件类型，分发事件
            for (const auto& listener : it.value()) {
                listener(eventVariant);
            }
            break;
        }
    }
}