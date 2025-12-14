#ifndef WEBVIEW_H
#define WEBVIEW_H

#include <QWebEngineView>

class WebView : public QWebEngineView
{
    Q_OBJECT
public:
    explicit WebView(QWidget *parent = nullptr);

signals:
    // Used by BrowserWindow to open new tabs
    void newTabRequested(WebView *view);

protected:
    QWebEngineView *createWindow(QWebEnginePage::WebWindowType type) override;
    void paintEvent(QPaintEvent *event) override;
};

#endif // WEBVIEW_H
