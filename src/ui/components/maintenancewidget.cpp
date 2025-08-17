#include "maintenancewidget.h"
#include <QVBoxLayout>
#include <QSpacerItem>
#include <QTimer>
#include <QDebug>

MaintenanceWidget::MaintenanceWidget(QWidget *parent)
    : BaseWidget(parent)
    , m_progress(0)
{
    setName("MaintenanceWidget");

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // 创建标题标签
    m_titleLabel = new QLabel(tr("系统维护"), this);
    m_titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    m_titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_titleLabel);

    // 创建状态标签
    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet("font-size: 18px;");
    m_statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_statusLabel);

    // 创建进度条
    m_progressBar = new QProgressBar(this);
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    m_progressBar->setStyleSheet(
        "QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; }"
        "QProgressBar::chunk { background-color: #2196F3; }"
    );
    mainLayout->addWidget(m_progressBar);

    // 创建进度标签
    m_progressLabel = new QLabel(this);
    m_progressLabel->setStyleSheet("font-size: 16px;");
    m_progressLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_progressLabel);

    // 添加占位符
    mainLayout->addSpacerItem(new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding));

    // 创建维护完成按钮
    m_completeButton = new QPushButton(tr("维护完成"), this);
    m_completeButton->setFixedSize(200, 50);
    m_completeButton->setStyleSheet(
        "QPushButton { background-color: #4CAF50; border-radius: 5px; color: white; font-size: 18px; font-weight: bold; }"
        "QPushButton:hover { background-color: #45a049; }"
    );
    connect(m_completeButton, &QPushButton::clicked, this, &MaintenanceWidget::onMaintenanceCompletedClicked);
    mainLayout->addWidget(m_completeButton, 0, Qt::AlignCenter);

    // 初始状态
    m_currentTask = tr("系统检查中...");
    updateDisplay();

    // 模拟维护进度更新
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MaintenanceWidget::updateMaintenanceProgress);
    timer->start(1000);
}

MaintenanceWidget::~MaintenanceWidget()
{
    // 析构函数
}

void MaintenanceWidget::setData(const QVariant &data)
{
    BaseWidget::setData(data);

    // 解析传入的数据
    if (data.canConvert<QMap<QString, QVariant>>()) {
        QMap<QString, QVariant> map = data.toMap();

        if (map.contains("progress")) {
            m_progress = map.value("progress").toInt();
        }

        if (map.contains("currentTask")) {
            m_currentTask = map.value("currentTask").toString();
        }

        // 更新显示
        updateDisplay();
    }
}

void MaintenanceWidget::updateDisplay()
{
    // 更新状态标签
    m_statusLabel->setText(m_currentTask);

    // 更新进度条
    m_progressBar->setValue(m_progress);

    // 更新进度标签
    m_progressLabel->setText(tr("进度: %1%").arg(m_progress));
}

void MaintenanceWidget::onMaintenanceCompletedClicked()
{
    qDebug() << "维护完成，请求返回待机状态";
    emit maintenanceCompleted();
}

void MaintenanceWidget::updateMaintenanceProgress()
{
    // 模拟维护进度
    if (m_progress < 100) {
        m_progress += 1;

        // 更新任务状态
        if (m_progress < 20) {
            m_currentTask = tr("系统检查中...");
        } else if (m_progress < 40) {
            m_currentTask = tr("硬件检测中...");
        } else if (m_progress < 60) {
            m_currentTask = tr("软件更新中...");
        } else if (m_progress < 80) {
            m_currentTask = tr("参数校准中...");
        } else {
            m_currentTask = tr("系统重启中...");
        }

        // 更新显示
        updateDisplay();
    } else {
        // 维护完成
        m_currentTask = tr("维护完成");
        updateDisplay();
    }
}