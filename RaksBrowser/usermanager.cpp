#include "usermanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

UserManager::UserManager(QObject *parent)
    : QObject(parent)
{
    initDatabase();
}

UserManager::~UserManager()
{
    if (m_db.isOpen())
        m_db.close();
}

bool UserManager::initDatabase()
{
    if (QSqlDatabase::contains("raksbrowser"))
        m_db = QSqlDatabase::database("raksbrowser");
    else
        m_db = QSqlDatabase::addDatabase("QSQLITE", "raksbrowser");

    m_db.setDatabaseName("raksbrowser_users.db");

    if (!m_db.open()) {
        qWarning() << "Failed to open DB:" << m_db.lastError().text();
        return false;
    }

    QSqlQuery q(m_db);

    // --- Users table ---
    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS users ("
            "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "  username TEXT UNIQUE NOT NULL,"
            "  password TEXT NOT NULL"
            ")")) {
        qWarning() << "Failed to create users table:" << q.lastError().text();
        return false;
    }

    // --- History table ---
    if (!q.exec(
            "CREATE TABLE IF NOT EXISTS history ("
            "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "  user_id INTEGER NOT NULL,"
            "  url TEXT NOT NULL,"
            "  title TEXT,"
            "  visited_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ")")) {
        qWarning() << "Failed to create history table:" << q.lastError().text();
        // not fatal for login, but history won't work
    }

    return true;
}

// ================= Core user APIs =================

int UserManager::validateUser(const QString &username, const QString &password)
{
    if (!m_db.isOpen())
        return -1;

    QSqlQuery q(m_db);
    q.prepare("SELECT id FROM users WHERE username = :u AND password = :p");
    q.bindValue(":u", username);
    q.bindValue(":p", password);

    if (!q.exec()) {
        qWarning() << "validateUser failed:" << q.lastError().text();
        return -1;
    }

    if (q.next())
        return q.value(0).toInt();

    return -1;
}

bool UserManager::addUser(const QString &username, const QString &password)
{
    if (!m_db.isOpen())
        return false;

    QSqlQuery q(m_db);
    q.prepare("INSERT INTO users(username, password) VALUES(:u, :p)");
    q.bindValue(":u", username);
    q.bindValue(":p", password);

    if (!q.exec()) {
        qWarning() << "addUser failed:" << q.lastError().text();
        return false;
    }

    return true;
}

QStringList UserManager::allUsers() const
{
    QStringList list;
    if (!m_db.isOpen())
        return list;

    QSqlQuery q(m_db);
    if (!q.exec("SELECT username FROM users ORDER BY username")) {
        qWarning() << "allUsers failed:" << q.lastError().text();
        return list;
    }

    while (q.next())
        list << q.value(0).toString();

    return list;
}

bool UserManager::changePassword(int userId,
                                 const QString &oldPassword,
                                 const QString &newPassword)
{
    if (!m_db.isOpen())
        return false;

    // 1) verify old password
    QSqlQuery check(m_db);
    check.prepare("SELECT password FROM users WHERE id = :id");
    check.bindValue(":id", userId);

    if (!check.exec()) {
        qWarning() << "changePassword check failed:" << check.lastError().text();
        return false;
    }

    if (!check.next())
        return false; // user not found

    const QString current = check.value(0).toString();
    if (current != oldPassword)
        return false; // old password mismatch

    // 2) update to new password
    QSqlQuery upd(m_db);
    upd.prepare("UPDATE users SET password = :p WHERE id = :id");
    upd.bindValue(":p", newPassword);
    upd.bindValue(":id", userId);

    if (!upd.exec()) {
        qWarning() << "changePassword update failed:" << upd.lastError().text();
        return false;
    }

    return true;
}

// ================= Compatibility: login =================

int UserManager::login(const QString &username, const QString &password)
{
    return validateUser(username, password);
}

bool UserManager::login(const QString &username,
                        const QString &password,
                        int           &userId,
                        QString       &usernameOut)
{
    int id = validateUser(username, password);
    if (id < 0) {
        userId = -1;
        usernameOut.clear();
        return false;
    }

    userId      = id;
    usernameOut = username;
    return true;
}

// ================= Compatibility: signup =================

bool UserManager::signup(const QString &username, const QString &password)
{
    return addUser(username, password);
}

bool UserManager::signup(const QString &username,
                         const QString &password,
                         const QString &extraField)
{
    Q_UNUSED(extraField);
    return addUser(username, password);
}

// ================= Session helpers =================

void UserManager::endSession()
{
    qDebug() << "endSession() called (no-op)";
}

void UserManager::endSession(int userId)
{
    Q_UNUSED(userId);
    qDebug() << "endSession(" << userId << ") called (no-op)";
}

// ================= NEW: History APIs =================

void UserManager::addHistory(int userId,
                             const QString &url,
                             const QString &title)
{
    if (!m_db.isOpen() || userId < 0 || url.isEmpty())
        return;

    QSqlQuery q(m_db);
    q.prepare("INSERT INTO history(user_id, url, title) "
              "VALUES(:uid, :u, :t)");
    q.bindValue(":uid", userId);
    q.bindValue(":u",   url);
    q.bindValue(":t",   title);

    if (!q.exec()) {
        qWarning() << "addHistory failed:" << q.lastError().text();
    }
}

QVector<HistoryEntry> UserManager::historyForUser(int userId) const
{
    QVector<HistoryEntry> result;

    if (!m_db.isOpen() || userId < 0)
        return result;

    QSqlQuery q(m_db);
    q.prepare(
        "SELECT url, title, visited_at "
        "FROM history "
        "WHERE user_id = :uid "
        "ORDER BY id DESC"
        );
    q.bindValue(":uid", userId);

    if (!q.exec()) {
        qWarning() << "historyForUser failed:" << q.lastError().text();
        return result;
    }

    while (q.next()) {
        HistoryEntry e;
        e.url       = q.value(0).toString();
        e.title     = q.value(1).toString();
        e.visitedAt = q.value(2).toString();
        result.push_back(e);
    }

    return result;
}
