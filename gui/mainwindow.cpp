#include "mainwindow.h"
#include "graphtab.h"
#include "stacktab.h"
#include "searchtab.h"
#include "bookingtab.h"
#include "heaptab.h"
#include "tickettab.h"
#include "headerbanner.h"
#include "theme.h"
#include "ticket.h"
#include <QStatusBar>
#include <QTabWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), tabs(new QTabWidget(this)) {
    setWindowTitle("Sistem Pemesanan Tiket Pesawat / Kereta");
    resize(1100, 760);
    setMinimumSize(900, 620);

    // Susunan jendela: banner di atas, tab fitur di bawahnya.
    QWidget* root = new QWidget(this);
    root->setObjectName("pageRoot");
    QVBoxLayout* rootLayout = new QVBoxLayout(root);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);
    rootLayout->addWidget(new HeaderBanner(
        "Sistem Pemesanan Tiket",
        "Pesawat & Kereta  \u2022  Sorting, Searching, Graph, Stack, Queue, dan Heap", root));

    QWidget* body = new QWidget(root);
    QVBoxLayout* bodyLayout = new QVBoxLayout(body);
    bodyLayout->setContentsMargins(14, 10, 14, 8);
    bodyLayout->addWidget(tabs);
    rootLayout->addWidget(body, 1);
    setCentralWidget(root);

    tabs->setIconSize(QSize(20, 20));
    tabs->setDocumentMode(true);

    SearchTab* searchTab = new SearchTab(this);
    StackTab* historyTab = new StackTab(this);

    addFeatureTab(new TicketTab(this), "Daftar Tiket dan Sorting", Theme::icon(Theme::IconList));
    addFeatureTab(searchTab, "Searching", Theme::icon(Theme::IconSearch));
    addFeatureTab(new GraphTab(this), "Graph", Theme::icon(Theme::IconGraph));
    addFeatureTab(new BookingTab(this), "Pemesanan", Theme::icon(Theme::IconBooking));

    addFeatureTab(historyTab, "Riwayat", Theme::icon(Theme::IconHistory));
    addFeatureTab(new HeapTab(this), "Heap", Theme::icon(Theme::IconHeap));

    // Setiap pencarian yang berhasil dijalankan dicatat ke tab Riwayat (Stack).
    connect(searchTab, &SearchTab::searchDone, historyTab, &StackTab::pushHistory);

    tabs->setCurrentIndex(0); // Daftar Tiket dan Sorting

    statusBar()->showMessage(QString("Siap  \u2022  %1 tiket dimuat").arg(tickets.size()));
}

void MainWindow::addFeatureTab(QWidget* tab, const QString& title, const QIcon& icon) {
    tabs->addTab(tab, icon, title);
}
