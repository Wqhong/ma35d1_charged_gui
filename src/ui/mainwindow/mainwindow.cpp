#include "mainwindow.h"
#include "../components/standbystatuswidget.h"
#include "../components/startingstatuswidget.h"
#include "../components/chargingstatuswidget.h"
#include "../components/chargedstatuswidget.h"
#include "../components/maintenancewidget.h"
#include "../../business/chargerbusiness.h"
#include <QApplication>
#include <QStyleFactory>
#include <QKeyEvent>
#include <QScreen>
#include <QDesktopWidget>
#include "../../log/logmanager.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_topBar(nullptr)
    , m_logoLabel(nullptr)
    , m_timeLabel(nullptr)
    , m_languageButton(nullptr)
    , m_helpButton(nullptr)
    , m_settingsButton(nullptr)
    , m_networkButton(nullptr)
    , m_gunSelection(nullptr)
    , m_gunAButton(nullptr)
    , m_gunBButton(nullptr)
    , m_mainContent(nullptr)
    , m_timeTimer(nullptr)
    , m_chargeManager(nullptr)
    , m_currentGunId(1)
{
    // 初始化充电枪UI组件
    for (int i = 0; i < 2; i++) {
        m_gunUIs[i].stackedLayout = nullptr;
        m_gunUIs[i].standbyWidget = nullptr;
        m_gunUIs[i].startingWidget = nullptr;
        m_gunUIs[i].chargingWidget = nullptr;
        m_gunUIs[i].chargedWidget = nullptr;
        m_gunUIs[i].maintenanceWidget = nullptr;
    }

    // 自动获取屏幕分辨率并设置窗口大小
    // 优先使用QScreen类(Qt 5+)获取分辨率
    int screenWidth = 800;
    int screenHeight = 480;

#if (QT_VERSION >= QT_VERSION_CHECK(5, 0, 0))
    // 使用Qt 5及以上版本的QScreen API
    QScreen *primaryScreen = QGuiApplication::primaryScreen();
    if (primaryScreen) {
        QRect screenGeometry = primaryScreen->geometry();
        screenWidth = screenGeometry.width();
        screenHeight = screenGeometry.height();
        LOG_INFO(QString("MainWindow: 使用QScreen获取屏幕分辨率成功 - 宽度: %1, 高度: %2").arg(screenWidth).arg(screenHeight));
    } else {
        LOG_WARNING("MainWindow: 无法获取主屏幕信息，使用默认分辨率");
    }
#else
    // 兼容Qt 4版本使用QDesktopWidget
    QDesktopWidget *desktopWidget = QApplication::desktop();
    if (desktopWidget) {
        QRect screenGeometry = desktopWidget->screenGeometry();
        screenWidth = screenGeometry.width();
        screenHeight = screenGeometry.height();
        LOG_INFO(QString("MainWindow: 使用QDesktopWidget获取屏幕分辨率成功 - 宽度: %1, 高度: %2").arg(screenWidth).arg(screenHeight));
    } else {
        LOG_WARNING("MainWindow: 无法获取桌面信息，使用默认分辨率");
    }
#endif

    // 设置窗口大小为屏幕分辨率
    resize(screenWidth, screenHeight);

    // 输出设置后的窗口大小日志
    LOG_INFO(QString("MainWindow: 窗口大小已设置为 - 宽度: %1, 高度: %2").arg(screenWidth).arg(screenHeight));

    // 创建中心部件
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 创建顶部状态栏
    createTopBar();
    mainLayout->addWidget(m_topBar);

    // 创建充电枪选择区域和主内容区域的水平布局
    QHBoxLayout *bottomLayout = new QHBoxLayout();
    bottomLayout->setContentsMargins(0, 0, 0, 0);
    bottomLayout->setSpacing(0);
    mainLayout->addLayout(bottomLayout);

    // 创建充电枪选择区域
    createGunSelection();
    bottomLayout->addWidget(m_gunSelection);

    // 创建主内容区域
    createMainContent();
    bottomLayout->addWidget(m_mainContent, 1);

    // 初始化定时器更新时间
    m_timeTimer = new QTimer(this);
    connect(m_timeTimer, &QTimer::timeout, this, &MainWindow::updateTime);
    m_timeTimer->start(1000); // 每秒更新一次
    updateTime(); // 立即更新一次

    // 充电管理器将由ApplicationController设置

    // 初始化界面组件之间的连接
    initializeConnections();
}

