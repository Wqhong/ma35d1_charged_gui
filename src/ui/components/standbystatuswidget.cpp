#include "src/ui/components/standbystatuswidget.h"
#include "ui_standbystatuswidget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QIcon>

// 资源文件中应该包含这些图标
const QString GUN_UNUSED_ICON = ":/resources/images/gun_unused.svg";
const QString GUN_CONNECTED_ICON = ":/resources/images/gun_connected.svg";

StandbyStatusWidget::StandbyStatusWidget(QWidget *parent)
    : BaseWidget(parent),
      ui(new Ui::StandbyStatusWidget),
      m_gunIconLabel(nullptr),
      m_statusMessageLabel(nullptr)
{
    // 不使用ui->setupUi(this)，因为我们要手动创建布局
    initUI();

    // 初始状态为充电枪未连接
    updateGunStatus(false);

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

    // 创建标题区域
    QHBoxLayout *titleLayout = new QHBoxLayout();
    QLabel *titleLabel = new QLabel(tr("待机状态"), this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    titleLayout->addWidget(titleLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(titleLayout);

    // 创建充电枪图标区域
    QHBoxLayout *gunLayout = new QHBoxLayout();
    m_gunIconLabel = new QLabel(this);
    m_gunIconLabel->setFixedSize(120, 120);
    gunLayout->addWidget(m_gunIconLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(gunLayout);

    // 创建状态消息区域
    QHBoxLayout *messageLayout = new QHBoxLayout();
    m_statusMessageLabel = new QLabel(this);
    m_statusMessageLabel->setStyleSheet("font-size: 18px;");
    messageLayout->addWidget(m_statusMessageLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(messageLayout);

    // 添加伸缩项，使内容居中
    mainLayout->addStretch();
}

void StandbyStatusWidget::updateGunStatus(bool isConnected)
{
    if (m_gunIconLabel) {
        QPixmap pixmap(isConnected ? GUN_CONNECTED_ICON : GUN_UNUSED_ICON);
        m_gunIconLabel->setPixmap(pixmap.scaled(m_gunIconLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }

    if (m_statusMessageLabel) {
        m_statusMessageLabel->setText(isConnected ? tr("充电枪已连接，请开始充电") : tr("等待充电枪连接..."));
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