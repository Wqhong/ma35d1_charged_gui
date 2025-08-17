#include "chargingstatuswidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QSpacerItem>
#include <QDebug>

ChargingStatusWidget::ChargingStatusWidget(QWidget *parent)
    : BaseWidget(parent)
    , m_gunId(-1)
    , m_currentSoc(0.0)
    , m_targetSoc(100.0)
    , m_current(0.0)
    , m_voltage(0.0)
    , m_chargingTime(0)
    , m_chargedEnergy(0.0)
{
    setName("ChargingStatusWidget");

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // 创建标题标签
    m_titleLabel = new QLabel(tr("充电中"), this);
    m_titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    m_titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_titleLabel);

    // 创建充电枪标签
    m_gunLabel = new QLabel(this);
    m_gunLabel->setStyleSheet("font-size: 18px;");
    m_gunLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_gunLabel);

    // 创建电池电量进度条
    m_socProgressBar = new QProgressBar(this);
    m_socProgressBar->setRange(0, 100);
    m_socProgressBar->setValue(0);
    m_socProgressBar->setStyleSheet(
        "QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; }"
        "QProgressBar::chunk { background-color: #4CAF50; }"
    );
    mainLayout->addWidget(m_socProgressBar);

    // 创建电池电量标签
    m_socLabel = new QLabel(this);
    m_socLabel->setStyleSheet("font-size: 18px;");
    m_socLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_socLabel);

    // 创建参数网格布局
    QGridLayout *paramsLayout = new QGridLayout();
    paramsLayout->setSpacing(15);

    // 电流标签
    m_currentLabel = new QLabel(tr("电流: -- A"), this);
    m_currentLabel->setStyleSheet("font-size: 16px;");
    paramsLayout->addWidget(m_currentLabel, 0, 0);

    // 电压标签
    m_voltageLabel = new QLabel(tr("电压: -- V"), this);
    m_voltageLabel->setStyleSheet("font-size: 16px;");
    paramsLayout->addWidget(m_voltageLabel, 0, 1);

    // 功率标签
    m_powerLabel = new QLabel(tr("功率: -- kW"), this);
    m_powerLabel->setStyleSheet("font-size: 16px;");
    paramsLayout->addWidget(m_powerLabel, 1, 0);

    // 充电时间标签
    m_timeLabel = new QLabel(tr("充电时间: -- 分钟"), this);
    m_timeLabel->setStyleSheet("font-size: 16px;");
    paramsLayout->addWidget(m_timeLabel, 1, 1);

    // 充电量标签
    m_energyLabel = new QLabel(tr("充电量: -- kWh"), this);
    m_energyLabel->setStyleSheet("font-size: 16px;");
    paramsLayout->addWidget(m_energyLabel, 2, 0, 1, 2);

    mainLayout->addLayout(paramsLayout);

    // 添加占位符
    mainLayout->addSpacerItem(new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding));

    // 创建停止充电按钮
    m_stopButton = new QPushButton(tr("停止充电"), this);
    m_stopButton->setFixedSize(200, 50);
    m_stopButton->setStyleSheet(
        "QPushButton { background-color: #f44336; border-radius: 5px; color: white; font-size: 18px; font-weight: bold; }"
        "QPushButton:hover { background-color: #d32f2f; }"
    );
    connect(m_stopButton, &QPushButton::clicked, this, &ChargingStatusWidget::onStopChargingClicked);
    mainLayout->addWidget(m_stopButton, 0, Qt::AlignCenter);

    // 初始化定时器
    m_progressTimer = new QTimer(this);
    connect(m_progressTimer, &QTimer::timeout, this, &ChargingStatusWidget::updateChargingProgress);
}

ChargingStatusWidget::~ChargingStatusWidget()
{
    delete m_progressTimer;
}

void ChargingStatusWidget::setData(const QVariant &data)
{
    BaseWidget::setData(data);

    // 解析传入的数据
    if (data.canConvert<QMap<QString, QVariant>>()) {
        QMap<QString, QVariant> map = data.toMap();

        if (map.contains("gunId")) {
            m_gunId = map.value("gunId").toInt();
        }

        if (map.contains("currentSoc")) {
            m_currentSoc = map.value("currentSoc").toDouble();
        }

        if (map.contains("targetSoc")) {
            m_targetSoc = map.value("targetSoc").toDouble();
        }

        if (map.contains("current")) {
            m_current = map.value("current").toDouble();
        }

        if (map.contains("voltage")) {
            m_voltage = map.value("voltage").toDouble();
        }

        if (map.contains("chargingTime")) {
            m_chargingTime = map.value("chargingTime").toInt();
        }

        if (map.contains("chargedEnergy")) {
            m_chargedEnergy = map.value("chargedEnergy").toDouble();
        }

        // 更新显示
        updateDisplay();

        // 启动定时器
        if (!m_progressTimer->isActive()) {
            m_progressTimer->start(1000); // 每秒更新一次
        }
    }
}

void ChargingStatusWidget::updateDisplay()
{
    // 更新充电枪信息
    m_gunLabel->setText(tr("使用 %1 枪充电").arg(m_gunId));

    // 更新SOC信息
    m_socProgressBar->setValue(static_cast<int>(m_currentSoc));
    m_socLabel->setText(tr("电池电量: %1% / %2%").arg(m_currentSoc, 0, 'f', 1).arg(m_targetSoc, 0, 'f', 1));

    // 更新电流信息
    m_currentLabel->setText(tr("电流: %1 A").arg(m_current, 0, 'f', 1));

    // 更新电压信息
    m_voltageLabel->setText(tr("电压: %1 V").arg(m_voltage, 0, 'f', 1));

    // 更新功率信息
    double power = m_current * m_voltage / 1000.0;
    m_powerLabel->setText(tr("功率: %1 kW").arg(power, 0, 'f', 2));

    // 更新充电时间信息
    m_timeLabel->setText(tr("充电时间: %1 分钟").arg(m_chargingTime));

    // 更新充电量信息
    m_energyLabel->setText(tr("充电量: %1 kWh").arg(m_chargedEnergy, 0, 'f', 2));
}

void ChargingStatusWidget::onStopChargingClicked()
{
    if (m_gunId != -1) {
        qDebug() << "请求停止充电，枪ID: " << m_gunId;
        emit stopChargingRequested(m_gunId);
    }
}

void ChargingStatusWidget::updateChargingProgress()
{
    // 模拟充电进度更新
    if (m_currentSoc < m_targetSoc) {
        // 增加SOC值（模拟）
        m_currentSoc += 0.1;
        if (m_currentSoc > m_targetSoc) {
            m_currentSoc = m_targetSoc;
        }

        // 增加充电时间
        m_chargingTime += 1 / 60; // 每分钟增加1分钟

        // 更新充电量（模拟）
        double power = m_current * m_voltage / 1000.0;
        m_chargedEnergy += power / 60; // 每秒钟增加的电量

        // 更新显示
        updateDisplay();
    } else {
        // 充电完成，停止定时器
        m_progressTimer->stop();

        // 发送充电完成事件
        emit widgetEvent("chargingCompleted", QVariant());
    }
}