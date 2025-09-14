#ifndef CHARGINGSTATUSWIDGET_H
#define CHARGINGSTATUSWIDGET_H

#include "src/ui/components/basewidget.h"
#include <QWidget>
#include <QLabel>
#include <QProgressBar>

namespace Ui {
class ChargingStatusWidget;
}

class ChargingStatusWidget : public BaseWidget
{
    Q_OBJECT

public:
    explicit ChargingStatusWidget(QWidget *parent = nullptr);
    ~ChargingStatusWidget();

    // 更新充电参数
    void setChargingParams(int soc, float current, float voltage, int remainingTime);

private:
    Ui::ChargingStatusWidget *ui;
    QLabel *m_socLabel;
    QLabel *m_currentLabel;
    QLabel *m_voltageLabel;
    QLabel *m_remainingTimeLabel;
    QProgressBar *m_chargingProgressBar;
    QLabel *m_batteryIconLabel;

    // 创建UI元素
    void initUI();
    // 创建充电进度区域
    void createChargingProgressArea(QVBoxLayout *mainLayout);
    // 创建充电信息区域
    void createChargingInfoArea(QVBoxLayout *mainLayout);

private slots:
    // 处理语言变更
    void onLanguageChanged();
};

#endif // CHARGINGSTATUSWIDGET_H