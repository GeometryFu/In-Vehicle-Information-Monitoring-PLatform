#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

struct VehicleInfo {
    int vehicleId;
    int userId;
    QString plateNumber;
    QString model;
    QString engineNo;
    int year;
    bool isDefault;
};

class DbManager
{
public:
    // 获取单例实例
    static DbManager& instance();

    // 初始化数据库：创建连接、建表
    bool initDatabase();

    // 关闭数据库连接
    void close();

    // 数据库操作示例：添加用户
    bool addUser(const QString& username, const QString& password);

    // 车辆管理
    VehicleInfo getVehiclesByUser(int userId);
    int addVehicle(int userId, const VehicleInfo &info);
    bool updateVehicle(const VehicleInfo &info);
    bool deleteVehicle(int vehicleId);
    bool setDefaultVehicle(int userId, int vehicleId);
    int getDefaultVehicleId(int userId);

    // 用户管理（登录验证和密码修改）
    bool checkUser(const QString &username, const QString &password, int &userId);
    bool changePassword(int userId, const QString &oldPassword, const QString &newPassword);

private:
    // 私有构造函数和析构函数
    DbManager();
    ~DbManager();

    // 禁止拷贝
    DbManager(const DbManager&) = delete;
    DbManager& operator=(const DbManager&) = delete;

    QSqlDatabase m_db;
    bool createTables(); // 建表
};

#endif // DBMANAGER_H
