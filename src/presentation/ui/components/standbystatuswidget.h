#ifndef STANDBYSTATUSWIDGET_H
#define STANDBYSTATUSWIDGET_H

#include "basewidget.h"
#include <QWidget>
#include <QPushButton>
#include "../../api/interfacedefinitions.h"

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
    void updateGunStatus(ChargerDataTypes::GunState state);

signals:
    // 扫码充电按钮点击信号
    void scanCodeChargingClicked();

private:
    Ui::StandbyStatusWidget *ui;
    QLabel *m_gunIconLabel;
    QLabel *m_statusMessageLabel;
    QPushButton *m_scanCodeButton; // 扫码充电按钮

    // 创建UI元素
    void initUI();
    // 处理扫码充电按钮点击
    void onScanCodeButtonClicked();

private slots:
    // 处理语言变更
    void onLanguageChanged();
};

#endif // STANDBYSTATUSWIDGET_H