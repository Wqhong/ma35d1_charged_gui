#include "statemanager.h"
#include "mainwindow.h"
#include "ui/components/standbystatuswidget.h"
#include "ui/components/startingstatuswidget.h"
#include "ui/components/chargingstatuswidget.h"
#include "ui/components/chargedstatuswidget.h"
#include "ui/components/maintenancewidget.h"
#include "business/chargerbusiness.h"
#include <QDebug>
#include <QTimer>

StateManager::StateManager(QObject *parent)
    : QObject(parent)
    , m_mainWindow(nullptr)
    , m_currentStatus(MainWindow::Status::Standby)
    , m_chargeManager(nullptr)
    , m_isChargingCompleted(false)
{
}

StateManager::~StateManager()
{
}

void StateManager::initialize(MainWindow *mainWindow)
{
    m_mainWindow = mainWindow;

    // 获取充电管理器
    m_chargeManager = m_mainWindow->findChild<ChargerBusiness*>();

    // 获取主内容区域的栈布局
    m_mainLayout = qobject_cast<QStackedLayout*>(m_mainWindow->findChild<QWidget*>("m_mainContent")->layout());

    // 初始化状态窗口映射
    m_stateWidgets[MainWindow::Status::Standby] = m_mainWindow->findChild<StandbyStatusWidget*>();
    m_stateWidgets[MainWindow::Status::Starting] = m_mainWindow->findChild<StartingStatusWidget*>();
    m_stateWidgets[MainWindow::Status::Charging] = m_mainWindow->findChild<ChargingStatusWidget*>();
    m_stateWidgets[MainWindow::Status::Charged] = m_mainWindow->findChild<ChargedStatusWidget*>();
    m_stateWidgets[MainWindow::Status::Maintenance] = m_mainWindow->findChild<MaintenanceWidget*>();

    // 连接信号和槽
    connect(m_stateWidgets[MainWindow::Status::Charged], SIGNAL(returnToStandbyRequested()),
            this, SLOT(handleReturnToStandby()));
    connect(m_stateWidgets[MainWindow::Status::Charged], SIGNAL(continueChargingRequested()),
            this, SLOT(handleContinueCharging()));
    connect(m_stateWidgets[MainWindow::Status::Maintenance], SIGNAL(maintenanceCompleted()),
            this, SLOT(handleReturnToStandby()));

    // 连接充电管理器信号
    if (m_chargeManager) {
        connect(m_chargeManager, &ChargerBusiness::chargingStateChanged,
            this, [this](int /*gunId*/, bool isCharging) {
                    if (isCharging) {
                        m_isChargingCompleted = false; // 重置标志位
                        switchToState(MainWindow::Status::Charging);
                    } else {
                        // 如果不是充电状态，且充电未完成，则切换到待机状态
                        if (!m_isChargingCompleted) {
                            switchToState(MainWindow::Status::Standby);
                        }
                    }
                });
        // 充电完成后设置标志位并切换到维护状态
        connect(m_chargeManager, &ChargerBusiness::chargingCompleted,
                this, [this](int /*gunId*/, const ChargerBusiness::ChargeInfo &/*info*/) {
                    m_isChargingCompleted = true;
                    qDebug() << "充电完成信号已接收，准备切换到维护状态";
                    switchToState(MainWindow::Status::Maintenance);
                });
    }

    // 设置初始状态
    switchToState(MainWindow::Status::Standby);
}

void StateManager::switchToState(MainWindow::Status status)
{
    m_currentStatus = status;

    // 使用栈布局切换到当前状态窗口
    if (m_stateWidgets.contains(status) && m_stateWidgets[status] && m_mainLayout)
    {
        m_mainLayout->setCurrentWidget(m_stateWidgets[status]);
        qDebug() << "Switched to state:" << static_cast<int>(status);
    }
    else
    {
        qWarning() << "Invalid state, widget not found, or layout not initialized:" << static_cast<int>(status);
    }
}

MainWindow::Status StateManager::currentState() const
{
    return m_currentStatus;
}

void StateManager::handleReturnToStandby()
{
    // 处理返回待机状态请求
    switchToState(MainWindow::Status::Standby);
}

void StateManager::handleContinueCharging()
{
    // 处理继续充电请求
    switchToState(MainWindow::Status::Charging);
}

void StateManager::testChargingCompleted()
{
    qDebug() << "手动触发充电完成测试";
    m_isChargingCompleted = true;
    switchToState(MainWindow::Status::Maintenance);
}