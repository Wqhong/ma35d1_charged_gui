#include "uistatemanager.h"
#include <QObject>
#include "../infrastructure/logging/logmanager.h"
#include "../../../api/interfacedefinitions.h"
#include "../../../api/appstates.h"
#include <QTimer>
#include <QStackedLayout>
#include <QWidget>
#include "../ui/mainwindow/mainwindow.h" // 包含我们自定义的MainWindow类（使用正确的相对路径）
#include "../ui/components/standbystatuswidget.h"
#include "../ui/components/startingstatuswidget.h"
#include "../ui/components/chargingstatuswidget.h"
#include "../ui/components/chargedstatuswidget.h"
#include "../ui/components/maintenancewidget.h"
#include "../../../api/uistatedata.h" // 包含界面状态数据定义
#include "../infrastructure/eventbus/eventbus.h"     // 包含事件总线
#include "../infrastructure/eventbus/applicationevents.h" // 包含应用事件类型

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

    // 订阅事件总线中的事件
    EventBus::instance()->subscribe<StateChangedEvent>([this](const StateChangedEvent& event) {
        this->handleStateChangedEvent(event);
    });

    EventBus::instance()->subscribe<UserActionEvent>([this](const UserActionEvent& event) {
        this->handleUserActionEvent(event);
    });

    EventBus::instance()->subscribe<IPCConnectionChangedEvent>([this](const IPCConnectionChangedEvent& event) {
        this->handleIPCConnectionChangedEvent(event);
    });

    EventBus::instance()->subscribe<SystemMessageEvent>([this](const SystemMessageEvent& event) {
        this->handleSystemMessageEvent(event);
    });
}

// 注意：MainWindow指针在构造函数中已设置

// 初始化方法已在下面实现

UIStateManager::~UIStateManager()
{
    // 取消订阅所有事件
    EventBus::instance()->unsubscribeAllForType<StateChangedEvent>();
    EventBus::instance()->unsubscribeAllForType<UserActionEvent>();
    EventBus::instance()->unsubscribeAllForType<IPCConnectionChangedEvent>();
    EventBus::instance()->unsubscribeAllForType<SystemMessageEvent>();
}

void UIStateManager::initialize()
{
    // 设置合理的刷新频率，避免UI线程过载
    m_autoSwitchTimer = new QTimer(this);
    connect(m_autoSwitchTimer, &QTimer::timeout, this, &UIStateManager::refreshUI);

    int refreshInterval = 33; // 约33毫秒 = 30次/秒 (30Hz)，提高界面刷新率
    m_autoSwitchTimer->start(refreshInterval);

    LOG_DEBUG("UIStateManager: UI refresh timer started, interval: %d ms (30 times per second)", refreshInterval);

    // 如果有businessInterface，保持向后兼容
    if (m_businessInterface) {
        LOG_DEBUG("UIStateManager: Initializing with BusinessInterface for backward compatibility");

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
    } else {
        LOG_DEBUG("UIStateManager: Initializing with EventBus only");
        // 发布初始状态事件
        for (int i = 1; i <= 2; i++) {
            BusinessData data;
            data.gunId = i;
            data.gunState = ChargerDataTypes::GunState::DISCONNECTED;

            StateChangedEvent event(AppState::Standby, data);
            EventBus::instance()->publish(event);
        }
    }
}


void UIStateManager::onStateChanged(AppState state, const BusinessData &data)
{
    LOG_DEBUG("UIStateManager: State changed to %d for gun %d", static_cast<int>(state), data.gunId);

    if (data.gunId < 1 || data.gunId > 2) {
        LOG_ERROR("UIStateManager: Invalid gun ID %d", data.gunId);
        return;
    }

    // 直接调用switchToState更新UI
    switchToState(state, data);
}

