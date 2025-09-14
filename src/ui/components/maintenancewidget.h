#ifndef MAINTENANCEWIDGET_H
#define MAINTENANCEWIDGET_H

#include "src/ui/components/basewidget.h"
#include <QWidget>
#include <QLabel>
#include <QTimer>

namespace Ui {
class MaintenanceWidget;
}

class MaintenanceWidget : public BaseWidget
{
    Q_OBJECT

public:
    explicit MaintenanceWidget(QWidget *parent = nullptr);
    ~MaintenanceWidget();

    // 更新维护信息
    void updateMaintenanceInfo(const QString &info);

    // 完成维护
    void finishMaintenance();

    // 更新维护进度
    void updateMaintenanceProgress();

signals:
    // 维护完成信号
    void maintenanceCompleted();

private:
    Ui::MaintenanceWidget *ui;
    QLabel *m_maintenanceInfoLabel;
    QVBoxLayout *m_mainLayout;
    QTimer *m_autoCompleteTimer;

    // 创建UI元素
    void initUI();
    void createMaintenanceInfoArea();
    void createActionButtons();

private slots:
    // 处理完成维护按钮点击
    void onFinishMaintenanceClicked();

    // 处理语言变更
    void onLanguageChanged();
};

#endif // MAINTENANCEWIDGET_H