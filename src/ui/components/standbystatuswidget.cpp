#include "standbystatuswidget.h"
#include "ui_standbystatuswidget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QIcon>
#include <QPushButton>

// 资源文件中应该包含这些图标
const QString GUN_UNUSED_ICON = ":/images/gun_unused.svg";
const QString GUN_CONNECTED_ICON = ":/images/gun_connected.svg";

StandbyStatusWidget::StandbyStatusWidget(QWidget *parent)
    : BaseWidget(parent),
      ui(new Ui::StandbyStatusWidget),
      m_gunIconLabel(nullptr),
      m_statusMessageLabel(nullptr),
      m_scanCodeButton(nullptr)
{
    // 不使用ui->setupUi(this)，因为我们要手动创建布局
    initUI();

    // 初始状态为充电枪离线
    updateGunStatus(ChargerDataTypes::GunState::OFFLINE);

    // 连接语言变更信号
    connect(this, &BaseWidget::languageChanged, this, &StandbyStatusWidget::onLanguageChanged);
}

StandbyStatusWidget::~StandbyStatusWidget()
{
    delete ui;
}

void StandbyStatusWidget::initUI()
{
    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // 添加顶部伸缩项，与底部伸缩项配合实现上下2:3的比例效果
    mainLayout->addStretch(2);

    // 创建标题区域
    QHBoxLayout *titleLayout = new QHBoxLayout();
    QLabel *titleLabel = new QLabel(tr("待机状态"), this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    titleLayout->addWidget(titleLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(titleLayout);

    // 创建充电枪图标区域
    QHBoxLayout *gunLayout = new QHBoxLayout();
    m_gunIconLabel = new QLabel(this);
    m_gunIconLabel->setFixedSize(200, 200);  // 调整图标尺寸为200x200（放大）
    gunLayout->addWidget(m_gunIconLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(gunLayout, 1);     // 调整权重

    // 创建状态消息区域
    QHBoxLayout *messageLayout = new QHBoxLayout();
    m_statusMessageLabel = new QLabel(this);
    m_statusMessageLabel->setStyleSheet("font-size: 18px;");
    messageLayout->addWidget(m_statusMessageLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(messageLayout);
    
    // 创建扫码充电按钮区域
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_scanCodeButton = new QPushButton(tr("扫码充电"), this);
    m_scanCodeButton->setFixedSize(200, 60);
    m_scanCodeButton->setStyleSheet(
        "QPushButton { background-color: #4CAF50; color: white; font-size: 18px; font-weight: bold; border-radius: 10px; }"
        "QPushButton:hover { background-color: #45a049; }"
        "QPushButton:pressed { background-color: #3d8b40; }"
    );
    buttonLayout->addWidget(m_scanCodeButton, 0, Qt::AlignCenter);
    mainLayout->addLayout(buttonLayout);

    // 连接按钮点击信号
    connect(m_scanCodeButton, &QPushButton::clicked, this, &StandbyStatusWidget::onScanCodeButtonClicked);

    // 添加底部伸缩项，与顶部伸缩项配合实现上下2:3的比例效果
    mainLayout->addStretch(3);
}

void StandbyStatusWidget::onScanCodeButtonClicked()
{
    // 发射扫码充电按钮点击信号
    emit scanCodeChargingClicked();
}

void StandbyStatusWidget::updateGunStatus(ChargerDataTypes::GunState state)
{
    if (m_gunIconLabel) {
        QString iconPath;
        if (state == ChargerDataTypes::GunState::CONNECTED) {
            iconPath = GUN_CONNECTED_ICON;
        } else if (state == ChargerDataTypes::GunState::OFFLINE) {
            // 离线状态 - 使用未使用的图标，但可以考虑添加灰色效果
            iconPath = GUN_UNUSED_ICON;
            // 这里可以添加灰色效果，比如设置label的样式
            m_gunIconLabel->setStyleSheet("opacity: 0.6;");
        } else {
            // 其他状态（未连接等）使用未使用的图标
            iconPath = GUN_UNUSED_ICON;
            m_gunIconLabel->setStyleSheet(""); // 重置样式
        }
        QPixmap pixmap(iconPath);
        m_gunIconLabel->setPixmap(pixmap.scaled(m_gunIconLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }

    if (m_statusMessageLabel) {
        switch (state) {
        case ChargerDataTypes::GunState::CONNECTED:
            m_statusMessageLabel->setText(tr("充电枪已连接，请开始充电"));
            break;
        case ChargerDataTypes::GunState::OFFLINE:
            m_statusMessageLabel->setText(tr("充电枪离线"));
            break;
        default:
            m_statusMessageLabel->setText(tr("等待充电枪连接..."));
            break;
        }
    }
}

void StandbyStatusWidget::onLanguageChanged()
{
    // 更新标题和状态消息
    QLayoutItem *titleItem = layout()->itemAt(0);
    if (titleItem && titleItem->layout()) {
        QLabel *titleLabel = qobject_cast<QLabel*>(titleItem->layout()->itemAt(0)->widget());
        if (titleLabel) {
            titleLabel->setText(tr("待机状态"));
        }
    }

    // 更新状态消息
    if (m_statusMessageLabel) {
        // 这里假设我们能获取当前充电枪状态
        bool isConnected = false;
        QPixmap currentPixmap;
        const QPixmap* pixmapPtr = m_gunIconLabel->pixmap();
        if (pixmapPtr) {
            currentPixmap = *pixmapPtr;
            isConnected = (currentPixmap.cacheKey() == QPixmap(GUN_CONNECTED_ICON).cacheKey());
        }
        m_statusMessageLabel->setText(isConnected ? tr("充电枪已连接，请开始充电") : tr("等待充电枪连接..."));
    }
}