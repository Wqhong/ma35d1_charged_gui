#ifndef CHARGEDSTATUSWIDGET_H
#define CHARGEDSTATUSWIDGET_H

#include "basewidget.h"
#include <QPushButton>
#include <QLabel>
#include <QPixmap>

/**
 * @brief 已充电状态组件
 * 显示充电完成后的信息和选项
 */
class ChargedStatusWidget : public BaseWidget
{
    Q_OBJECT

public:
    explicit ChargedStatusWidget(QWidget *parent = nullptr);
    ~ChargedStatusWidget() override;

    // 重写基类方法
    void setData(const QVariant &data) override;
    void updateDisplay() override;

public slots:
    /**
     * @brief 处理返回待机按钮点击
     */
    void onReturnToStandbyClicked();

    /**
     * @brief 处理继续充电按钮点击
     */
    void onContinueChargingClicked();

signals:
    /**
     * @brief 请求返回待机状态
     */
    void returnToStandbyRequested();

    /**
     * @brief 请求继续充电
     * @param gunId 充电枪ID
     */
    void continueChargingRequested(int gunId);

private:
    // UI组件
    QLabel *m_titleLabel; ///< 标题标签
    QLabel *m_gunLabel; ///< 充电枪标签
    QLabel *m_socLabel; ///< 电池电量标签
    QLabel *m_timeLabel; ///< 充电时间标签
    QLabel *m_energyLabel; ///< 充电量标签
    QLabel *m_amountLabel; ///< 充电金额标签
    QLabel *m_statusImage; ///< 状态图片
    QPushButton *m_returnButton; ///< 返回待机按钮
    QPushButton *m_continueButton; ///< 继续充电按钮

    int m_gunId; ///< 充电枪ID
    double m_finalSoc; ///< 最终SOC值
    int m_totalChargingTime; ///< 总充电时间(分钟)
    double m_totalChargedEnergy; ///< 总充电量(kWh)
    double m_totalAmount; ///< 总金额(元)
};

#endif // CHARGEDSTATUSWIDGET_H