#include "heaptab.h"
#include "ticket.h"
#include "theme.h"

#include <QFrame>
#include <QHBoxLayout>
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

    Theme::setRole(popButton, "primary");
    topLabel->setObjectName("status");

    QFrame* controlCard = Theme::card(this);
    QHBoxLayout* controls = new QHBoxLayout(controlCard);
    controls->setContentsMargins(14, 12, 14, 12);
    controls->setSpacing(10);
    controls->addWidget(topLabel, 1);
    controls->addWidget(popButton);
    controls->addWidget(resetButton);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 16, 18, 14);
    layout->setSpacing(12);
    layout->addWidget(Theme::pageHeader("Heap / Priority Queue",
        "Min-Heap menjaga tiket termurah selalu berada di puncak. Ambil satu per satu dari yang termurah.", this));
    layout->addWidget(controlCard);
    layout->addWidget(listView, 1);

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
        + "\nHarga: Rp " + Theme::rupiah(t.price));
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
                          + " | Rp " + Theme::rupiah(top.price));
    } else {
        topLabel->setText("Heap kosong.");
    }

    vector<Ticket> sorted = heap.toSortedVector();
    for (size_t i = 0; i < sorted.size(); i++) {
        const Ticket& t = sorted[i];
        listView->addItem(QString::number(i + 1) + ". ID " + QString::number(t.id)
                          + " | " + QString::fromStdString(t.origin) + " - "
                          + QString::fromStdString(t.destination)
                          + " | Rp " + Theme::rupiah(t.price));
    }
}