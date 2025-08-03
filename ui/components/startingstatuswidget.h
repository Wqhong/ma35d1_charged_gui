#ifndef STARTINGSTATUSWIDGET_H
#define STARTINGSTATUSWIDGET_H

#include "ui/components/basewidget.h"
#include <QWidget>

namespace Ui {
class StartingStatusWidget;
}

class StartingStatusWidget : public BaseWidget
{
    Q_OBJECT

public:
    explicit StartingStatusWidget(QWidget *parent = nullptr);
    ~StartingStatusWidget();

    // 更新启动进度
    void updateProgress(int progress);

private:
    Ui::StartingStatusWidget *ui;
    QLabel *m_progressLabel;
    QLabel *m_statusMessageLabel;

    // 创建UI元素
    void initUI();

private slots:
    // 处理语言变更
    void onLanguageChanged();
};

#endif // STARTINGSTATUSWIDGET_H