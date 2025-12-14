#ifndef SIGNUPDIALOG_H
#define SIGNUPDIALOG_H

#include <QDialog>

class QLineEdit;
class QPushButton;
class UserManager;

class SignupDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SignupDialog(UserManager *mgr, QWidget *parent = nullptr);

private slots:
    void onCreate();

private:
    UserManager *m_mgr;
    QLineEdit   *m_userEdit;
    QLineEdit   *m_passEdit;
    QLineEdit   *m_confirmEdit;
    QPushButton *m_createButton;
};

#endif // SIGNUPDIALOG_H

