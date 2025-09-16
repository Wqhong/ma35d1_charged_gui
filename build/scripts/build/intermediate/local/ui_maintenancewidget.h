/********************************************************************************
** Form generated from reading UI file 'maintenancewidget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINTENANCEWIDGET_H
#define UI_MAINTENANCEWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MaintenanceWidget
{
public:

    void setupUi(QWidget *MaintenanceWidget)
    {
        if (MaintenanceWidget->objectName().isEmpty())
            MaintenanceWidget->setObjectName(QString::fromUtf8("MaintenanceWidget"));
        MaintenanceWidget->resize(800, 480);

        retranslateUi(MaintenanceWidget);

        QMetaObject::connectSlotsByName(MaintenanceWidget);
    } // setupUi

    void retranslateUi(QWidget *MaintenanceWidget)
    {
        MaintenanceWidget->setWindowTitle(QApplication::translate("MaintenanceWidget", "MaintenanceWidget", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MaintenanceWidget: public Ui_MaintenanceWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINTENANCEWIDGET_H
