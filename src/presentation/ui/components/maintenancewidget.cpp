#include "maintenancewidget.h"
#include "ui_maintenancewidget.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QHBoxLayout>
#include <QPushButton>
#include "../../infrastructure/logging/logmanager.h"
#include <QPixmap>
#include <QTimer>
#include <QFont>
#include <QFontDatabase>

MaintenanceWidget::MaintenanceWidget(QWidget *parent)
    : BaseWidget(parent),
      ui(new Ui::MaintenanceWidget),
      m_maintenanceInfoLabel(nullptr),
      m_mainLayout(nullptr),
      m_autoCompleteTimer(nullptr)
{
    // 不使用ui->setupUi(this)，因为我们要手动创建布局
    initUI();

    // 连接语言变更信号
    connect(this, &BaseWidget::languageChanged, this, &MaintenanceWidget::onLanguageChanged);

    // 创建自动完成维护的定时器（10秒后自动返回待机状态）
    m_autoCompleteTimer = new QTimer(this);
    m_autoCompleteTimer->setSingleShot(true);
    m_autoCompleteTimer->setInterval(10000); // 10秒
    connect(m_autoCompleteTimer, &QTimer::timeout, this, &MaintenanceWidget::finishMaintenance);

    // 启动定时器
    m_autoCompleteTimer->start();
}

MaintenanceWidget::~MaintenanceWidget()
{
    delete m_autoCompleteTimer;
    delete ui;
}

void MaintenanceWidget::initUI()
{
    // 设置背景颜色
    setStyleSheet("background-color: #f8f8f8;");

    // 设置中文字体，解决乱码问题
    // 尝试多种字体路径
    QStringList fontPaths = {
        "/home/wqhong/arm-gui-demo/fonts/wqy-microhei.ttf",
        ":/fonts/wqy-microhei.ttf",
        "/usr/share/fonts/wqy-microhei/wqy-microhei.ttc"
    };

    QFont font;
    bool fontLoaded = false;

    // 尝试加载项目中提供的中文字体
    for (const QString &path : fontPaths) {
        int fontId = QFontDatabase::addApplicationFont(path);
        if (fontId != -1) {
            QString fontFamily = QFontDatabase::applicationFontFamilies(fontId).at(0);
            font.setFamily(fontFamily);
            font.setPointSize(12);
            setFont(font);
            LOG_DEBUG("Successfully loaded Chinese font: %s from %s", fontFamily.toStdString().c_str(), path.toStdString().c_str());
            fontLoaded = true;
            break;
        }
    }

    if (!fontLoaded) {
        LOG_WARNING("Failed to load Chinese font from specified paths, using system default font");
        // 使用系统默认中文字体
        font.setFamily("WenQuanYi Micro Hei, Heiti TC, SimHei, Microsoft YaHei, NSimSun, Sans Serif");
        font.setPointSize(12);
        setFont(font);
    }

    // 创建主布局
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(20, 20, 20, 20);
    m_mainLayout->setSpacing(20);

    // 创建标题区域
    QWidget *titleArea = createTitleArea(tr("系统维护中"));
    m_mainLayout->addWidget(titleArea);

    // 添加归还枪位提示到标题区域
    QLabel *returnTipLabel = new QLabel(tr("请还枪归位，系统正在维护"), this);
    returnTipLabel->setStyleSheet("font-size: 14px; color: #e74c3c; font-weight: bold;");

    QHBoxLayout *titleLayout = qobject_cast<QHBoxLayout*>(titleArea->layout());
    if (titleLayout) {
        // 先移除占位符
        QLayoutItem *stretchItem = titleLayout->takeAt(titleLayout->count() - 1);
        delete stretchItem;

        titleLayout->addWidget(returnTipLabel, 0, Qt::AlignCenter);
        titleLayout->addStretch();
    }

    // 维护图标已在createMaintenanceInfoArea方法中创建和加载

    // 创建维护信息区域
    createMaintenanceInfoArea();

    // 创建操作按钮
    createActionButtons();

    // 设置默认维护信息
    updateMaintenanceInfo(tr("系统正在进行例行维护，请稍等"));
}

void MaintenanceWidget::updateMaintenanceInfo(const QString &info)
{
    if (m_maintenanceInfoLabel) {
        m_maintenanceInfoLabel->setText(info);
    }
}

void MaintenanceWidget::finishMaintenance()
{
    emit maintenanceCompleted();
}

