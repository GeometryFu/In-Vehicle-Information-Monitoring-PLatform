#include "vehiclewidget.h"
#include "ui_vehiclewidget.h"
#include "vehicleeditdialog.h"
#include <QMessageBox>

VehicleWidget::VehicleWidget(int userId, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::VehicleWidget),
    m_userId(userId)
{
    ui->setupUi(this);

    connect(ui->btn_add, &QPushButton::clicked, this, &VehicleWidget::onAddClicked);
    connect(ui->btn_edit, &QPushButton::clicked, this, &VehicleWidget::onEditClicked);
    connect(ui->btn_delete, &QPushButton::clicked, this, &VehicleWidget::onDeleteClicked);
    connect(ui->btn_default, &QPushButton::clicked, this, &VehicleWidget::onSetDefaultClicked);

    // 设置表格选择行为
    ui->tableWidget_vehicles->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget_vehicles->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidget_vehicles->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget_vehicles->horizontalHeader()->setStretchLastSection(true);
}

VehicleWidget::~VehicleWidget()
{
    delete ui;
}

void VehicleWidget::setUserId(int userId)
{
    m_userId = userId;
    refreshList();
}

void VehicleWidget::refreshList()
{
    ui->tableWidget_vehicles->setRowCount(0);
    if (m_userId <= 0) return;

    QList<VehicleInfo> vehicles = DbManager::instance().getVehiclesByUser(m_userId);
    for (const VehicleInfo &info : vehicles) {
        int row = ui->tableWidget_vehicles->rowCount();
        ui->tableWidget_vehicles->insertRow(row);
        ui->tableWidget_vehicles->setItem(row, 0, new QTableWidgetItem(info.plateNumber));
        ui->tableWidget_vehicles->setItem(row, 1, new QTableWidgetItem(info.model));
        ui->tableWidget_vehicles->setItem(row, 2, new QTableWidgetItem(info.engineNo));
        ui->tableWidget_vehicles->setItem(row, 3, new QTableWidgetItem(QString::number(info.year)));
        ui->tableWidget_vehicles->setItem(row, 4, new QTableWidgetItem(info.isDefault ? "是" : "否"));
        // 隐藏存储 vehicleId
        ui->tableWidget_vehicles->item(row, 0)->setData(Qt::UserRole, info.vehicleId);
    }
}

int VehicleWidget::getSelectedVehicleId()
{
    int row = ui->tableWidget_vehicles->currentRow();
    if (row < 0) {
        return -1;
    }
    return ui->tableWidget_vehicles->item(row, 0)->data(Qt::UserRole).toInt();
}

void VehicleWidget::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    refreshList(); // 每次显示时刷新数据
}

void VehicleWidget::onAddClicked()
{
    VehicleEditDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        VehicleInfo info = dlg.getVehicleInfo();
        // 调用数据库添加
        int newId = DbManager::instance().addVehicle(m_userId, info);
        if (newId > 0) {
            refreshList();
            emit vehicleListChanged();
        } else {
            QMessageBox::critical(this, "错误", "添加车辆失败，可能车牌号已存在。");
        }
    }
}

void VehicleWidget::onEditClicked()
{
    int vehicleId = getSelectedVehicleId();
    if (vehicleId < 0) {
        QMessageBox::warning(this, "提示", "请先选择一辆车。");
        return;
    }

    // 获取现有车辆信息（可能需要一个 getVehicle 方法）
    // 为了简便，可以从表格中获取部分数据，但更可靠的是从数据库重新查
    // 这里我们简单实现：通过调用 DbManager 添加一个 getVehicle 方法
    // 先假设我们有这个方法： VehicleInfo DbManager::getVehicle(int vehicleId)
    // 如果没有，需要添加。我们先添加这个方法的声明和实现。
    VehicleInfo info = DbManager::instance().getVehicle(vehicleId);
    if (info.vehicleId <= 0) {
        QMessageBox::critical(this, "错误", "获取车辆信息失败。");
        return;
    }

    VehicleEditDialog dlg(this);
    dlg.setVehicle(info);
    if (dlg.exec() == QDialog::Accepted) {
        VehicleInfo newInfo = dlg.getVehicleInfo();
        newInfo.vehicleId = vehicleId;
        newInfo.userId = info.userId; // 保持 userId 不变
        if (DbManager::instance().updateVehicle(newInfo)) {
            refreshList();
            emit vehicleListChanged();
        } else {
            QMessageBox::critical(this, "错误", "修改车辆失败。");
        }
    }
}

void VehicleWidget::onDeleteClicked()
{
    int vehicleId = getSelectedVehicleId();
    if (vehicleId < 0) {
        QMessageBox::warning(this, "提示", "请先选择一辆车。");
        return;
    }
    int ret = QMessageBox::question(this, "确认删除", "确定要删除这辆车吗？",
                                    QMessageBox::Yes | QMessageBox::No);
    if (ret == QMessageBox::Yes) {
        if (DbManager::instance().deleteVehicle(vehicleId)) {
            refreshList();
            emit vehicleListChanged();
        } else {
            QMessageBox::critical(this, "错误", "删除车辆失败。");
        }
    }
}

void VehicleWidget::onSetDefaultClicked()
{
    int vehicleId = getSelectedVehicleId();
    if (vehicleId < 0) {
        QMessageBox::warning(this, "提示", "请先选择一辆车。");
        return;
    }
    if (DbManager::instance().setDefaultVehicle(m_userId, vehicleId)) {
        refreshList();
        emit vehicleListChanged();
    } else {
        QMessageBox::critical(this, "错误", "设置默认车辆失败。");
    }
}
