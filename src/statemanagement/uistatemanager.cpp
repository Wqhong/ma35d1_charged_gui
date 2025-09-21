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

    // 只有当状态真正改变时才执行UI切换操作
    if (m_currentState != state) {
        // 更新当前状态
        m_currentState = state;
        
        // 直接更新UI数据
        updateUIData(data);

        // 实际切换界面显示
        QWidget *mainContent = m_mainWindow->findChild<QWidget*>("m_mainContent");
        if (mainContent) {
            qDebug() << "UIStateManager: Found mainContent widget";
            QStackedLayout *stackedLayout = qobject_cast<QStackedLayout*>(mainContent->layout());
            if (stackedLayout) {
                qDebug() << "UIStateManager: Found stackedLayout with" << stackedLayout->count() << "widgets";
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

                qDebug() << "UIStateManager: Calculated index" << index << "for state" << static_cast<int>(state);
                if (index >= 0 && index < stackedLayout->count()) {
                    if (stackedLayout->currentIndex() != index) {
                        qDebug() << "UIStateManager: Setting stackedLayout current index to" << index;
                        stackedLayout->setCurrentIndex(index);
                        
                        // 强制刷新界面
                        mainContent->update();
                    }
                    
                    // 获取当前显示的窗口部件并打印其类型名称
                    QWidget *currentWidget = stackedLayout->currentWidget();
                    if (currentWidget) {
                        qDebug() << "UIStateManager: Current widget is" << currentWidget->metaObject()->className();
                    } else {
                        qDebug() << "UIStateManager: Current widget is null";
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
    } else {
        // 状态没有变化，只更新UI数据
        updateUIData(data);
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
                // 更新充电枪状态，通过gunId判断是否连接（gunId为0表示未连接，非0表示已连接）
                bool isConnected = (data.gunId > 0);
                qDebug() << "UIStateManager: Determined gun connection status from data - GunId:" << data.gunId << "Connected:" << isConnected;
                standbyWidget->updateGunStatus(isConnected);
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