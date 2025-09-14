#ifndef STANDBYSTATUSWIDGET_H
#define STANDBYSTATUSWIDGET_H

#include "src/ui/components/basewidget.h"
#include <QWidget>

namespace Ui {
class StandbyStatusWidget;
}

class StandbyStatusWidget : public BaseWidget
{
    Q_OBJECT

public:
    explicit StandbyStatusWidget(QWidget *parent = nullptr);
    ~StandbyStatusWidget();

    // 更新充电枪状态
    void updateGunStatus(bool isConnected);

private:
    Ui::StandbyStatusWidget *ui;
    QLabel *m_gunIconLabel;
    QLabel *m_statusMessageLabel;

    // 创建UI元素
    void initUI();

private slots:
    // 处理语言变更
    void onLanguageChanged();
};

#endif // STANDBYSTATUSWIDGET_H