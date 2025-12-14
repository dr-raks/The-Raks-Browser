#include "logindialog.h"
#include "usermanager.h"
#include "signupdialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

LoginDialog::LoginDialog(UserManager *mgr, QWidget *parent)
    : QDialog(parent),
    m_mgr(mgr),
    m_userId(-1)
{
    setWindowTitle("Raks BR v1.0 - Sign In");
    setModal(true);

    m_userEdit = new QLineEdit(this);
    m_passEdit = new QLineEdit(this);
    m_passEdit->setEchoMode(QLineEdit::Password);

    m_signInButton = new QPushButton("Sign In", this);
    m_signUpButton = new QPushButton("Sign Up", this);

    auto *formLayout = new QVBoxLayout;
    formLayout->addWidget(new QLabel("Username:", this));
    formLayout->addWidget(m_userEdit);
    formLayout->addWidget(new QLabel("Password:", this));
    formLayout->addWidget(m_passEdit);

    auto *btnLayout = new QHBoxLayout;
    btnLayout->addWidget(m_signInButton);
    btnLayout->addWidget(m_signUpButton);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(btnLayout);
    setLayout(mainLayout);

    connect(m_signInButton, &QPushButton::clicked,
            this, &LoginDialog::onSignIn);
    connect(m_signUpButton, &QPushButton::clicked,
            this, &LoginDialog::onSignUp);
}

void LoginDialog::onSignIn()
{
    QString username = m_userEdit->text().trimmed();
    QString password = m_passEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Error",
                             "Please enter both username and password.");
        return;
    }

    int userId;
    QString error;
    if (!m_mgr->login(username, password, userId, error)) {
        QMessageBox::critical(this, "Login Failed", error);
        return;
    }

    m_userId = userId;
    m_username = username;
    accept(); // close dialog with success
}

void LoginDialog::onSignUp()
{
    SignupDialog dlg(m_mgr, this);
    dlg.exec();
}

int LoginDialog::userId() const
{
    return m_userId;
}

QString LoginDialog::username() const
{
    return m_username;
}
