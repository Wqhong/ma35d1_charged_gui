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
#include <QMessageBox>
#include "../../infrastructure/logging/logmanager.h"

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
    , m_isFullScreen(false)
    , m_idealSize(QSize()) // 初始化为无效大小，稍后通过自适应计算
    , m_lastWindowedSize(QSize())
    , m_baseWidth(0) // 初始化为0，表示尚未计算基准宽度
    , m_baseHeight(0) // 初始化为0，表示尚未计算基准高度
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

    // 创建中心部件和布局
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 创建并添加顶部状态栏
    createTopBar();
    mainLayout->addWidget(m_topBar);

    // 创建充电枪选择区域和主内容区域的水平布局
    QHBoxLayout *bottomLayout = new QHBoxLayout();
    bottomLayout->setContentsMargins(0, 0, 0, 0);
    bottomLayout->setSpacing(0);
    mainLayout->addLayout(bottomLayout);

    // 创建并添加充电枪选择区域
    createGunSelection();
    bottomLayout->addWidget(m_gunSelection);

    // 创建并添加主内容区域
    createMainContent();
    bottomLayout->addWidget(m_mainContent, 1);

    // 允许窗口根据内容自适应大小
    adjustSize();
    m_idealSize = size();
    m_lastWindowedSize = m_idealSize;

    // 在初始化窗口时就计算基准尺寸，避免首次切换充电枪时出现界面异常
    forceContentAdaptation();

    // 检查并适配屏幕分辨率
    checkAndAdaptScreenResolution();

    // 输出设置后的窗口大小日志
    LOG_INFO("MainWindow: 窗口大小已自适应设置为 - 宽度: %d, 高度: %d", this->width(), this->height());
    LOG_INFO("MainWindow: 全屏状态: %s", m_isFullScreen ? "是" : "否");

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
    if (selectedGunId == 1)
    {
        aGunStyle.prepend("background-color: #f8f8f8; font-weight: bold;");
        aGunStyle.append(selectedBorder);
        bGunStyle.append(unselectedBorder);
    }
    else if (selectedGunId == 2)
    {
        bGunStyle.prepend("background-color: #f8f8f8; font-weight: bold;");
        bGunStyle.append(selectedBorder);
        aGunStyle.append(unselectedBorder);
    }
    else
    {
        aGunStyle.append(unselectedBorder);
        bGunStyle.append(unselectedBorder);
    }

    // 应用圆角和字体样式
    aGunStyle.append("; border-radius: 10px; font-family: SimHei; font-size: 12px; text-align: center;");
    bGunStyle.append("; border-radius: 10px; font-family: SimHei; font-size: 12px; text-align: center;");

    m_gunAButton->setStyleSheet(aGunStyle);
    m_gunBButton->setStyleSheet(bGunStyle);
}

void MainWindow::switchToState(int gunId, Status status)
{
    // 判断充电枪ID是否有效
    if (gunId < 1 || gunId > 2)
    {
        LOG_QERROR(QString("MainWindow: 无效的充电枪ID: %1，有效范围是1-2").arg(gunId));
        return;
    }

    int index = gunId - 1;
    if (index < 0 || index >= 2)
    {
        LOG_QERROR(QString("MainWindow: Invalid gun ID %1 in switchToState").arg(gunId));
        return;
    }

    if (!m_gunUIs[index].stackedLayout)
    {
        LOG_QERROR(QString("MainWindow: Stacked layout for gun %1 is not initialized").arg(gunId));
        return;
    }

    // 记录日志
    LOG_DEBUG("MainWindow: 切换到充电枪%1的%2状态", gunId, static_cast<int>(status));

    // 根据状态切换到对应的界面
    int layoutIndex = -1;
    switch (status)
    {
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
        LOG_QWARNING(QString("MainWindow: Unknown status %1").arg(static_cast<int>(status)));
        return;
    }

    if (layoutIndex >= 0 && layoutIndex < m_gunUIs[index].stackedLayout->count())
    {
        m_gunUIs[index].stackedLayout->setCurrentIndex(layoutIndex);

        // 强制刷新界面
        if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(gunId)))
        {
            stackWidget->update();
            stackWidget->repaint();
        }
    }
}

