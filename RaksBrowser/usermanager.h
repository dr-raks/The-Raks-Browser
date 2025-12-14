#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QSqlDatabase>
#include <QVector>

// Simple struct to expose history rows
struct HistoryEntry
{
    QString url;
    QString title;
    QString visitedAt;
};

class UserManager : public QObject
{
    Q_OBJECT
public:
    explicit UserManager(QObject *parent = nullptr);
    ~UserManager();

    // === Core user APIs ===

    int  validateUser(const QString &username, const QString &password);
    bool addUser(const QString &username, const QString &password);
    QStringList allUsers() const;

    bool changePassword(int userId,
                        const QString &oldPassword,
                        const QString &newPassword);

    // === Compatibility APIs already used in your dialogs ===

    int  login(const QString &username, const QString &password);

    bool login(const QString &username,
               const QString &password,
               int           &userId,
               QString       &usernameOut);

    bool signup(const QString &username, const QString &password);
    bool signup(const QString &username,
                const QString &password,
                const QString &extraField);   // ignored but kept for signature

    void endSession();
    void endSession(int userId);

    // === NEW: History APIs ===

    void addHistory(int userId,
                    const QString &url,
                    const QString &title);

    QVector<HistoryEntry> historyForUser(int userId) const;

private:
    QSqlDatabase m_db;
    bool initDatabase();
};

#endif // USERMANAGER_H
