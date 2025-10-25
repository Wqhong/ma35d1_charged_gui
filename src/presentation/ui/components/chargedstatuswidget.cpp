#include "chargedstatuswidget.h"
#include "ui_chargedstatuswidget.h"
#include <QPixmap>
#include <QFont>
#include <QIcon>
#include <QApplication>
#include "../../infrastructure/logging/logmanager.h"
#include <QHBoxLayout>
#include <QMouseEvent>
#include <QGridLayout>
#include <QColor>
#include <QLinearGradient>

ChargedStatusWidget::ChargedStatusWidget(QWidget *parent) :
    BaseWidget(parent),
    ui(new Ui::ChargedStatusWidget),
    m_socLabel(new QLabel(this)),
    m_chargedEnergyLabel(new QLabel(this)),
    m_chargedAmountLabel(new QLabel(this)),
    m_startTimeLabel(new QLabel(this)),
    m_chargingTimeLabel(new QLabel(this)),
    m_startSocLabel(new QLabel(this)),
    m_endReasonLabel(new QLabel(this)),
    m_currentSoc(100),
    m_returnButton(nullptr),
    m_continueButton(nullptr)
{
    // 不使用ui->setupUi(this)，因为我们要手动创建布局
    m_mainLayout = new QVBoxLayout(this);

    // 设置最小高度，确保内容不会被过度压缩
    this->setMinimumHeight(400);

    // 检查是否已有布局
    if (!m_mainLayout) {
        LOG_WARNING("Main layout is null in ChargedStatusWidget");
        return;
    }

    // 创建标题区域
    QWidget *titleArea = createTitleArea("充电完成");
    m_mainLayout->addWidget(titleArea);

    // 添加归还枪位提示到标题区域
    QLabel *returnTipLabel = new QLabel(tr("请还枪归位，谢谢合作"), this);
    returnTipLabel->setStyleSheet("font-size: 14px; color: #4caf50; font-weight: bold;");

    QHBoxLayout *titleLayout = qobject_cast<QHBoxLayout*>(titleArea->layout());
    if (titleLayout) {
        // 先移除占位符
        QLayoutItem *stretchItem = titleLayout->takeAt(titleLayout->count() - 1);
        delete stretchItem;

        titleLayout->addWidget(returnTipLabel, 0, Qt::AlignCenter);
        titleLayout->addStretch();
    }

    // 加载充电完成图标
    if (m_gunIconLabel) {
        loadIcon(m_gunIconLabel, "/home/wqhong/arm-gui-demo/src/resources/images/car_charged.svg", ":/images/car_charged.svg", "充电完成图标");
    } else {
        LOG_WARNING("m_gunIconLabel is null in ChargedStatusWidget");
    }

    // 默认显示充电枪A充电完成状态
    updateGunStatus(tr("A枪 充电完成"));

    // 创建充电进度和报告区域的水平布局
    QHBoxLayout *progressAndReportLayout = new QHBoxLayout();
    progressAndReportLayout->setSpacing(20);
    m_mainLayout->addLayout(progressAndReportLayout);

    // 创建充电进度区域
    QWidget *progressWidget = createChargingProgressArea();
    progressAndReportLayout->addWidget(progressWidget);

    // 创建充电报告区域
    QWidget *reportWidget = createChargingReportArea();
    progressAndReportLayout->addWidget(reportWidget, 1);

    // 创建操作按钮区域
    createActionButtonsArea();

    // 设置默认充电完成信息
    setChargedInfo(30.0, 60.0, tr("2023/05/15 14:30"), 60, 50, tr("自动充满终止"), 100);
}

ChargedStatusWidget::~ChargedStatusWidget()
{
    delete ui;
}

void ChargedStatusWidget::updateGunStatus(const QString &status)
{
    // 更新充电枪状态
    m_gunStatusLabel->setText(status);
}

void ChargedStatusWidget::setChargedInfo(double chargedEnergy, double chargedAmount, const QString &startTime,
                                       int chargingTime, int startSoc, const QString &endReason, int endSoc)
{
    // 更新已充电量
    m_chargedEnergyLabel->setText(QString("%1 kWh").arg(chargedEnergy, 0, 'f', 1));

    // 更新已充金额
    m_chargedAmountLabel->setText(QString("%1 元").arg(chargedAmount, 0, 'f', 1));

    // 更新起始时间
    m_startTimeLabel->setText(startTime);

    // 更新充电时长
    m_chargingTimeLabel->setText(QString("%1 min").arg(chargingTime));

    // 更新起始SOC
    m_startSocLabel->setText(QString("%1%").arg(startSoc));

    // 更新终止原因
    m_endReasonLabel->setText(endReason);

    // 使用传入的结束SOC值更新显示和按钮状态
    m_socLabel->setText(QString("%1%").arg(endSoc));
    m_currentSoc = endSoc;

    // 根据SOC值更新颜色
    updateColorBySOC(endSoc);

    // 更新按钮状态
    updateButtonState();
}

