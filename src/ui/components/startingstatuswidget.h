#ifndef STARTINGSTATUSWIDGET_H
#define STARTINGSTATUSWIDGET_H

#include "basewidget.h"
#include <QLabel>
#include <QProgressBar>

/**
 * @brief 启动状态组件
 * 显示充电桩系统启动过程
 */
class StartingStatusWidget : public BaseWidget
{
    Q_OBJECT

public:
    explicit StartingStatusWidget(QWidget *parent = nullptr);
    ~StartingStatusWidget() override;

    // 重写基类方法
    void setData(const QVariant &data) override;
    void updateDisplay() override;

public slots:
    /**
     * @brief 更新启动进度
     */
    void updateStartingProgress();

signals:
    /**
     * @brief 启动完成信号
     */
    void startingCompleted();

private:
    // UI组件
    QLabel *m_titleLabel; ///< 标题标签
    QLabel *m_statusLabel; ///< 状态标签
    QProgressBar *m_progressBar; ///< 进度条
    QLabel *m_progressLabel; ///< 进度标签

    int m_progress; ///< 启动进度(%)
    QString m_currentTask; ///< 当前任务
};

#endif // STARTINGSTATUSWIDGET_H