void UIStateManager::switchToState(AppState state, const BusinessData &data)
{
    LOG_DEBUG("UIStateManager: Switching to state %d for gun %d", static_cast<int>(state), data.gunId);

    if (data.gunId < 1 || data.gunId > 2) {
        LOG_ERROR("UIStateManager: Invalid gun ID %d", data.gunId);
        return;
    }

    // 确保主窗口存在
    if (!m_mainWindow) {
        LOG_ERROR("UIStateManager: m_mainWindow is nullptr");
        return;
    }

    // 检查当前用户选择的充电枪
    int currentSelectedGun = m_mainWindow->getCurrentGunId();
    
    // 只在当前充电枪状态变化时才更新UI
    if (data.gunId == currentSelectedGun) {
        // 先更新充电枪状态
        m_gunStates[data.gunId - 1] = state;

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
        LOG_DEBUG("UIStateManager: Calling MainWindow::switchToState for gun %d, status %d", data.gunId, static_cast<int>(status));
        m_mainWindow->switchToState(data.gunId, status);

        // 更新UI数据
        updateUIData(data);
    } else {
        // 对于非当前选择的充电枪，只更新状态数据
        m_gunStates[data.gunId - 1] = state;
        // 更新充电枪状态显示
        m_mainWindow->updateGunStatus(data.gunId, data.gunState);
    }

    LOG_DEBUG("UIStateManager: Switching to state %d for gun %d", static_cast<int>(state), data.gunId);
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

        // 只更新实际收到数据的充电枪的UI，不复制数据给未启用的充电枪
        // 这样可以避免未启用的充电枪状态异常变化
        updateUIData(defaultData);

        // 发布充电参数更新事件
        if (defaultData.gunId >= 1 && defaultData.gunId <= 2) {
            ChargingParamsUpdatedEvent event(defaultData.gunId,
                                           defaultData.soc,
                                           defaultData.current,
                                           defaultData.voltage,
                                           defaultData.chargingTime);
            EventBus::instance()->publish(event);
        }
    } else {
        // 如果没有businessInterface，通过事件总线定期刷新UI
        for (int gunId = 1; gunId <= 2; gunId++) {
            BusinessData data;
            data.gunId = gunId;
            // 设置默认值
            data.soc = 0;
            data.current = 0;
            data.voltage = 0;
            data.chargingTime = 0;

            // 发布充电参数更新事件
            ChargingParamsUpdatedEvent event(gunId, data.soc, data.current, data.voltage, data.chargingTime);
            EventBus::instance()->publish(event);
        }
    }
}

