#include "bookingtab.h"
#include "booking.h"
#include "ticket.h"
#include "validation.h"
#include "graph.h" // formatRupiah

#include <QFormLayout>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTextEdit>
#include <QVBoxLayout>

BookingTab::BookingTab(QWidget* parent) : QWidget(parent) {
    idInput = new QSpinBox(this);
    idInput->setRange(1, 9999);

    passengerInput = new QSpinBox(this);
    passengerInput->setRange(1, 100);

    QPushButton* bookButton = new QPushButton("Masukkan ke Antrian", this);
    QPushButton* processButton = new QPushButton("Proses Pesanan Berikutnya", this);

    queueView = new QListWidget(this);

    receiptView = new QTextEdit(this);
    receiptView->setReadOnly(true);

    QFormLayout* form = new QFormLayout();
    form->addRow("ID Tiket:", idInput);
    form->addRow("Jumlah Penumpang:", passengerInput);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(bookButton);
    layout->addWidget(new QLabel("Antrian Pemesanan:", this));
    layout->addWidget(queueView);
    layout->addWidget(processButton);
    layout->addWidget(receiptView);

    connect(bookButton, &QPushButton::clicked, this, &BookingTab::onBookClicked);
    connect(processButton, &QPushButton::clicked, this, &BookingTab::onProcessClicked);
}

void BookingTab::onBookClicked() {
    // Validasi input (modul validation) agar pesan error lebih spesifik.
    string error = ticketIDError(tickets, idInput->value());
    if (error.empty()) error = passengerCountError(passengerInput->value());
    if (!error.empty()) {
        QMessageBox::warning(this, "Input tidak valid", QString::fromStdString(error));
        return;
    }

    BookingResult r = createBooking(idInput->value(), passengerInput->value());

    if (!r.success) {
        QMessageBox::warning(this, "Pemesanan Gagal",
                             QString::fromStdString(r.errorMessage));
        return;
    }

    queue.enqueue(r);
    refreshQueue();
}

void BookingTab::onProcessClicked() {
    BookingResult r;
    if (!queue.dequeue(r)) {
        QMessageBox::information(this, "Antrian Kosong",
                                 "Tidak ada pesanan dalam antrian.");
        return;
    }

    refreshQueue();
    showReceipt(r);
}

void BookingTab::refreshQueue() {
    queueView->clear();

    vector<BookingResult> items = queue.toVector();
    for (size_t i = 0; i < items.size(); i++) {
        const BookingResult& r = items[i];
        QString line = QString::number(i + 1) + ". Tiket " + QString::number(r.ticket.id)
                       + " | " + QString::fromStdString(r.ticket.origin) + " - "
                       + QString::fromStdString(r.ticket.destination)
                       + " | " + QString::number(r.passengers) + " penumpang";
        queueView->addItem(line);
    }
}

void BookingTab::showReceipt(const BookingResult& r) {
    QString text;
    text += "========== BUKTI PEMESANAN ==========\n";
    text += "ID Tiket        : " + QString::number(r.ticket.id) + "\n";
    text += "Transportasi    : " + QString::fromStdString(r.ticket.transport) + "\n";
    text += "Rute            : " + QString::fromStdString(r.ticket.origin) + " - "
            + QString::fromStdString(r.ticket.destination) + "\n";
    text += "Berangkat       : " + QString::fromStdString(r.ticket.departure) + "\n";
    text += "Harga/penumpang : " + QString::fromStdString(formatRupiah(r.ticket.price)) + "\n";
    text += "Jumlah penumpang: " + QString::number(r.passengers) + "\n";
    text += "Total bayar     : " + QString::fromStdString(formatRupiah(r.total)) + "\n";
    text += "=====================================";
    receiptView->setPlainText(text);
}