MainWindow::~MainWindow()
{
    // 清理资源
    delete m_timeTimer;
}

// 事件过滤器已移除，测试功能现在由外部的MouseEventFilter处理
bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::updateTime()
{
    QDateTime currentTime = QDateTime::currentDateTime();
    m_timeLabel->setText(currentTime.toString("yyyy/MM/dd HH:mm:ss"));
}

// 更新充电枪按钮选中状态
void MainWindow::updateGunButtonSelection(int selectedGunId)
{
    // 根据选中状态设置不同的样式，移除边框样式避免出现细细的黄色线
    QString aGunStyle = "background-color: #e0e0e0;";
    QString bGunStyle = "background-color: #e0e0e0;";

    // 选中的边框样式
    QString selectedBorder = "border: 3px solid #FFD700;";
    QString unselectedBorder = "border: 2px solid #BDBDBD;"; // 浅灰色边框，使未选中按钮也有明显轮廓

    // 如果选中充电枪A，背景色与主内容区一致
    if (selectedGunId == 1) {
        aGunStyle = QString("background-color: #f8f8f8; font-weight: bold; %1; border-radius: 10px;").arg(selectedBorder);
        bGunStyle = QString("background-color: #e0e0e0; %1; border-radius: 10px;").arg(unselectedBorder);
        m_gunSelection->setStyleSheet("background-color: #e0e0e0;");
    }
    // 如果选中充电枪B，背景色与主内容区一致
    else {
        aGunStyle = QString("background-color: #e0e0e0; %1; border-radius: 10px;").arg(unselectedBorder);
        bGunStyle = QString("background-color: #f8f8f8; font-weight: bold; %1; border-radius: 10px;").arg(selectedBorder);
        m_gunSelection->setStyleSheet("background-color: #e0e0e0;");
    }

    // 应用样式
    m_gunAButton->setStyleSheet(aGunStyle);
    m_gunBButton->setStyleSheet(bGunStyle);
}

// 处理窗口关闭事件
void MainWindow::closeEvent(QCloseEvent *event)
{
    // 停止定时器
    if (m_timeTimer && m_timeTimer->isActive()) {
        m_timeTimer->stop();
    }

    // 接受关闭事件
    event->accept();
}

void MainWindow::resetIPCConnection()
{
    LOG_INFO("MainWindow: 触发IPC连接重置");

    if (m_chargeManager) {
        m_chargeManager->resetIPCConnection();
    } else {
        LOG_WARNING("MainWindow: 充电管理器不存在，无法重置IPC连接");
    }
}

void MainWindow::createTopBar()
{
    m_topBar = new QWidget(this);
    m_topBar->setFixedHeight(40);
    m_topBar->setStyleSheet("background-color: #f0f0f0;");

    QHBoxLayout *layout = new QHBoxLayout(m_topBar);
    layout->setContentsMargins(10, 0, 10, 0);

    // LOGO
    m_logoLabel = new QLabel(tr("LOGO"));
    m_logoLabel->setStyleSheet("font-weight: bold; font-size: 16px;");
    layout->addWidget(m_logoLabel);

    // 占位符
    layout->addStretch();

    // 语言按钮
    m_languageButton = new QPushButton(tr("语言"));
    m_languageButton->setFixedSize(60, 30);
    layout->addWidget(m_languageButton);

    // 帮助按钮
    m_helpButton = new QPushButton(tr("?"));
    m_helpButton->setFixedSize(30, 30);
    layout->addWidget(m_helpButton);

    // 设置按钮
    m_settingsButton = new QPushButton(tr("设置"));
    m_settingsButton->setFixedSize(60, 30);
    layout->addWidget(m_settingsButton);

    // 网络按钮
    m_networkButton = new QPushButton(tr("网络"));
    m_networkButton->setFixedSize(60, 30);
    layout->addWidget(m_networkButton);

    // 时间显示
    m_timeLabel = new QLabel();
    m_timeLabel->setStyleSheet("font-size: 14px;");
    layout->addWidget(m_timeLabel);
}

