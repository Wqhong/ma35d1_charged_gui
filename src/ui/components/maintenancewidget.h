#ifndef MAINTENANCEWIDGET_H
#define MAINTENANCEWIDGET_H

#include "basewidget.h"
#include <QPushButton>
#include <QLabel>
#include <QProgressBar>

/**
 * @brief 维护状态组件
 * 显示充电桩维护状态和进度
 */
class MaintenanceWidget : public BaseWidget
{
    Q_OBJECT

public:
    explicit MaintenanceWidget(QWidget *parent = nullptr);
    ~MaintenanceWidget() override;

    // 重写基类方法
    void setData(const QVariant &data) override;
    void updateDisplay() override;

public slots:
    /**
     * @brief 处理维护完成按钮点击
     */
    void onMaintenanceCompletedClicked();

    /**
     * @brief 更新维护进度
     */
    void updateMaintenanceProgress();

signals:
    /**
     * @brief 维护完成信号
     */
    void maintenanceCompleted();

private:
    // UI组件
    QLabel *m_titleLabel; ///< 标题标签
    QLabel *m_statusLabel; ///< 状态标签
    QProgressBar *m_progressBar; ///< 进度条
    QLabel *m_progressLabel; ///< 进度标签
    QPushButton *m_completeButton; ///< 维护完成按钮

    int m_progress; ///< 维护进度(%)
    QString m_currentTask; ///< 当前任务
};

#endif // MAINTENANCEWIDGET_H