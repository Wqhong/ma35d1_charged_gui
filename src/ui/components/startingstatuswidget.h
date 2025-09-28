#ifndef STARTINGSTATUSWIDGET_H
#define STARTINGSTATUSWIDGET_H

#include "basewidget.h"
#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>
#include "../../api/interfacedefinitions.h"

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
    void updateProgress(int progress, ChargerDataTypes::GunState gunState);

    // 更新二维码
    void updateQrCode(const QString &qrCodeData);

private:
    // 获取二维码图片缓存的静态方法
    static QPixmap& getQrCodePixmapCache();
    Ui::StartingStatusWidget *ui;
    QLabel *m_progressLabel;
    QLabel *m_statusMessageLabel;
    QLabel *m_qrCodeLabel; // 二维码标签
    QLabel *m_gunStatusIconLabel; // 充电枪状态图标标签
    QString m_lastClickedButtonName; // 存储最后点击的按钮名称

    // 创建UI元素
    void initUI();

    // 创建支付按钮
    void createPaymentButton(QHBoxLayout *layout, const QString &text, const QString &iconPath);

    // 应用按钮文本标签的所有必要属性
    void applyTextLabelProperties(QLabel *textLabel, const QString &text);

protected:
    // 重写事件过滤器来处理按钮点击
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    // 处理语言变更
    void onLanguageChanged();
    // 处理支付按钮点击
    void onPaymentButtonClicked();
};

#endif // STARTINGSTATUSWIDGET_H