#ifndef APPSTATEMANAGER_H
#define APPSTATEMANAGER_H

#include <QObject>
#include <QEvent>
#include "../ui/mainwindow/mainwindow.h"

/**
 * @brief 应用程序状态管理器
 * 
 * 负责管理应用程序的状态，接收外部事件（如鼠标点击）并更新状态
 * 将状态变化通知给主窗口，实现业务逻辑与UI的解耦
 */
class AppStateManager : public QObject
{
    Q_OBJECT

public:
    explicit AppStateManager(QObject *parent = nullptr);
    ~AppStateManager();

    /**
     * @brief 设置主窗口引用
     * @param mainWindow 主窗口指针
     */
    void setMainWindow(MainWindow *mainWindow);

    /**
     * @brief 处理鼠标点击事件，用于测试状态切换
     * @return 处理结果
     */
    bool handleMouseClick();

    /**
     * @brief 处理充电完成测试
     */
    void handleChargingCompletedTest();

    /**
     * @brief 设置当前状态
     * @param status 要设置的状态
     */
    void setState(MainWindow::Status status);

    /**
     * @brief 获取当前状态
     * @return 当前状态
     */
    MainWindow::Status getCurrentState() const;

private:
    // 主窗口指针
    MainWindow *m_mainWindow;
    
    // 当前状态
    MainWindow::Status m_currentState;
};

#endif // APPSTATEMANAGER_H