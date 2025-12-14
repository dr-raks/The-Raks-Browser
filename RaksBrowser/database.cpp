#include "database.h"
#include <QSqlError>
#include <QSqlQuery>
#include <QDebug>

QSqlDatabase Database::db;

bool Database::init()
{
    // Use QSQLITE instead of QMYSQL
    if (QSqlDatabase::contains("raks_connection"))
        db = QSqlDatabase::database("raks_connection");
    else
        db = QSqlDatabase::addDatabase("QSQLITE", "raks_connection");

    // DB file will be created next to the .exe
    db.setDatabaseName("RaksBrowserDB.sqlite");

    if (!db.open()) {
        qCritical() << "Failed to open database:" << db.lastError().text();
        return false;
    }

    // ---- Create tables if they don't exist (SQLite dialect) ----
    QSqlQuery q(db);

    // users table
    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS users ("
            "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "  username TEXT UNIQUE NOT NULL,"
            "  password TEXT NOT NULL"
            ")"
            )) {
        qCritical() << "Failed to create users table:" << q.lastError().text();
        return false;
    }

    // session_history table
    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS session_history ("
            "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "  user_id INTEGER,"
            "  login_time TEXT,"
            "  logout_time TEXT"
            ")"
            )) {
        qCritical() << "Failed to create session_history table:"
                    << q.lastError().text();
        return false;
    }

    // Insert Master user if not present
    if (!q.exec(
            "INSERT OR IGNORE INTO users(username, password) "
            "VALUES('Master', 'AdminPass')"
            )) {
        qCritical() << "Failed to insert Master user:" << q.lastError().text();
        return false;
    }

    return true;
}

QSqlDatabase Database::connection()
{
    return db;
}
