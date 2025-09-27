#include "uistatemanager.h"
#include "../log/logmanager.h"
#include "../../api/interfacedefinitions.h"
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
    , m_autoSwitchTimer(nullptr)
{
    // 初始化每个充电枪的状态
    for (int i = 0; i < 2; i++) {
        m_gunStates[i] = AppState::Standby;
    }
}

UIStateManager::~UIStateManager()
{
}

void UIStateManager::initialize()
{
    // 连接状态变化信号
    connect(m_businessInterface, &BusinessInterface::stateChanged, this, &UIStateManager::onStateChanged);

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

    int refreshInterval = 1000; // 1000毫秒 = 1次/秒，降低频率以避免闪屏
    m_autoSwitchTimer->start(refreshInterval);

    LOG_DEBUG("UIStateManager: UI refresh timer started, interval: 1000 ms (1 time per second)");
}


void UIStateManager::onStateChanged(AppState state, const BusinessData &data)
{
    LOG_DEBUG("UIStateManager: State changed to %d for gun %d", static_cast<int>(state), data.gunId);
    
    if (data.gunId < 1 || data.gunId > 2) {
        LOG_ERROR("UIStateManager: Invalid gun ID %d", data.gunId);
        return;
    }
    
    // 更新对应充电枪的状态
    m_gunStates[data.gunId - 1] = state;

    // 切换到对应的UI状态
    switchToState(state, data);
}

void UIStateManager::switchToState(AppState state, const BusinessData &data)
{
    LOG_DEBUG("UIStateManager: Switching to state %d for gun %d", static_cast<int>(state), data.gunId);

    if (data.gunId < 1 || data.gunId > 2) {
        LOG_ERROR("UIStateManager: Invalid gun ID %d", data.gunId);
        return;
    }
    
    // 直接更新UI数据
    updateUIData(data);

    // 将AppState映射到MainWindow::Status枚举
    MainWindow::Status status = MainWindow::Status::Standby;
    switch (state) {
    case AppState::Maintenance: status = MainWindow::Status::Maintenance; break;
    case AppState::Standby: status = MainWindow::Status::Standby; break;
    case AppState::Starting: status = MainWindow::Status::Starting; break;
    case AppState::Charging: status = MainWindow::Status::Charging; break;
    case AppState::Charged: status = MainWindow::Status::Charged; break;
    default: status = MainWindow::Status::Standby; break;
    }

    // 调用MainWindow的switchToState方法进行状态切换
    m_mainWindow->switchToState(data.gunId, status);

    LOG_DEBUG("UIStateManager: Updated UI data for state %d and gun %d", static_cast<int>(state), data.gunId);
}

// 定期刷新UI数据的函数
void UIStateManager::refreshUI()
{
    // 刷新UI的定时任务
    // 这里可以添加定时更新的逻辑，比如实时时钟等

    // 由于我们现在支持多充电枪，应该通过businessInterface获取最新数据
    if (m_businessInterface) {
        // 获取默认业务数据
        BusinessData defaultData = m_businessInterface->getCurrentBusinessData();
        
        // 为两个充电枪分别更新UI数据
        for (int gunId = 1; gunId <= 2; gunId++) {
            // 复制默认数据并修改gunId
            BusinessData latestData = defaultData;
            latestData.gunId = gunId;
            // 更新UI数据显示，但不切换状态
            updateUIData(latestData);
        }
    }
}

