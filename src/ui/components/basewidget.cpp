#include "basewidget.h"

BaseWidget::BaseWidget(QWidget *parent)
    : QWidget(parent)
{
    // 基类构造函数
    // 设置默认样式
    setStyleSheet("background-color: #f5f5f5;");
}

BaseWidget::~BaseWidget()
{
    // 基类析构函数
}

void BaseWidget::setData(const QVariant &data)
{
    m_data = data;
    updateDisplay(); // 数据更新后刷新显示
}

QVariant BaseWidget::getData() const
{
    return m_data;
}

void BaseWidget::updateDisplay()
{
    // 默认实现为空
    // 子类应根据需要重写此方法
}

QString BaseWidget::name() const
{
    return m_name;
}

void BaseWidget::setName(const QString &name)
{
    m_name = name;
}