void MainWindow::createGunSelection()
{
    m_gunSelection = new QWidget(this);
    m_gunSelection->setFixedWidth(130);
    m_gunSelection->setStyleSheet("background-color: #e0e0e0;");

    QVBoxLayout *layout = new QVBoxLayout(m_gunSelection);
    layout->setContentsMargins(15, 30, 0, 10); // 右侧无边距，实现与主内容区的连通
    layout->setSpacing(30);

    // 充电枪A按钮
    m_gunAButton = new QPushButton(tr("充电枪A\n离线"));
    m_gunAButton->setFixedSize(100, 80);
    m_gunAButton->setStyleSheet("background-color: #f8f8f8; font-weight: bold; font-family: SimHei; font-size: 12px; text-align: center;");
    layout->addWidget(m_gunAButton);

    // 充电枪B按钮
    m_gunBButton = new QPushButton(tr("充电枪B\n离线"));
    m_gunBButton->setFixedSize(100, 80);
    m_gunBButton->setStyleSheet("background-color: #e0e0e0; font-family: SimHei; font-size: 12px; text-align: center;");
    layout->addWidget(m_gunBButton);

    // 连接按钮点击信号
    connect(m_gunAButton, &QPushButton::clicked, this, [this]() { setCurrentGunId(1); });
    connect(m_gunBButton, &QPushButton::clicked, this, [this]() { setCurrentGunId(2); });

    // 占位符
    layout->addStretch();

    // 初始化时设置第一个充电枪为选中状态
    updateGunButtonSelection(1);
}

void MainWindow::createMainContent()
{
    m_mainContent = new QWidget(this);
    m_mainContent->setObjectName("m_mainContent");
    m_mainContent->setStyleSheet("background-color: #f8f8f8;");

    QVBoxLayout *layout = new QVBoxLayout(m_mainContent);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // 为两个充电枪创建独立的UI组件
    createGunUI(1); // 充电枪1
    createGunUI(2); // 充电枪2

    // 默认显示充电枪1的待机界面
    switchToState(1, Status::Standby);
}

void MainWindow::createGunUI(int gunId)
{
    int index = gunId - 1; // 0对应枪1，1对应枪2
    if (index < 0 || index >= 2) {
        LOG_ERROR("MainWindow: Invalid gun ID %d", gunId);
        return;
    }

    // 创建堆叠布局
    m_gunUIs[index].stackedLayout = new QStackedLayout();
    m_gunUIs[index].stackedLayout->setContentsMargins(0, 0, 0, 0);
    m_gunUIs[index].stackedLayout->setSpacing(0);

    // 创建各个状态窗口
    m_gunUIs[index].standbyWidget = new StandbyStatusWidget(m_mainContent);
    m_gunUIs[index].startingWidget = new StartingStatusWidget(m_mainContent);
    m_gunUIs[index].chargingWidget = new ChargingStatusWidget(m_mainContent);
    m_gunUIs[index].chargedWidget = new ChargedStatusWidget(m_mainContent);
    m_gunUIs[index].maintenanceWidget = new MaintenanceWidget(m_mainContent);

    // 添加到布局
    m_gunUIs[index].stackedLayout->addWidget(m_gunUIs[index].standbyWidget);
    m_gunUIs[index].stackedLayout->addWidget(m_gunUIs[index].startingWidget);
    m_gunUIs[index].stackedLayout->addWidget(m_gunUIs[index].chargingWidget);
    m_gunUIs[index].stackedLayout->addWidget(m_gunUIs[index].chargedWidget);
    m_gunUIs[index].stackedLayout->addWidget(m_gunUIs[index].maintenanceWidget);

    // 将堆叠布局添加到主内容区域的布局
    if (QVBoxLayout *mainLayout = qobject_cast<QVBoxLayout*>(m_mainContent->layout())) {
        QWidget *stackWidget = new QWidget(m_mainContent);
        stackWidget->setLayout(m_gunUIs[index].stackedLayout);
        stackWidget->setObjectName(QString("gun%1Stack").arg(gunId));
        stackWidget->setVisible(gunId == 1); // 默认只显示枪1的界面
        mainLayout->addWidget(stackWidget);
    }
}

StandbyStatusWidget* MainWindow::getStandbyWidget(int gunId) const
{
    int index = gunId - 1;
    if (index < 0 || index >= 2) {
        LOG_ERROR("MainWindow: Invalid gun ID %d in getStandbyWidget", gunId);
        return nullptr;
    }
    return m_gunUIs[index].standbyWidget;
}

StartingStatusWidget* MainWindow::getStartingWidget(int gunId) const
{
    int index = gunId - 1;
    if (index < 0 || index >= 2) {
        LOG_ERROR("MainWindow: Invalid gun ID %d in getStartingWidget", gunId);
        return nullptr;
    }
    return m_gunUIs[index].startingWidget;
}

