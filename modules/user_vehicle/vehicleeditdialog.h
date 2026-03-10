#ifndef VEHICLEEDITDIALOG_H
#define VEHICLEEDITDIALOG_H

#include <QDialog>
#include "database/dbmanager.h"

namespace Ui {
class VehicleEditDialog;
}

class VehicleEditDialog : public QDialog
{
    Q_OBJECT

public:
    explicit VehicleEditDialog(QWidget *parent = nullptr);
    ~VehicleEditDialog();

    // 设置要编辑的车辆数据（修改时调用）
    void setVehicle(const VehicleInfo &info);
    // 获取输入的数据
    VehicleInfo getVehicleInfo() const;

private:
    Ui::VehicleEditDialog *ui;
};

#endif // VEHICLEEDITDIALOG_H
