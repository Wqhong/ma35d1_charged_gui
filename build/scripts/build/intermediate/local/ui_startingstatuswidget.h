/********************************************************************************
** Form generated from reading UI file 'startingstatuswidget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STARTINGSTATUSWIDGET_H
#define UI_STARTINGSTATUSWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_StartingStatusWidget
{
public:

    void setupUi(QWidget *StartingStatusWidget)
    {
        if (StartingStatusWidget->objectName().isEmpty())
            StartingStatusWidget->setObjectName(QString::fromUtf8("StartingStatusWidget"));
        StartingStatusWidget->resize(800, 480);

        retranslateUi(StartingStatusWidget);

        QMetaObject::connectSlotsByName(StartingStatusWidget);
    } // setupUi

    void retranslateUi(QWidget *StartingStatusWidget)
    {
        StartingStatusWidget->setWindowTitle(QApplication::translate("StartingStatusWidget", "StartingStatusWidget", nullptr));
    } // retranslateUi

};

namespace Ui {
    class StartingStatusWidget: public Ui_StartingStatusWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STARTINGSTATUSWIDGET_H
