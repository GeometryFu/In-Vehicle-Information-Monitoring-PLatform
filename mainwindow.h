#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    int m_currentUserId;
    int m_currentVehicleId;
    QComboBox *m_vehicleCombo;  // 车辆切换下拉框
    VehicleWidget *m_vehicleWidget; // 车辆管理界面
};
#endif
