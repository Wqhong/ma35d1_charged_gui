#ifndef STARTINGSTATUSWIDGET_H
#define STARTINGSTATUSWIDGET_H

#include "src/ui/components/basewidget.h"
#include "src/ui/utils/qrcodegenerator.h"
#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>

namespace Ui {
class StartingStatusWidget;
}

class StartingStatusWidget : public BaseWidget
{
    Q_OBJECT

public:
    explicit StartingStatusWidget(QWidget *parent = nullptr);
    ~StartingStatusWidget();

    // 更新启动进度
    void updateProgress(int progress);

    // 更新二维码
    void updateQrCode(const QString &qrCodeData);

private:
    Ui::StartingStatusWidget *ui;
    QLabel *m_progressLabel;
    QLabel *m_statusMessageLabel;
    QLabel *m_qrCodeLabel; // 二维码标签
    QRCodeGenerator *m_qrCodeGenerator; // 二维码生成器

    // 创建UI元素
    void initUI();

    // 创建支付按钮
    void createPaymentButton(QHBoxLayout *layout, const QString &text, const QString &iconPath);

private slots:
    // 处理语言变更
    void onLanguageChanged();
};

#endif // STARTINGSTATUSWIDGET_H