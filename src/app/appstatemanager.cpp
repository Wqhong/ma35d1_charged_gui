#include "appstatemanager.h"
#include "../states/statemanager.h"
#include <QDebug>

AppStateManager::AppStateManager(QObject *parent) 
    : QObject(parent)
    , m_mainWindow(nullptr)
    , m_currentState(MainWindow::Status::Standby)
{
}

AppStateManager::~AppStateManager()
{
}

void AppStateManager::setMainWindow(MainWindow *mainWindow)
{
    m_mainWindow = mainWindow;
    
    // 初始化时同步主窗口的当前状态
    if (m_mainWindow) {
        StateManager *stateManager = m_mainWindow->findChild<StateManager*>();
        if (stateManager) {
            m_currentState = stateManager->currentState();
        }
    }
}

bool AppStateManager::handleMouseClick()
{
    // 循环切换状态：待机 -> 启动 -> 充电中 -> 充电完成 -> 维护 -> 待机
    m_currentState = static_cast<MainWindow::Status>((static_cast<int>(m_currentState) + 1) % 5);
    
    qDebug() << "状态已切换至：" << static_cast<int>(m_currentState);
    
    // 通知主窗口更新状态
    if (m_mainWindow) {
        StateManager *stateManager = m_mainWindow->findChild<StateManager*>();
        if (stateManager) {
            stateManager->switchToState(m_currentState);
            return true;
        }
    }
    
    return false;
}

void AppStateManager::handleChargingCompletedTest()
{
    qDebug() << "手动触发充电完成测试";
    
    // 将状态设置为维护状态
    setState(MainWindow::Status::Maintenance);
    
    // 通知主窗口的状态管理器
    if (m_mainWindow) {
        StateManager *stateManager = m_mainWindow->findChild<StateManager*>();
        if (stateManager) {
            stateManager->testChargingCompleted();
        }
    }
}

void AppStateManager::setState(MainWindow::Status status)
{
    m_currentState = status;
    
    // 通知主窗口更新状态
    if (m_mainWindow) {
        StateManager *stateManager = m_mainWindow->findChild<StateManager*>();
        if (stateManager) {
            stateManager->switchToState(m_currentState);
        }
    }
}

MainWindow::Status AppStateManager::getCurrentState() const
{
    return m_currentState;
}