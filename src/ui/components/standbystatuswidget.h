#ifndef STANDBYSTATUSWIDGET_H
#define STANDBYSTATUSWIDGET_H

#include "basewidget.h"
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

/**
 * @brief 待机状态组件
 * 显示充电桩待机状态，提供启动充电按钮
 */
class StandbyStatusWidget : public BaseWidget
{
    Q_OBJECT

public:
    explicit StandbyStatusWidget(QWidget *parent = nullptr);
    ~StandbyStatusWidget() override;

    // 重写基类方法
    void setData(const QVariant &data) override;
    void updateDisplay() override;

public slots:
    /**
     * @brief 处理启动充电按钮点击
     */
    void onStartChargingClicked();

    /**
     * @brief 处理充电枪选择
     * @param gunId 充电枪ID
     */
    void onGunSelected(int gunId);

signals:
    /**
     * @brief 请求启动充电
     * @param gunId 充电枪ID
     */
    void startChargingRequested(int gunId);

private:
    // UI组件
    QLabel *m_titleLabel; ///< 标题标签
    QLabel *m_statusLabel; ///< 状态标签
    QPushButton *m_startButton; ///< 启动充电按钮
    QPushButton *m_gunAButton; ///< A枪选择按钮
    QPushButton *m_gunBButton; ///< B枪选择按钮
    QVBoxLayout *m_mainLayout; ///< 主布局

    int m_selectedGunId; ///< 选中的充电枪ID
};

#endif // STANDBYSTATUSWIDGET_H