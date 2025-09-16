/********************************************************************************
** Form generated from reading UI file 'chargingstatuswidget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHARGINGSTATUSWIDGET_H
#define UI_CHARGINGSTATUSWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ChargingStatusWidget
{
public:

    void setupUi(QWidget *ChargingStatusWidget)
    {
        if (ChargingStatusWidget->objectName().isEmpty())
            ChargingStatusWidget->setObjectName(QString::fromUtf8("ChargingStatusWidget"));
        ChargingStatusWidget->resize(800, 480);

        retranslateUi(ChargingStatusWidget);

        QMetaObject::connectSlotsByName(ChargingStatusWidget);
    } // setupUi

    void retranslateUi(QWidget *ChargingStatusWidget)
    {
        ChargingStatusWidget->setWindowTitle(QApplication::translate("ChargingStatusWidget", "ChargingStatusWidget", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChargingStatusWidget: public Ui_ChargingStatusWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHARGINGSTATUSWIDGET_H
