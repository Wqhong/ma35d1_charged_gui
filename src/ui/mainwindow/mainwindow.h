#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStackedLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QDateTime>
#include <QEvent>

#include "../components/standbystatuswidget.h"
#include "../components/startingstatuswidget.h"
#include "../components/chargingstatuswidget.h"
#include "../components/chargedstatuswidget.h"
#include "../components/maintenancewidget.h"
#include "../../business/chargerbusiness.h"
#include "../../api/interfacedefinitions.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    enum class Status {
        Standby,
        Starting,
        Charging,
        Charged,
        Maintenance
    };

    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // 处理鼠标点击事件，用于测试状态切换
    bool eventFilter(QObject *watched, QEvent *event) override;

    // 处理窗口关闭事件
    void closeEvent(QCloseEvent *event) override;

    // 重置IPC连接
    void resetIPCConnection();

private slots:
    // 更新时间显示
    void updateTime();

private:
    // 创建顶部状态栏
    void createTopBar();

    // 创建充电枪选择区域
    void createGunSelection();

    // 创建主内容区域
    void createMainContent();

    // 顶部状态栏组件
    QWidget *m_topBar;
    QLabel *m_logoLabel;
    QLabel *m_timeLabel;
    QPushButton *m_languageButton;
    QPushButton *m_helpButton;
    QPushButton *m_settingsButton;
    QPushButton *m_networkButton;

    // 充电枪选择组件
    QWidget *m_gunSelection;
    QPushButton *m_gunAButton;
    QPushButton *m_gunBButton;

    // 主内容区域组件
    QWidget *m_mainContent;
    StandbyStatusWidget *m_standbyWidget;
    StartingStatusWidget *m_startingWidget;
    ChargingStatusWidget *m_chargingWidget;
    ChargedStatusWidget *m_chargedWidget;
    MaintenanceWidget *m_maintenanceWidget;

    // 定时器用于更新时间
    QTimer *m_timeTimer;

    // 充电管理器
    ChargerBusiness *m_chargeManager;

public:
    // 设置充电管理器
    void setChargeManager(ChargerBusiness *chargeManager) {
        m_chargeManager = chargeManager;
    }
    StandbyStatusWidget* getStandbyWidget() const { return m_standbyWidget; }
    StartingStatusWidget* getStartingWidget() const { return m_startingWidget; }
    ChargingStatusWidget* getChargingWidget() const { return m_chargingWidget; }
    ChargedStatusWidget* getChargedWidget() const { return m_chargedWidget; }
    MaintenanceWidget* getMaintenanceWidget() const { return m_maintenanceWidget; }

    // 更新充电枪A状态
    void updateGunAStatus(ChargerDataTypes::GunState state);

    // 更新充电枪B状态
    void updateGunBStatus(ChargerDataTypes::GunState state);

    // 初始化界面组件之间的连接
    void initializeConnections();

    // 切换到扫码充电界面
    void switchToScanCodeInterface();

    // 切换到待机界面
    void switchToStandbyInterface();
};

#endif // MAINWINDOW_H