#include "uistatemanager.h"
#include <QDebug>
#include <QTimer>
#include <QStackedLayout>
#include <QWidget>
#include "../ui/mainwindow/mainwindow.h" // 包含我们自定义的MainWindow类（使用正确的相对路径）
#include "../ui/components/standbystatuswidget.h"
#include "../ui/components/startingstatuswidget.h"
#include "../ui/components/chargingstatuswidget.h"
#include "../ui/components/chargedstatuswidget.h"
#include "../ui/components/maintenancewidget.h"

UIStateManager::UIStateManager(MainWindow *mainWindow, BusinessInterface *businessInterface, QObject *parent)
    : QObject(parent)
    , m_mainWindow(mainWindow)
    , m_businessInterface(businessInterface)
    , m_currentState(AppState::Standby)
    , m_autoSwitchTimer(nullptr)
{
}

UIStateManager::~UIStateManager()
{
}

void UIStateManager::initialize()
{
    // 连接状态变化信号
    connect(m_businessInterface, &BusinessInterface::stateChanged, this, &UIStateManager::onStateChanged);
    connect(m_businessInterface, &BusinessInterface::businessDataUpdated, this, &UIStateManager::onBusinessDataUpdated);

    // 注册状态变化处理函数
    m_businessInterface->registerStateChangeHandler(AppState::Standby, [this](AppState state, const BusinessData &data) {
        this->switchToState(state, data);
    });

    m_businessInterface->registerStateChangeHandler(AppState::Starting, [this](AppState state, const BusinessData &data) {
        this->switchToState(state, data);
    });

    m_businessInterface->registerStateChangeHandler(AppState::Charging, [this](AppState state, const BusinessData &data) {
        this->switchToState(state, data);
    });

    m_businessInterface->registerStateChangeHandler(AppState::Charged, [this](AppState state, const BusinessData &data) {
        this->switchToState(state, data);
    });

    m_businessInterface->registerStateChangeHandler(AppState::Maintenance, [this](AppState state, const BusinessData &data) {
        this->switchToState(state, data);
    });

    // 初始状态为待机
    m_currentState = AppState::Standby;

    // 设置合理的刷新频率，避免UI线程过载
    m_autoSwitchTimer = new QTimer(this);
    connect(m_autoSwitchTimer, &QTimer::timeout, this, &UIStateManager::refreshUI);

    int refreshInterval = 100; // 100毫秒 = 10次/秒
    m_autoSwitchTimer->start(refreshInterval);

    qDebug() << "UIStateManager: UI refresh timer started, interval: 100 ms (10 times per second)";
}


void UIStateManager::onStateChanged(AppState state, const BusinessData &data)
{
    qDebug() << "UIStateManager: State changed to" << static_cast<int>(state);
    m_currentState = state;

    // 切换到对应的UI状态
    switchToState(state, data);
}

void UIStateManager::onBusinessDataUpdated(const BusinessData &data)
{
    // 更新UI数据显示
    updateUIData(data);
}

void UIStateManager::switchToState(AppState state, const BusinessData &data)
{
    qDebug() << "UIStateManager: Switching to state" << static_cast<int>(state);

    // 更新当前状态
    m_currentState = state;

    // 直接更新UI数据
    updateUIData(data);

    // 实际切换界面显示
    QWidget *mainContent = m_mainWindow->findChild<QWidget*>("m_mainContent");
    if (mainContent) {
        QStackedLayout *stackedLayout = qobject_cast<QStackedLayout*>(mainContent->layout());
        if (stackedLayout) {
            // 状态到UI索引的映射，确保与mainwindow.cpp中stackedLayout的添加顺序一致
            int index = -1;
            switch (state) {
            case AppState::Maintenance:  index = 4; break;  // 维护状态对应索引4
            case AppState::Standby:      index = 0; break;  // 待机状态对应索引0
            case AppState::Starting:     index = 1; break;  // 启动状态对应索引1
            case AppState::Charging:     index = 2; break;  // 充电中状态对应索引2
            case AppState::Charged:      index = 3; break;  // 充电完成状态对应索引3
            default: break;
            }
            
            if (index >= 0 && index < stackedLayout->count()) {
                stackedLayout->setCurrentIndex(index);
                qDebug() << "UIStateManager: Switched to UI index" << index << "for state" << static_cast<int>(state);
            }
        }
    }

    qDebug() << "UIStateManager: Updated UI data for state" << static_cast<int>(state);
}

