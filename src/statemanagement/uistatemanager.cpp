#include "uistatemanager.h"
#include <QDebug>
#include <QTimer>
#include <QStackedLayout>
#include <QWidget>
#include <QCoreApplication>
#include <QThread>
#include "../ui/mainwindow/mainwindow.h" // 包含我们自定义的MainWindow类（使用正确的相对路径）
#include "../ui/components/standbystatuswidget.h"
#include "../ui/components/startingstatuswidget.h"
#include "../ui/components/chargingstatuswidget.h"
#include "../ui/components/chargedstatuswidget.h"
#include "../ui/components/maintenancewidget.h"
#include "../../api/uistatedata.h" // 包含界面状态数据定义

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

    // 不在这里设置初始状态，让ChargerBusiness来设置

    // 设置合理的刷新频率，避免UI线程过载
    m_autoSwitchTimer = new QTimer(this);
    connect(m_autoSwitchTimer, &QTimer::timeout, this, &UIStateManager::refreshUI);

    int refreshInterval = 5000; // 5000毫秒 = 1次/5秒，进一步降低频率以避免闪屏和黑屏
    m_autoSwitchTimer->start(refreshInterval);

    qDebug() << "UIStateManager: UI refresh timer started, interval: 5000 ms (1 time per 5 seconds)";
}


