#include "credentialsdialog.h"
#include "usermanager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>

CredentialsDialog::CredentialsDialog(UserManager *mgr, int userId,
                                     QWidget *parent)
    : QDialog(parent),
    m_mgr(mgr),
    m_userId(userId),
    m_oldPassEdit(new QLineEdit(this)),
    m_newPassEdit(new QLineEdit(this)),
    m_confirmEdit(new QLineEdit(this)),
    m_changeButton(new QPushButton(tr("Change Password"), this))
{
    setWindowTitle(tr("Change Password"));
    setModal(true);

    m_oldPassEdit->setEchoMode(QLineEdit::Password);
    m_newPassEdit->setEchoMode(QLineEdit::Password);
    m_confirmEdit->setEchoMode(QLineEdit::Password);

    // --- Layout ---
    auto *mainLayout = new QVBoxLayout(this);

    {
        auto *row = new QHBoxLayout;
        row->addWidget(new QLabel(tr("Old password:"), this));
        row->addWidget(m_oldPassEdit);
        mainLayout->addLayout(row);
    }
    {
        auto *row = new QHBoxLayout;
        row->addWidget(new QLabel(tr("New password:"), this));
        row->addWidget(m_newPassEdit);
        mainLayout->addLayout(row);
    }
    {
        auto *row = new QHBoxLayout;
        row->addWidget(new QLabel(tr("Confirm new password:"), this));
        row->addWidget(m_confirmEdit);
        mainLayout->addLayout(row);
    }

    mainLayout->addWidget(m_changeButton);

    connect(m_changeButton, &QPushButton::clicked,
            this, &CredentialsDialog::onChange);
}

void CredentialsDialog::onChange()
{
    const QString oldPass = m_oldPassEdit->text().trimmed();
    const QString newPass = m_newPassEdit->text().trimmed();
    const QString confirm = m_confirmEdit->text().trimmed();

    if (newPass.isEmpty()) {
        QMessageBox::warning(this, tr("Error"),
                             tr("New password cannot be empty."));
        return;
    }

    if (newPass != confirm) {
        QMessageBox::warning(this, tr("Error"),
                             tr("New password and confirm password do not match."));
        return;
    }

    if (!m_mgr || !m_mgr->changePassword(m_userId, oldPass, newPass)) {
        QMessageBox::warning(this, tr("Error"),
                             tr("Old password incorrect or update failed."));
        return;
    }

    QMessageBox::information(this, tr("Success"),
                             tr("Password changed successfully."));
    accept();
}