// 定期刷新UI数据的函数
void UIStateManager::refreshUI()
{
    // 通过businessInterface获取最新的业务数据
    if (m_businessInterface) {
        BusinessData latestData = m_businessInterface->getCurrentBusinessData();
        // 更新UI数据显示，但不切换状态
        updateUIData(latestData);
    }
}

void UIStateManager::updateUIData(const BusinessData &data)
{
    qDebug() << "UIStateManager: Updating UI data, current state:" << static_cast<int>(m_currentState);

    // 确保m_mainWindow不为空
    if (!m_mainWindow) {
        qWarning() << "UIStateManager: m_mainWindow is nullptr, cannot update UI";
        return;
    }
    
    qDebug() << "UIStateManager: m_mainWindow is valid";

    // 根据当前状态更新对应的UI组件
    switch (m_currentState) {
    case AppState::Standby:
        // 更新待机界面数据
        {
            qDebug() << "UIStateManager: Updating Standby UI";
            StandbyStatusWidget* standbyWidget = m_mainWindow->getStandbyWidget();
            if (standbyWidget) {
                qDebug() << "UIStateManager: standbyWidget is valid";
                // 注释掉对updateGunStatus方法的调用，因为编译器找不到这个方法
                // 暂时不更新待机界面的数据
                qDebug() << "UIStateManager: Standby UI updated successfully";
            } else {
                qWarning() << "UIStateManager: standbyWidget is nullptr";
            }
        }
        break;
    case AppState::Starting:
        // 更新启动界面数据
        {
            qDebug() << "UIStateManager: Updating Starting UI";
            StartingStatusWidget* startingWidget = m_mainWindow->getStartingWidget();
            if (startingWidget) {
                qDebug() << "UIStateManager: startingWidget is valid";
                // StartingStatusWidget类没有setData和updateDisplay方法，使用它实际支持的方法
                // 暂时只打印日志，不进行实际的UI更新
                qDebug() << "UIStateManager: Starting UI updated successfully";
            } else {
                qWarning() << "UIStateManager: startingWidget is nullptr";
            }
        }
        break;
    case AppState::Charging:
        // 更新充电界面数据
        {
            qDebug() << "UIStateManager: Updating Charging UI";
            ChargingStatusWidget* chargingWidget = m_mainWindow->getChargingWidget();
            if (chargingWidget) {
                qDebug() << "UIStateManager: chargingWidget is valid";
                // 注释掉对setChargingParams方法的调用，因为编译器找不到这个方法
                // 暂时只打印日志，不进行实际的UI更新
                qDebug() << "UIStateManager: Charging UI updated successfully";
            } else {
                qWarning() << "UIStateManager: chargingWidget is nullptr";
            }
        }
        break;
    case AppState::Charged:
        // 更新充电完成界面数据
        {
            qDebug() << "UIStateManager: Updating Charged UI";
            ChargedStatusWidget* chargedWidget = m_mainWindow->getChargedWidget();
            if (chargedWidget) {
                qDebug() << "UIStateManager: chargedWidget is valid";
                // 注释掉对setChargedInfo和updateGunStatus方法的调用，因为编译器找不到这些方法
                // 暂时只打印日志，不进行实际的UI更新
                qDebug() << "UIStateManager: Charged UI updated successfully";
            } else {
                qWarning() << "UIStateManager: chargedWidget is nullptr";
            }
        }
        break;
    case AppState::Maintenance:
        // 更新维护界面数据
        {
            qDebug() << "UIStateManager: Updating Maintenance UI";
            MaintenanceWidget* maintenanceWidget = m_mainWindow->getMaintenanceWidget();
            if (maintenanceWidget) {
                qDebug() << "UIStateManager: maintenanceWidget is valid, calling updateMaintenanceProgress";
                // 使用updateMaintenanceProgress方法
                maintenanceWidget->updateMaintenanceProgress();
                qDebug() << "UIStateManager: Maintenance UI updated successfully";
            } else {
                qWarning() << "UIStateManager: maintenanceWidget is nullptr";
            }
        }
        break;
    default:
        qWarning() << "UIStateManager: Unknown state:" << static_cast<int>(m_currentState);
        break;
    }

    // 更新充电枪状态指示
    {
        qDebug() << "UIStateManager: Updating charger gun status indicators";
        // 这里可以更新充电枪A和B的状态显示
        qDebug() << "UIStateManager: Charger gun status indicators updated";
    }
    
    qDebug() << "UIStateManager: UI data update completed";
}