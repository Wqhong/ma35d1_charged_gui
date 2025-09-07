#include "uistatemanager.h"
#include <QDebug>
#include <QTimer>
#include <QMainWindow>
#include <QStackedLayout>
#include <QWidget>

UIStateManager::UIStateManager(QMainWindow *mainWindow, BusinessInterface *businessInterface, QObject *parent)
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
    
    // 初始化自动状态切换定时器
    m_autoSwitchTimer = new QTimer(this);
    connect(m_autoSwitchTimer, &QTimer::timeout, this, &UIStateManager::autoSwitchState);
    
    // 每10秒自动切换一次状态
    m_autoSwitchTimer->start(10000);
    
    qDebug() << "UIStateManager: Auto state switch timer started, interval: 10 seconds";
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
    
    // 不再通过businessInterface触发状态变化，避免循环调用
    // UI状态切换现在由autoSwitchState方法直接处理
    qDebug() << "UIStateManager: Updated UI data for state" << static_cast<int>(state);
}

void UIStateManager::autoSwitchState()
{
    // 获取当前状态
    AppState currentState = m_currentState; // 直接使用本地状态
    
    // 循环切换状态：待机 -> 启动 -> 充电中 -> 充电完成 -> 维护 -> 待机
    AppState nextState;
    switch (currentState) {
    case AppState::Standby:
        nextState = AppState::Starting;
        break;
    case AppState::Starting:
        nextState = AppState::Charging;
        break;
    case AppState::Charging:
        nextState = AppState::Charged;
        break;
    case AppState::Charged:
        nextState = AppState::Maintenance;
        break;
    case AppState::Maintenance:
        nextState = AppState::Standby;
        break;
    default:
        nextState = AppState::Standby;
        break;
    }
    
    // 生成对应的业务数据
    BusinessData data;
    data.gunId = 1;
    switch (nextState) {
    case AppState::Standby:
        data.soc = 0;
        data.current = 0;
        data.voltage = 0;
        data.power = 0;
        data.energy = 0;
        data.chargingTime = 0;
        data.chargedAmount = 0;
        data.message = "待机状态，等待充电请求";
        break;
    case AppState::Starting:
        data.soc = 0;
        data.current = 0;
        data.voltage = 0;
        data.power = 0;
        data.energy = 0;
        data.chargingTime = 0;
        data.chargedAmount = 0;
        data.message = "系统启动中，准备充电";
        break;
    case AppState::Charging:
        data.soc = 50;
        data.current = 20;
        data.voltage = 380;
        data.power = data.current * data.voltage / 1000;
        data.energy = 25;
        data.chargingTime = 30;
        data.chargedAmount = data.energy * 1.5;
        data.message = "充电中，请不要断开连接";
        break;
    case AppState::Charged:
        data.soc = 100;
        data.current = 0;
        data.voltage = 0;
        data.power = 0;
        data.energy = 50;
        data.chargingTime = 60;
        data.chargedAmount = data.energy * 1.5;
        data.message = "充电完成，感谢使用";
        break;
    case AppState::Maintenance:
        data.soc = 0;
        data.current = 0;
        data.voltage = 0;
        data.power = 0;
        data.energy = 0;
        data.chargingTime = 0;
        data.chargedAmount = 0;
        data.message = "系统维护中，请稍后再试";
        break;
    }
    
    // 记录状态切换日志
    qDebug() << "UIStateManager: Auto state switching from" << static_cast<int>(currentState) << "to" << static_cast<int>(nextState);
    
    // 直接更新本地状态
    m_currentState = nextState;
    
    // 更新UI数据
    updateUIData(data);
    
    // 简化UI状态切换：直接使用QMetaObject::invokeMethod调用QStackedLayout的setCurrentIndex方法
    if (m_mainWindow) {
        // 将AppState转换为对应的整数值
        int mainWindowStatus = static_cast<int>(nextState);
        
        // 尝试直接获取m_mainContent部件
        QWidget *mainContent = m_mainWindow->findChild<QWidget*>("m_mainContent");
        if (mainContent) {
            // 尝试直接操作QStackedLayout
            QLayout *layout = mainContent->layout();
            if (layout) {
                QStackedLayout *stackedLayout = static_cast<QStackedLayout*>(layout);
                if (stackedLayout && mainWindowStatus >= 0 && mainWindowStatus < stackedLayout->count()) {
                    stackedLayout->setCurrentIndex(mainWindowStatus);
                    qDebug() << "UIStateManager: Successfully switched UI state to" << mainWindowStatus;
                } else {
                    qWarning() << "UIStateManager: Failed to switch UI state";
                }
            }
        }
    }
}

void UIStateManager::updateUIData(const BusinessData &data)
{
    qDebug() << "UIStateManager: Updating UI data";
    
    // 这里应该更新UI组件的数据显示
    // 由于实际UI组件的实现细节未知，这里只输出日志
    // 例如: 更新SOC显示、电流显示、电压显示等
}