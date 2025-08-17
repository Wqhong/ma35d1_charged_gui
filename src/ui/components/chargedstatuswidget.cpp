#include "chargedstatuswidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSpacerItem>
#include <QDebug>

ChargedStatusWidget::ChargedStatusWidget(QWidget *parent)
    : BaseWidget(parent)
    , m_gunId(-1)
    , m_finalSoc(0.0)
    , m_totalChargingTime(0)
    , m_totalChargedEnergy(0.0)
    , m_totalAmount(0.0)
{
    setName("ChargedStatusWidget");

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // 创建标题标签
    m_titleLabel = new QLabel(tr("充电完成"), this);
    m_titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    m_titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_titleLabel);

    // 创建状态图片
    m_statusImage = new QLabel(this);
    m_statusImage->setFixedSize(150, 150);
    // 尝试加载图片，如果失败则显示文本
    QPixmap pixmap("../images/car_charged.svg");
    if (!pixmap.isNull()) {
        m_statusImage->setPixmap(pixmap.scaled(150, 150, Qt::KeepAspectRatio));
    } else {
        m_statusImage->setText(tr("充电完成"));
        m_statusImage->setStyleSheet("font-size: 18px;");
    }
    m_statusImage->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_statusImage, 0, Qt::AlignCenter);

    // 创建充电枪标签
    m_gunLabel = new QLabel(this);
    m_gunLabel->setStyleSheet("font-size: 18px;");
    m_gunLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_gunLabel);

    // 创建电池电量标签
    m_socLabel = new QLabel(this);
    m_socLabel->setStyleSheet("font-size: 18px;");
    m_socLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_socLabel);

    // 创建充电信息标签
    m_timeLabel = new QLabel(this);
    m_timeLabel->setStyleSheet("font-size: 16px;");
    m_timeLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_timeLabel);

    m_energyLabel = new QLabel(this);
    m_energyLabel->setStyleSheet("font-size: 16px;");
    m_energyLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_energyLabel);

    m_amountLabel = new QLabel(this);
    m_amountLabel->setStyleSheet("font-size: 16px; color: #f44336; font-weight: bold;");
    m_amountLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_amountLabel);

    // 添加占位符
    mainLayout->addSpacerItem(new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding));

    // 创建按钮水平布局
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(20);

    // 创建返回待机按钮
    m_returnButton = new QPushButton(tr("返回待机"), this);
    m_returnButton->setFixedSize(150, 50);
    m_returnButton->setStyleSheet(
        "QPushButton { background-color: #2196F3; border-radius: 5px; color: white; font-size: 16px; font-weight: bold; }"
        "QPushButton:hover { background-color: #0b7dda; }"
    );
    connect(m_returnButton, &QPushButton::clicked, this, &ChargedStatusWidget::onReturnToStandbyClicked);
    buttonLayout->addWidget(m_returnButton);

    // 创建继续充电按钮
    m_continueButton = new QPushButton(tr("继续充电"), this);
    m_continueButton->setFixedSize(150, 50);
    m_continueButton->setStyleSheet(
        "QPushButton { background-color: #4CAF50; border-radius: 5px; color: white; font-size: 16px; font-weight: bold; }"
        "QPushButton:hover { background-color: #45a049; }"
    );
    connect(m_continueButton, &QPushButton::clicked, this, &ChargedStatusWidget::onContinueChargingClicked);
    buttonLayout->addWidget(m_continueButton);

    mainLayout->addLayout(buttonLayout);
}

ChargedStatusWidget::~ChargedStatusWidget()
{
    // 析构函数
}

void ChargedStatusWidget::setData(const QVariant &data)
{
    BaseWidget::setData(data);

    // 解析传入的数据
    if (data.canConvert<QMap<QString, QVariant>>()) {
        QMap<QString, QVariant> map = data.toMap();

        if (map.contains("gunId")) {
            m_gunId = map.value("gunId").toInt();
        }

        if (map.contains("finalSoc")) {
            m_finalSoc = map.value("finalSoc").toDouble();
        }

        if (map.contains("totalChargingTime")) {
            m_totalChargingTime = map.value("totalChargingTime").toInt();
        }

        if (map.contains("totalChargedEnergy")) {
            m_totalChargedEnergy = map.value("totalChargedEnergy").toDouble();
        }

        if (map.contains("totalAmount")) {
            m_totalAmount = map.value("totalAmount").toDouble();
        }

        // 更新显示
        updateDisplay();
    }
}

void ChargedStatusWidget::updateDisplay()
{
    // 更新充电枪信息
    m_gunLabel->setText(tr("使用 %1 枪充电").arg(m_gunId));

    // 更新SOC信息
    m_socLabel->setText(tr("电池电量: %1%").arg(m_finalSoc, 0, 'f', 1));

    // 更新充电时间信息
    m_timeLabel->setText(tr("充电时间: %1 分钟").arg(m_totalChargingTime));

    // 更新充电量信息
    m_energyLabel->setText(tr("充电量: %1 kWh").arg(m_totalChargedEnergy, 0, 'f', 2));

    // 更新金额信息
    m_amountLabel->setText(tr("充电金额: %1 元").arg(m_totalAmount, 0, 'f', 2));
}

void ChargedStatusWidget::onReturnToStandbyClicked()
{
    qDebug() << "请求返回待机状态";
    emit returnToStandbyRequested();
}

void ChargedStatusWidget::onContinueChargingClicked()
{
    if (m_gunId != -1) {
        qDebug() << "请求继续充电，枪ID: " << m_gunId;
        emit continueChargingRequested(m_gunId);
    }
}