QWidget* ChargedStatusWidget::createChargingProgressArea()
{
    QWidget *progressWidget = new QWidget(this);
    progressWidget->setStyleSheet("background-color: #ffffff; border-radius: 10px;");
    progressWidget->setFixedWidth(200);

    QVBoxLayout *layout = new QVBoxLayout(progressWidget);
    layout->setContentsMargins(30, 30, 30, 30);
    layout->setAlignment(Qt::AlignCenter);

    // SOC标签
    m_socLabel = new QLabel(tr("100%"));
    m_socLabel->setStyleSheet("font-size: 48px; font-weight: bold; color: #4caf50;");
    m_socLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_socLabel);

    // 电池图标（使用10个格子表示电量，根据SOC值显示不同颜色）
    QWidget *batteryWidget = new QWidget();
    QVBoxLayout *batteryLayout = new QVBoxLayout(batteryWidget);
    batteryLayout->setSpacing(5);

    for (int i = 0; i < 10; i++) {
        QLabel *cellLabel = new QLabel();
        cellLabel->setFixedHeight(20);
        cellLabel->setStyleSheet("background-color: #4caf50; border-radius: 3px;");
        m_batteryCells.append(cellLabel);
        batteryLayout->addWidget(cellLabel);
    }

    layout->addWidget(batteryWidget);
    return progressWidget;
}

QWidget* ChargedStatusWidget::createChargingReportArea()
{
    QWidget *reportWidget = new QWidget(this);
    reportWidget->setStyleSheet("background-color: #ffffff; border-radius: 10px;");

    QVBoxLayout *layout = new QVBoxLayout(reportWidget);
    layout->setContentsMargins(30, 30, 30, 30);

    // 充电报告标签
    QLabel *reportTitleLabel = new QLabel(tr("充电报告"));
    reportTitleLabel->setStyleSheet(
        "font-size: 20px; background-color: #4caf50; color: white; font-weight: bold; padding: 10px 20px; border-top-left-radius: 5px; border-top-right-radius: 5px;"
    );
    reportTitleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(reportTitleLabel);

    // 创建报告网格布局
    QGridLayout *reportGridLayout = new QGridLayout();
    reportGridLayout->setSpacing(20);
    layout->addLayout(reportGridLayout);

    // 已充电量
    QLabel *chargedEnergyTitle = new QLabel(tr("充电电量"));
    chargedEnergyTitle->setStyleSheet("font-size: 16px; color: #666666;");
    reportGridLayout->addWidget(chargedEnergyTitle, 0, 0, Qt::AlignRight);

    m_chargedEnergyLabel = new QLabel();
    m_chargedEnergyLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    reportGridLayout->addWidget(m_chargedEnergyLabel, 0, 1);

    // 已充金额
    QLabel *chargedAmountTitle = new QLabel(tr("充电金额"));
    chargedAmountTitle->setStyleSheet("font-size: 16px; color: #666666;");
    reportGridLayout->addWidget(chargedAmountTitle, 1, 0, Qt::AlignRight);

    m_chargedAmountLabel = new QLabel();
    m_chargedAmountLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    reportGridLayout->addWidget(m_chargedAmountLabel, 1, 1);

    // 起始时间
    QLabel *startTimeTitle = new QLabel(tr("起始时间"));
    startTimeTitle->setStyleSheet("font-size: 16px; color: #666666;");
    reportGridLayout->addWidget(startTimeTitle, 2, 0, Qt::AlignRight);

    m_startTimeLabel = new QLabel();
    m_startTimeLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    reportGridLayout->addWidget(m_startTimeLabel, 2, 1);

    // 充电时长
    QLabel *chargingTimeTitle = new QLabel(tr("充电时长"));
    chargingTimeTitle->setStyleSheet("font-size: 16px; color: #666666;");
    reportGridLayout->addWidget(chargingTimeTitle, 3, 0, Qt::AlignRight);

    m_chargingTimeLabel = new QLabel();
    m_chargingTimeLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    reportGridLayout->addWidget(m_chargingTimeLabel, 3, 1);

    // 起始SOC
    QLabel *startSocTitle = new QLabel(tr("起始SOC"));
    startSocTitle->setStyleSheet("font-size: 16px; color: #666666;");
    reportGridLayout->addWidget(startSocTitle, 4, 0, Qt::AlignRight);

    m_startSocLabel = new QLabel();
    m_startSocLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    reportGridLayout->addWidget(m_startSocLabel, 4, 1);

    // 终止原因
    QLabel *endReasonTitle = new QLabel(tr("终止原因"));
    endReasonTitle->setStyleSheet("font-size: 16px; color: #666666;");
    reportGridLayout->addWidget(endReasonTitle, 5, 0, Qt::AlignRight);

    m_endReasonLabel = new QLabel();
    m_endReasonLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    reportGridLayout->addWidget(m_endReasonLabel, 5, 1);
    return reportWidget;
}

