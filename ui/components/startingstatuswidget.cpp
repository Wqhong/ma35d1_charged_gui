#include "ui/components/startingstatuswidget.h"
#include "ui_startingstatuswidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>

StartingStatusWidget::StartingStatusWidget(QWidget *parent)
    : BaseWidget(parent),
      ui(new Ui::StartingStatusWidget),
      m_progressLabel(nullptr),
      m_statusMessageLabel(nullptr)
{
    // 不使用ui->setupUi(this)，因为我们要手动创建布局
    initUI();

    // 初始进度为0
    updateProgress(0);

    // 连接语言变更信号
    connect(this, &BaseWidget::languageChanged, this, &StartingStatusWidget::onLanguageChanged);
}

StartingStatusWidget::~StartingStatusWidget()
{
    delete ui;
}

void StartingStatusWidget::initUI()
{
    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // 创建标题区域
    QHBoxLayout *titleLayout = new QHBoxLayout();
    QLabel *titleLabel = new QLabel(tr("启动中"), this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    titleLayout->addWidget(titleLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(titleLayout);

    // 创建状态消息区域
    QHBoxLayout *messageLayout = new QHBoxLayout();
    m_statusMessageLabel = new QLabel(tr("系统正在启动，请稍候..."), this);
    m_statusMessageLabel->setStyleSheet("font-size: 18px;");
    messageLayout->addWidget(m_statusMessageLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(messageLayout);

    // 创建进度条区域
    QHBoxLayout *progressLayout = new QHBoxLayout();
    QProgressBar *progressBar = new QProgressBar(this);
    progressBar->setRange(0, 100);
    progressBar->setValue(0);
    progressBar->setFixedWidth(400);
    progressLayout->addWidget(progressBar, 0, Qt::AlignCenter);
    mainLayout->addLayout(progressLayout);

    // 创建进度标签区域
    QHBoxLayout *progressLabelLayout = new QHBoxLayout();
    m_progressLabel = new QLabel("0%", this);
    m_progressLabel->setStyleSheet("font-size: 18px;");
    progressLabelLayout->addWidget(m_progressLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(progressLabelLayout);

    // 添加伸缩项，使内容居中
    mainLayout->addStretch();
}

void StartingStatusWidget::updateProgress(int progress)
{
    if (m_progressLabel) {
        m_progressLabel->setText(QString("%1%").arg(progress));
    }

    // 更新进度条
    QLayoutItem *progressItem = layout()->itemAt(2);
    if (progressItem && progressItem->layout()) {
        QProgressBar *progressBar = qobject_cast<QProgressBar*>(progressItem->layout()->itemAt(0)->widget());
        if (progressBar) {
            progressBar->setValue(progress);
        }
    }

    // 如果进度达到100%，更新状态消息
    if (progress >= 100 && m_statusMessageLabel) {
        m_statusMessageLabel->setText(tr("启动完成，准备开始充电"));
    }
}

void StartingStatusWidget::onLanguageChanged()
{
    // 更新标题
    QLayoutItem *titleItem = layout()->itemAt(0);
    if (titleItem && titleItem->layout()) {
        QLabel *titleLabel = qobject_cast<QLabel*>(titleItem->layout()->itemAt(0)->widget());
        if (titleLabel) {
            titleLabel->setText(tr("启动中"));
        }
    }

    // 更新状态消息
    if (m_statusMessageLabel) {
        QLayoutItem *progressItem = layout()->itemAt(2);
        if (progressItem && progressItem->layout()) {
            QProgressBar *progressBar = qobject_cast<QProgressBar*>(progressItem->layout()->itemAt(0)->widget());
            if (progressBar && progressBar->value() >= 100) {
                m_statusMessageLabel->setText(tr("启动完成，准备开始充电"));
            } else {
                m_statusMessageLabel->setText(tr("系统正在启动，请稍候..."));
            }
        }
    }
}