void UIStateManager::updateUIData(const BusinessData &data)
{
    if (data.gunId < 1 || data.gunId > 2) {
        LOG_ERROR("UIStateManager: Invalid gun ID %d", data.gunId);
        return;
    }
    
    LOG_DEBUG("UIStateManager: Updating UI data for gun %d, state: %d", data.gunId, static_cast<int>(m_gunStates[data.gunId - 1]));

    // 确保m_mainWindow不为空
    if (!m_mainWindow) {
        LOG_WARNING("UIStateManager: m_mainWindow is nullptr, cannot update UI");
        return;
    }

    // 更新充电枪状态
    m_mainWindow->updateGunStatus(data.gunId, data.gunState);

    // 根据充电枪的状态更新对应的UI组件
    AppState currentState = m_gunStates[data.gunId - 1];
    switch (currentState) {
    case AppState::Standby:
        // 更新待机界面数据
        {
            LOG_DEBUG("UIStateManager: Updating Standby UI for gun %d", data.gunId);
            StandbyStatusWidget* standbyWidget = m_mainWindow->getStandbyWidget(data.gunId);
            if (standbyWidget) {
                // 使用传入的BusinessData中的gunState来更新充电枪状态
                standbyWidget->updateGunStatus(data.gunState);
                LOG_DEBUG("UIStateManager: Standby UI updated successfully for gun %d - Gun state: %d", 
                         data.gunId, static_cast<int>(data.gunState));
            } else {
                LOG_WARNING("UIStateManager: standbyWidget is nullptr for gun %d", data.gunId);
            }
        }
        break;
    case AppState::Starting:
        // 更新启动界面数据
        {
            LOG_DEBUG("UIStateManager: Updating Starting UI for gun %d", data.gunId);
            StartingStatusWidget* startingWidget = m_mainWindow->getStartingWidget(data.gunId);
            if (startingWidget) {
                // 使用数据更新启动进度和二维码
                // 假设启动进度根据soc值估算
                int progress = static_cast<int>(data.soc) > 50 ? 70 : 30;
                startingWidget->updateProgress(progress, data.gunState);

                // 生成模拟的二维码数据
                QString qrCodeData = QString("CHARGE_GUN=%1&STATE=%2&SOC=%3")
                                    .arg(QString::number(data.gunId))
                                    .arg(static_cast<int>(currentState))
                                    .arg(static_cast<int>(data.soc));
                startingWidget->updateQrCode(qrCodeData);

                LOG_DEBUG("UIStateManager: Starting UI updated successfully for gun %d - Progress: %d", 
                         data.gunId, progress);
            } else {
                LOG_WARNING("UIStateManager: startingWidget is nullptr for gun %d", data.gunId);
            }
        }
        break;
    case AppState::Charging:
        // 更新充电界面数据
        {
            LOG_DEBUG("UIStateManager: Updating Charging UI for gun %d", data.gunId);
            ChargingStatusWidget* chargingWidget = m_mainWindow->getChargingWidget(data.gunId);
            if (chargingWidget) {
                // 调用setChargingParams方法更新充电数据
                chargingWidget->setChargingParams(static_cast<int>(data.soc), data.current, data.voltage, data.chargingTime);
                LOG_DEBUG("UIStateManager: Charging UI updated successfully for gun %d with SOC: %d, Current: %.2f, Voltage: %.2f",
                         data.gunId, static_cast<int>(data.soc), data.current, data.voltage);
            } else {
                LOG_WARNING("UIStateManager: chargingWidget is nullptr for gun %d", data.gunId);
            }
        }
        break;
    case AppState::Charged:
        // 更新充电完成界面数据
        {
            LOG_DEBUG("UIStateManager: Updating Charged UI for gun %d", data.gunId);
            ChargedStatusWidget* chargedWidget = m_mainWindow->getChargedWidget(data.gunId);
            if (chargedWidget) {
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
                    tr("自动充满终止"),
                    static_cast<int>(data.soc) // 使用实际接收到的SOC值
                );

                // 更新充电枪状态
                chargedWidget->updateGunStatus(tr("%1 充电完成").arg(QString::number(data.gunId)));

                LOG_DEBUG("UIStateManager: Charged UI updated successfully for gun %d", data.gunId);
            } else {
                LOG_WARNING("UIStateManager: chargedWidget is nullptr for gun %d", data.gunId);
            }
        }
        break;
    case AppState::Maintenance:
        // 更新维护界面数据
        {
            LOG_DEBUG("UIStateManager: Updating Maintenance UI for gun %d", data.gunId);
            MaintenanceWidget* maintenanceWidget = m_mainWindow->getMaintenanceWidget(data.gunId);
            if (maintenanceWidget) {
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

                LOG_DEBUG("UIStateManager: Maintenance UI updated successfully for gun %d", data.gunId);
            } else {
                LOG_WARNING("UIStateManager: maintenanceWidget is nullptr for gun %d", data.gunId);
            }
        }
        break;
    default:
        LOG_WARNING("UIStateManager: Unknown state: %d for gun %d", static_cast<int>(currentState), data.gunId);
        break;
    }

    LOG_DEBUG("UIStateManager: UI data update completed for gun %d", data.gunId);
}