#include "browserwindow.h"
#include "webview.h"
#include "historydialog.h"
#include "credentialsdialog.h"
#include "usermanager.h"

#include <QTabWidget>
#include <QLineEdit>
#include <QToolBar>
#include <QMenuBar>
#include <QMenu>
#include <QStatusBar>
#include <QLabel>
#include <QAction>
#include <QIcon>
#include <QUrl>
#include <QSettings>
#include <QInputDialog>
#include <QMessageBox>
#include <QApplication>

namespace {
const char *HOME_URL = "https://rs365.allauthor.com/";
}

// =====================================================================
//  Constructor
// =====================================================================

BrowserWindow::BrowserWindow(UserManager *mgr,
                             int userId,
                             const QString &username,
                             QWidget *parent)
    : QMainWindow(parent)
    , m_mgr(mgr)
    , m_userId(userId)
    , m_username(username)
    , m_tabWidget(nullptr)
    , m_urlEdit(nullptr)
    , m_bookmarksMenu(nullptr)
    , m_backAction(nullptr)
    , m_forwardAction(nullptr)
    , m_reloadAction(nullptr)
    , m_homeAction(nullptr)
    , m_goAction(nullptr)
    , m_addBookmarkAction(nullptr)
{
    setWindowTitle(QStringLiteral("Raks Browser — !!Browse Securely!!"));
    setWindowIcon(QIcon(QStringLiteral(":/icons/raks_browser_logo.png")));

    createCentralWidgets();
    createToolBar();
    createMenus();

    // First tab loads home page
    createTab(QUrl(QString::fromLatin1(HOME_URL)));

    resize(1200, 800);
}

// =====================================================================
//  UI setup
// =====================================================================

void BrowserWindow::createCentralWidgets()
{
    m_tabWidget = new QTabWidget(this);
    m_tabWidget->setDocumentMode(true);
    m_tabWidget->setTabsClosable(true);
    m_tabWidget->setMovable(true);

    connect(m_tabWidget, &QTabWidget::currentChanged,
            this, &BrowserWindow::onCurrentTabChanged);
    connect(m_tabWidget, &QTabWidget::tabCloseRequested,
            this, &BrowserWindow::handleTabCloseRequested);

    setCentralWidget(m_tabWidget);
}

void BrowserWindow::createToolBar()
{
    QToolBar *tb = addToolBar(tr("Navigation"));
    tb->setMovable(false);

    m_backAction    = tb->addAction(tr("Back"),    this, &BrowserWindow::goBack);
    m_forwardAction = tb->addAction(tr("Forward"), this, &BrowserWindow::goForward);
    m_reloadAction  = tb->addAction(tr("Reload"),  this, &BrowserWindow::reloadPage);
    m_homeAction    = tb->addAction(tr("Home"),    this, &BrowserWindow::goHome);

    m_urlEdit = new QLineEdit(this);
    m_urlEdit->setClearButtonEnabled(true);
    m_urlEdit->setPlaceholderText(tr("Enter URL or search term"));
    connect(m_urlEdit, &QLineEdit::returnPressed,
            this, &BrowserWindow::openUrl);
    tb->addWidget(m_urlEdit);

    m_goAction = tb->addAction(tr("Go"), this, &BrowserWindow::openUrl);
}

void BrowserWindow::createMenus()
{
    // ----- File -----
    QMenu *fileMenu = menuBar()->addMenu(tr("&File"));

    QAction *newTabAct = fileMenu->addAction(tr("New Tab"), this, [this]() {
        createTab(QUrl(QString::fromLatin1(HOME_URL)));
    });
    newTabAct->setShortcut(QKeySequence::AddTab);

    fileMenu->addSeparator();
    fileMenu->addAction(tr("Close Tab"), this, &BrowserWindow::closeCurrentTab);
    fileMenu->addSeparator();
    fileMenu->addAction(tr("Exit"), this, &QWidget::close);

    // ----- View -----
    QMenu *viewMenu = menuBar()->addMenu(tr("&View"));
    viewMenu->addAction(m_backAction);
    viewMenu->addAction(m_forwardAction);
    viewMenu->addAction(m_reloadAction);
    viewMenu->addAction(m_homeAction);

    // ----- Bookmarks -----
    m_bookmarksMenu = menuBar()->addMenu(tr("&Bookmarks"));
    m_addBookmarkAction =
        m_bookmarksMenu->addAction(tr("Add Bookmark"), this, &BrowserWindow::addBookmark);
    m_bookmarksMenu->addSeparator();
    reloadBookmarksMenu();

    // ----- Help -----
    QMenu *helpMenu = menuBar()->addMenu(tr("&Help"));
    helpMenu->addAction(tr("About Raks Browser..."),
                        this,
                        &BrowserWindow::showAboutRaksBrowser);
}

