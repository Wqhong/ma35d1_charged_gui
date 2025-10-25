#ifndef CHARGEDSTATUSWIDGET_H
#define CHARGEDSTATUSWIDGET_H

#include "basewidget.h"
#include <QLabel>
#include <QPushButton>
#include <QList>

namespace Ui {
class ChargedStatusWidget;
}

class ChargedStatusWidget : public BaseWidget
{
    Q_OBJECT
public:
    explicit ChargedStatusWidget(QWidget *parent = nullptr);
    ~ChargedStatusWidget();

    // 更新充电枪状态
    void updateGunStatus(const QString &status);

    // 设置充电完成信息
    void setChargedInfo(double chargedEnergy, double chargedAmount, const QString &startTime,
                       int chargingTime, int startSoc, const QString &endReason, int endSoc);

signals:
    // 返回待机状态请求
    void returnToStandbyRequested();

    // 继续充电请求
    void continueChargingRequested();

private slots:
    // 继续充电按钮点击
    void onContinueChargingClicked();

    // 返回待机按钮点击
    void onReturnToStandbyClicked();

private:
    // 创建充电进度区域
    QWidget* createChargingProgressArea();

    // 创建充电报告区域
    QWidget* createChargingReportArea();

    // 创建操作按钮区域
    void createActionButtonsArea();

    // 重写鼠标点击事件
    void mousePressEvent(QMouseEvent *event) override;

    Ui::ChargedStatusWidget *ui;

    // SOC标签
    QLabel *m_socLabel;

    // 已充电量标签
    QLabel *m_chargedEnergyLabel;

    // 已充金额标签
    QLabel *m_chargedAmountLabel;

    // 起始时间标签
    QLabel *m_startTimeLabel;

    // 充电时长标签
    QLabel *m_chargingTimeLabel;

    // 起始SOC标签
    QLabel *m_startSocLabel;

    // 终止原因标签
    QLabel *m_endReasonLabel;
    
    // 当前SOC值
    int m_currentSoc;
    
    // 返回待机按钮
    QPushButton *m_returnButton;
    
    // 继续充电按钮
    QPushButton *m_continueButton;
    
    // 根据SOC值更新按钮状态
    void updateButtonState();
    
    // 根据SOC值更新颜色
    void updateColorBySOC(int soc);
    
    // 根据SOC值获取渐变颜色
    QString getColorBySOC(int soc);
    
    // 电池格子标签列表
    QList<QLabel*> m_batteryCells;
};

#endif // CHARGEDSTATUSWIDGET_H