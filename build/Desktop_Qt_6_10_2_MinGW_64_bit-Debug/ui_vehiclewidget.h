/********************************************************************************
** Form generated from reading UI file 'vehiclewidget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_VEHICLEWIDGET_H
#define UI_VEHICLEWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_vehiclewidget
{
public:

    void setupUi(QWidget *vehiclewidget)
    {
        if (vehiclewidget->objectName().isEmpty())
            vehiclewidget->setObjectName("vehiclewidget");
        vehiclewidget->resize(400, 300);

        retranslateUi(vehiclewidget);

        QMetaObject::connectSlotsByName(vehiclewidget);
    } // setupUi

    void retranslateUi(QWidget *vehiclewidget)
    {
        vehiclewidget->setWindowTitle(QCoreApplication::translate("vehiclewidget", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class vehiclewidget: public Ui_vehiclewidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_VEHICLEWIDGET_H
