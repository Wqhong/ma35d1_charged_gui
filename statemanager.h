#ifndef STATEMANAGER_H
#define STATEMANAGER_H

#include <QObject>
#include <QMap>
#include <QStackedLayout>
#include "mainwindow.h"
#include "ui/components/basewidget.h"
#include "business/chargemanager.h"

class MainWindow;
class BaseWidget;
class ChargeManager;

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
    ChargeManager *m_chargeManager;
};

#endif // STATEMANAGER_H