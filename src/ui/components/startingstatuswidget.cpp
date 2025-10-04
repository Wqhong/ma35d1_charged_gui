#include "startingstatuswidget.h"
#include "ui_startingstatuswidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QPixmap>
#include <QTimer>
#include <QMouseEvent>
#include "../../infrastructure/logging/logmanager.h"

// 引用资源文件中的图标
const QString SCAN_CODE_PLACEHOLDER = ":/images/qrcode.jpg"; // 二维码图片
const QString CARD_ICON = ":/images/card.svg"; // 刷卡图标（使用用户提供的新图标）
const QString POS_ICON = ":/images/POS.svg"; // POS机图标（使用用户提供的新图标）
const QString VIN_ICON = ":/images/VIN.svg"; // VIN识别图标（使用用户提供的新图标）
const QString GUN_UNUSED_ICON = ":/images/gun_unused.svg"; // 充电枪未连接图标
const QString GUN_CONNECTED_ICON = ":/images/gun_connected.svg"; // 充电枪已连接图标

StartingStatusWidget::StartingStatusWidget(QWidget *parent)
    : BaseWidget(parent),
      ui(new Ui::StartingStatusWidget),
      m_qrCodeLabel(nullptr),
      m_progressLabel(nullptr),
      m_gunStatusIconLabel(nullptr)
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