ChargingStatusWidget* MainWindow::getChargingWidget(int gunId) const
{
    int index = gunId - 1;
    if (index < 0 || index >= 2) {
        LOG_ERROR("MainWindow: Invalid gun ID %d in getChargingWidget", gunId);
        return nullptr;
    }
    return m_gunUIs[index].chargingWidget;
}

ChargedStatusWidget* MainWindow::getChargedWidget(int gunId) const
{
    int index = gunId - 1;
    if (index < 0 || index >= 2) {
        LOG_ERROR("MainWindow: Invalid gun ID %d in getChargedWidget", gunId);
        return nullptr;
    }
    return m_gunUIs[index].chargedWidget;
}

MaintenanceWidget* MainWindow::getMaintenanceWidget(int gunId) const
{
    int index = gunId - 1;
    if (index < 0 || index >= 2) {
        LOG_ERROR("MainWindow: Invalid gun ID %d in getMaintenanceWidget", gunId);
        return nullptr;
    }
    return m_gunUIs[index].maintenanceWidget;
}

StandbyStatusWidget* MainWindow::getCurrentStandbyWidget() const
{
    return getStandbyWidget(m_currentGunId);
}

StartingStatusWidget* MainWindow::getCurrentStartingWidget() const
{
    return getStartingWidget(m_currentGunId);
}

ChargingStatusWidget* MainWindow::getCurrentChargingWidget() const
{
    return getChargingWidget(m_currentGunId);
}

ChargedStatusWidget* MainWindow::getCurrentChargedWidget() const
{
    return getChargedWidget(m_currentGunId);
}

MaintenanceWidget* MainWindow::getCurrentMaintenanceWidget() const
{
    return getMaintenanceWidget(m_currentGunId);
}

void MainWindow::setCurrentGunId(int gunId)
{
    if (gunId < 1 || gunId > 2) {
        LOG_ERROR("MainWindow: Invalid gun ID %d in setCurrentGunId", gunId);
        return;
    }

    m_currentGunId = gunId;

    // 更新按钮选中状态
    updateGunButtonSelection(gunId);

    // 更新主内容区域的背景色，移除边框样式以避免出现细细的黄色线
    m_mainContent->setStyleSheet("background-color: #f8f8f8;");

    // 先隐藏所有充电枪界面，然后再显示选中的界面
    // 这样可以确保在调整大小时，窗口完全基于新内容计算
    for (int i = 0; i < 2; i++) {
        if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(i + 1))) {
            stackWidget->setVisible(false);
        }
    }

    // 显示选中的充电枪界面
    if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(gunId))) {
        stackWidget->setVisible(true);
    }

    // 窗口大小应该根据内容自适应，而不是硬编码固定值
    // 只设置最小尺寸以确保基本可用性，不限制最大尺寸
    // 这样可以保证各种状态的界面都能完整显示
    this->setMinimumSize(800, 480); // 设置最小窗口大小，确保不会太小
    this->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX); // 不限制最大窗口大小，允许根据内容自适应

    // 强制布局更新并调整窗口大小
    this->layout()->update();
    this->adjustSize(); // 让窗口根据当前内容重新计算合适的大小
    this->adjustSize(); // 再次调用以确保完全适应

    LOG_DEBUG("MainWindow: Switched to gun %d", m_currentGunId);
}