void UIStateManager::onStateChanged(AppState state, const BusinessData &data)
{
    qDebug() << "UIStateManager: State changed to" << static_cast<int>(state);
    
    // 先记录旧状态，然后调用switchToState，让switchToState决定是否更新m_currentState
    AppState oldState = m_currentState;
    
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
    qDebug() << "UIStateManager: Current thread ID:" << QThread::currentThreadId();

    // 添加主窗口详细状态信息
    if (m_mainWindow) {
        qDebug() << "UIStateManager: MainWindow info - visible:" << m_mainWindow->isVisible() 
                 << "windowState:" << m_mainWindow->windowState()
                 << "isActiveWindow:" << m_mainWindow->isActiveWindow()
                 << "geometry:" << m_mainWindow->geometry();
        qDebug() << "UIStateManager: MainWindow updatesEnabled:" << m_mainWindow->updatesEnabled()
                 << "isMinimized:" << m_mainWindow->isMinimized()
                 << "isMaximized:" << m_mainWindow->isMaximized();
        qDebug() << "UIStateManager: MainWindow windowFlags:" << m_mainWindow->windowFlags();
    } else {
        qWarning() << "UIStateManager: m_mainWindow is nullptr in switchToState";
        return;
    }

    // 检查是否状态发生变化
    bool stateChanged = (m_currentState != state);
    
    if (stateChanged) {
        qDebug() << "UIStateManager: State change detected - old:" << static_cast<int>(m_currentState) << "new:" << static_cast<int>(state);
        // 更新当前状态
        m_currentState = state;
    }
    
    // 获取主内容区域
    QWidget *mainContent = m_mainWindow->findChild<QWidget*>("m_mainContent");
    if (mainContent) {
        qDebug() << "UIStateManager: Found mainContent widget";
        
        // 添加更详细的渲染调试信息
        qDebug() << "UIStateManager: mainContent geometry - x:" << mainContent->x() << "y:" << mainContent->y() 
                 << "width:" << mainContent->width() << "height:" << mainContent->height();
        qDebug() << "UIStateManager: mainContent visible:" << mainContent->isVisible() 
                 << "enabled:" << mainContent->isEnabled() 
                 << "updatesEnabled:" << mainContent->updatesEnabled()
                 << "autoFillBackground:" << mainContent->autoFillBackground()
                 << "hasHeightForWidth:" << mainContent->hasHeightForWidth();
        
        QStackedLayout *stackedLayout = qobject_cast<QStackedLayout*>(mainContent->layout());
        if (stackedLayout) {
            qDebug() << "UIStateManager: Found stackedLayout with" << stackedLayout->count() << "widgets";
            
            // 打印所有堆叠部件的信息
            for (int i = 0; i < stackedLayout->count(); i++) {
                QWidget *widget = stackedLayout->widget(i);
                if (widget) {
                    qDebug() << "UIStateManager: Widget at index" << i << "is" << widget->metaObject()->className()
                             << "visible:" << widget->isVisible()
                             << "updatesEnabled:" << widget->updatesEnabled();
                } else {
                    qDebug() << "UIStateManager: Widget at index" << i << "is null";
                }
            }
            
            // 状态到UI索引的映射，根据实际StackedLayout中的widget索引调整
            int index = -1;
            switch (state) {
            case AppState::Maintenance:  index = 4; break;  // 维护状态对应索引4
            case AppState::Standby:      index = 0; break;  // 待机状态对应索引0
            case AppState::Starting:     index = 1; break;  // 启动状态对应索引1
            case AppState::Charging:     index = 2; break;  // 充电中状态对应索引2
            case AppState::Charged:      index = 3; break;  // 充电完成状态对应索引3
            default: break;
            }
            
            // 特别添加调试信息，确保状态映射正确
            qDebug() << "UIStateManager: State to index mapping - Maintenance:4, Standby:0, Starting:1, Charging:2, Charged:3";

            qDebug() << "UIStateManager: Calculated index" << index << "for state" << static_cast<int>(state);
            if (index >= 0 && index < stackedLayout->count()) {
                // 无论状态是否变化，都确保当前显示的是正确的索引
                if (stackedLayout->currentIndex() != index) {
                    qDebug() << "UIStateManager: Setting stackedLayout current index to" << index;
                    
                    // 记录切换前后的状态
                    qDebug() << "UIStateManager: Before state change - current widget:" 
                             << (stackedLayout->currentWidget() ? stackedLayout->currentWidget()->metaObject()->className() : "null")
                             << "current index:" << stackedLayout->currentIndex();
                    
                    stackedLayout->setCurrentIndex(index);
                    
                    // 记录切换后的状态
                    qDebug() << "UIStateManager: After state change - current widget:" 
                             << (stackedLayout->currentWidget() ? stackedLayout->currentWidget()->metaObject()->className() : "null")
                             << "current index:" << stackedLayout->currentIndex();
                }
                
                // 获取当前显示的窗口部件并打印其类型名称
                QWidget *currentWidget = stackedLayout->currentWidget();
                if (currentWidget) {
                    qDebug() << "UIStateManager: Current widget is" << currentWidget->metaObject()->className();
                    
                    // 添加当前部件的详细信息
                    qDebug() << "UIStateManager: Current widget geometry - x:" << currentWidget->x() << "y:" << currentWidget->y() 
                             << "width:" << currentWidget->width() << "height:" << currentWidget->height();
                    qDebug() << "UIStateManager: Current widget visible:" << currentWidget->isVisible() 
                             << "enabled:" << currentWidget->isEnabled() 
                             << "updatesEnabled:" << currentWidget->updatesEnabled()
                             << "autoFillBackground:" << currentWidget->autoFillBackground()
                             << "sizePolicy:" << currentWidget->sizePolicy().horizontalPolicy() 
                             << "/" << currentWidget->sizePolicy().verticalPolicy();
                } else {
                    qWarning() << "UIStateManager: Current widget is null after state switch";
                }
                
                qDebug() << "UIStateManager: Switched to UI index" << index << "for state" << static_cast<int>(state);
            } else {
                qWarning() << "UIStateManager: Invalid index" << index << ", stackedLayout count is" << stackedLayout->count();
            }
        } else {
            qWarning() << "UIStateManager: stackedLayout is null, mainContent layout type:" << mainContent->layout()->metaObject()->className();
        }
    } else {
        qWarning() << "UIStateManager: mainContent is null";
    }
    
    // 强制刷新界面，无论状态是否变化
                if (mainContent) {
                    qDebug() << "UIStateManager: Forcing UI refresh";
                    // 强制打开更新
                    mainContent->setUpdatesEnabled(true);
                    mainContent->update();
                    mainContent->repaint(); // 强制立即重绘
                    
                    // 调用processEvents确保UI事件被处理
                    QCoreApplication::processEvents();
                    
                    // 确保当前窗口部件也被刷新
                    if (mainContent->layout() && qobject_cast<QStackedLayout*>(mainContent->layout())) {
                        QStackedLayout *stackedLayout = qobject_cast<QStackedLayout*>(mainContent->layout());
                        QWidget *currentWidget = stackedLayout->currentWidget();
                        if (currentWidget) {
                            qDebug() << "UIStateManager: Force refresh for widget" << currentWidget->metaObject()->className();
                            // 强制打开更新
                            currentWidget->setUpdatesEnabled(true);
                            currentWidget->update();
                            currentWidget->repaint();
                            
                            // 调用processEvents确保UI事件被处理
                            QCoreApplication::processEvents();
                        }
                    }
                }
    
    // 强制更新UI数据，无论状态是否变化
    qDebug() << "UIStateManager: Force updating UI data";
    updateUIData(data);
    
    qDebug() << "UIStateManager: State switching completed for state" << static_cast<int>(state);
}

