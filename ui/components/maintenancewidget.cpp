#include "ui/components/maintenancewidget.h"
#include "ui_maintenancewidget.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QHBoxLayout>
#include <QPushButton>
#include <QDebug>
#include <QPixmap>

MaintenanceWidget::MaintenanceWidget(QWidget *parent)
    : BaseWidget(parent),
      ui(new Ui::MaintenanceWidget),
      m_maintenanceInfoLabel(nullptr),
      m_gunIconLabel(nullptr),
      m_mainLayout(nullptr)
{
    // 不使用ui->setupUi(this)，因为我们要手动创建布局
    initUI();

    // 连接语言变更信号
    connect(this, &BaseWidget::languageChanged, this, &MaintenanceWidget::onLanguageChanged);
}

MaintenanceWidget::~MaintenanceWidget()
{
    delete ui;
}

void MaintenanceWidget::initUI()
{
    // 设置背景颜色
    setStyleSheet("background-color: #f8f8f8;");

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

    // 加载维护图标
    if (m_gunIconLabel) {
        loadIcon(m_gunIconLabel, "/root/arm-gui-demo/images/maintenance.svg", "qrc:/images/maintenance.svg", "维护图标");
    } else {
        qWarning() << "m_gunIconLabel is null in MaintenanceWidget";
    }

    // 创建维护信息区域
    createMaintenanceInfoArea();

    // 创建操作按钮
    createActionButtons();

    // 设置默认维护信息
    updateMaintenanceInfo(tr("系统正在进行例行维护，请稍候..."));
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
    infoWidget->setStyleSheet("background-color: #ffffff; border-radius: 10px; padding: 40px; margin: 20px;");

    QVBoxLayout *layout = new QVBoxLayout(infoWidget);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(30);

    // 维护图标
    QLabel *iconLabel = new QLabel(this);
    loadIcon(iconLabel, "/root/arm-gui-demo/images/maintenance.svg", "qrc:/images/maintenance.svg", "维护图标");
    iconLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(iconLabel);

    // 维护信息标签
    m_maintenanceInfoLabel = new QLabel(this);
    m_maintenanceInfoLabel->setStyleSheet(
        "font-size: 24px; "
        "font-weight: bold; "
        "color: #e74c3c; "
        "text-align: center; "
    );
    m_maintenanceInfoLabel->setAlignment(Qt::AlignCenter);
    m_maintenanceInfoLabel->setWordWrap(true);
    layout->addWidget(m_maintenanceInfoLabel);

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