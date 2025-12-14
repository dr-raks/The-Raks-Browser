#include "signupdialog.h"
#include "usermanager.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>

SignupDialog::SignupDialog(UserManager *mgr, QWidget *parent)
    : QDialog(parent),
    m_mgr(mgr)
{
    setWindowTitle("Raks BR v1.0 - Sign Up");
    setModal(true);

    m_userEdit    = new QLineEdit(this);
    m_passEdit    = new QLineEdit(this);
    m_confirmEdit = new QLineEdit(this);

    m_passEdit->setEchoMode(QLineEdit::Password);
    m_confirmEdit->setEchoMode(QLineEdit::Password);

    m_createButton = new QPushButton("Create Account", this);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("New Username:", this));
    layout->addWidget(m_userEdit);
    layout->addWidget(new QLabel("Password:", this));
    layout->addWidget(m_passEdit);
    layout->addWidget(new QLabel("Confirm Password:", this));
    layout->addWidget(m_confirmEdit);
    layout->addWidget(m_createButton);

    connect(m_createButton, &QPushButton::clicked,
            this, &SignupDialog::onCreate);
}

void SignupDialog::onCreate()
{
    QString user = m_userEdit->text().trimmed();
    QString pass = m_passEdit->text();
    QString conf = m_confirmEdit->text();

    if (user.isEmpty() || pass.isEmpty() || conf.isEmpty()) {
        QMessageBox::warning(this, "Error", "All fields are required.");
        return;
    }

    if (pass != conf) {
        QMessageBox::warning(this, "Error", "Passwords do not match.");
        return;
    }

    QString error;
    if (!m_mgr->signup(user, pass, error)) {
        QMessageBox::critical(this, "Sign Up Failed", error);
        return;
    }

    QMessageBox::information(this, "Success",
                             "Account created successfully. You can now sign in.");
    accept();
}
