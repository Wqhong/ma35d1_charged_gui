#ifndef UISTATEMANAGER_H
#define UISTATEMANAGER_H

#include <QObject>
#include <QTimer>
#include "../interface/businessinterface.h"
#include "../../api/appstates.h"
#include "../ui/mainwindow/mainwindow.h" // 包含Status枚举定义
#include "../common/eventbus.h"          // 包含事件总线
#include "../common/applicationevents.h" // 包含应用事件类型

// 前向声明MainWindow类
class MainWindow;
class QStackedLayout;

/**
 * @brief UI状态管理器
 *
 * 负责接收状态变化事件并更新UI
 * 将UI操作通过事件总线转发给业务层
 * 实现UI和业务逻辑的解耦
 */
class UIStateManager : public QObject
{
    Q_OBJECT
public:
    explicit UIStateManager(MainWindow *mainWindow, BusinessInterface *businessInterface = nullptr, QObject *parent = nullptr);
    ~UIStateManager() override;

    // 初始化UI状态管理器
    void initialize();

    // 定期刷新UI数据
    void refreshUI();

private slots:
    // 处理状态变化
    void onStateChanged(AppState state, const BusinessData &data);

private:
    // 处理状态变化事件（通过事件总线接收）
    void handleStateChangedEvent(const StateChangedEvent& event);
    
    // 处理用户操作事件（通过事件总线接收）
    void handleUserActionEvent(const UserActionEvent& event);
    
    // 处理IPC连接状态变化事件（通过事件总线接收）
    void handleIPCConnectionChangedEvent(const IPCConnectionChangedEvent& event);
    
    // 处理系统消息事件（通过事件总线接收）
    void handleSystemMessageEvent(const SystemMessageEvent& event);

    // 切换到指定状态的UI
    void switchToState(AppState state, const BusinessData &data);

    // 更新UI数据
    void updateUIData(const BusinessData &data);

    // 主窗口指针
    MainWindow *m_mainWindow;

    // 业务接口指针（可选，用于兼容旧代码）
    BusinessInterface *m_businessInterface;

    // 每个充电枪的应用状态
    AppState m_gunStates[2];

    // 自动状态切换定时器
    QTimer *m_autoSwitchTimer;
};

#endif // UISTATEMANAGER_H