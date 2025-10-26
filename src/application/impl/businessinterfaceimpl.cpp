#include "businessinterfaceimpl.h"
#include <QDebug>

BusinessInterfaceImpl::BusinessInterfaceImpl(QObject *parent)
    : BusinessInterface(parent),
      m_currentState(AppState::Maintenance),
      m_currentData()
{
    qDebug() << "BusinessInterfaceImpl created";
}

BusinessInterfaceImpl::~BusinessInterfaceImpl()
{
    qDebug() << "BusinessInterfaceImpl destroyed";
    shutdown();
}

bool BusinessInterfaceImpl::initialize()
{
    qDebug() << "BusinessInterfaceImpl initialized";
    return true;
}

void BusinessInterfaceImpl::shutdown()
{
    qDebug() << "BusinessInterfaceImpl shutting down";
    m_stateHandlers.clear();
    m_operationHandlers.clear();
}

bool BusinessInterfaceImpl::startCharging(int gunId)
{
    qDebug() << "Starting charging for gun" << gunId;
    BusinessData data = m_currentData;
    data.gunId = gunId;
    data.gunState = ChargerDataTypes::GunState::CHARGING;
    updateBusinessData(data);
    return true;
}

bool BusinessInterfaceImpl::stopCharging(int gunId)
{
    qDebug() << "Stopping charging for gun" << gunId;
    BusinessData data = m_currentData;
    data.gunId = gunId;
    data.gunState = ChargerDataTypes::GunState::CONNECTED;
    updateBusinessData(data);
    return true;
}

bool BusinessInterfaceImpl::selectGun(int gunId)
{
    qDebug() << "Selecting gun" << gunId;
    m_currentData.gunId = gunId;
    return true;
}

void BusinessInterfaceImpl::updateBusinessData(const BusinessData &data)
{
    m_currentData = data;
    emit businessStateChanged(m_currentData);
    emit businessDataUpdated(m_currentData);
    qDebug() << "Business data updated for gun" << data.gunId;
}

BusinessData BusinessInterfaceImpl::getCurrentData(int gunId) const
{
    return m_currentData;
}

void BusinessInterfaceImpl::handleError(int errorCode, const QString &errorMessage)
{
    qDebug() << "Error occurred:" << errorCode << errorMessage;
    emit errorOccurred(errorCode, errorMessage);
}

void BusinessInterfaceImpl::registerStateChangeHandler(AppState state, const StateChangeHandler &handler)
{
    m_stateHandlers[state] = handler;
    qDebug() << "State change handler registered for state" << static_cast<int>(state);
}

void BusinessInterfaceImpl::triggerStateChange(AppState state, const BusinessData &data)
{
    m_currentState = state;
    
    // 直接更新数据
    m_currentData = data;
    
    auto it = m_stateHandlers.find(state);
    if (it != m_stateHandlers.end()) {
        it->second(state, m_currentData);
    }
    
    emit stateChanged(state, m_currentData);
    qDebug() << "State changed to" << static_cast<int>(state);
}

void BusinessInterfaceImpl::registerBusinessOperation(const QString &operation, const BusinessOperationHandler &handler)
{
    m_operationHandlers[operation] = handler;
    qDebug() << "Business operation handler registered for" << operation;
}

bool BusinessInterfaceImpl::executeBusinessOperation(const QString &operation, int gunId, const QString &param)
{
    auto it = m_operationHandlers.find(operation);
    if (it != m_operationHandlers.end()) {
        it->second(gunId, param);
        emit operationRequested(operation, gunId, param);
        return true;
    }
    
    qWarning() << "Operation not found:" << operation;
    return false;
}

AppState BusinessInterfaceImpl::getCurrentState() const
{
    return m_currentState;
}

const BusinessData& BusinessInterfaceImpl::getCurrentBusinessData() const
{
    return m_currentData;
}