void UIStateManager::updateUIData(const BusinessData &data)
{
    LOG_DEBUG("UIStateManager: Updating UI data for gun %d", data.gunId);

    if (!m_mainWindow) {
        LOG_ERROR("UIStateManager: m_mainWindow is nullptr");
        return;
    }

    if (data.gunId < 1 || data.gunId > 2) {
        LOG_ERROR("UIStateManager: Invalid gun ID %d in updateUIData", data.gunId);
        return;
    }

    // 获取当前用户选择的充电枪
    int currentSelectedGun = m_mainWindow->getCurrentGunId();
    
    // 记录更新的充电数据
    LOG_DEBUG("UIStateManager: Updating UI data for gun %d with voltage: %f, current: %f, soc: %d",
           data.gunId, data.voltage, data.current, static_cast<int>(data.soc));
    
    // 更新充电枪状态
    m_mainWindow->updateGunStatus(data.gunId, data.gunState);
    
    // 只有当数据属于当前选择的充电枪时才继续更新UI组件
    if (data.gunId != currentSelectedGun) {
        LOG_DEBUG("UIStateManager: Data belongs to non-selected gun %d (current selection: %d), skipping UI component update", 
              data.gunId, currentSelectedGun);
        return;
    }
    
    LOG_DEBUG("UIStateManager: Updating UI components for current gun %d, state: %d", 
          data.gunId, static_cast<int>(m_gunStates[data.gunId - 1]));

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

void UIStateManager::handleStateChangedEvent(const StateChangedEvent& event)
{
    LOG_DEBUG("UIStateManager: Handling state changed event to %d for gun %d",
             static_cast<int>(event.state), event.data.gunId);

    // 验证充电枪ID
    if (event.data.gunId >= 1 && event.data.gunId <= 2) {
        // 始终更新充电枪的状态数据
        m_gunStates[event.data.gunId - 1] = event.state;
        
        // 检查当前用户选择的充电枪
        int currentSelectedGun = m_mainWindow ? m_mainWindow->getCurrentGunId() : 1;
        
        if (event.data.gunId == currentSelectedGun) {
            // 只有当状态变化的充电枪是用户当前选择的充电枪时，才切换UI状态
            LOG_DEBUG("UIStateManager: Updating UI state for currently selected gun %d", currentSelectedGun);
            
            // 将AppState映射到MainWindow::Status枚举
            MainWindow::Status status = MainWindow::Status::Standby;
            switch (event.state) {
            case AppState::Maintenance: status = MainWindow::Status::Maintenance; break;
            case AppState::Standby: status = MainWindow::Status::Standby; break;
            case AppState::Starting: status = MainWindow::Status::Starting; break;
            case AppState::Charging: status = MainWindow::Status::Charging; break;
            case AppState::Charged: status = MainWindow::Status::Charged; break;
            default: status = MainWindow::Status::Standby; break;
            }
            
            // 调用MainWindow的switchToState方法进行状态切换
            if (m_mainWindow) {
                m_mainWindow->switchToState(event.data.gunId, status);
                // 更新UI数据
                updateUIData(event.data);
            }
        } else {
            // 对于非当前选择的充电枪，只更新数据但不切换UI显示
            LOG_DEBUG("UIStateManager: Updating data only for non-selected gun %d (current selection: %d)", 
                  event.data.gunId, currentSelectedGun);
            // 只更新充电枪状态
            if (m_mainWindow) {
                m_mainWindow->updateGunStatus(event.data.gunId, event.data.gunState);
            }
        }
    } else {
        LOG_ERROR("UIStateManager: Invalid gun ID %d in StateChangedEvent - valid range is 1-2", event.data.gunId);
    }
}

void UIStateManager::handleUserActionEvent(const UserActionEvent& event)
{
    LOG_DEBUG("UIStateManager: Handling user action event: %d, gunId: %d",
             static_cast<int>(event.action), event.gunId);

    if (!m_mainWindow) {
        LOG_WARNING("UIStateManager: m_mainWindow is nullptr, cannot handle user action");
        return;
    }

    // 验证充电枪ID的有效性
    if (event.action != UserActionEvent::ResetIPCConnection && event.action != UserActionEvent::ToggleFullScreen &&
        (event.gunId < 1 || event.gunId > 2)) {
        LOG_ERROR("UIStateManager: Invalid gun ID %d for user action %d",
                 event.gunId, static_cast<int>(event.action));
        return;
    }

    // 根据用户操作执行相应的UI操作
    switch (event.action) {
    case UserActionEvent::ScanCodeCharging:
        LOG_INFO("UIStateManager: User requested scan code charging for gun %d", event.gunId);
        m_mainWindow->setCurrentGunId(event.gunId);
        m_mainWindow->switchToScanCodeInterface();
        break;
    case UserActionEvent::ContinueCharging:
        LOG_INFO("UIStateManager: User requested continue charging for gun %d", event.gunId);
        m_mainWindow->setCurrentGunId(event.gunId);
        m_mainWindow->switchToState(event.gunId, MainWindow::Status::Starting);
        break;
    case UserActionEvent::ReturnToStandby:
        LOG_INFO("UIStateManager: User requested return to standby for gun %d", event.gunId);
        m_mainWindow->setCurrentGunId(event.gunId);
        m_mainWindow->switchToStandbyInterface();
        break;
    case UserActionEvent::ResetIPCConnection:
        LOG_INFO("UIStateManager: User requested reset IPC connection");
        m_mainWindow->resetIPCConnection();
        break;
    case UserActionEvent::ToggleFullScreen:
        LOG_INFO("UIStateManager: User requested toggle full screen");
        m_mainWindow->toggleFullScreen();
        break;
    default:
        LOG_WARNING("UIStateManager: Unknown user action: %d with gunId: %d",
                   static_cast<int>(event.action), event.gunId);
        break;
    }
}

void UIStateManager::handleIPCConnectionChangedEvent(const IPCConnectionChangedEvent& event)
{
    // 处理IPC连接状态变化
    switch (event.state) {
    case IPCConnectionChangedEvent::Connected: {
        LOG_DEBUG("IPC连接已建立: %s", qPrintable(event.message));
        // 发布系统消息事件
        SystemMessageEvent systemEvent(SystemMessageEvent::Success,
                                      "连接成功",
                                      "已成功连接到业务处理模块");
        EventBus::instance()->publish(systemEvent);
        break;
    }
    case IPCConnectionChangedEvent::Disconnected: {
        LOG_DEBUG("IPC连接已断开: %s", qPrintable(event.message));
        // 发布系统消息事件
        SystemMessageEvent disconnectEvent(SystemMessageEvent::Warning,
                                         "连接断开",
                                         "与业务处理模块的连接已断开");
        EventBus::instance()->publish(disconnectEvent);
        break;
    }
    case IPCConnectionChangedEvent::Connecting:
        LOG_DEBUG("正在建立IPC连接...: %s", qPrintable(event.message));
        break;
    case IPCConnectionChangedEvent::Error: {
        LOG_ERROR("IPC连接错误: %s", qPrintable(event.message));
        // 发布系统消息事件
        SystemMessageEvent errorEvent(SystemMessageEvent::Error,
                                    "连接错误",
                                    event.message);
        EventBus::instance()->publish(errorEvent);
        break;
    }
    default:
        LOG_WARNING("Unknown IPC connection state: %d", static_cast<int>(event.state));
        break;
    }
}

void UIStateManager::handleSystemMessageEvent(const SystemMessageEvent& event)
{
    // 处理系统消息
    LOG_DEBUG("System message event handled");

    // 这里可以添加消息弹窗或状态栏消息等UI反馈
    // 由于我们在UI层，可能需要在MainWindow中添加显示消息的方法
}