// =====================================================================
//  Web / Tabs
// =====================================================================

WebView *BrowserWindow::currentWebView() const
{
    if (!m_tabWidget)
        return nullptr;
    return qobject_cast<WebView *>(m_tabWidget->currentWidget());
}

WebView *BrowserWindow::createTab(const QUrl &url)
{
    auto *view = new WebView(this);

    connect(view, &WebView::newTabRequested,
            this, &BrowserWindow::handleNewTabRequested);

    connect(view, &QWebEngineView::titleChanged,
            this, [this, view](const QString &title) {
                int idx = m_tabWidget->indexOf(view);
                if (idx >= 0)
                    m_tabWidget->setTabText(idx, title);
            });

    connect(view, &QWebEngineView::iconChanged,
            this, [this, view](const QIcon &icon) {
                int idx = m_tabWidget->indexOf(view);
                if (idx >= 0)
                    m_tabWidget->setTabIcon(idx, icon);
            });

    connect(view, &QWebEngineView::urlChanged,
            this, [this, view](const QUrl &u) {
                if (view == currentWebView() && m_urlEdit)
                    m_urlEdit->setText(u.toString());
            });

    int idx = m_tabWidget->addTab(view, tr("New Tab"));
    m_tabWidget->setCurrentIndex(idx);

    if (url.isValid())
        view->load(url);

    return view;
}

// =====================================================================
//  Navigation slots
// =====================================================================

void BrowserWindow::openUrl()
{
    if (!m_urlEdit)
        return;

    const QString text = m_urlEdit->text().trimmed();
    if (text.isEmpty())
        return;

    QUrl url = QUrl::fromUserInput(text);
    if (!url.isValid())
        return;

    if (WebView *view = currentWebView())
        view->load(url);
}

void BrowserWindow::goHome()
{
    if (WebView *view = currentWebView())
        view->load(QUrl(QString::fromLatin1(HOME_URL)));
}

void BrowserWindow::goBack()
{
    if (WebView *view = currentWebView())
        view->back();
}

void BrowserWindow::goForward()
{
    if (WebView *view = currentWebView())
        view->forward();
}

void BrowserWindow::reloadPage()
{
    if (WebView *view = currentWebView())
        view->reload();
}

void BrowserWindow::onCurrentTabChanged(int index)
{
    Q_UNUSED(index);
    if (!m_urlEdit)
        return;

    if (WebView *view = currentWebView())
        m_urlEdit->setText(view->url().toString());
    else
        m_urlEdit->clear();
}

void BrowserWindow::handleTabCloseRequested(int index)
{
    QWidget *w = m_tabWidget->widget(index);
    m_tabWidget->removeTab(index);
    if (w)
        w->deleteLater();

    if (m_tabWidget->count() == 0)
        createTab(QUrl(QString::fromLatin1(HOME_URL)));
}

void BrowserWindow::closeCurrentTab()
{
    int idx = m_tabWidget->currentIndex();
    if (idx >= 0)
        handleTabCloseRequested(idx);
}

void BrowserWindow::handleNewTabRequested(WebView *view)
{
    if (!view)
        return;

    connect(view, &WebView::newTabRequested,
            this, &BrowserWindow::handleNewTabRequested);

    connect(view, &QWebEngineView::titleChanged,
            this, [this, view](const QString &title) {
                int idx = m_tabWidget->indexOf(view);
                if (idx >= 0)
                    m_tabWidget->setTabText(idx, title);
            });

    connect(view, &QWebEngineView::iconChanged,
            this, [this, view](const QIcon &icon) {
                int idx = m_tabWidget->indexOf(view);
                if (idx >= 0)
                    m_tabWidget->setTabIcon(idx, icon);
            });

    connect(view, &QWebEngineView::urlChanged,
            this, [this, view](const QUrl &u) {
                if (view == currentWebView() && m_urlEdit)
                    m_urlEdit->setText(u.toString());
            });

    int idx = m_tabWidget->addTab(view, tr("New Tab"));
    m_tabWidget->setCurrentIndex(idx);
}

// =====================================================================
//  History / credentials / password / logout
// =====================================================================