void MaintenanceWidget::createMaintenanceInfoArea()
{
    QWidget *infoWidget = new QWidget(this);
    infoWidget->setStyleSheet("background-color: #ffffff; border-radius: 10px; padding: 20px;");

    QVBoxLayout *layout = new QVBoxLayout(infoWidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(30);

    // 创建一个容器来放置图标和标签，确保它们宽度一致
    QWidget *centerContainer = new QWidget(this);
    centerContainer->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    QVBoxLayout *centerLayout = new QVBoxLayout(centerContainer);
    centerLayout->setContentsMargins(0, 0, 0, 0);
    centerLayout->setAlignment(Qt::AlignCenter);
    centerLayout->setSpacing(30);

    // 创建水平居中布局来包裹图标，确保图标在水平方向上完美居中
    QWidget *iconWrapper = new QWidget(centerContainer);
    QHBoxLayout *iconWrapperLayout = new QHBoxLayout(iconWrapper);
    iconWrapperLayout->setContentsMargins(0, 0, 0, 0);
    iconWrapperLayout->setAlignment(Qt::AlignCenter);
    
    // 添加伸缩项以确保图标居中
    iconWrapperLayout->addStretch(1);

    // 维护图标
    QLabel *iconLabel = new QLabel(iconWrapper);
    // 图标宽度设置为动态，高度保持150，确保与下方文本等宽
    int iconSize = 150;
    iconLabel->setFixedSize(iconSize, iconSize);
    iconLabel->setAlignment(Qt::AlignCenter);
    
    // 尝试加载资源文件中的维护图标
    QPixmap maintenancePixmap(":/images/maintenance.svg");
    if (!maintenancePixmap.isNull()) {
        // 缩放图标以适应标签大小，保持比例
        iconLabel->setPixmap(maintenancePixmap.scaled(iconSize, iconSize, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        LOG_DEBUG("Successfully loaded maintenance icon from resource file");
    } else {
        // 使用备选方案显示维护图标，避免资源加载失败
        LOG_WARNING("Failed to load maintenance icon from resource file, using fallback text");
        QString maintenanceIcon = "⚙️ 维护中 ⚙️";
        QFont iconFont = font();
        iconFont.setPointSize(48);
        iconLabel->setFont(iconFont);
        iconLabel->setText(maintenanceIcon);
    }
    
    // 添加图标到包装布局
    iconWrapperLayout->addWidget(iconLabel, 0, Qt::AlignCenter);
    // 添加另一侧的伸缩项
    iconWrapperLayout->addStretch(1);
    
    // 将图标包装器添加到居中布局
    centerLayout->addWidget(iconWrapper, 0, Qt::AlignCenter);

    // 维护信息标签
    m_maintenanceInfoLabel = new QLabel(centerContainer);

    // 确保中文显示正常，设置特定的字体样式
    QFont infoFont = font();
    infoFont.setPointSize(24);
    infoFont.setBold(true);
    m_maintenanceInfoLabel->setFont(infoFont);

    m_maintenanceInfoLabel->setStyleSheet(
        "color: #e74c3c; "
        "text-align: center; "
        "font-family: 'WenQuanYi Micro Hei', 'Heiti TC', 'SimHei', 'Microsoft YaHei', 'NSimSun', 'Sans Serif';"
    );
    m_maintenanceInfoLabel->setAlignment(Qt::AlignCenter);
    m_maintenanceInfoLabel->setWordWrap(true);
    centerLayout->addWidget(m_maintenanceInfoLabel, 0, Qt::AlignCenter);

    // 将居中容器添加到布局
    layout->addWidget(centerContainer, 1, Qt::AlignCenter);

    m_mainLayout->addWidget(infoWidget, 1, Qt::AlignCenter);
}

void MaintenanceWidget::createActionButtons()
{
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(40);
    buttonLayout->setAlignment(Qt::AlignCenter);
    m_mainLayout->addLayout(buttonLayout);

    // 完成维护按钮
    QPushButton *finishButton = new QPushButton(tr("完成维护"));
    finishButton->setFixedSize(200, 60);
    finishButton->setStyleSheet(
        "QPushButton { background-color: #4caf50; color: white; font-size: 18px; font-weight: bold; border-radius: 10px; }"
        "QPushButton:hover { background-color: #45a049; }"
        "QPushButton:pressed { background-color: #3d8b40; }"
    );
    buttonLayout->addWidget(finishButton);
    connect(finishButton, &QPushButton::clicked, this, &MaintenanceWidget::onFinishMaintenanceClicked);
}

void MaintenanceWidget::onFinishMaintenanceClicked()
{
    finishMaintenance();
}

void MaintenanceWidget::onLanguageChanged()
{
    // 更新维护信息
    if (m_maintenanceInfoLabel) {
        m_maintenanceInfoLabel->setText(tr("系统正在进行例行维护，请稍候..."));
    }

    // 更新按钮文本
    QList<QPushButton *> buttons = findChildren<QPushButton *>();
    for (QPushButton *button : buttons) {
        if (button->text() == tr("完成维护")) {
            button->setText(tr("完成维护"));
        }
    }
}

void MaintenanceWidget::updateMaintenanceProgress()
{
    // 更新维护进度的实现
    LOG_DEBUG("MaintenanceWidget: Updating maintenance progress");

    // 简单实现：可以添加进度指示器或其他视觉反馈
    // 例如更新信息标签显示当前维护进度
    if (m_maintenanceInfoLabel) {
        m_maintenanceInfoLabel->setText(tr("设备维护进行中..."));
    } else {
        LOG_WARNING("m_maintenanceInfoLabel is null in updateMaintenanceProgress");
    }
}