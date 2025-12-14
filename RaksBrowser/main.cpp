#include <QApplication>
#include "logindialog.h"
#include "browserwindow.h"
#include "usermanager.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    UserManager *mgr = new UserManager;

    LoginDialog login(mgr);
    if (login.exec() != QDialog::Accepted) {
        return 0;
    }

    int userId = login.userId();
    QString username = login.username();

    BrowserWindow *win = new BrowserWindow(mgr, userId, username);
    win->show();

    return a.exec();
}
