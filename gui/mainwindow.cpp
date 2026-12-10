#include "mainwindow.h"
#include "graphtab.h"
#include "stacktab.h"

#include <QLabel>
#include <QTabWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), tabs(new QTabWidget(this)) {
    setWindowTitle("Sistem Pemesanan Tiket Pesawat / Kereta");
    resize(1000, 680);
    setCentralWidget(tabs);

    // Satu tab per fitur. Untuk integrasi, ganti createPlaceholderTab(...)
    // dengan widget milik modul masing-masing, contoh: new TicketTab(this).
    // Buat widget di file sendiri (misal gui/tickettab.h/.cpp) agar tidak bentrok.
    addFeatureTab(createPlaceholderTab(
        "Daftar Tiket\n(tabel semua tiket dari vector tickets)"), "Daftar Tiket");
    addFeatureTab(createPlaceholderTab(
        "Sorting\n(urutkan berdasarkan harga / waktu keberangkatan)"), "Sorting");
    addFeatureTab(createPlaceholderTab(
        "Searching\n(cari berdasarkan kota asal, tujuan, atau rute)"), "Searching");
    addFeatureTab(new GraphTab(this), "Graph");
    addFeatureTab(createPlaceholderTab(
        "Pemesanan\n(pilih ID tiket dan jumlah penumpang)"), "Pemesanan");

    addFeatureTab(new StackTab(this), "Riwayat");

    // Tab tambahan (Queue/Heap) ditambahkan di sini bila modulnya sudah ada:
    // addFeatureTab(new HeapTab(this), "Heap");

    tabs->setCurrentIndex(3); // tab Graph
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