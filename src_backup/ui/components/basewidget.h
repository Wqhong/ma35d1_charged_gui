#ifndef BASEWIDGET_H
#define BASEWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>

namespace Ui {
class BaseWidget;
}

class BaseWidget : public QWidget
{
    Q_OBJECT
public:
    explicit BaseWidget(QWidget *parent = nullptr);
    ~BaseWidget();

    // 创建标题区域
    QWidget* createTitleArea(const QString &title);

    // 加载图标
    void loadIcon(QLabel *label, const QString &absolutePath, const QString &resourcePath, const QString &debugMsg);

protected:
    // 主布局
    QVBoxLayout *m_mainLayout;

    // 图标标签
    QLabel *m_gunIconLabel;

    // 状态标签
    QLabel *m_gunStatusLabel;

signals:
    // 语言变更信号
    void languageChanged();

private:
    Ui::BaseWidget *ui;
};

#endif // BASEWIDGET_H