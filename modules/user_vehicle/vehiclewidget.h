#ifndef VEHICLEWIDGET_H
#define VEHICLEWIDGET_H

#include <QWidget>
#include "database/dbmanager.h"

namespace Ui {
class VehicleWidget;
}

class VehicleWidget : public QWidget
{
    Q_OBJECT

public:
    explicit VehicleWidget(int userId, QWidget *parent = nullptr);
    ~VehicleWidget();

    void setUserId(int userId);  // 当切换用户时调用
    void refreshList();          // 刷新车辆列表

signals:
    void vehicleListChanged();   // 车辆列表变化时发出，用于主窗口更新切换控件

private slots:
    void onAddClicked();
    void onEditClicked();
    void onDeleteClicked();
    void onSetDefaultClicked();

private:
    Ui::VehicleWidget *ui;
    int m_userId;
    int getSelectedVehicleId();
    void showEvent(QShowEvent *event) override; // 每次显示时刷新
};

#endif // VEHICLEWIDGET_H
