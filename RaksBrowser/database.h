#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QString>

class Database
{
public:
    static bool init();
    static QSqlDatabase connection();

private:
    static QSqlDatabase db;
};

#endif // DATABASE_H
