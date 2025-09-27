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
    , m_standbyWidget(nullptr)
    , m_startingWidget(nullptr)
    , m_chargingWidget(nullptr)
    , m_chargedWidget(nullptr)
    , m_maintenanceWidget(nullptr)
    , m_timeTimer(nullptr)
    , m_chargeManager(nullptr)
{
    // 设置窗口标题
    setWindowTitle(tr("Arm Charger GUI"));

    // 设置窗口大小
    resize(800, 480);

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
    m_gunSelection->setFixedWidth(120);
    m_gunSelection->setStyleSheet("background-color: #e0e0e0;");

    QVBoxLayout *layout = new QVBoxLayout(m_gunSelection);
    layout->setContentsMargins(10, 20, 10, 10);
    layout->setSpacing(20);

    // 充电枪A按钮
    m_gunAButton = new QPushButton();
    m_gunAButton->setFixedSize(100, 100);
    m_gunAButton->setStyleSheet(
        "QPushButton { background-color: #4CAF50; border-radius: 10px; color: white; font-weight: bold; }"
        "QPushButton:hover { background-color: #45a049; }"
    );
    m_gunAButton->setText(tr("A枪\n空闲"));
    layout->addWidget(m_gunAButton);

    // 充电枪B按钮
    m_gunBButton = new QPushButton();
    m_gunBButton->setFixedSize(100, 100);
    m_gunBButton->setStyleSheet(
        "QPushButton { background-color: #f44336; border-radius: 10px; color: white; font-weight: bold; }"
        "QPushButton:hover { background-color: #d32f2f; }"
    );
    m_gunBButton->setText(tr("B枪\n离线"));
    layout->addWidget(m_gunBButton);

    // 占位符
    layout->addStretch();
}

void MainWindow::createMainContent()
{
    m_mainContent = new QWidget(this);
    m_mainContent->setObjectName("m_mainContent");
    m_mainContent->setStyleSheet("background-color: #f8f8f8;");

    QStackedLayout *layout = new QStackedLayout(m_mainContent);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // 创建各个状态窗口
    m_standbyWidget = new StandbyStatusWidget(m_mainContent);
    m_startingWidget = new StartingStatusWidget(m_mainContent);
    m_chargingWidget = new ChargingStatusWidget(m_mainContent);
    m_chargedWidget = new ChargedStatusWidget(m_mainContent);
    m_maintenanceWidget = new MaintenanceWidget(m_mainContent);

    // 添加到布局
    layout->addWidget(m_standbyWidget);
    layout->addWidget(m_startingWidget);
    layout->addWidget(m_chargingWidget);
    layout->addWidget(m_chargedWidget);
    layout->addWidget(m_maintenanceWidget);

    // 默认显示待机窗口
    layout->setCurrentWidget(m_standbyWidget);
}

void MainWindow::initializeConnections()
{
    // 连接待机界面的扫码充电按钮信号到MainWindow的槽函数
    if (m_standbyWidget) {
        connect(m_standbyWidget, &StandbyStatusWidget::scanCodeChargingClicked,
                this, &MainWindow::switchToScanCodeInterface);
    }

    // 连接充电完成界面的按钮信号
    if (m_chargedWidget) {
        // 继续充电按钮跳转到扫码界面
        connect(m_chargedWidget, &ChargedStatusWidget::continueChargingRequested,
                this, &MainWindow::switchToScanCodeInterface);

        // 返回待机按钮跳转到待机界面
        connect(m_chargedWidget, &ChargedStatusWidget::returnToStandbyRequested,
                this, &MainWindow::switchToStandbyInterface);
    }
}

void MainWindow::switchToScanCodeInterface()
{
    // 找到主内容区域的堆叠布局
    QWidget *mainContent = findChild<QWidget*>("m_mainContent");
    if (mainContent) {
        QStackedLayout *stackedLayout = qobject_cast<QStackedLayout*>(mainContent->layout());
        if (stackedLayout) {
            // 切换到启动界面（扫码充电界面）
            // 索引1对应启动界面，根据UIStateManager中的状态映射关系
            stackedLayout->setCurrentIndex(1);

            // 强制刷新界面
            mainContent->update();
            mainContent->repaint();
        }
    }
}