void MainWindow::updateGunStatus(int gunId, ChargerDataTypes::GunState state)
{
    QPushButton *button = nullptr;
    QString gunName = (gunId == 1) ? "A枪" : "B枪";

    if (gunId == 1) {
        button = m_gunAButton;
    } else if (gunId == 2) {
        button = m_gunBButton;
    }

    if (!button) {
        LOG_ERROR("MainWindow: Invalid gun ID %d", gunId);
        return;
    }

    QString statusText;
    QString backgroundColor;

    // 根据状态设置文本描述和背景颜色
    switch (state) {
    case ChargerDataTypes::GunState::OFFLINE:
        statusText = tr("%1\n离线").arg(gunName);
        backgroundColor = "#9E9E9E"; // 灰色
        break;
    case ChargerDataTypes::GunState::DISCONNECTED:
        statusText = tr("%1\n未连接").arg(gunName);
        backgroundColor = "#4CAF50"; // 深绿色
        break;
    case ChargerDataTypes::GunState::CONNECTED:
        statusText = tr("%1\n已连接").arg(gunName);
        backgroundColor = "#4CAF50"; // 深绿色
        break;
    case ChargerDataTypes::GunState::CHARGING:
        statusText = tr("%1\n充电中").arg(gunName);
        backgroundColor = "#FF9800"; // 橙黄色
        break;
    case ChargerDataTypes::GunState::CHARGED:
        statusText = tr("%1\n充电完成").arg(gunName);
        backgroundColor = "#FF9800"; // 橙黄色
        break;
    case ChargerDataTypes::GunState::UNRETURNED:
        statusText = tr("%1\n未归位").arg(gunName);
        backgroundColor = "#f44336"; // 红色
        break;
    default:
        statusText = tr("%1\n未知状态").arg(gunName);
        backgroundColor = "#9E9E9E"; // 灰色
        break;
    }

    // 获取当前按钮的边框样式
    QString borderStyle = "";
    if (gunId == m_currentGunId) {
        borderStyle = "border: 3px solid #FFD700;";
    } else {
        borderStyle = "border: 2px solid transparent;";
    }

    // 设置按钮文本和样式（保留选中状态的边框）
    button->setText(statusText);
    button->setStyleSheet(
        QString("QPushButton { background-color: %1; border-radius: 10px; color: white; font-weight: bold; %2 }").arg(backgroundColor, borderStyle) +
        QString("QPushButton:hover { background-color: %1; }").arg(backgroundColor)
    );

    // 强制刷新按钮
    button->update();
    button->repaint();
}

void MainWindow::initializeConnections()
{
    // 为两个充电枪都连接信号
    for (int gunId = 1; gunId <= 2; gunId++) {
        // 连接待机界面的扫码充电按钮信号到MainWindow的槽函数
        if (StandbyStatusWidget *standbyWidget = getStandbyWidget(gunId)) {
            connect(standbyWidget, &StandbyStatusWidget::scanCodeChargingClicked,
                    [this, gunId]() {
                        // 确保当前选中的是该充电枪
                        if (m_currentGunId != gunId) {
                            setCurrentGunId(gunId);
                        }
                        switchToScanCodeInterface();
                    });
        }

        // 连接充电完成界面的按钮信号
        if (ChargedStatusWidget *chargedWidget = getChargedWidget(gunId)) {
            // 继续充电按钮跳转到扫码界面
            connect(chargedWidget, &ChargedStatusWidget::continueChargingRequested,
                    [this, gunId]() {
                        // 确保当前选中的是该充电枪
                        if (m_currentGunId != gunId) {
                            setCurrentGunId(gunId);
                        }
                        switchToScanCodeInterface();
                    });

            // 返回待机按钮跳转到待机界面
            connect(chargedWidget, &ChargedStatusWidget::returnToStandbyRequested,
                    [this, gunId]() {
                        // 确保当前选中的是该充电枪
                        if (m_currentGunId != gunId) {
                            setCurrentGunId(gunId);
                        }
                        switchToStandbyInterface();
                    });
        }
    }
}

void MainWindow::switchToState(int gunId, Status status)
{
    int index = gunId - 1;
    if (index < 0 || index >= 2) {
        LOG_ERROR("MainWindow: Invalid gun ID %d in switchToState", gunId);
        return;
    }

    if (!m_gunUIs[index].stackedLayout) {
        LOG_ERROR("MainWindow: Stacked layout for gun %d is not initialized", gunId);
        return;
    }

    // 根据状态切换到对应的界面
    int layoutIndex = -1;
    switch (status) {
    case Status::Standby:
        layoutIndex = 0;
        break;
    case Status::Starting:
        layoutIndex = 1;
        break;
    case Status::Charging:
        layoutIndex = 2;
        break;
    case Status::Charged:
        layoutIndex = 3;
        break;
    case Status::Maintenance:
        layoutIndex = 4;
        break;
    default:
        LOG_WARNING("MainWindow: Unknown status %d", static_cast<int>(status));
        return;
    }

    if (layoutIndex >= 0 && layoutIndex < m_gunUIs[index].stackedLayout->count()) {
        m_gunUIs[index].stackedLayout->setCurrentIndex(layoutIndex);

        // 强制刷新界面
        if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(gunId))) {
            stackWidget->update();
            stackWidget->repaint();
        }
    }
}

void MainWindow::switchToScanCodeInterface()
{
    // 切换到当前选中充电枪的启动界面
    switchToState(m_currentGunId, Status::Starting);
}

void MainWindow::switchToStandbyInterface()
{
    // 切换到当前选中充电枪的待机界面
    switchToState(m_currentGunId, Status::Standby);
}