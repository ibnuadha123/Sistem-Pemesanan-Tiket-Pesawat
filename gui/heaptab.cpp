#include "heaptab.h"
#include "ticket.h"
#include "graph.h" // formatRupiah

#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

HeapTab::HeapTab(QWidget* parent) : QWidget(parent) {
    topLabel = new QLabel(this);
    listView = new QListWidget(this);

    QPushButton* popButton = new QPushButton("Ambil Tiket Termurah", this);
    QPushButton* resetButton = new QPushButton("Reset Heap", this);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(topLabel);
    layout->addWidget(listView);
    layout->addWidget(popButton);
    layout->addWidget(resetButton);

    connect(popButton, &QPushButton::clicked, this, &HeapTab::onPopClicked);
    connect(resetButton, &QPushButton::clicked, this, &HeapTab::onResetClicked);

    heap.buildFrom(tickets);
    refreshView();
}

void HeapTab::onPopClicked() {
    Ticket t;
    if (!heap.pop(t)) {
        QMessageBox::information(this, "Heap Kosong",
                                 "Semua tiket sudah diambil. Tekan Reset Heap.");
        return;
    }

    QMessageBox::information(this, "Tiket Termurah",
        "ID " + QString::number(t.id) + ": "
        + QString::fromStdString(t.origin) + " - "
        + QString::fromStdString(t.destination)
        + "\nHarga: " + QString::fromStdString(formatRupiah(t.price)));
    refreshView();
}

void HeapTab::onResetClicked() {
    heap.buildFrom(tickets);
    refreshView();
}

void HeapTab::refreshView() {
    listView->clear();

    Ticket top;
    if (heap.top(top)) {
        topLabel->setText("Tiket termurah (puncak heap): ID " + QString::number(top.id)
                          + " | " + QString::fromStdString(top.origin) + " - "
                          + QString::fromStdString(top.destination)
                          + " | " + QString::fromStdString(formatRupiah(top.price)));
    } else {
        topLabel->setText("Heap kosong.");
    }

    vector<Ticket> sorted = heap.toSortedVector();
    for (size_t i = 0; i < sorted.size(); i++) {
        const Ticket& t = sorted[i];
        listView->addItem(QString::number(i + 1) + ". ID " + QString::number(t.id)
                          + " | " + QString::fromStdString(t.origin) + " - "
                          + QString::fromStdString(t.destination)
                          + " | " + QString::fromStdString(formatRupiah(t.price)));
    }
}