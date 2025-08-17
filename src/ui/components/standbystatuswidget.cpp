#include "standbystatuswidget.h"
#include <QHBoxLayout>
#include <QSpacerItem>
#include <QDebug>

StandbyStatusWidget::StandbyStatusWidget(QWidget *parent)
    : BaseWidget(parent)
    , m_selectedGunId(-1)
{
    setName("StandbyStatusWidget");

    // 创建主布局
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(20, 20, 20, 20);
    m_mainLayout->setSpacing(20);

    // 创建标题标签
    m_titleLabel = new QLabel(tr("充电桩系统"), this);
    m_titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    m_titleLabel->setAlignment(Qt::AlignCenter);
    m_mainLayout->addWidget(m_titleLabel);

    // 创建状态标签
    m_statusLabel = new QLabel(tr("系统待机中"), this);
    m_statusLabel->setStyleSheet("font-size: 18px; color: #666;");
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_mainLayout->addWidget(m_statusLabel);

    // 添加占位符
    m_mainLayout->addSpacerItem(new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding));

    // 创建充电枪选择区域
    QWidget *gunSelectionWidget = new QWidget(this);
    QHBoxLayout *gunLayout = new QHBoxLayout(gunSelectionWidget);
    gunLayout->setSpacing(20);

    // A枪按钮
    m_gunAButton = new QPushButton(tr("A枪\n空闲"), this);
    m_gunAButton->setFixedSize(120, 120);
    m_gunAButton->setStyleSheet(
        "QPushButton { background-color: #4CAF50; border-radius: 10px; color: white; font-weight: bold; font-size: 16px; }"
        "QPushButton:hover { background-color: #45a049; }"
        "QPushButton:disabled { background-color: #cccccc; }"
    );
    connect(m_gunAButton, &QPushButton::clicked, this, [this]() { onGunSelected(1); });
    gunLayout->addWidget(m_gunAButton);

    // B枪按钮
    m_gunBButton = new QPushButton(tr("B枪\n离线"), this);
    m_gunBButton->setFixedSize(120, 120);
    m_gunBButton->setStyleSheet(
        "QPushButton { background-color: #f44336; border-radius: 10px; color: white; font-weight: bold; font-size: 16px; }"
        "QPushButton:hover { background-color: #d32f2f; }"
        "QPushButton:disabled { background-color: #cccccc; }"
    );
    connect(m_gunBButton, &QPushButton::clicked, this, [this]() { onGunSelected(2); });
    gunLayout->addWidget(m_gunBButton);

    m_mainLayout->addWidget(gunSelectionWidget, 0, Qt::AlignCenter);

    // 添加占位符
    m_mainLayout->addSpacerItem(new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding));

    // 创建启动充电按钮
    m_startButton = new QPushButton(tr("启动充电"), this);
    m_startButton->setFixedSize(200, 50);
    m_startButton->setStyleSheet(
        "QPushButton { background-color: #2196F3; border-radius: 5px; color: white; font-size: 18px; font-weight: bold; }"
        "QPushButton:hover { background-color: #0b7dda; }"
        "QPushButton:disabled { background-color: #cccccc; }"
    );
    m_startButton->setDisabled(true); // 初始禁用，选择充电枪后启用
    connect(m_startButton, &QPushButton::clicked, this, &StandbyStatusWidget::onStartChargingClicked);
    m_mainLayout->addWidget(m_startButton, 0, Qt::AlignCenter);
}

StandbyStatusWidget::~StandbyStatusWidget()
{
    // 析构函数
}

void StandbyStatusWidget::setData(const QVariant &data)
{
    BaseWidget::setData(data);
    // 可以在这里处理传入的数据
}

void StandbyStatusWidget::updateDisplay()
{
    // 根据数据更新UI
    // 这里可以更新充电枪状态等信息
}

void StandbyStatusWidget::onStartChargingClicked()
{
    if (m_selectedGunId != -1) {
        qDebug() << "请求启动充电，枪ID: " << m_selectedGunId;
        emit startChargingRequested(m_selectedGunId);
    }
}

void StandbyStatusWidget::onGunSelected(int gunId)
{
    m_selectedGunId = gunId;

    // 更新按钮样式
    if (gunId == 1) {
        m_gunAButton->setStyleSheet(
            "QPushButton { background-color: #2196F3; border-radius: 10px; color: white; font-weight: bold; font-size: 16px; }"
        );
        m_gunBButton->setStyleSheet(
            "QPushButton { background-color: #f44336; border-radius: 10px; color: white; font-weight: bold; font-size: 16px; }"
            "QPushButton:hover { background-color: #d32f2f; }"
        );
    } else if (gunId == 2) {
        m_gunAButton->setStyleSheet(
            "QPushButton { background-color: #4CAF50; border-radius: 10px; color: white; font-weight: bold; font-size: 16px; }"
            "QPushButton:hover { background-color: #45a049; }"
        );
        m_gunBButton->setStyleSheet(
            "QPushButton { background-color: #2196F3; border-radius: 10px; color: white; font-weight: bold; font-size: 16px; }"
        );
    }

    m_startButton->setDisabled(false); // 启用启动充电按钮
}