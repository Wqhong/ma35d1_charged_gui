#include "businessinterface.h"
#include <QDebug>

BusinessInterface::BusinessInterface(QObject *parent) : QObject(parent)
{
    m_currentState = AppState::Standby;
    m_uiInitialized = false;
}

BusinessInterface::~BusinessInterface()
{
}

void BusinessInterface::registerStateChangeHandler(AppState state, const StateChangeHandler &handler)
{
    m_stateHandlers[state] = handler;
}

void BusinessInterface::triggerStateChange(AppState state, const BusinessData &data)
{
    m_currentState = state;
    m_currentData = data; // 保存当前业务数据

    // 如果UI未初始化，只更新状态和数据，但不发出信号
    if (!m_uiInitialized) {
        qWarning() << "UI未初始化，不发出状态变化信号：" << static_cast<int>(state);
        return;
    }
    
    // 发出状态变化信号
    emit stateChanged(state, data);

    // 如果有针对该状态的处理函数，则调用
    auto it = m_stateHandlers.find(state);
    if (it != m_stateHandlers.end()) {
        it->second(state, data);
    }
}

const BusinessData& BusinessInterface::getCurrentBusinessData() const
{
    return m_currentData;
}

void BusinessInterface::registerBusinessOperation(const QString &operation, const BusinessOperationHandler &handler)
{
    m_operationHandlers[operation] = handler;
}

bool BusinessInterface::executeBusinessOperation(const QString &operation, int gunId, const QString &param)
{
    // 发出业务操作请求信号
    emit operationRequested(operation, gunId, param);

    // 如果有对应的处理函数，则调用并返回处理结果
    auto it = m_operationHandlers.find(operation);
    if (it != m_operationHandlers.end()) {
        it->second(gunId, param);
        return true;
    }

    return false;
}

AppState BusinessInterface::getCurrentState() const
{
    return m_currentState;
}

void BusinessInterface::setUiInitialized(bool initialized)
{
    m_uiInitialized = initialized;
    qInfo() << "UI初始化状态已更新为：" << initialized;
    
    // UI初始化完成后，如果有等待中的状态变化，立即触发
    if (initialized) {
        qInfo() << "UI初始化完成，立即触发当前状态：" << static_cast<int>(m_currentState);
        emit stateChanged(m_currentState, m_currentData);
        
        // 如果有针对当前状态的处理函数，则调用
        auto it = m_stateHandlers.find(m_currentState);
        if (it != m_stateHandlers.end()) {
            it->second(m_currentState, m_currentData);
        }
    }
}