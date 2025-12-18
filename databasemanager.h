#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>

class DatabaseManager {
public:
    // 单例模式获取实例
    static DatabaseManager& instance();
    // 连接数据库
    bool connect(const QString& dbName = "hospital.db");
    // 关闭数据库
    void close();
    // 执行查询
    QSqlQuery executeQuery(const QString& sql);
    // 执行增删改
    bool executeNonQuery(const QString& sql);
    // 获取数据库对象
    QSqlDatabase getDatabase() const;

private:
    // 私有构造函数（禁止外部实例化）
    DatabaseManager();
    // 禁止拷贝
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    QSqlDatabase m_db;
};

#endif // DATABASEMANAGER_H
