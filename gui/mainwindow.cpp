#include "mainwindow.h"
#include "graphtab.h"
#include "stacktab.h"
#include "searchtab.h"

#include "bookingtab.h"
#include "heaptab.h"
#include "tickettab.h"
#include <QLabel>
#include <QTabWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), tabs(new QTabWidget(this)) {
    setWindowTitle("Sistem Pemesanan Tiket Pesawat / Kereta");
    resize(1000, 680);
    setCentralWidget(tabs);

    SearchTab* searchTab = new SearchTab(this);
    StackTab* historyTab = new StackTab(this);

    addFeatureTab(new TicketTab(this), "Daftar Tiket dan Sorting");
    addFeatureTab(searchTab, "Searching");
    addFeatureTab(new GraphTab(this), "Graph");
    addFeatureTab(new BookingTab(this), "Pemesanan");

    addFeatureTab(historyTab, "Riwayat");
    addFeatureTab(new HeapTab(this), "Heap");

    // Setiap pencarian yang berhasil dijalankan dicatat ke tab Riwayat (Stack).
    connect(searchTab, &SearchTab::searchDone, historyTab, &StackTab::pushHistory);

    tabs->setCurrentIndex(0); // Daftar Tiket dan Sorting
}

void MainWindow::addFeatureTab(QWidget* tab, const QString& title) {
    tabs->addTab(tab, title);
}

QWidget* MainWindow::createPlaceholderTab(const QString& description) {
    QWidget* page = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(page);

    QLabel* label = new QLabel(description + "\n\nBelum diimplementasikan.", page);
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet("color: gray; font-size: 14px;");

    layout->addWidget(label);
    return page;
}