void MainWindow::switchToStandbyInterface()
{
    // 切换到当前选中充电枪的待机界面
    if (m_currentGunId < 1 || m_currentGunId > 2)
    {
        LOG_QERROR(QString("MainWindow: 无效的充电枪ID: %1，有效范围是1-2").arg(m_currentGunId));
        return;
    }
    
    // 调用正确的实现
    int index = m_currentGunId - 1;
    if (index >= 0 && index < 2 && m_gunUIs[index].stackedLayout)
    {
        m_gunUIs[index].stackedLayout->setCurrentIndex(0);
        
        // 强制刷新界面
        if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(m_currentGunId)))
        {
            stackWidget->update();
            stackWidget->repaint();
        }
        
        LOG_QINFO(QString("MainWindow: 切换到充电枪%1的待机界面").arg(m_currentGunId));
    }
}

// 切换到扫码充电界面
void MainWindow::switchToScanCodeInterface()
{
    // 切换到当前选中充电枪的启动界面
    switchToState(m_currentGunId, Status::Starting);
}

// 切换到启动界面（未实现的方法，用于编译通过）
void MainWindow::switchToStartingInterface()
{
    // 切换到当前选中充电枪的启动界面
    if (m_currentGunId < 1 || m_currentGunId > 2)
    {
        LOG_ERROR("MainWindow: 无效的充电枪ID: %d，有效范围是1-2", m_currentGunId);
        return;
    }
    
    int index = m_currentGunId - 1;
    if (index >= 0 && index < 2 && m_gunUIs[index].stackedLayout)
    {
        m_gunUIs[index].stackedLayout->setCurrentIndex(1);
        
        // 强制刷新界面
        if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(m_currentGunId)))
        {
            stackWidget->update();
            stackWidget->repaint();
        }
        
        LOG_INFO("MainWindow: 切换到充电枪%d的启动界面", m_currentGunId);
    }
}

// 切换到充电界面（未实现的方法，用于编译通过）
void MainWindow::switchToChargingInterface()
{
    // 切换到当前选中充电枪的充电界面
    if (m_currentGunId < 1 || m_currentGunId > 2)
    {
        LOG_ERROR("MainWindow: 无效的充电枪ID: %d，有效范围是1-2", m_currentGunId);
        return;
    }
    
    int index = m_currentGunId - 1;
    if (index >= 0 && index < 2 && m_gunUIs[index].stackedLayout)
    {
        m_gunUIs[index].stackedLayout->setCurrentIndex(2);
        
        // 强制刷新界面
        if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(m_currentGunId)))
        {
            stackWidget->update();
            stackWidget->repaint();
        }
        
        LOG_INFO("MainWindow: 切换到充电枪%d的充电界面", m_currentGunId);
    }
}

// 切换到维护界面（未实现的方法，用于编译通过）
void MainWindow::switchToMaintenanceInterface()
{
    // 切换到当前选中充电枪的维护界面
    if (m_currentGunId < 1 || m_currentGunId > 2)
    {
        LOG_ERROR("MainWindow: 无效的充电枪ID: %d，有效范围是1-2", m_currentGunId);
        return;
    }
    
    int index = m_currentGunId - 1;
    if (index >= 0 && index < 2 && m_gunUIs[index].stackedLayout)
    {
        m_gunUIs[index].stackedLayout->setCurrentIndex(4);
        
        // 强制刷新界面
        if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(m_currentGunId)))
        {
            stackWidget->update();
            stackWidget->repaint();
        }
        
        LOG_INFO("MainWindow: 切换到充电枪%d的维护界面", m_currentGunId);
    }
}

void MainWindow::showErrorMessage(const QString& message)
{
    LOG_ERROR("MainWindow: 显示错误消息: %s", message.toStdString().c_str());
    QMessageBox::critical(this, tr("错误"), message);
}

void MainWindow::showNotification(const QString& message)
{
    LOG_INFO("MainWindow: 显示通知消息: %s", message.toStdString().c_str());
    QMessageBox::information(this, tr("通知"), message);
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

// 重置IPC连接
void MainWindow::resetIPCConnection()
{
    LOG_INFO("MainWindow: 触发IPC连接重置");

    if (m_chargeManager) {
        m_chargeManager->resetIPCConnection();
    } else {
        LOG_WARNING("MainWindow: 充电管理器不存在，无法重置IPC连接");
    }
}

// 创建顶部状态栏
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

    // 全屏切换按钮
    QPushButton *fullScreenButton = new QPushButton(tr("全屏"));
    fullScreenButton->setFixedSize(60, 30);
    connect(fullScreenButton, &QPushButton::clicked, this, &MainWindow::onFullScreenButtonClicked);
    layout->addWidget(fullScreenButton);

    // 时间显示
    m_timeLabel = new QLabel();
    m_timeLabel->setStyleSheet("font-size: 14px;");
    layout->addWidget(m_timeLabel);
}