// 获取二维码图片缓存的静态方法实现
QPixmap& StartingStatusWidget::getQrCodePixmapCache()
{
    // 在函数内部创建静态变量，确保在第一次调用时才初始化
    static QPixmap qrCodePixmapCache;

    // 如果缓存为空，尝试加载图片
    if (qrCodePixmapCache.isNull()) {
        LOG_DEBUG("首次访问二维码图片缓存，尝试加载图片");

        // 方法1：尝试资源路径
        if (qrCodePixmapCache.load(SCAN_CODE_PLACEHOLDER)) {
            LOG_DEBUG("成功通过资源路径加载二维码图片");
        }
        // 方法2：尝试绝对路径
        else {
            QString absolutePath = "/home/wqhong/arm-gui-demo/src/resources/images/qrcode.jpg";
            LOG_DEBUG("资源路径加载失败，尝试绝对路径: %s", absolutePath.toStdString().c_str());
            if (qrCodePixmapCache.load(absolutePath)) {
                LOG_DEBUG("成功通过绝对路径加载二维码图片");
            } else {
                LOG_WARNING("无法加载二维码图片，将使用占位文本");
            }
        }
    }

    return qrCodePixmapCache;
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
    if (!getQrCodePixmapCache().isNull()) {
        m_qrCodeLabel->setPixmap(getQrCodePixmapCache().scaled(m_qrCodeLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        m_qrCodeLabel->setText(tr("扫码区域"));
        m_qrCodeLabel->setStyleSheet("font-size: 16px; color: #666; background-color: #f0f0f0; border-radius: 5px;");
    }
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
    paymentButtonsLayout->setSpacing(40); // 调整按钮间距以匹配设计稿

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

// 应用按钮文本标签的所有必要属性
void StartingStatusWidget::applyTextLabelProperties(QLabel *textLabel, const QString &text)
{
    if (!textLabel) return;

    textLabel->setText(text);
    // 修改文本样式，使其更接近设计稿
    textLabel->setStyleSheet("font-size: 14px; color: #333; font-weight: 500;");
    textLabel->setAlignment(Qt::AlignCenter);
    textLabel->setWordWrap(false); // 不换行，一行显示
    textLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    textLabel->setMaximumWidth(180); // 增加最大宽度，确保文本一行显示
    textLabel->setMinimumHeight(30); // 调整最小高度
}

void StartingStatusWidget::createPaymentButton(QHBoxLayout *layout, const QString &text, const QString &iconPath)
{
    QVBoxLayout *buttonLayout = new QVBoxLayout();
    buttonLayout->setSpacing(8);

    // 创建按钮容器
    QFrame *buttonFrame = new QFrame(this);
    // 移除边框，使用与周围一致的背景色
    buttonFrame->setStyleSheet(
        "QFrame { background-color: transparent; border-radius: 10px; }" 
        "QFrame:hover { background-color: #e6f2ff; }" 
        "QFrame:pressed { background-color: #d4eaff; }"
    );
    buttonFrame->setFixedSize(140, 100); // 调整按钮尺寸，适合一行文本显示
    buttonFrame->setCursor(Qt::PointingHandCursor); // 设置鼠标光标为手型
    buttonFrame->setObjectName(text); // 设置对象名以便在点击处理中识别

    // 为按钮添加事件过滤器来处理点击
    buttonFrame->installEventFilter(this);

    QVBoxLayout *buttonInnerLayout = new QVBoxLayout(buttonFrame);
    buttonInnerLayout->setContentsMargins(10, 15, 10, 10); // 调整内边距，优化空间利用

    // 按钮图标区域 - 创建一个带背景色的图标容器
    QFrame *iconContainer = new QFrame(this);
    iconContainer->setStyleSheet("QFrame { background-color: #d4eaff; border-radius: 8px; }" );
    iconContainer->setFixedSize(40, 40); // 图标容器大小
    QVBoxLayout *iconContainerLayout = new QVBoxLayout(iconContainer);
    iconContainerLayout->setContentsMargins(5, 5, 5, 5);

    // 按钮图标
    QLabel *iconLabel = new QLabel(this);
    iconLabel->setFixedSize(30, 30); // 图标大小
    QPixmap iconPixmap(iconPath);
    if (iconPixmap.isNull()) {
        // 如果图标不存在，使用占位符图标
        iconLabel->setText("?");
        iconLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #333;");
        iconLabel->setAlignment(Qt::AlignCenter);
    } else {
        iconLabel->setPixmap(iconPixmap.scaled(iconLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        iconLabel->setAlignment(Qt::AlignCenter);
    }
    iconContainerLayout->addWidget(iconLabel, 0, Qt::AlignCenter);
    buttonInnerLayout->addWidget(iconContainer, 0, Qt::AlignCenter);

    // 按钮文本
    QLabel *textLabel = new QLabel(this);
    textLabel->setObjectName("textLabel" + text); // 设置对象名以便在点击处理中识别
    applyTextLabelProperties(textLabel, text); // 使用统一的属性应用函数
    buttonInnerLayout->addWidget(textLabel, 0, Qt::AlignCenter); // 调整权重，适合一行显示
    
    // 将按钮添加到布局
    layout->addWidget(buttonFrame);
}

// 重写事件过滤器来处理按钮点击
bool StartingStatusWidget::eventFilter(QObject *obj, QEvent *event)
{
    // 检查是否是按钮的鼠标按下事件
    if (event->type() == QEvent::MouseButtonPress && 
        qobject_cast<QFrame*>(obj) && 
        (obj->objectName() == "刷卡" || obj->objectName() == "POS刷卡" || obj->objectName() == "VIN识别")) {
        
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            // 存储被点击按钮的名称
            m_lastClickedButtonName = obj->objectName();
            onPaymentButtonClicked();
        }
    }
    
    // 调用父类的事件过滤器
    return BaseWidget::eventFilter(obj, event);
}

// 处理支付按钮点击
void StartingStatusWidget::onPaymentButtonClicked()
{
    // 查找对应的文本标签
    QString textLabelName = "textLabel" + m_lastClickedButtonName;
    QLabel *textLabel = findChild<QLabel*>(textLabelName);
    
    if (textLabel) {
        // 保存原始文本
        QString originalText = textLabel->text();
        
        // 切换为提示文本
        textLabel->setText(tr("功能暂不支持"));
        textLabel->setStyleSheet("font-size: 14px; color: #ff6b6b; font-weight: bold;");
        
        // 3秒后恢复原始文本和样式
        QTimer::singleShot(3000, [this, textLabel, originalText]() {
            textLabel->setText(originalText);
            textLabel->setStyleSheet("font-size: 14px; color: #333; font-weight: 500;");
        });
        
        // 记录点击日志
        LOG_DEBUG("StartingStatusWidget: Payment button clicked: %s", m_lastClickedButtonName.toStdString().c_str());
    }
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
                    applyTextLabelProperties(cardButtonText, tr("刷卡")); // 应用所有属性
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
                    applyTextLabelProperties(posButtonText, tr("POS刷卡")); // 应用所有属性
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
                    applyTextLabelProperties(vinButtonText, tr("VIN识别")); // 应用所有属性
                }
            }
        }
    }
}

