#ifndef CREDENTIALSDIALOG_H
#define CREDENTIALSDIALOG_H

#include <QDialog>

class QLineEdit;
class QPushButton;
class UserManager;

class CredentialsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit CredentialsDialog(UserManager *mgr, int userId,
                               QWidget *parent = nullptr);

private slots:
    void onChange();

private:
    UserManager *m_mgr;
    int          m_userId;

    QLineEdit   *m_oldPassEdit;
    QLineEdit   *m_newPassEdit;
    QLineEdit   *m_confirmEdit;
    QPushButton *m_changeButton;
};

#endif // CREDENTIALSDIALOG_H
