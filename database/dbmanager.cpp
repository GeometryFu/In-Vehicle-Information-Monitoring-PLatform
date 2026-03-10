#include "dbmanager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QCryptographicHash>
#include <QVariant>

DbManager::DbManager()
{
    // 添加 SQLite 数据库驱动
    m_db = QSqlDatabase::addDatabase("QSQLITE");
}

DbManager::~DbManager()
{
    close();
}

DbManager& DbManager::instance()
{
    static DbManager instance;
    return instance;
}

bool DbManager::initDatabase()
{
    // 设置数据库文件名（存放在可执行文件目录下）
    m_db.setDatabaseName("carinfo.db");

    if (!m_db.open()) {
        qDebug() << "数据库打开失败:" << m_db.lastError().text();
        return false;
    }

    // 创建表
    return createTables();
}

void DbManager::close()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool DbManager::createTables()
{
    QSqlQuery query;

    // 用户表
    QString createUserTable = R"(
        CREATE TABLE IF NOT EXISTS users (
            user_id INTEGER PRIMARY KEY AUTOINCREMENT,
            username TEXT UNIQUE NOT NULL,
            password TEXT NOT NULL,
            created_time DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";
    if (!query.exec(createUserTable)) {
        qDebug() << "创建用户表失败:" << query.lastError().text();
        return false;
    }

    // 其他表（车辆、故障等）稍后添加

    return true;
}

bool DbManager::addUser(const QString& username, const QString& password)
{
    // 密码加密（简单示例：SHA-256 哈希）
    QByteArray hash = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
    QString hashedPwd = QString::fromUtf8(hash.toHex());

    QSqlQuery query;
    query.prepare("INSERT INTO users (username, password) VALUES (:username, :password)");
    query.bindValue(":username", username);
    query.bindValue(":password", hashedPwd);

    if (!query.exec()) {
        qDebug() << "添加用户失败:" << query.lastError().text();
        return false;
    }
    return true;
}

QList<VehicleInfo> DbManager::getVehiclesByUser(int userId)
{
    QList<VehicleInfo> list;
    QSqlQuery query;
    query.prepare("SELECT vehicle_id, plate_number, model, engine_no, year, is_default "
                  "FROM vehicles WHERE user_id = :userId");
    query.bindValue(":userId", userId);
    if (query.exec()) {
        while (query.next()) {
            VehicleInfo info;
            info.vehicleId = query.value(0).toInt();
            info.plateNumber = query.value(1).toString();
            info.model = query.value(2).toString();
            info.engineNo = query.value(3).toString();
            info.year = query.value(4).toInt();
            info.isDefault = query.value(5).toBool();
            list.append(info);
        }
    } else {
        qDebug() << "查询车辆失败:" << query.lastError().text();
    }
    return list;
}

bool DbManager::setDefaultVehicle(int userId, int vehicleId)
{
    QSqlQuery query;
    // 先将该用户所有车辆设为非默认
    query.prepare("UPDATE vehicles SET is_default = 0 WHERE user_id = :userId");
    query.bindValue(":userId", userId);
    if (!query.exec()) return false;

    // 再将指定车辆设为默认
    query.prepare("UPDATE vehicles SET is_default = 1 WHERE vehicle_id = :vehicleId");
    query.bindValue(":vehicleId", vehicleId);
    return query.exec();
}

bool DbManager::checkUser(const QString &username, const QString &password, int &userId)
{
    QByteArray hash = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
    QString hashedPwd = QString::fromUtf8(hash.toHex());

    QSqlQuery query;
    query.prepare("SELECT user_id FROM users WHERE username = :username AND password = :password");
    query.bindValue(":username", username);
    query.bindValue(":password", hashedPwd);
    if (query.exec() && query.next()) {
        userId = query.value(0).toInt();
        return true;
    }
    return false;
}

bool DbManager::changePassword(int userId, const QString &oldPassword, const QString &newPassword)
{
    // 先验证旧密码
    int id;
    // 需要获取用户名，可以通过另一个查询先得到用户名，但这里简化：直接从users表查用户信息
    // 这里实现需要先获取用户名，或者你可以在调用时传入用户名。
    // 为了简化，我们假设登录后已有用户名，可以传入用户名。
    // 修改：将参数改为 (int userId, const QString &oldPassword, const QString &newPassword)
    // 需要先验证旧密码，可以查询该用户的密码是否正确。
    QSqlQuery query;
    query.prepare("SELECT password FROM users WHERE user_id = :userId");
    query.bindValue(":userId", userId);
    if (query.exec() && query.next()) {
        QString storedPwd = query.value(0).toString();
        QByteArray oldHash = QCryptographicHash::hash(oldPassword.toUtf8(), QCryptographicHash::Sha256);
        QString oldHashed = QString::fromUtf8(oldHash.toHex());
        if (storedPwd != oldHashed) {
            return false; // 旧密码错误
        }
    } else {
        return false;
    }

    QByteArray newHash = QCryptographicHash::hash(newPassword.toUtf8(), QCryptographicHash::Sha256);
    QString newHashed = QString::fromUtf8(newHash.toHex());
    query.prepare("UPDATE users SET password = :password WHERE user_id = :userId");
    query.bindValue(":password", newHashed);
    query.bindValue(":userId", userId);
    return query.exec();
}

VehicleInfo DbManager::getVehicle(int vehicleId)
{
    VehicleInfo info;
    QSqlQuery query;
    query.prepare("SELECT vehicle_id, user_id, plate_number, model, engine_no, year, is_default "
                  "FROM vehicles WHERE vehicle_id = :vehicleId");
    query.bindValue(":vehicleId", vehicleId);
    if (query.exec() && query.next()) {
        info.vehicleId = query.value(0).toInt();
        info.userId = query.value(1).toInt();
        info.plateNumber = query.value(2).toString();
        info.model = query.value(3).toString();
        info.engineNo = query.value(4).toString();
        info.year = query.value(5).toInt();
        info.isDefault = query.value(6).toBool();
    }
    return info;
}

bool DbManager::updateVehicle(const VehicleInfo &info)
{
    QSqlQuery query;
    query.prepare("UPDATE vehicles SET plate_number=:plate, model=:model, engine_no=:engine, "
                  "year=:year, is_default=:isDefault WHERE vehicle_id=:vehicleId");
    query.bindValue(":plate", info.plateNumber);
    query.bindValue(":model", info.model);
    query.bindValue(":engine", info.engineNo);
    query.bindValue(":year", info.year);
    query.bindValue(":isDefault", info.isDefault ? 1 : 0);
    query.bindValue(":vehicleId", info.vehicleId);
    if (query.exec()) {
        // 如果设置为默认，则处理其他默认
        if (info.isDefault) {
            setDefaultVehicle(info.userId, info.vehicleId);
        }
        return true;
    }
    return false;
}

bool DbManager::deleteVehicle(int vehicleId)
{
    QSqlQuery query;
    query.prepare("DELETE FROM vehicles WHERE vehicle_id = :vehicleId");
    query.bindValue(":vehicleId", vehicleId);
    return query.exec();
}