void StartingStatusWidget::updateProgress(int progress, ChargerDataTypes::GunState gunState)
{
    // 防御性编程，确保布局有效
    if (!layout()) {
        LOG_WARNING("StartingStatusWidget::updateProgress: Layout is nullptr");
        return;
    }

    // 如果没有进度标签和图标标签，先创建它们
    if (!m_progressLabel || !m_gunStatusIconLabel) {
        QLayoutItem *titleItem = layout()->itemAt(0);
        if (titleItem && titleItem->layout()) {
            QHBoxLayout *titleLayout = static_cast<QHBoxLayout*>(titleItem->layout());

            // 创建水平布局来包含图标和文本
            QHBoxLayout *gunStatusLayout = new QHBoxLayout();
            gunStatusLayout->setSpacing(5);

            // 创建图标标签
            if (!m_gunStatusIconLabel) {
                m_gunStatusIconLabel = new QLabel(this);
                m_gunStatusIconLabel->setStyleSheet("font-size: 16px;");
                gunStatusLayout->addWidget(m_gunStatusIconLabel);
            }

            // 创建文本标签
            if (!m_progressLabel) {
                m_progressLabel = new QLabel(this);
                m_progressLabel->setStyleSheet("font-size: 16px; color: #666;");
                gunStatusLayout->addWidget(m_progressLabel);
            }

            // 将布局添加到标题布局中
            titleLayout->addLayout(gunStatusLayout);
            titleLayout->setAlignment(gunStatusLayout, Qt::AlignRight);
        } else {
            LOG_WARNING("StartingStatusWidget::updateProgress: Title layout not found");
            return;
        }
    }

    // 更新文本和图标
    if (m_progressLabel) {
        if (gunState == ChargerDataTypes::GunState::CONNECTED) {
            m_progressLabel->setText(tr("充电枪已连接"));
        } else {
            m_progressLabel->setText(tr("等待充电枪连接..."));
        }
    }

    // 更新图标
    if (m_gunStatusIconLabel) {
        QString iconPath = (gunState == ChargerDataTypes::GunState::CONNECTED) ? GUN_CONNECTED_ICON : GUN_UNUSED_ICON;
        QPixmap iconPixmap(iconPath);

        if (!iconPixmap.isNull()) {
            // 设置图标高度与文字大小基本一致（约16px）
            QSize iconSize = QSize(16, 16);
            m_gunStatusIconLabel->setPixmap(iconPixmap.scaled(iconSize, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            m_gunStatusIconLabel->setText(""); // 清空文本
        } else {
            // 如果图标加载失败，使用文本替代
            m_gunStatusIconLabel->setText((gunState == ChargerDataTypes::GunState::CONNECTED) ? "⚡" : "🔌");
            LOG_WARNING("Failed to load gun status icon");
        }
    }
}

void StartingStatusWidget::updateQrCode(const QString &qrCodeData)
{
    // 防御性编程，确保布局有效
    if (!layout()) {
        LOG_WARNING("StartingStatusWidget::updateQrCode: Layout is nullptr");
        return;
    }

    // 只在首次加载或文本变化时更新
    static QString lastQrCodeData;
    if (lastQrCodeData.isEmpty() || lastQrCodeData != qrCodeData) {
        lastQrCodeData = qrCodeData;

        // 使用静态方法获取二维码图片缓存
                LOG_DEBUG("更新二维码图片，使用静态缓存方法");

                if (m_qrCodeLabel) {
                    if (!getQrCodePixmapCache().isNull()) {
                        m_qrCodeLabel->setPixmap(getQrCodePixmapCache().scaled(m_qrCodeLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
                        m_qrCodeLabel->setStyleSheet(""); // 重置样式
                        LOG_DEBUG("成功使用静态缓存更新二维码图片");
                    } else {
                        // 如果静态缓存为空，显示占位文本
                        m_qrCodeLabel->setText(tr("扫码区域"));
                        m_qrCodeLabel->setStyleSheet("font-size: 16px; color: #666; background-color: #f0f0f0; border-radius: 5px;");
                        LOG_WARNING("静态缓存为空，显示占位文本");
                    }
                } else {
                    LOG_WARNING("StartingStatusWidget::updateQrCode: m_qrCodeLabel is nullptr");
                }

        // 更新二维码下方的文本
        QLayoutItem *qrCodeItem = layout()->itemAt(1);
        if (qrCodeItem && qrCodeItem->layout()) {
            QFrame *qrCodeFrame = qobject_cast<QFrame*>(qrCodeItem->layout()->itemAt(0)->widget());
            if (qrCodeFrame && qrCodeFrame->layout()) {
                QLabel *qrCodeTextLabel = qobject_cast<QLabel*>(qrCodeFrame->layout()->itemAt(1)->widget());
                if (qrCodeTextLabel) {
                    qrCodeTextLabel->setText(qrCodeData);
                } else {
                            LOG_WARNING("StartingStatusWidget::updateQrCode: qrCodeTextLabel is nullptr");
                        }
                    } else {
                        LOG_WARNING("StartingStatusWidget::updateQrCode: qrCodeFrame or its layout is nullptr");
                    }
                } else {
                    LOG_WARNING("StartingStatusWidget::updateQrCode: qrCodeItem or its layout is nullptr");
                }
    }
}