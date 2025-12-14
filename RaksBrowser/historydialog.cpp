#include "historydialog.h"

#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QTableWidgetItem>
#include <QDebug>

HistoryDialog::HistoryDialog(QWidget *parent)
    : QDialog(parent),
    m_mgr(nullptr),
    m_userId(-1),
    m_table(new QTableWidget(this))
{
    setWindowTitle(tr("Browsing History"));
    resize(700, 450);

    initUi();
    // No data loaded, because we don't know user / manager.
}

HistoryDialog::HistoryDialog(UserManager *mgr,
                             int          userId,
                             QWidget     *parent)
    : QDialog(parent),
    m_mgr(mgr),
    m_userId(userId),
    m_table(new QTableWidget(this))
{
    setWindowTitle(tr("Browsing History"));
    resize(700, 450);

    initUi();
    loadData();
}

void HistoryDialog::initUi()
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_table);

    m_table->setColumnCount(3);
    QStringList headers;
    headers << tr("Visited At") << tr("Title") << tr("URL");
    m_table->setHorizontalHeaderLabels(headers);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

void HistoryDialog::loadData()
{
    if (!m_mgr || m_userId < 0) {
        qDebug() << "HistoryDialog::loadData: no UserManager or invalid user id";
        m_table->setRowCount(0);
        return;
    }

    QVector<HistoryEntry> entries = m_mgr->historyForUser(m_userId);
    m_table->setRowCount(entries.size());

    for (int i = 0; i < entries.size(); ++i) {
        const HistoryEntry &e = entries.at(i);

        m_table->setItem(i, 0, new QTableWidgetItem(e.visitedAt));
        m_table->setItem(i, 1, new QTableWidgetItem(e.title));
        m_table->setItem(i, 2, new QTableWidgetItem(e.url));
    }

    m_table->resizeColumnsToContents();
}
