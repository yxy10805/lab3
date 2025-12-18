#include "databasemanager.h"

DatabaseManager::DatabaseManager() {}

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::connect(const QString& dbName) {
    if (m_db.isOpen()) return true;

    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(dbName);

    if (!m_db.open()) {
        qDebug() << "数据库连接失败：" << m_db.lastError().text();
        return false;
    }

    // 初始化数据表
    QString createPatientTable = R"(
        CREATE TABLE IF NOT EXISTS Patient (
            ID TEXT(32) PRIMARY KEY,
            ID_CARD TEXT(20) UNIQUE NOT NULL,
            NAME TEXT NOT NULL,
            SEX INTEGER NOT NULL, -- 0:女 1:男
            DOB TEXT NOT NULL,
            HEIGHT REAL,
            WEIGHT REAL,
            MOBILEPHONE TEXT,
            AGE INTEGER,
            CREATEDTIMESTAMP TEXT NOT NULL
        )
    )";

    QString createUserTable = R"(
        CREATE TABLE IF NOT EXISTS User (
            ID TEXT PRIMARY KEY,
            USERNAME TEXT UNIQUE NOT NULL,
            PASSWORD TEXT NOT NULL,
            FULLNAME TEXT NOT NULL
        )
    )";

    QString createHistoryTable = R"(
        CREATE TABLE IF NOT EXISTS History (
            ID TEXT PRIMARY KEY,
            USER_ID TEXT NOT NULL,
            EVENT TEXT NOT NULL,
            TIMESTAMP TEXT NOT NULL,
            FOREIGN KEY(USER_ID) REFERENCES User(ID)
        )
    )";

    // 插入默认管理员账号（admin/123456）
    QString insertAdmin = R"(
        INSERT OR IGNORE INTO User (ID, USERNAME, PASSWORD, FULLNAME)
        VALUES ('1', 'admin', '123456', '系统管理员')
    )";

    executeNonQuery(createPatientTable);
    executeNonQuery(createUserTable);
    executeNonQuery(createHistoryTable);
    executeNonQuery(insertAdmin);

    return true;
}

void DatabaseManager::close() {
    if (m_db.isOpen()) {
        m_db.close();
        QSqlDatabase::removeDatabase(m_db.connectionName());
    }
}

QSqlQuery DatabaseManager::executeQuery(const QString& sql) {
    QSqlQuery query(m_db);
    if (!query.exec(sql)) {
        qDebug() << "查询失败：" << sql << "错误：" << query.lastError().text();
    }
    return query;
}

bool DatabaseManager::executeNonQuery(const QString& sql) {
    QSqlQuery query(m_db);
    if (!query.exec(sql)) {
        qDebug() << "执行失败：" << sql << "错误：" << query.lastError().text();
        return false;
    }
    return true;
}

QSqlDatabase DatabaseManager::getDatabase() const {
    return m_db;
}