// 创建充电枪选择区域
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

// 创建主内容区域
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

// 为指定充电枪创建状态界面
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

// 根据充电枪ID获取对应状态的界面组件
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

// 获取当前选中充电枪的状态界面组件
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

// 设置当前选中的充电枪ID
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
    for (int i = 0; i < 2; i++) {
        if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(i + 1))) {
            stackWidget->setVisible(false);
        }
    }

    // 显示选中的充电枪界面
    if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(gunId))) {
        stackWidget->setVisible(true);
    }

    // 确保在切换充电枪之前，基准尺寸已经计算完成
    if (m_baseWidth == 0 || m_baseHeight == 0) {
        // 如果基准尺寸尚未计算，先调用forceContentAdaptation计算基准尺寸
        LOG_INFO("MainWindow: 首次切换充电枪ID: %d，先计算基准窗口大小", gunId);
        forceContentAdaptation();
    }

    // 立即强制应用基准大小，确保窗口大小不会先自适应再调整导致的高度异常
    LOG_INFO("MainWindow: 切换充电枪后立即应用基准窗口大小: 宽度=%d, 高度=%d", m_baseWidth, m_baseHeight);
    resize(m_baseWidth, m_baseHeight);

    // 在切换充电枪后进行内容自适应调整
    if (m_isFullScreen) {
        // 全屏模式下，确保内容正确适应全屏
        LOG_INFO("MainWindow: 全屏模式下切换充电枪ID: %d，调整内容适应全屏", gunId);
        forceContentAdaptation();
        showFullScreen(); // 确保仍保持全屏状态
    } else {
        // 窗口模式下，调整窗口适应内容
        LOG_INFO("MainWindow: 窗口模式下切换充电枪ID: %d，调整窗口适应内容", gunId);
        resetWindowSizeConstraints();
        forceContentAdaptation();
    }
}

// 更新充电枪状态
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

// 初始化界面组件之间的连接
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

// 检查并适配屏幕分辨率
void MainWindow::checkAndAdaptScreenResolution()
{
    // 获取屏幕大小
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->availableGeometry();
    QSize screenSize = screenGeometry.size();

    LOG_INFO("MainWindow: 屏幕分辨率 - 宽度: %d, 高度: %d", screenSize.width(), screenSize.height());
    LOG_INFO("MainWindow: 内容自适应大小 - 宽度: %d, 高度: %d", m_idealSize.width(), m_idealSize.height());

    // 检查屏幕分辨率是否足够显示自适应内容大小
    if (screenSize.width() < m_idealSize.width() * 0.8 || screenSize.height() < m_idealSize.height() * 0.8) {
        // 分辨率严重不足，强制全屏并缩放内容
        LOG_INFO("MainWindow: 屏幕分辨率严重不足，强制全屏并适配");
        showFullScreen();
        m_isFullScreen = true;
        adjustSize(); // 确保内容在全屏下正确调整
    } else if (screenSize.width() < m_idealSize.width() || screenSize.height() < m_idealSize.height()) {
        // 分辨率略小，以窗口模式显示并适配屏幕大小
        LOG_INFO("MainWindow: 屏幕分辨率略小，适配窗口大小");
        resize(qMin(m_idealSize.width(), screenSize.width()), qMin(m_idealSize.height(), screenSize.height()));
        resetWindowSizeConstraints();
    } else {
        // 分辨率足够，以窗口模式显示自适应大小
        resize(m_idealSize);
        resetWindowSizeConstraints();
    }
}

// 切换全屏/窗口模式
void MainWindow::toggleFullScreen()
{
    if (m_isFullScreen) {
        // 从全屏切换到窗口模式
        this->showNormal();
        resize(m_lastWindowedSize);
        resetWindowSizeConstraints(); // 允许调整窗口大小
        LOG_INFO("MainWindow: 已切换到窗口模式 - 窗口大小: %dx%d", m_lastWindowedSize.width(), m_lastWindowedSize.height());
    } else {
        // 保存当前窗口大小
        m_lastWindowedSize = this->size();

        // 从窗口切换到全屏模式
        this->showFullScreen();
        LOG_INFO("MainWindow: 已切换到全屏模式 - 保存窗口大小: %dx%d", m_lastWindowedSize.width(), m_lastWindowedSize.height());
    }

    m_isFullScreen = !m_isFullScreen;
}

