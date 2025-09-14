#ifndef STATEMANAGER_H
#define STATEMANAGER_H

#include <QObject>
#include <QMap>
#include <QStackedLayout>
#include "../ui/mainwindow/mainwindow.h"
#include "../ui/components/basewidget.h"
#include "../business/chargerbusiness.h"

class BaseWidget;
class ChargerBusiness;

class StateManager : public QObject
{
    Q_OBJECT

public:
    explicit StateManager(QObject *parent = nullptr);
    ~StateManager();

    // 初始化状态管理器
    void initialize(MainWindow *mainWindow);

    // 切换到指定状态
    void switchToState(MainWindow::Status status);

    // 获取当前状态
    MainWindow::Status currentState() const;

    // 测试方法：手动触发充电完成
    void testChargingCompleted();

private slots:
    // 处理从状态窗口发出的信号
    void handleReturnToStandby();
    void handleContinueCharging();

private:
    // 主窗口指针
    MainWindow *m_mainWindow;

    // 当前状态
    MainWindow::Status m_currentStatus;

    // 主内容区域的栈布局
    QStackedLayout *m_mainLayout;

    // 状态窗口映射
    QMap<MainWindow::Status, BaseWidget*> m_stateWidgets;

    // 充电管理器指针
    ChargerBusiness *m_chargeManager;

    // 跟踪充电是否已完成
    bool m_isChargingCompleted;
};

#endif // STATEMANAGER_H