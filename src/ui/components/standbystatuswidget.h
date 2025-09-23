#ifndef STANDBYSTATUSWIDGET_H
#define STANDBYSTATUSWIDGET_H

#include "basewidget.h"
#include <QWidget>

// 不需要Ui命名空间，因为我们手动创建UI

class StandbyStatusWidget : public BaseWidget
{
    Q_OBJECT

public:
    explicit StandbyStatusWidget(QWidget *parent = nullptr);
    ~StandbyStatusWidget();

    // 更新充电枪状态
    void updateGunStatus(bool isConnected);

private:
    QLabel *m_gunIconLabel;
    QLabel *m_statusMessageLabel;

    // 创建UI元素
    void initUI();

private slots:
    // 处理语言变更
    void onLanguageChanged();
};

#endif // STANDBYSTATUSWIDGET_H