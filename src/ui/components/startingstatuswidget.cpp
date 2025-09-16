#include "src/ui/components/startingstatuswidget.h"
#include "ui_startingstatuswidget.h"
#include "src/ui/utils/qrcodegenerator.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QPixmap>

// 引用资源文件中的图标
const QString SCAN_CODE_PLACEHOLDER = ":/resources/images/placeholder_qrcode.svg"; // 二维码占位图
const QString CARD_ICON = ":/resources/images/card_icon.png"; // 刷卡图标
const QString POS_ICON = ":/resources/images/pos_icon.png"; // POS机图标
const QString VIN_ICON = ":/resources/images/vin_icon.png"; // VIN识别图标

StartingStatusWidget::StartingStatusWidget(QWidget *parent)
    : BaseWidget(parent),
      ui(new Ui::StartingStatusWidget),
      m_qrCodeLabel(nullptr),
      m_qrCodeGenerator(new QRCodeGenerator(this))
{
    // 不使用ui->setupUi(this)，因为我们要手动创建布局
    initUI();

    // 连接语言变更信号
    connect(this, &BaseWidget::languageChanged, this, &StartingStatusWidget::onLanguageChanged);
}

StartingStatusWidget::~StartingStatusWidget()
{
    delete ui;
}

void StartingStatusWidget::initUI()
{
    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(30);

    // 创建标题区域
    QHBoxLayout *titleLayout = new QHBoxLayout();
    QLabel *titleLabel = new QLabel(tr("扫码启动充电"), this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    titleLayout->addWidget(titleLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(titleLayout);

    // 创建二维码区域
    QHBoxLayout *qrCodeLayout = new QHBoxLayout();
    QFrame *qrCodeFrame = new QFrame(this);
    qrCodeFrame->setStyleSheet("QFrame { background-color: white; border: 1px solid #ddd; border-radius: 10px; }");
    qrCodeFrame->setFixedSize(300, 300);

    QVBoxLayout *qrCodeInnerLayout = new QVBoxLayout(qrCodeFrame);
    qrCodeInnerLayout->setContentsMargins(20, 20, 20, 20);

    // 二维码图片
    m_qrCodeLabel = new QLabel(this);
    m_qrCodeLabel->setFixedSize(240, 240);
    
    // 初始显示占位图
    QPixmap qrCodePixmap(SCAN_CODE_PLACEHOLDER);
    m_qrCodeLabel->setPixmap(qrCodePixmap.scaled(m_qrCodeLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    qrCodeInnerLayout->addWidget(m_qrCodeLabel, 0, Qt::AlignCenter);

    // 二维码下方文字
    QLabel *qrCodeTextLabel = new QLabel(tr("3702120321129"), this);
    qrCodeTextLabel->setStyleSheet("font-size: 14px;");
    qrCodeInnerLayout->addWidget(qrCodeTextLabel, 0, Qt::AlignCenter);

    qrCodeLayout->addWidget(qrCodeFrame, 0, Qt::AlignCenter);
    mainLayout->addLayout(qrCodeLayout);

    // 创建其他支付方式文字
    QHBoxLayout *otherPaymentsTextLayout = new QHBoxLayout();
    QLabel *otherPaymentsTextLabel = new QLabel(tr("其他启动充电方式"), this);
    otherPaymentsTextLabel->setStyleSheet("font-size: 16px; color: #666;");
    otherPaymentsTextLayout->addWidget(otherPaymentsTextLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(otherPaymentsTextLayout);

    // 创建支付方式按钮区域
    QHBoxLayout *paymentButtonsLayout = new QHBoxLayout();
    paymentButtonsLayout->setSpacing(30);

    // 刷卡按钮
    createPaymentButton(paymentButtonsLayout, tr("刷卡"), CARD_ICON);

    // POS刷卡按钮
    createPaymentButton(paymentButtonsLayout, tr("POS刷卡"), POS_ICON);

    // VIN识别按钮
    createPaymentButton(paymentButtonsLayout, tr("VIN识别"), VIN_ICON);

    mainLayout->addLayout(paymentButtonsLayout);

    // 添加伸缩项，使内容居中
    mainLayout->addStretch();
}

void StartingStatusWidget::createPaymentButton(QHBoxLayout *layout, const QString &text, const QString &iconPath)
{
    QVBoxLayout *buttonLayout = new QVBoxLayout();
    buttonLayout->setSpacing(10);

    QFrame *buttonFrame = new QFrame(this);
    buttonFrame->setStyleSheet("QFrame { background-color: #e6f2ff; border-radius: 10px; }");
    buttonFrame->setFixedSize(100, 100);

    QVBoxLayout *buttonInnerLayout = new QVBoxLayout(buttonFrame);
    buttonInnerLayout->setContentsMargins(10, 10, 10, 10);

    // 按钮图标
    QLabel *iconLabel = new QLabel(this);
    iconLabel->setFixedSize(40, 40);
    QPixmap iconPixmap(iconPath);
    if (iconPixmap.isNull()) {
        // 如果图标不存在，使用文本替代
        iconLabel->setText(text);
        iconLabel->setStyleSheet("font-size: 14px; font-weight: bold;");
    } else {
        iconLabel->setPixmap(iconPixmap.scaled(iconLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    buttonInnerLayout->addWidget(iconLabel, 0, Qt::AlignCenter);

    // 按钮文本
    QLabel *textLabel = new QLabel(text, this);
    textLabel->setStyleSheet("font-size: 14px;");
    buttonInnerLayout->addWidget(textLabel, 0, Qt::AlignCenter);

    buttonLayout->addWidget(buttonFrame);
    layout->addLayout(buttonLayout);
}

void StartingStatusWidget::onLanguageChanged()
{
    // 更新标题
    QLayoutItem *titleItem = layout()->itemAt(0);
    if (titleItem && titleItem->layout()) {
        QLabel *titleLabel = qobject_cast<QLabel*>(titleItem->layout()->itemAt(0)->widget());
        if (titleLabel) {
            titleLabel->setText(tr("扫码启动充电"));
        }
    }

    // 更新其他支付方式文字
    QLayoutItem *otherPaymentsTextItem = layout()->itemAt(3);
    if (otherPaymentsTextItem && otherPaymentsTextItem->layout()) {
        QLabel *otherPaymentsTextLabel = qobject_cast<QLabel*>(otherPaymentsTextItem->layout()->itemAt(0)->widget());
        if (otherPaymentsTextLabel) {
            otherPaymentsTextLabel->setText(tr("其他启动充电方式"));
        }
    }

    // 更新支付按钮文本
    QLayoutItem *paymentButtonsItem = layout()->itemAt(4);
    if (paymentButtonsItem && paymentButtonsItem->layout()) {
        // 更新刷卡按钮
        QLayoutItem *cardButtonItem = paymentButtonsItem->layout()->itemAt(0);
        if (cardButtonItem && cardButtonItem->layout()) {
            QFrame *cardButtonFrame = qobject_cast<QFrame*>(cardButtonItem->layout()->itemAt(0)->widget());
            if (cardButtonFrame && cardButtonFrame->layout()) {
                QLabel *cardButtonText = qobject_cast<QLabel*>(cardButtonFrame->layout()->itemAt(1)->widget());
                if (cardButtonText) {
                    cardButtonText->setText(tr("刷卡"));
                }
            }
        }

        // 更新POS刷卡按钮
        QLayoutItem *posButtonItem = paymentButtonsItem->layout()->itemAt(1);
        if (posButtonItem && posButtonItem->layout()) {
            QFrame *posButtonFrame = qobject_cast<QFrame*>(posButtonItem->layout()->itemAt(0)->widget());
            if (posButtonFrame && posButtonFrame->layout()) {
                QLabel *posButtonText = qobject_cast<QLabel*>(posButtonFrame->layout()->itemAt(1)->widget());
                if (posButtonText) {
                    posButtonText->setText(tr("POS刷卡"));
                }
            }
        }

        // 更新VIN识别按钮
        QLayoutItem *vinButtonItem = paymentButtonsItem->layout()->itemAt(2);
        if (vinButtonItem && vinButtonItem->layout()) {
            QFrame *vinButtonFrame = qobject_cast<QFrame*>(vinButtonItem->layout()->itemAt(0)->widget());
            if (vinButtonFrame && vinButtonFrame->layout()) {
                QLabel *vinButtonText = qobject_cast<QLabel*>(vinButtonFrame->layout()->itemAt(1)->widget());
                if (vinButtonText) {
                    vinButtonText->setText(tr("VIN识别"));
                }
            }
        }
    }
}

void StartingStatusWidget::updateProgress(int progress)
{
    // 如果没有进度标签，先创建它
    if (!m_progressLabel) {
        QLayoutItem *titleItem = layout()->itemAt(0);
        if (titleItem && titleItem->layout()) {
            QHBoxLayout *titleLayout = static_cast<QHBoxLayout*>(titleItem->layout());
            m_progressLabel = new QLabel(this);
            m_progressLabel->setStyleSheet("font-size: 16px; color: #666;");
            titleLayout->addWidget(m_progressLabel, 0, Qt::AlignRight);
        }
    }
    
    // 更新进度文本
    if (m_progressLabel) {
        m_progressLabel->setText(tr("启动进度: %1%").arg(progress));
    }
}

void StartingStatusWidget::updateQrCode(const QString &qrCodeData)
{
    // 生成二维码图片
    if (m_qrCodeGenerator && m_qrCodeLabel) {
        QPixmap qrCodePixmap = m_qrCodeGenerator->generateQRCode(qrCodeData, 240);
        m_qrCodeLabel->setPixmap(qrCodePixmap.scaled(m_qrCodeLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    
    // 更新二维码下方的文本
    QLayoutItem *qrCodeItem = layout()->itemAt(1);
    if (qrCodeItem && qrCodeItem->layout()) {
        QFrame *qrCodeFrame = qobject_cast<QFrame*>(qrCodeItem->layout()->itemAt(0)->widget());
        if (qrCodeFrame && qrCodeFrame->layout()) {
            QLabel *qrCodeTextLabel = qobject_cast<QLabel*>(qrCodeFrame->layout()->itemAt(1)->widget());
            if (qrCodeTextLabel) {
                qrCodeTextLabel->setText(qrCodeData);
            }
        }
    }
}