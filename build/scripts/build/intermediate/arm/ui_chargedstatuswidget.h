/********************************************************************************
** Form generated from reading UI file 'chargedstatuswidget.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHARGEDSTATUSWIDGET_H
#define UI_CHARGEDSTATUSWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ChargedStatusWidget
{
public:

    void setupUi(QWidget *ChargedStatusWidget)
    {
        if (ChargedStatusWidget->objectName().isEmpty())
            ChargedStatusWidget->setObjectName(QString::fromUtf8("ChargedStatusWidget"));
        ChargedStatusWidget->resize(800, 480);

        retranslateUi(ChargedStatusWidget);

        QMetaObject::connectSlotsByName(ChargedStatusWidget);
    } // setupUi

    void retranslateUi(QWidget *ChargedStatusWidget)
    {
        ChargedStatusWidget->setWindowTitle(QApplication::translate("ChargedStatusWidget", "ChargedStatusWidget", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChargedStatusWidget: public Ui_ChargedStatusWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHARGEDSTATUSWIDGET_H
