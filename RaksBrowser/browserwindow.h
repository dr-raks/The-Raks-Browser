#ifndef BROWSERWINDOW_H
#define BROWSERWINDOW_H

#include <QMainWindow>
#include <QUrl>

class QTabWidget;
class QLineEdit;
class QMenu;
class QAction;
class UserManager;
class WebView;

class BrowserWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit BrowserWindow(UserManager *mgr,
                           int userId,
                           const QString &username,
                           QWidget *parent = nullptr);

    WebView *currentWebView() const;

public slots:
    // Navigation
    void openUrl();
    void goHome();
    void goBack();
    void goForward();
    void reloadPage();
    void closeCurrentTab();

    // User-related
    void showHistory();
    void showCredentials();
    void changePassword();
    void logout();

    // Bookmarks
    void addBookmark();
    void reloadBookmarksMenu();

    // About
    void showAboutRaksBrowser();

private slots:
    void onCurrentTabChanged(int index);
    void handleTabCloseRequested(int index);
    void handleNewTabRequested(WebView *view);

private:
    void createCentralWidgets();
    void createToolBar();
    void createMenus();
    WebView *createTab(const QUrl &url = QUrl());

private:
    UserManager *m_mgr;
    int          m_userId;
    QString      m_username;

    QTabWidget  *m_tabWidget;
    QLineEdit   *m_urlEdit;

    QMenu       *m_bookmarksMenu;
    QAction     *m_backAction;
    QAction     *m_forwardAction;
    QAction     *m_reloadAction;
    QAction     *m_homeAction;
    QAction     *m_goAction;
    QAction     *m_addBookmarkAction;
};

#endif // BROWSERWINDOW_H