// 重置窗口大小限制
void MainWindow::resetWindowSizeConstraints()
{
    // 设置最小大小为理想大小的一部分，允许用户调整窗口大小
    this->setMinimumSize(m_idealSize.width() * 0.8, m_idealSize.height() * 0.8);
    this->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
}

// 强制重新计算并调整窗口大小以适应内容
void MainWindow::forceContentAdaptation()
{
    // 重置窗口大小约束，允许自由调整
    setMinimumSize(0, 0);
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    
    // 调整所有子部件大小
    for (int i = 0; i < children().size(); i++) {
        QWidget *widget = qobject_cast<QWidget*>(children().at(i));
        if (widget) {
            widget->adjustSize();
        }
    }
    
    // 先隐藏再显示主内容区域，确保布局完全重新计算
    m_mainContent->hide();
    m_mainContent->show();
    
    // 调整主窗口大小
    adjustSize();
    
    // 窗口大小标准化处理 - 确保所有界面保持一致的宽度和高度
    // 使用类成员变量存储基准宽度和高度，确保在对象生命周期内有效
    
    // 计算所有充电枪界面的最大宽度和高度作为基准
    if (m_baseWidth == 0 || m_baseHeight == 0) {
        // 首次初始化时，确保两个充电枪界面都被正确计算
        int maxWidth = 0;
        int maxHeight = 0;
        
        // 保存当前选中的充电枪ID
        int originalGunId = m_currentGunId;
        
        // 临时显示两个充电枪界面以计算其大小
        for (int gunId = 1; gunId <= 2; gunId++) {
            // 临时显示对应充电枪的界面
            if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(gunId))) {
                // 强制显示所有充电枪界面以便准确计算尺寸
                stackWidget->setVisible(true);
                stackWidget->adjustSize();
                
                // 获取该充电枪界面所需的最小大小
                QSize sizeHint = stackWidget->sizeHint();
                // 获取实际的布局大小，这比sizeHint更准确
                QSize actualSize = stackWidget->size();
                maxWidth = qMax(maxWidth, qMax(sizeHint.width(), actualSize.width()));
                maxHeight = qMax(maxHeight, qMax(sizeHint.height(), actualSize.height()));
                LOG_INFO("MainWindow: 计算充电枪%d界面尺寸 - sizeHint: %dx%d, actualSize: %dx%d", 
                    gunId, sizeHint.width(), sizeHint.height(), actualSize.width(), actualSize.height());
                
                // 如果不是当前选中的充电枪，暂时保持显示但透明度设为0
                // 这样可以保证它完全布局但不影响视觉
                if (gunId != originalGunId) {
                    stackWidget->setWindowOpacity(0);
                }
            }
        }
        
        // 调整窗口到计算出的最大尺寸
        resize(maxWidth, maxHeight);
        adjustSize();
        
        // 更新基准尺寸为最终调整后的窗口尺寸
        m_baseWidth = this->width();
        m_baseHeight = this->height();
        
        // 恢复原来的显示状态
        for (int gunId = 1; gunId <= 2; gunId++) {
            if (QWidget *stackWidget = m_mainContent->findChild<QWidget*>(QString("gun%1Stack").arg(gunId))) {
                stackWidget->setWindowOpacity(1);
                stackWidget->setVisible(gunId == originalGunId);
            }
        }
        
        LOG_INFO("MainWindow: 设置基准窗口大小(考虑所有充电枪界面): 宽度=%d, 高度=%d", m_baseWidth, m_baseHeight);
    }
    
    // 后续调整时，保持基准大小不变
    if (width() != m_baseWidth || height() != m_baseHeight) {
        LOG_INFO("MainWindow: 标准化窗口大小 - 从(宽度=%d, 高度=%d) 调整到(宽度=%d, 高度=%d)", width(), height(), m_baseWidth, m_baseHeight);
        resize(m_baseWidth, m_baseHeight);
    }
    
    // 更新理想大小
    m_idealSize = size();
    if (!m_isFullScreen) {
        m_lastWindowedSize = m_idealSize;
        // 设置合理的窗口大小限制
        resetWindowSizeConstraints();
    }
    
    LOG_INFO("MainWindow: 内容自适应调整后窗口大小 - 宽度: %d, 高度: %d", width(), height());
}

// 处理全屏/窗口切换按钮点击
void MainWindow::onFullScreenButtonClicked()
{
    toggleFullScreen();
}