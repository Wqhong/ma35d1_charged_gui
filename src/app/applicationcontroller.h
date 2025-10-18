#ifndef APPLICATIONCONTROLLER_H
#define APPLICATIONCONTROLLER_H

#include <QtCore/QObject>
#include <QtWidgets/QApplication>
#include "../ui/mainwindow/mainwindow.h"
#include "../interface/businessinterface.h"
#include "../statemanagement/uistatemanager.h"
#include "../business/chargerbusiness.h"
#include "../infrastructure/eventbus/eventbus.h"     // 包含事件总线
#include "../infrastructure/eventbus/applicationevents.h" // 包含应用事件类型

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
    // 构造函数 - 支持依赖注入
    explicit ApplicationController(QApplication *app, 
                                  MainWindow *mainWindow = nullptr,
                                  BusinessInterface *businessInterface = nullptr,
                                  UIStateManager *uiStateManager = nullptr,
                                  ChargerBusiness *chargerBusiness = nullptr,
                                  QObject *parent = nullptr);
    
    ~ApplicationController() override;

    // 初始化应用程序组件
    bool initialize();
    
    // 启动应用程序
    int start();

public Q_SLOTS:
    // 重置IPC连接
    void resetIPCConnection();
    
    // 事件处理方法
    void handleUserActionEvent(const class UserActionEvent& event);
    void handleSystemMessageEvent(const class SystemMessageEvent& event);

private:
    // 设置字体和编码
    void setupFontAndEncoding();
    
    // 创建默认依赖项
    void createDefaultDependencies();
    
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
    
    // 标记是否需要清理依赖（如果是外部注入的则不清理）
    bool m_shouldCleanupMainWindow;
    bool m_shouldCleanupBusinessInterface;
    bool m_shouldCleanupUIStateManager;
    bool m_shouldCleanupChargerBusiness;
};

#endif // APPLICATIONCONTROLLER_H