#include "ui/components/maintenancewidget.h"
#include "ui_maintenancewidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>
#include <QFrame>

// 资源文件中应该包含这些图标
const QString GUN_ICON = ":/images/gun_connected.svg";

MaintenanceWidget::MaintenanceWidget(QWidget *parent)
    : BaseWidget(parent),
      ui(new Ui::MaintenanceWidget),
      m_maintenanceInfoLabel(nullptr),
      m_gunIconLabel(nullptr),
      m_gunStatusLabel(nullptr)
{
    // 不使用ui->setupUi(this)，因为我们要手动创建布局
    initUI();

    // 初始状态
    updateMaintenanceInfo(tr("设备正常，无需要维护的项目"));
    updateGunStatus(tr("充电枪已连接"));

    // 连接语言变更信号
    connect(this, &BaseWidget::languageChanged, this, &MaintenanceWidget::onLanguageChanged);
}

MaintenanceWidget::~MaintenanceWidget()
{
    delete ui;
}

void MaintenanceWidget::initUI()
{
    // 创建主布局
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(20, 20, 20, 20);
    m_mainLayout->setSpacing(20);

    // 创建标题区域
    QHBoxLayout *titleLayout = new QHBoxLayout();
    QLabel *titleLabel = new QLabel(tr("维护状态"), this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    titleLayout->addWidget(titleLabel, 0, Qt::AlignCenter);
    m_mainLayout->addLayout(titleLayout);

    // 创建充电枪状态区域
    createGunStatusArea();
    m_mainLayout->addWidget(m_gunIconLabel->parentWidget());

    // 创建维护信息区域
    createMaintenanceInfoArea();
    m_mainLayout->addWidget(m_maintenanceInfoLabel->parentWidget());

    // 创建操作按钮区域
    createActionButtons();
    m_mainLayout->addStretch();
}

void MaintenanceWidget::createGunStatusArea()
{
    QFrame *gunFrame = new QFrame(this);
    gunFrame->setStyleSheet("QFrame { background-color: #f0f0f0; border-radius: 10px; }");
    gunFrame->setFixedHeight(120);

    QHBoxLayout *gunLayout = new QHBoxLayout(gunFrame);
    gunLayout->setContentsMargins(20, 20, 20, 20);
    gunLayout->setSpacing(20);

    // 充电枪图标
    m_gunIconLabel = new QLabel(this);
    m_gunIconLabel->setFixedSize(80, 80);
    QPixmap gunPixmap(GUN_ICON);
    m_gunIconLabel->setPixmap(gunPixmap.scaled(m_gunIconLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    gunLayout->addWidget(m_gunIconLabel);

    // 充电枪状态
    m_gunStatusLabel = new QLabel(this);
    m_gunStatusLabel->setStyleSheet("font-size: 18px;");
    gunLayout->addWidget(m_gunStatusLabel, 0, Qt::AlignVCenter);
}

void MaintenanceWidget::createMaintenanceInfoArea()
{
    QFrame *infoFrame = new QFrame(this);
    infoFrame->setStyleSheet("QFrame { background-color: #f0f0f0; border-radius: 10px; }");
    infoFrame->setFixedHeight(200);

    QVBoxLayout *infoLayout = new QVBoxLayout(infoFrame);
    infoLayout->setContentsMargins(20, 20, 20, 20);

    // 信息标题
    QLabel *infoTitleLabel = new QLabel(tr("维护信息"), this);
    infoTitleLabel->setStyleSheet("font-size: 20px; font-weight: bold;");
    infoLayout->addWidget(infoTitleLabel, 0, Qt::AlignLeft);

    // 维护信息内容
    m_maintenanceInfoLabel = new QLabel(this);
    m_maintenanceInfoLabel->setStyleSheet("font-size: 16px;");
    m_maintenanceInfoLabel->setWordWrap(true);
    m_maintenanceInfoLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    infoLayout->addWidget(m_maintenanceInfoLabel);
}

void MaintenanceWidget::createActionButtons()
{
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(20);

    // 完成维护按钮
    QPushButton *finishButton = new QPushButton(tr("完成维护"), this);
    finishButton->setStyleSheet("font-size: 18px; padding: 10px 20px;");
    connect(finishButton, &QPushButton::clicked, this, &MaintenanceWidget::onFinishMaintenanceClicked);
    buttonLayout->addWidget(finishButton, 0, Qt::AlignCenter);

    m_mainLayout->addLayout(buttonLayout);
}

void MaintenanceWidget::updateMaintenanceInfo(const QString &info)
{
    if (m_maintenanceInfoLabel) {
        m_maintenanceInfoLabel->setText(info);
    }
}

void MaintenanceWidget::updateGunStatus(const QString &status)
{
    if (m_gunStatusLabel) {
        m_gunStatusLabel->setText(status);
    }
}

void MaintenanceWidget::finishMaintenance()
{
    emit maintenanceCompleted();
}

void MaintenanceWidget::onFinishMaintenanceClicked()
{
    finishMaintenance();
}

void MaintenanceWidget::onLanguageChanged()
{
    // 更新标题
    QLayoutItem *titleItem = layout()->itemAt(0);
    if (titleItem && titleItem->layout()) {
        QLabel *titleLabel = qobject_cast<QLabel*>(titleItem->layout()->itemAt(0)->widget());
        if (titleLabel) {
            titleLabel->setText(tr("维护状态"));
        }
    }

    // 更新维护信息标题
    QLayoutItem *infoItem = layout()->itemAt(2);
    if (infoItem && infoItem->widget()) {
        QFrame *infoFrame = qobject_cast<QFrame*>(infoItem->widget());
        if (infoFrame && infoFrame->layout()) {
            QLabel *infoTitleLabel = qobject_cast<QLabel*>(infoFrame->layout()->itemAt(0)->widget());
            if (infoTitleLabel) {
                infoTitleLabel->setText(tr("维护信息"));
            }
        }
    }

    // 更新按钮文本
    QLayoutItem *buttonItem = layout()->itemAt(3);
    if (buttonItem && buttonItem->layout()) {
        QPushButton *finishButton = qobject_cast<QPushButton*>(buttonItem->layout()->itemAt(0)->widget());
        if (finishButton) {
            finishButton->setText(tr("完成维护"));
        }
    }
}