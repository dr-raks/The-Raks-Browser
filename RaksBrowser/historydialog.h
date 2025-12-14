#ifndef HISTORYDIALOG_H
#define HISTORYDIALOG_H

#include <QDialog>
#include <QVector>
#include "usermanager.h"

class QTableWidget;

class HistoryDialog : public QDialog
{
    Q_OBJECT
public:
    // Old-style constructor: used by existing mainwindow.cpp
    explicit HistoryDialog(QWidget *parent = nullptr);

    // New per-user constructor: used by BrowserWindow
    explicit HistoryDialog(UserManager *mgr,
                           int          userId,
                           QWidget     *parent = nullptr);

private:
    void initUi();          // common UI setup
    void loadData();        // fill table if we have mgr + userId

    UserManager   *m_mgr;
    int            m_userId;
    QTableWidget  *m_table;
};

#endif // HISTORYDIALOG_H
