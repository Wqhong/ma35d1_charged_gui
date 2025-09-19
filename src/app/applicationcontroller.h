#ifndef APPLICATIONCONTROLLER_H
#define APPLICATIONCONTROLLER_H

#include <QObject>
#include <QApplication>
#include "../ui/mainwindow/mainwindow.h"
#include "../interface/businessinterface.h"
#include "../statemanagement/uistatemanager.h"
#include "../business/chargerbusiness.h"

/**
 * @brief 应用程序控制器
 * 
 * 负责管理应用程序的生命周期、初始化各个组件、
 * 协调UI和业务逻辑之间的交互
 */
class ApplicationController : public QObject
{
    Q_OBJECT

public:
    explicit ApplicationController(QApplication *app, QObject *parent = nullptr);
    ~ApplicationController();

    /**
     * @brief 初始化应用程序
     * @return 是否初始化成功
     */
    bool initialize();

    /**
     * @brief 启动应用程序
     * @return 应用程序退出码
     */
    int start();
    
    /**
     * @brief 重置IPC连接
     * 
     * 允许在不重启应用程序的情况下重置与测试进程的连接
     * 用于实现GUI进程的独立复位功能
     */
    void resetIPCConnection();

private:
    // 设置应用程序字体和编码
    void setupFontAndEncoding();

    // 应用程序实例
    QApplication *m_application;
    
    // 主窗口
    MainWindow *m_mainWindow;
    
    // 业务接口
    BusinessInterface *m_businessInterface;
    
    // UI状态管理器
    UIStateManager *m_uiStateManager;
    
    // 充电桩业务逻辑
    ChargerBusiness *m_chargerBusiness;
};

#endif // APPLICATIONCONTROLLER_H