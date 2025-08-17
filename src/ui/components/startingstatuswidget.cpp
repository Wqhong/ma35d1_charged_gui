#include "startingstatuswidget.h"
#include <QVBoxLayout>
#include <QSpacerItem>
#include <QTimer>
#include <QDebug>

StartingStatusWidget::StartingStatusWidget(QWidget *parent)
    : BaseWidget(parent)
    , m_progress(0)
{
    setName("StartingStatusWidget");

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // 创建标题标签
    m_titleLabel = new QLabel(tr("系统启动中"), this);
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
        "QProgressBar::chunk { background-color: #4CAF50; }"
    );
    mainLayout->addWidget(m_progressBar);

    // 创建进度标签
    m_progressLabel = new QLabel(this);
    m_progressLabel->setStyleSheet("font-size: 16px;");
    m_progressLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_progressLabel);

    // 添加占位符
    mainLayout->addSpacerItem(new QSpacerItem(20, 80, QSizePolicy::Minimum, QSizePolicy::Expanding));

    // 初始状态
    m_currentTask = tr("初始化系统...");
    updateDisplay();

    // 模拟启动进度更新
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &StartingStatusWidget::updateStartingProgress);
    timer->start(500);
}

StartingStatusWidget::~StartingStatusWidget()
{
    // 析构函数
}

void StartingStatusWidget::setData(const QVariant &data)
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

void StartingStatusWidget::updateDisplay()
{
    // 更新状态标签
    m_statusLabel->setText(m_currentTask);

    // 更新进度条
    m_progressBar->setValue(m_progress);

    // 更新进度标签
    m_progressLabel->setText(tr("进度: %1%").arg(m_progress));
}

void StartingStatusWidget::updateStartingProgress()
{
    // 模拟启动进度
    if (m_progress < 100) {
        m_progress += 2;

        // 更新任务状态
        if (m_progress < 20) {
            m_currentTask = tr("初始化系统...");
        } else if (m_progress < 40) {
            m_currentTask = tr("加载硬件驱动...");
        } else if (m_progress < 60) {
            m_currentTask = tr("初始化网络...");
        } else if (m_progress < 80) {
            m_currentTask = tr("加载配置文件...");
        } else if (m_progress < 95) {
            m_currentTask = tr("系统自检...");
        } else {
            m_currentTask = tr("准备就绪...");
        }

        // 更新显示
        updateDisplay();
    } else {
        // 启动完成
        updateDisplay();
        qDebug() << "系统启动完成";
        emit startingCompleted();
    }
}