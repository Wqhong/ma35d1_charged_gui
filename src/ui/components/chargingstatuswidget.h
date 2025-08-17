#ifndef CHARGINGSTATUSWIDGET_H
#define CHARGINGSTATUSWIDGET_H

#include "basewidget.h"
#include <QPushButton>
#include <QLabel>
#include <QProgressBar>
#include <QTimer>

/**
 * @brief 充电中状态组件
 * 显示充电桩充电过程中的各种参数和状态
 */
class ChargingStatusWidget : public BaseWidget
{
    Q_OBJECT

public:
    explicit ChargingStatusWidget(QWidget *parent = nullptr);
    ~ChargingStatusWidget() override;

    // 重写基类方法
    void setData(const QVariant &data) override;
    void updateDisplay() override;

public slots:
    /**
     * @brief 处理停止充电按钮点击
     */
    void onStopChargingClicked();

    /**
     * @brief 更新充电进度
     */
    void updateChargingProgress();

signals:
    /**
     * @brief 请求停止充电
     * @param gunId 充电枪ID
     */
    void stopChargingRequested(int gunId);

private:
    // UI组件
    QLabel *m_titleLabel; ///< 标题标签
    QLabel *m_gunLabel; ///< 充电枪标签
    QLabel *m_socLabel; ///< 电池电量标签
    QProgressBar *m_socProgressBar; ///< 电池电量进度条
    QLabel *m_currentLabel; ///< 电流标签
    QLabel *m_voltageLabel; ///< 电压标签
    QLabel *m_powerLabel; ///< 功率标签
    QLabel *m_timeLabel; ///< 充电时间标签
    QLabel *m_energyLabel; ///< 充电量标签
    QPushButton *m_stopButton; ///< 停止充电按钮

    QTimer *m_progressTimer; ///< 进度更新定时器
    int m_gunId; ///< 充电枪ID
    double m_currentSoc; ///< 当前SOC值
    double m_targetSoc; ///< 目标SOC值
    double m_current; ///< 电流值
    double m_voltage; ///< 电压值
    int m_chargingTime; ///< 充电时间(分钟)
    double m_chargedEnergy; ///< 充电量(kWh)
};

#endif // CHARGINGSTATUSWIDGET_H