void BrowserWindow::showHistory()
{
    if (!m_mgr || m_userId < 0)
        return;

    HistoryDialog dlg(m_mgr, m_userId, this);
    dlg.exec();
}

void BrowserWindow::showCredentials()
{
    if (!m_mgr || m_userId < 0)
        return;

    CredentialsDialog dlg(m_mgr, m_userId, this);
    dlg.exec();
}

void BrowserWindow::changePassword()
{
    if (!m_mgr || m_userId < 0)
        return;

    CredentialsDialog dlg(m_mgr, m_userId, this);
    dlg.exec();
}

void BrowserWindow::logout()
{
    auto reply = QMessageBox::question(
        this,
        tr("Logout"),
        tr("Do you really want to logout from Raks Browser?"));

    if (reply == QMessageBox::Yes) {
        close();
    }
}

// =====================================================================
//  Bookmarks
// =====================================================================

void BrowserWindow::addBookmark()
{
    WebView *view = currentWebView();
    if (!view)
        return;

    const QUrl url = view->url();
    if (!url.isValid())
        return;

    QString suggestedTitle = view->title();
    bool ok = false;

    QString title = QInputDialog::getText(
        this,
        tr("Add Bookmark"),
        tr("Title:"),
        QLineEdit::Normal,
        suggestedTitle,
        &ok);

    if (!ok)
        return;

    if (title.trimmed().isEmpty())
        title = suggestedTitle.isEmpty() ? url.toString() : suggestedTitle;

    QSettings s(QStringLiteral("Raks"), QStringLiteral("RaksBrowser"));
    const QString groupName = QStringLiteral("Bookmarks/user_%1").arg(m_userId);

    s.beginGroup(groupName);
    int count = s.value(QStringLiteral("count"), 0).toInt();
    s.setValue(QStringLiteral("title_%1").arg(count), title);
    s.setValue(QStringLiteral("url_%1").arg(count), url.toString());
    s.setValue(QStringLiteral("count"), count + 1);
    s.endGroup();

    reloadBookmarksMenu();
}

void BrowserWindow::reloadBookmarksMenu()
{
    if (!m_bookmarksMenu)
        return;

    QList<QAction *> actions = m_bookmarksMenu->actions();
    while (actions.size() > 2) {
        QAction *a = actions.takeLast();
        m_bookmarksMenu->removeAction(a);
        delete a;
    }

    QSettings s(QStringLiteral("Raks"), QStringLiteral("RaksBrowser"));
    const QString groupName = QStringLiteral("Bookmarks/user_%1").arg(m_userId);

    s.beginGroup(groupName);
    int count = s.value(QStringLiteral("count"), 0).toInt();

    for (int i = 0; i < count; ++i) {
        const QString title =
            s.value(QStringLiteral("title_%1").arg(i)).toString();
        const QUrl url =
            QUrl(s.value(QStringLiteral("url_%1").arg(i)).toString());

        if (!url.isValid())
            continue;

        QAction *a = m_bookmarksMenu->addAction(
            title.isEmpty() ? url.toString() : title);
        a->setData(url);

        connect(a, &QAction::triggered, this, [this, a]() {
            const QUrl u = a->data().toUrl();
            if (WebView *view = currentWebView())
                view->setUrl(u);
        });
    }

    s.endGroup();
}

// =====================================================================
//  About Raks Browser
// =====================================================================

void BrowserWindow::showAboutRaksBrowser()
{
    const QString text = QStringLiteral(
        "<b>Raks Browser — !!Browse Securely!!</b><br><br>"
        "Raks Browser is a modern, secure, and user-friendly web browser designed to enhance the way "
        "users explore the internet. Built with advanced WebEngine technology, it ensures smooth performance, "
        "fast page rendering, and seamless navigation across websites. Raks Browser prioritizes personalized "
        "browsing with features like secure login, password management, session history, and customizable "
        "bookmarks — all stored safely using encrypted data handling techniques. With a clean interface, elegant "
        "design, and a unique watermark identity, Raks Browser aims to deliver a trusted and intelligent browsing "
        "experience that empowers users with simplicity, speed, and security.<br><br>"
        "Engineered with privacy-first principles, Raks Browser helps users browse confidently, free from "
        "intrusive tracking. Whether used for work, research, or entertainment — every interaction is optimized "
        "to protect user data while maintaining performance excellence."
        );

    QMessageBox::about(this,
                       tr("About Raks Browser"),
                       text);
}
