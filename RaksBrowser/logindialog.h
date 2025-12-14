#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

class QLineEdit;
class QPushButton;
class UserManager;

class LoginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit LoginDialog(UserManager *mgr, QWidget *parent = nullptr);

    int  userId() const;
    QString username() const;

private slots:
    void onSignIn();
    void onSignUp();

private:
    UserManager *m_mgr;
    QLineEdit   *m_userEdit;
    QLineEdit   *m_passEdit;
    QPushButton *m_signInButton;
    QPushButton *m_signUpButton;

    int     m_userId;
    QString m_username;
};

#endif // LOGINDIALOG_H

