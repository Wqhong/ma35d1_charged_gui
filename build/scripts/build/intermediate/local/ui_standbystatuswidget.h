/********************************************************************************
** Form generated from reading UI file 'standbystatuswidget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STANDBYSTATUSWIDGET_H
#define UI_STANDBYSTATUSWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_StandbyStatusWidget
{
public:

    void setupUi(QWidget *StandbyStatusWidget)
    {
        if (StandbyStatusWidget->objectName().isEmpty())
            StandbyStatusWidget->setObjectName(QString::fromUtf8("StandbyStatusWidget"));
        StandbyStatusWidget->resize(800, 480);

        retranslateUi(StandbyStatusWidget);

        QMetaObject::connectSlotsByName(StandbyStatusWidget);
    } // setupUi

    void retranslateUi(QWidget *StandbyStatusWidget)
    {
        StandbyStatusWidget->setWindowTitle(QApplication::translate("StandbyStatusWidget", "StandbyStatusWidget", nullptr));
    } // retranslateUi

};

namespace Ui {
    class StandbyStatusWidget: public Ui_StandbyStatusWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STANDBYSTATUSWIDGET_H