void ChargedStatusWidget::createActionButtonsArea()
{
    if (!m_mainLayout) {
        LOG_WARNING("m_mainLayout is null in ChargedStatusWidget::createActionButtonsArea");
        return;
    }

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(40);
    buttonLayout->setAlignment(Qt::AlignCenter);
    m_mainLayout->addLayout(buttonLayout);

    // 继续充电按钮
    m_continueButton = new QPushButton(tr("继续充电"));
    m_continueButton->setFixedSize(200, 60);
    buttonLayout->addWidget(m_continueButton);
    connect(m_continueButton, &QPushButton::clicked, this, &ChargedStatusWidget::onContinueChargingClicked);

    // 返回待机按钮
    m_returnButton = new QPushButton(tr("返回待机"));
    m_returnButton->setFixedSize(200, 60);
    buttonLayout->addWidget(m_returnButton);
    connect(m_returnButton, &QPushButton::clicked, this, &ChargedStatusWidget::onReturnToStandbyClicked);

    // 初始化按钮状态
    updateButtonState();
}

void ChargedStatusWidget::onContinueChargingClicked()
{
    emit continueChargingRequested();
}

void ChargedStatusWidget::onReturnToStandbyClicked()
{
    emit returnToStandbyRequested();
}

void ChargedStatusWidget::mousePressEvent(QMouseEvent *event)
{
    // 注释掉鼠标点击返回待机状态的功能，避免重复跳转
    // emit returnToStandbyRequested();
    QWidget::mousePressEvent(event);
}

void ChargedStatusWidget::updateButtonState()
{
    if (!m_returnButton || !m_continueButton) {
        LOG_WARNING("m_returnButton or m_continueButton is null in ChargedStatusWidget::updateButtonState");
        return;
    }

    // 返回待机按钮始终可点击
    m_returnButton->setEnabled(true);
    m_returnButton->setStyleSheet(
        "QPushButton { background-color: #f44336; color: white; font-size: 18px; font-weight: bold; border-radius: 10px; }"
        "QPushButton:hover { background-color: #d32f2f; }"
        "QPushButton:pressed { background-color: #b71c1c; }"
    );

    // 根据SOC值控制继续充电按钮状态
    if (m_currentSoc == 100) {
        // 当SOC为100%时，继续充电按钮变灰不可点击
        m_continueButton->setEnabled(false);
        m_continueButton->setStyleSheet(
            "QPushButton { background-color: #cccccc; color: #666666; font-size: 18px; font-weight: bold; border-radius: 10px; }"
        );
    } else {
        // 当SOC小于100%时，继续充电按钮可点击
        m_continueButton->setEnabled(true);
        m_continueButton->setStyleSheet(
            "QPushButton { background-color: #4caf50; color: white; font-size: 18px; font-weight: bold; border-radius: 10px; }"
            "QPushButton:hover { background-color: #45a049; }"
            "QPushButton:pressed { background-color: #3d8b40; }"
        );
    }
}

void ChargedStatusWidget::updateColorBySOC(int soc)
{
    // 确保SOC在0-100范围内
    soc = qBound(0, soc, 100);

    // 获取当前SOC对应的颜色
    QString socColor = getColorBySOC(soc);

    // 更新SOC标签颜色
    m_socLabel->setStyleSheet(QString("font-size: 48px; font-weight: bold; color: %1;").arg(socColor));

    // 更新所有电池格子颜色 - 所有格子使用相同的颜色
    for (int i = 0; i < m_batteryCells.size(); i++) {
        QLabel *cell = m_batteryCells.at(i);
        if (cell) {
            cell->setStyleSheet(QString("background-color: %1; border-radius: 3px;").arg(socColor));
        }
    }
}

QString ChargedStatusWidget::getColorBySOC(int soc)
{
    // 确保SOC在0-100范围内
    soc = qBound(0, soc, 100);

    // 从返回待机按钮的红色(#f44336)渐变到继续充电按钮的绿色(#4caf50)
    // 红色: #f44336 = RGB(244, 67, 54)
    // 绿色: #4caf50 = RGB(76, 175, 80)
    int redStart = 244, greenStart = 67, blueStart = 54;
    int redEnd = 76, greenEnd = 175, blueEnd = 80;

    // 根据SOC值进行线性插值
    double ratio = soc / 100.0;
    int red = qRound(redStart + (redEnd - redStart) * ratio);
    int green = qRound(greenStart + (greenEnd - greenStart) * ratio);
    int blue = qRound(blueStart + (blueEnd - blueStart) * ratio);

    return QString("#%1%2%3").arg(red, 2, 16, QLatin1Char('0'))
                              .arg(green, 2, 16, QLatin1Char('0'))
                              .arg(blue, 2, 16, QLatin1Char('0'));
}