// 定期刷新UI数据的函数
void UIStateManager::refreshUI()
{
    qDebug() << "UIStateManager: Triggering periodic UI refresh (every 5 seconds)";
    
    // 检查主窗口状态
    if (!m_mainWindow) {
        qWarning() << "UIStateManager: m_mainWindow is nullptr in refreshUI";
        return;
    }
    
    qDebug() << "UIStateManager: MainWindow status during refresh - visible:" << m_mainWindow->isVisible()
             << "updatesEnabled:" << m_mainWindow->updatesEnabled();
    
    // 获取mainContent部件状态
    QWidget *mainContent = m_mainWindow->findChild<QWidget*>("m_mainContent");
    if (mainContent) {
        qDebug() << "UIStateManager: mainContent status during refresh - visible:" << mainContent->isVisible()
                 << "updatesEnabled:" << mainContent->updatesEnabled();
        
        // 检查stackedLayout状态
        QStackedLayout *stackedLayout = qobject_cast<QStackedLayout*>(mainContent->layout());
        if (stackedLayout) {
            QWidget *currentWidget = stackedLayout->currentWidget();
            if (currentWidget) {
                qDebug() << "UIStateManager: Current widget during refresh is" << currentWidget->metaObject()->className()
                         << "visible:" << currentWidget->isVisible()
                         << "updatesEnabled:" << currentWidget->updatesEnabled();
            } else {
                qWarning() << "UIStateManager: Current widget is null during refresh";
            }
        } else {
            qWarning() << "UIStateManager: stackedLayout is null during refresh";
        }
    }
    
    // 通过businessInterface获取最新的业务数据
    if (m_businessInterface) {
        BusinessData latestData = m_businessInterface->getCurrentBusinessData();
        // 更新UI数据显示，但不切换状态
        updateUIData(latestData);
    }
    
    qDebug() << "UIStateManager: Periodic UI refresh completed";
        
        // 添加额外的检查和刷新
        if (m_mainWindow) {
            QWidget *mainContent = m_mainWindow->findChild<QWidget*>("m_mainContent");
            if (mainContent && mainContent->layout() && qobject_cast<QStackedLayout*>(mainContent->layout())) {
                QStackedLayout *stackedLayout = qobject_cast<QStackedLayout*>(mainContent->layout());
                QWidget *currentWidget = stackedLayout->currentWidget();
                if (currentWidget) {
                    qDebug() << "UIStateManager: Extra refresh during periodic update for widget" << currentWidget->metaObject()->className();
                    currentWidget->setUpdatesEnabled(true);
                    currentWidget->update();
                    currentWidget->repaint();
                    QCoreApplication::processEvents();
                }
            }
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

    // 检查当前显示的窗口部件状态
    QWidget *mainContent = m_mainWindow->findChild<QWidget*>("m_mainContent");
    if (mainContent) {
        QStackedLayout *stackedLayout = qobject_cast<QStackedLayout*>(mainContent->layout());
        if (stackedLayout) {
            QWidget *currentWidget = stackedLayout->currentWidget();
            if (currentWidget) {
                qDebug() << "UIStateManager: Current widget before data update -" << currentWidget->metaObject()->className()
                         << "visible:" << currentWidget->isVisible()
                         << "updatesEnabled:" << currentWidget->updatesEnabled();
            }
        }
    }

    // 根据当前状态更新对应的UI组件
    switch (m_currentState) {
    case AppState::Standby:
        // 更新待机界面数据
        {
            qDebug() << "UIStateManager: Updating Standby UI";
            StandbyStatusWidget* standbyWidget = m_mainWindow->getStandbyWidget();
            if (standbyWidget) {
                qDebug() << "UIStateManager: standbyWidget is valid -" << "visible:" << standbyWidget->isVisible()
                         << "updatesEnabled:" << standbyWidget->updatesEnabled();
                // 更新充电枪状态，通过gunId判断是否连接（gunId为0表示未连接，非0表示已连接）
                bool isConnected = (data.gunId > 0);
                qDebug() << "UIStateManager: Determined gun connection status from data - GunId:" << data.gunId << "Connected:" << isConnected;
                
                // 在更新状态前添加更多调试信息
                qDebug() << "UIStateManager: About to call updateGunStatus with parameter" << isConnected;
                standbyWidget->updateGunStatus(isConnected);
                
                // 强制刷新
                qDebug() << "UIStateManager: Force refreshing Standby widget after update";
                standbyWidget->update();
                standbyWidget->repaint();
                
                qDebug() << "UIStateManager: Standby UI updated successfully - Gun connected:" << isConnected;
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
                // 使用数据更新启动进度和二维码
                // 假设启动进度根据soc值估算
                int progress = static_cast<int>(data.soc) > 50 ? 70 : 30;
                startingWidget->updateProgress(progress);

                // 生成模拟的二维码数据
                QString qrCodeData = QString("CHARGE_GUN=%1&STATE=%2&SOC=%3")
                                    .arg(QString::number(data.gunId))
                                    .arg(static_cast<int>(m_currentState))
                                    .arg(static_cast<int>(data.soc));
                startingWidget->updateQrCode(qrCodeData);

                qDebug() << "UIStateManager: Starting UI updated successfully - Progress:" << progress;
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
                // 调用setChargingParams方法更新充电数据
                chargingWidget->setChargingParams(static_cast<int>(data.soc), data.current, data.voltage, data.chargingTime);
                qDebug() << "UIStateManager: Charging UI updated successfully with SOC: " << data.soc << ", Current: " << data.current << ", Voltage: " << data.voltage;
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

                // 模拟计算充电量和金额
                double chargedEnergy = (data.soc - 30.0) * 0.8; // 假设从30%充到当前电量，每1%约0.8kWh
                double chargedAmount = chargedEnergy * 1.5; // 假设电价1.5元/kWh

                // 设置充电完成信息
                chargedWidget->setChargedInfo(
                    chargedEnergy,
                    chargedAmount,
                    "2023/05/15 14:30", // 模拟开始时间
                    data.chargingTime,
                    30, // 模拟起始SOC
                    tr("自动充满终止")
                );

                // 更新充电枪状态
                chargedWidget->updateGunStatus(tr("%1 充电完成").arg(QString::number(data.gunId)));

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
                qDebug() << "UIStateManager: maintenanceWidget is valid";

                // 更新维护进度
                maintenanceWidget->updateMaintenanceProgress();

                // 根据当前电池电量设置维护信息
                QString maintenanceInfo;
                if (data.soc < 25) {
                    maintenanceInfo = tr("系统正在进行电池检测维护");
                } else if (data.soc < 50) {
                    maintenanceInfo = tr("系统正在进行充电枪校准");
                } else if (data.soc < 75) {
                    maintenanceInfo = tr("系统正在进行软件更新");
                } else {
                    maintenanceInfo = tr("系统正在进行最终测试");
                }
                maintenanceWidget->updateMaintenanceInfo(maintenanceInfo);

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