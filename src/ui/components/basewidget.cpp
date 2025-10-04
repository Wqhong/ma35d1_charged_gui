#include "basewidget.h"
#include "ui_basewidget.h"
#include <QPixmap>
#include <QHBoxLayout>
#include "../../infrastructure/logging/logmanager.h"

BaseWidget::BaseWidget(QWidget *parent) :
    QWidget(parent),
    m_mainLayout(nullptr),
    m_gunIconLabel(nullptr),
    m_gunStatusLabel(nullptr),
    ui(new Ui::BaseWidget)
{
    // 不使用ui->setupUi(this)，因为我们要手动创建布局

    // 设置背景颜色
    setStyleSheet("background-color: #f8f8f8;");

    // 主布局将在子类的initUI()方法中创建
    m_mainLayout = nullptr;
}

BaseWidget::~BaseWidget()
{
    delete ui;
}

QWidget* BaseWidget::createTitleArea(const QString &title)
{
    QWidget *titleWidget = new QWidget();
    titleWidget->setStyleSheet("background-color: #ffffff; border-radius: 10px;");

    QHBoxLayout *layout = new QHBoxLayout(titleWidget);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(20);

    // 图标
    m_gunIconLabel = new QLabel(titleWidget);
    m_gunIconLabel->setFixedSize(100, 100);
    layout->addWidget(m_gunIconLabel, 0, Qt::AlignCenter);

    // 标题标签
    m_gunStatusLabel = new QLabel(title, titleWidget);
    m_gunStatusLabel->setStyleSheet("font-size: 20px; font-weight: bold;");
    layout->addWidget(m_gunStatusLabel, 0, Qt::AlignCenter);

    // 占位符
    layout->addStretch();

    return titleWidget;
}

void BaseWidget::loadIcon(QLabel *label, const QString &absolutePath, const QString &resourcePath, const QString &debugMsg)
{
    // 尝试使用绝对路径加载图标
    QPixmap pixmap(absolutePath);
    if (pixmap.isNull()) {
        LOG_DEBUG("Failed to load %s with absolute path!", debugMsg.toStdString().c_str());
        // 回退到资源路径
        pixmap.load(resourcePath);
        if (pixmap.isNull()) {
            LOG_DEBUG("Failed to load %s with resource path too!", debugMsg.toStdString().c_str());
            label->setStyleSheet("background-color: #ffcccc; border-radius: 10px;");
        } else {
            label->setPixmap(pixmap);
            label->setScaledContents(true);
        }
    } else {
        LOG_DEBUG("%s loaded successfully with absolute path!", debugMsg.toStdString().c_str());
        label->setPixmap(pixmap);
        label->setScaledContents(true);
    }
}