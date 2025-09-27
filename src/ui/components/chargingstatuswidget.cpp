#include "chargingstatuswidget.h"
#include "ui_chargingstatuswidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QRegularExpression>
#include <QPixmap>
#include <QGridLayout>
#include <QFrame>

// 资源文件中应该包含这些图标
const QString BATTERY_ICON = ":/images/car_charging.svg";

ChargingStatusWidget::ChargingStatusWidget(QWidget *parent)
    : BaseWidget(parent),
      ui(new Ui::ChargingStatusWidget),
      m_socLabel(nullptr),
      m_currentLabel(nullptr),
      m_voltageLabel(nullptr),
      m_remainingTimeLabel(nullptr),
      m_chargingProgressBar(nullptr),
      m_batteryIconLabel(nullptr)
{
    // 不使用ui->setupUi(this)，因为我们要手动创建布局
    initUI();

    // 初始充电参数
    setChargingParams(0, 0.0f, 0.0f, 0);

    // 连接语言变更信号
    connect(this, &BaseWidget::languageChanged, this, &ChargingStatusWidget::onLanguageChanged);
}

ChargingStatusWidget::~ChargingStatusWidget()
{
    delete ui;
}

void ChargingStatusWidget::initUI()
{
    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // 创建标题区域
    QHBoxLayout *titleLayout = new QHBoxLayout();
    QLabel *titleLabel = new QLabel(tr("充电中"), this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    titleLayout->addWidget(titleLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(titleLayout);

    // 创建充电进度区域
    createChargingProgressArea(mainLayout);

    // 创建充电信息区域
    createChargingInfoArea(mainLayout);

    // 添加伸缩项，使内容居中
    mainLayout->addStretch();
}

void ChargingStatusWidget::createChargingProgressArea(QVBoxLayout *mainLayout)
{
    // 创建充电进度区域的容器
    QFrame *progressFrame = new QFrame(this);
    progressFrame->setStyleSheet("QFrame { background-color: #f0f0f0; border-radius: 10px; }");
    progressFrame->setFixedHeight(150);

    QHBoxLayout *progressLayout = new QHBoxLayout(progressFrame);
    progressLayout->setContentsMargins(20, 20, 20, 20);
    progressLayout->setSpacing(20);

    // 电池图标
    m_batteryIconLabel = new QLabel(this);
    m_batteryIconLabel->setFixedSize(100, 100);
    QPixmap batteryPixmap(BATTERY_ICON);
    m_batteryIconLabel->setPixmap(batteryPixmap.scaled(m_batteryIconLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    progressLayout->addWidget(m_batteryIconLabel);

    // 充电进度条和SOC显示
    QVBoxLayout *socLayout = new QVBoxLayout();

    // SOC标签
    m_socLabel = new QLabel("0%", this);
    m_socLabel->setStyleSheet("font-size: 36px; font-weight: bold;");
    socLayout->addWidget(m_socLabel, 0, Qt::AlignCenter);

    // 充电进度条
    m_chargingProgressBar = new QProgressBar(this);
    m_chargingProgressBar->setRange(0, 100);
    m_chargingProgressBar->setValue(0);
    m_chargingProgressBar->setFixedWidth(300);
    socLayout->addWidget(m_chargingProgressBar);

    progressLayout->addLayout(socLayout);

    // 剩余时间标签
    QVBoxLayout *timeLayout = new QVBoxLayout();
    QLabel *timeTextLabel = new QLabel(tr("剩余时间"), this);
    timeTextLabel->setStyleSheet("font-size: 16px;");
    timeLayout->addWidget(timeTextLabel, 0, Qt::AlignCenter);

    m_remainingTimeLabel = new QLabel(tr("0分钟"), this);
    m_remainingTimeLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    timeLayout->addWidget(m_remainingTimeLabel, 0, Qt::AlignCenter);

    progressLayout->addLayout(timeLayout);

    mainLayout->addWidget(progressFrame);
}

// 充电枪已连接图标路径
const QString GUN_CONNECTED_ICON = ":/images/gun_connected.svg";

void ChargingStatusWidget::createChargingInfoArea(QVBoxLayout *mainLayout)
{
    // 创建充电信息区域的容器
    QFrame *infoFrame = new QFrame(this);
    infoFrame->setStyleSheet("QFrame { background-color: #f0f0f0; border-radius: 10px; }");

    QVBoxLayout *infoLayout = new QVBoxLayout(infoFrame);
    infoLayout->setContentsMargins(20, 20, 20, 20);

    // 信息标题
    QLabel *infoTitleLabel = new QLabel(tr("充电参数"), this);
    infoTitleLabel->setStyleSheet("font-size: 20px; font-weight: bold;");
    infoLayout->addWidget(infoTitleLabel, 0, Qt::AlignLeft);

    // 创建水平布局来放置充电枪图标和参数网格
    QHBoxLayout *chargingInfoLayout = new QHBoxLayout();
    chargingInfoLayout->setSpacing(20);

    // 创建充电枪已连接图标
    QLabel *gunIconLabel = new QLabel(this);
    gunIconLabel->setFixedSize(100, 100);
    QPixmap gunPixmap(GUN_CONNECTED_ICON);
    gunIconLabel->setPixmap(gunPixmap.scaled(gunIconLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    chargingInfoLayout->addWidget(gunIconLabel, 0, Qt::AlignCenter);

    // 创建网格布局来显示充电参数
    QGridLayout *paramsGridLayout = new QGridLayout();
    // 设置网格布局间距
    paramsGridLayout->setSpacing(10);

    // 电流参数
    QLabel *currentTextLabel = new QLabel(tr("电流:"), this);
    currentTextLabel->setStyleSheet("font-size: 16px;");
    paramsGridLayout->addWidget(currentTextLabel, 0, 0, Qt::AlignRight);

    m_currentLabel = new QLabel("0.0 A", this);
    m_currentLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    paramsGridLayout->addWidget(m_currentLabel, 0, 1, Qt::AlignLeft);

    // 电压参数
    QLabel *voltageTextLabel = new QLabel(tr("电压:"), this);
    voltageTextLabel->setStyleSheet("font-size: 16px;");
    paramsGridLayout->addWidget(voltageTextLabel, 1, 0, Qt::AlignRight);

    m_voltageLabel = new QLabel("0.0 V", this);
    m_voltageLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    paramsGridLayout->addWidget(m_voltageLabel, 1, 1, Qt::AlignLeft);

    // 预留更多参数位置
    paramsGridLayout->setRowStretch(2, 1);

    chargingInfoLayout->addLayout(paramsGridLayout, 1);
    infoLayout->addLayout(chargingInfoLayout);
    mainLayout->addWidget(infoFrame);
}

void ChargingStatusWidget::setChargingParams(int soc, float current, float voltage, int remainingTime)
{
    if (m_socLabel) {
        m_socLabel->setText(QString("%1%").arg(soc));
    }

    if (m_chargingProgressBar) {
        m_chargingProgressBar->setValue(soc);
    }

    if (m_currentLabel) {
        m_currentLabel->setText(QString("%1 A").arg(current, 0, 'f', 1));
    }

    if (m_voltageLabel) {
        m_voltageLabel->setText(QString("%1 V").arg(voltage, 0, 'f', 1));
    }

    if (m_remainingTimeLabel) {
        m_remainingTimeLabel->setText(tr("%1分钟").arg(remainingTime));
    }
}

void ChargingStatusWidget::onLanguageChanged()
{
    // 更新标题
    QLayoutItem *titleItem = layout()->itemAt(0);
    if (titleItem && titleItem->layout()) {
        QLabel *titleLabel = qobject_cast<QLabel*>(titleItem->layout()->itemAt(0)->widget());
        if (titleLabel) {
            titleLabel->setText(tr("充电中"));
        }
    }

    // 更新充电信息标题
    QLayoutItem *progressItem = layout()->itemAt(1);
    if (progressItem && progressItem->widget()) {
        QFrame *progressFrame = qobject_cast<QFrame*>(progressItem->widget());
        if (progressFrame && progressFrame->layout()) {
            QLayoutItem *timeLayoutItem = progressFrame->layout()->itemAt(2);
            if (timeLayoutItem && timeLayoutItem->layout()) {
                QLabel *timeTextLabel = qobject_cast<QLabel*>(timeLayoutItem->layout()->itemAt(0)->widget());
                if (timeTextLabel) {
                    timeTextLabel->setText(tr("剩余时间"));
                }
            }
        }
    }

    // 更新充电参数标题
    QLayoutItem *infoItem = layout()->itemAt(2);
    if (infoItem && infoItem->widget()) {
        QFrame *infoFrame = qobject_cast<QFrame*>(infoItem->widget());
        if (infoFrame && infoFrame->layout()) {
            QLabel *infoTitleLabel = qobject_cast<QLabel*>(infoFrame->layout()->itemAt(0)->widget());
            if (infoTitleLabel) {
                infoTitleLabel->setText(tr("充电参数"));
            }

            QLayoutItem *gridItem = infoFrame->layout()->itemAt(1);
            if (gridItem && gridItem->layout()) {
                QGridLayout *paramsGridLayout = qobject_cast<QGridLayout*>(gridItem->layout());
                if (paramsGridLayout) {
                    QLabel *currentTextLabel = qobject_cast<QLabel*>(paramsGridLayout->itemAtPosition(0, 0)->widget());
                    if (currentTextLabel) {
                        currentTextLabel->setText(tr("电流:"));
                    }

                    QLabel *voltageTextLabel = qobject_cast<QLabel*>(paramsGridLayout->itemAtPosition(1, 0)->widget());
                    if (voltageTextLabel) {
                        voltageTextLabel->setText(tr("电压:"));
                    }
                }
            }
        }
    }

    // 更新剩余时间文本格式
    if (m_remainingTimeLabel) {
        QString text = m_remainingTimeLabel->text();
        // 解析时间文本，提取分钟数
    int minutes = text.split(QRegularExpression("\\D+"))[0].toInt();
        m_remainingTimeLabel->setText(tr("%1分钟").arg(minutes));
    }
}