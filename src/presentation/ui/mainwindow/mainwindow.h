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
#include <QTabWidget>
#include <QScreen>
#include <QDesktopWidget>

#include "../components/standbystatuswidget.h"
#include "../components/startingstatuswidget.h"
#include "../components/chargingstatuswidget.h"
#include "../components/chargedstatuswidget.h"
#include "../components/maintenancewidget.h"
#include "../../../application/usecases/chargerbusiness.h"
#include "../../../api/interfacedefinitions.h"
#include "../../../api/appstates.h"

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

public slots:
    // 更新时间显示
    void updateTime();
    
    // 处理全屏/窗口切换按钮点击
    void onFullScreenButtonClicked();

private:
    // 创建顶部状态栏
    void createTopBar();
    
    // 检查并适配屏幕分辨率
    void checkAndAdaptScreenResolution();
    
    // 重置窗口大小限制
    void resetWindowSizeConstraints();
    
public:
    // 切换全屏/窗口模式
    void toggleFullScreen();
    
    // 强制重新计算并调整窗口大小以适应内容
    void forceContentAdaptation();

    // 创建充电枪选择区域
    void createGunSelection();

    // 创建主内容区域
    void createMainContent();

    // 为指定充电枪创建状态界面
    void createGunUI(int gunId);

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

    // 充电枪状态界面映射 - 为每个充电枪创建独立的UI组件
    struct GunUIComponents {
        QStackedLayout *stackedLayout; // 每个充电枪的独立stack
        StandbyStatusWidget *standbyWidget;
        StartingStatusWidget *startingWidget;
        ChargingStatusWidget *chargingWidget;
        ChargedStatusWidget *chargedWidget;
        MaintenanceWidget *maintenanceWidget;
    };

    // 存储两个充电枪的UI组件
    GunUIComponents m_gunUIs[2]; // 索引0对应枪1，索引1对应枪2
    int m_currentGunId; // 当前选中的充电枪ID

    // 定时器用于更新时间
    QTimer *m_timeTimer;
    
    // 全屏状态标志
    bool m_isFullScreen;
    
    // 理想的窗口大小
    QSize m_idealSize;
    
    // 上次窗口大小（在进入全屏前）
    QSize m_lastWindowedSize;
    
    // 基准窗口大小（考虑所有充电枪界面的最大尺寸）
    int m_baseWidth;     // 基准宽度
    int m_baseHeight;    // 基准高度

    // 充电管理器
    ChargerBusiness *m_chargeManager;

public:
    // 设置充电管理器
    void setChargeManager(ChargerBusiness *chargeManager) {
        m_chargeManager = chargeManager;
    }

    // 根据充电枪ID获取对应状态的界面组件
    StandbyStatusWidget* getStandbyWidget(int gunId) const;
    StartingStatusWidget* getStartingWidget(int gunId) const;
    ChargingStatusWidget* getChargingWidget(int gunId) const;
    ChargedStatusWidget* getChargedWidget(int gunId) const;
    MaintenanceWidget* getMaintenanceWidget(int gunId) const;

    // 获取当前选中充电枪的状态界面组件
    StandbyStatusWidget* getCurrentStandbyWidget() const;
    StartingStatusWidget* getCurrentStartingWidget() const;
    ChargingStatusWidget* getCurrentChargingWidget() const;
    ChargedStatusWidget* getCurrentChargedWidget() const;
    MaintenanceWidget* getCurrentMaintenanceWidget() const;

    // 获取当前选中的充电枪ID
    int getCurrentGunId() const { return m_currentGunId; }

    // 设置当前选中的充电枪ID
    void setCurrentGunId(int gunId);

    // 更新充电枪状态
    void updateGunStatus(int gunId, ChargerDataTypes::GunState state);

    // 初始化界面组件之间的连接
    void initializeConnections();

    // 更新充电枪按钮选中状态
    void updateGunButtonSelection(int selectedGunId);

    // 切换到指定充电枪的指定状态界面
    void switchToState(int gunId, Status status);

    // 切换到扫码充电界面
    void switchToScanCodeInterface();

    // 切换到待机界面
    void switchToStandbyInterface();
    
    // 切换到启动界面
    void switchToStartingInterface();
    
    // 切换到充电界面
    void switchToChargingInterface();
    
    // 切换到维护界面
    void switchToMaintenanceInterface();
    
    // 显示错误消息
    void showErrorMessage(const QString& message);
    
    // 显示通知消息
    void showNotification(const QString& message);
};

#endif // MAINWINDOW_H