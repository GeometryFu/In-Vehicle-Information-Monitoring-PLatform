/********************************************************************************
** Form generated from reading UI file 'vehicleeditdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_VEHICLEEDITDIALOG_H
#define UI_VEHICLEEDITDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_VehicleEditDialog
{
public:
    QCheckBox *checkBox_default;
    QDialogButtonBox *buttonBox;
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QWidget *widget1;
    QVBoxLayout *verticalLayout_2;
    QLineEdit *lineEdit_plate;
    QLineEdit *lineEdit_model;
    QLineEdit *lineEdit_engine;
    QSpinBox *spinBox_year;

    void setupUi(QWidget *VehicleEditDialog)
    {
        if (VehicleEditDialog->objectName().isEmpty())
            VehicleEditDialog->setObjectName("VehicleEditDialog");
        VehicleEditDialog->resize(400, 300);
        checkBox_default = new QCheckBox(VehicleEditDialog);
        checkBox_default->setObjectName("checkBox_default");
        checkBox_default->setGeometry(QRect(90, 190, 141, 23));
        buttonBox = new QDialogButtonBox(VehicleEditDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setGeometry(QRect(20, 230, 193, 28));
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        widget = new QWidget(VehicleEditDialog);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(10, 40, 62, 121));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(widget);
        label->setObjectName("label");

        verticalLayout->addWidget(label);

        label_2 = new QLabel(widget);
        label_2->setObjectName("label_2");

        verticalLayout->addWidget(label_2);

        label_3 = new QLabel(widget);
        label_3->setObjectName("label_3");

        verticalLayout->addWidget(label_3);

        label_4 = new QLabel(widget);
        label_4->setObjectName("label_4");

        verticalLayout->addWidget(label_4);

        widget1 = new QWidget(VehicleEditDialog);
        widget1->setObjectName("widget1");
        widget1->setGeometry(QRect(90, 40, 169, 123));
        verticalLayout_2 = new QVBoxLayout(widget1);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        lineEdit_plate = new QLineEdit(widget1);
        lineEdit_plate->setObjectName("lineEdit_plate");

        verticalLayout_2->addWidget(lineEdit_plate);

        lineEdit_model = new QLineEdit(widget1);
        lineEdit_model->setObjectName("lineEdit_model");

        verticalLayout_2->addWidget(lineEdit_model);

        lineEdit_engine = new QLineEdit(widget1);
        lineEdit_engine->setObjectName("lineEdit_engine");

        verticalLayout_2->addWidget(lineEdit_engine);

        spinBox_year = new QSpinBox(widget1);
        spinBox_year->setObjectName("spinBox_year");

        verticalLayout_2->addWidget(spinBox_year);


        retranslateUi(VehicleEditDialog);

        QMetaObject::connectSlotsByName(VehicleEditDialog);
    } // setupUi

    void retranslateUi(QWidget *VehicleEditDialog)
    {
        VehicleEditDialog->setWindowTitle(QCoreApplication::translate("VehicleEditDialog", "Form", nullptr));
        checkBox_default->setText(QCoreApplication::translate("VehicleEditDialog", "\350\256\276\344\270\272\351\273\230\350\256\244\350\275\246\350\276\206", nullptr));
        label->setText(QCoreApplication::translate("VehicleEditDialog", "\350\275\246\347\211\214\345\217\267", nullptr));
        label_2->setText(QCoreApplication::translate("VehicleEditDialog", "\345\236\213\345\217\267", nullptr));
        label_3->setText(QCoreApplication::translate("VehicleEditDialog", "\345\217\221\345\212\250\346\234\272\345\217\267", nullptr));
        label_4->setText(QCoreApplication::translate("VehicleEditDialog", "\345\271\264\351\231\220", nullptr));
    } // retranslateUi

};

namespace Ui {
    class VehicleEditDialog: public Ui_VehicleEditDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_VEHICLEEDITDIALOG_H
