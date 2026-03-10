#include "vehicleeditdialog.h"
#include "ui_vehicleeditdialog.h"
#include <QDialogButtonBox>
#include <QDate>

VehicleEditDialog::VehicleEditDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::VehicleEditDialog)
{
    ui->setupUi(this);
    // 设置年限范围
    ui->spinBox_year->setRange(1900, 2100);
    ui->spinBox_year->setValue(QDate::currentDate().year());

    // 连接按钮盒的信号到对话框的槽
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

VehicleEditDialog::~VehicleEditDialog()
{
    delete ui;
}

void VehicleEditDialog::setVehicle(const VehicleInfo &info)
{
    ui->lineEdit_plate->setText(info.plateNumber);
    ui->lineEdit_model->setText(info.model);
    ui->lineEdit_engine->setText(info.engineNo);
    ui->spinBox_year->setValue(info.year);
    ui->checkBox_default->setChecked(info.isDefault);
}

VehicleInfo VehicleEditDialog::getVehicleInfo() const
{
    VehicleInfo info;
    info.plateNumber = ui->lineEdit_plate->text().trimmed();
    info.model = ui->lineEdit_model->text().trimmed();
    info.engineNo = ui->lineEdit_engine->text().trimmed();
    info.year = ui->spinBox_year->value();
    info.isDefault = ui->checkBox_default->isChecked();
    return info;
}
