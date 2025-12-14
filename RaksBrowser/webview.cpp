#include "webview.h"

#include <QWebEnginePage>
#include <QPainter>
#include <QPaintEvent>

WebView::WebView(QWidget *parent)
    : QWebEngineView(parent)
{
    // You can tweak default settings here if needed, e.g.:
    // settings()->setAttribute(QWebEngineSettings::JavascriptEnabled, true);
}

QWebEngineView *WebView::createWindow(QWebEnginePage::WebWindowType type)
{
    Q_UNUSED(type);

    // Create a new WebView for popups / "open in new tab"
    auto *view = new WebView;
    view->setAttribute(Qt::WA_DeleteOnClose);

    // Let BrowserWindow decide how to show this (new tab, new window, etc.)
    emit newTabRequested(view);

    return view;
}

void WebView::paintEvent(QPaintEvent *event)
{
    // First let the normal web contents draw
    QWebEngineView::paintEvent(event);

    // Then draw overlay watermark on top
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    QFont font(QStringLiteral("Segoe UI"), 11, QFont::Bold);
    p.setFont(font);

    // Neon green-ish, transparent
    QColor color(0, 255, 170, 80); // RGBA
    p.setPen(color);

    const QString text = QStringLiteral("Raks Browser  •  Browse Securely!!");

    // Slight padding inside the widget rect
    QRect r = rect().adjusted(10, 10, -10, -10);

    // Bottom-right watermark
    p.drawText(r, Qt::AlignBottom | Qt::AlignRight, text);
}
