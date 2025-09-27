#ifndef UISTATEMANAGER_H
#define UISTATEMANAGER_H

#include <QObject>
#include <QTimer>
#include "../interface/businessinterface.h"
#include "../../api/appstates.h"
#include "../ui/mainwindow/mainwindow.h" // 包含Status枚举定义

// 前向声明MainWindow类
class MainWindow;
class QStackedLayout;

/**
 * @brief UI状态管理器
 *
 * 负责接收BusinessInterface的状态变化信号并更新UI
 * 将UI操作转发给BusinessInterface
 * 实现UI和业务逻辑的解耦
 */
class UIStateManager : public QObject
{
    Q_OBJECT
public:
    explicit UIStateManager(MainWindow *mainWindow, BusinessInterface *businessInterface, QObject *parent = nullptr);
    ~UIStateManager() override;

    // 初始化UI状态管理器
    void initialize();

    // 定期刷新UI数据
    void refreshUI();

private slots:
    // 处理状态变化
    void onStateChanged(AppState state, const BusinessData &data);

private:
    // 切换到指定状态的UI
    void switchToState(AppState state, const BusinessData &data);

    // 更新UI数据
    void updateUIData(const BusinessData &data);

    // 主窗口指针
    MainWindow *m_mainWindow;

    // 业务接口指针
    BusinessInterface *m_businessInterface;

    // 每个充电枪的应用状态
    AppState m_gunStates[2];

    // 自动状态切换定时器
    QTimer *m_autoSwitchTimer;
};

#endif // UISTATEMANAGER_H