void MainWindow::switchToStandbyInterface()
{
    // 找到主内容区域的堆叠布局
    QWidget *mainContent = findChild<QWidget*>("m_mainContent");
    if (mainContent) {
        QStackedLayout *stackedLayout = qobject_cast<QStackedLayout*>(mainContent->layout());
        if (stackedLayout) {
            // 切换到待机界面
            // 索引0对应待机界面，根据UIStateManager中的状态映射关系
            stackedLayout->setCurrentIndex(0);

            // 强制刷新界面
            mainContent->update();
            mainContent->repaint();
        }
    }
}

void MainWindow::updateGunAStatus(ChargerDataTypes::GunState state)
{
    if (!m_gunAButton) {
        return;
    }

    QString statusText;
    QString backgroundColor;

    // 根据状态设置文本描述和背景颜色
    switch (state) {
    case ChargerDataTypes::GunState::DISCONNECTED:
        statusText = tr("A枪\n未连接");
        backgroundColor = "#4CAF50"; // 深绿色
        break;
    case ChargerDataTypes::GunState::CONNECTED:
        statusText = tr("A枪\n已连接");
        backgroundColor = "#4CAF50"; // 深绿色
        break;
    case ChargerDataTypes::GunState::CHARGING:
        statusText = tr("A枪\n充电中");
        backgroundColor = "#FF9800"; // 橙黄色
        break;
    case ChargerDataTypes::GunState::CHARGED:
        statusText = tr("A枪\n充电完成");
        backgroundColor = "#FF9800"; // 橙黄色
        break;
    case ChargerDataTypes::GunState::UNRETURNED:
        statusText = tr("A枪\n未归位");
        backgroundColor = "#f44336"; // 红色，与B枪离线状态一致
        break;
    default:
        statusText = tr("A枪\n未知状态");
        backgroundColor = "#9E9E9E"; // 灰色
        break;
    }

    // 设置按钮文本和样式
    m_gunAButton->setText(statusText);
    m_gunAButton->setStyleSheet(
        QString("QPushButton { background-color: %1; border-radius: 10px; color: white; font-weight: bold; }").arg(backgroundColor) +
        QString("QPushButton:hover { background-color: %1; }").arg(backgroundColor)
    );

    // 强制刷新按钮
    m_gunAButton->update();
    m_gunAButton->repaint();
}

// 更新充电枪B状态
void MainWindow::updateGunBStatus(ChargerDataTypes::GunState state)
{
    LOG_DEBUG("MainWindow: Updating Gun B status to %d", static_cast<int>(state));

    QString statusText;
    QString backgroundColor;

    // 根据用户需求，当状态为离线时，显示为灰色
    switch (state) {
    case ChargerDataTypes::GunState::OFFLINE:
        statusText = tr("B枪\n离线");
        backgroundColor = "#9E9E9E"; // 灰色
        break;
    case ChargerDataTypes::GunState::DISCONNECTED:
        statusText = tr("B枪\n未连接");
        backgroundColor = "#4CAF50"; // 深绿色
        break;
    case ChargerDataTypes::GunState::CONNECTED:
        statusText = tr("B枪\n已连接");
        backgroundColor = "#4CAF50"; // 深绿色
        break;
    case ChargerDataTypes::GunState::CHARGING:
        statusText = tr("B枪\n充电中");
        backgroundColor = "#FF9800"; // 橙黄色
        break;
    case ChargerDataTypes::GunState::CHARGED:
        statusText = tr("B枪\n充电完成");
        backgroundColor = "#FF9800"; // 橙黄色
        break;
    case ChargerDataTypes::GunState::UNRETURNED:
        statusText = tr("B枪\n未归位");
        backgroundColor = "#f44336"; // 红色
        break;
    default:
        statusText = tr("B枪\n未知状态");
        backgroundColor = "#9E9E9E"; // 灰色
        break;
    }

    // 设置按钮文本和样式
    m_gunBButton->setText(statusText);
    m_gunBButton->setStyleSheet(
        QString("QPushButton { background-color: %1; border-radius: 10px; color: white; font-weight: bold; }").arg(backgroundColor) +
        QString("QPushButton:hover { background-color: %1; }").arg(backgroundColor)
    );

    // 强制刷新按钮
    m_gunBButton->update();
    m_gunBButton->repaint();
}