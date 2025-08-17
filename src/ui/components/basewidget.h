#ifndef BASEWIDGET_H
#define BASEWIDGET_H

#include <QWidget>
#include <QString>
#include <QVariant>

/**
 * @brief 所有UI组件的基础基类
 * 提供通用功能和接口，便于统一管理和交互
 */
class BaseWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BaseWidget(QWidget *parent = nullptr);
    virtual ~BaseWidget();

    /**
     * @brief 设置组件数据
     * @param data 要设置的数据
     */
    virtual void setData(const QVariant &data);

    /**
     * @brief 获取组件数据
     * @return 组件当前数据
     */
    virtual QVariant getData() const;

    /**
     * @brief 更新组件显示
     * 根据当前数据更新UI
     */
    virtual void updateDisplay();

    /**
     * @brief 获取组件名称
     * @return 组件名称
     */
    QString name() const;

    /**
     * @brief 设置组件名称
     * @param name 组件名称
     */
    void setName(const QString &name);

signals:
    /**
     * @brief 组件事件信号
     * @param eventName 事件名称
     * @param data 事件数据
     */
    void widgetEvent(const QString &eventName, const QVariant &data);

protected:
    QString m_name; ///< 组件名称
    QVariant m_data; ///< 组件数据
};

#endif // BASEWIDGET_H