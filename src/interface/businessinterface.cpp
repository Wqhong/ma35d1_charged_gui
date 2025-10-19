#include "businessinterface.h"
#include "../infrastructure/eventbus/eventbus.h"
#include "../infrastructure/eventbus/applicationevents.h"

BusinessInterface::BusinessInterface(QObject *parent) : QObject(parent)
{
    m_currentState = AppState::Standby;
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

    // 发出状态变化信号
    emit stateChanged(state, data);

    // 通过EventBus发布状态变化事件，确保UI能够接收到
    StateChangedEvent event(state, data);
    EventBus::instance()->publish(event);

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