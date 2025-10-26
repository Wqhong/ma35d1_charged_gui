#ifndef UISTATEMANAGER_H
#define UISTATEMANAGER_H

#include <QtCore/QObject>
#include <QtCore/QTimer>
#include <QString>
#include "../../../api/appstates.h"
#include "../../../api/interfacedefinitions.h"
#include "../ui/mainwindow/mainwindow.h" // 包含Status枚举定义
#include "../infrastructure/eventbus/eventbus.h"        // 包含事件总线
#include "../infrastructure/eventbus/applicationevents.h" // 包含应用事件类型

// 业务接口类前向声明
class BusinessInterface;

// 确保BusinessData结构体在头文件中可见
struct BusinessData;

// 为Qt元对象系统提供必要的声明
Q_DECLARE_METATYPE(AppState);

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
    ~UIStateManager();

    // 初始化UI状态管理器
    void initialize();

    // 定期刷新UI数据
    void refreshUI();
    
    // 获取当前UI状态
    AppState getCurrentState() const;

    // 发送用户操作事件
    void sendUserActionEvent(UserActionEvent::Action action, int gunId = -1);

    // 发送系统消息事件
    void sendSystemMessageEvent(SystemMessageEvent::MessageType type, const QString& title, const QString& message);
    
Q_SIGNALS:
    // UI状态变化信号
    void uiStateChanged(AppState state, const struct BusinessData& data);
    
    // 错误消息信号
    void errorMessage(const QString& message);

private Q_SLOTS:
    // 处理状态变化
    void onStateChanged(AppState state, const struct BusinessData &data);

private:
    // 处理状态变化事件（通过事件总线接收）
    void handleStateChangedEvent(const class StateChangedEvent& event);
    
    // 处理用户操作事件（通过事件总线接收）
    void handleUserActionEvent(const class UserActionEvent& event);
    
    // 处理IPC连接状态变化事件（通过事件总线接收）
    void handleIPCConnectionChangedEvent(const class IPCConnectionChangedEvent& event);
    
    // 处理系统消息事件（通过事件总线接收）
    void handleSystemMessageEvent(const class SystemMessageEvent& event);

    // 切换到指定状态的UI
    void switchToState(AppState state, const struct BusinessData &data);

    // 更新UI数据
    void updateUIData(const struct BusinessData &data);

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