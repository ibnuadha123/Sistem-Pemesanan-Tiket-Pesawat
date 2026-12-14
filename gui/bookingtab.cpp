#include "bookingtab.h"
#include "booking.h"
#include "ticket.h"
#include "validation.h"
#include "theme.h"

#include <QFont>
#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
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

    Theme::setRole(bookButton, "primary");
    QFont mono("Consolas");
    mono.setStyleHint(QFont::Monospace);
    mono.setFixedPitch(true);
    receiptView->setFont(mono);
    receiptView->setPlaceholderText("Bukti pemesanan akan muncul di sini setelah pesanan diproses.");

    // Kartu kiri atas: formulir pemesanan.
    QFrame* formCard = Theme::card(this);
    QVBoxLayout* formLayout = new QVBoxLayout(formCard);
    formLayout->setContentsMargins(16, 14, 16, 16);
    formLayout->setSpacing(10);
    QLabel* formTitle = new QLabel("Pesan Tiket", formCard);
    formTitle->setObjectName("cardTitle");
    QFormLayout* form = new QFormLayout();
    form->setHorizontalSpacing(14);
    form->setVerticalSpacing(10);
    form->addRow("ID Tiket:", idInput);
    form->addRow("Jumlah Penumpang:", passengerInput);
    formLayout->addWidget(formTitle);
    formLayout->addLayout(form);
    formLayout->addWidget(bookButton);

    // Kartu kiri bawah: antrian (Queue).
    QFrame* queueCard = Theme::card(this);
    QVBoxLayout* queueLayout = new QVBoxLayout(queueCard);
    queueLayout->setContentsMargins(16, 14, 16, 16);
    queueLayout->setSpacing(10);
    QLabel* queueTitle = new QLabel("Antrian Pemesanan", queueCard);
    queueTitle->setObjectName("cardTitle");
    queueLayout->addWidget(queueTitle);
    queueLayout->addWidget(queueView, 1);
    queueLayout->addWidget(processButton);

    // Kartu kanan: bukti pemesanan.
    QFrame* receiptCard = Theme::card(this);
    QVBoxLayout* receiptLayout = new QVBoxLayout(receiptCard);
    receiptLayout->setContentsMargins(16, 14, 16, 16);
    receiptLayout->setSpacing(10);
    QLabel* receiptTitle = new QLabel("Bukti Pemesanan", receiptCard);
    receiptTitle->setObjectName("cardTitle");
    receiptLayout->addWidget(receiptTitle);
    receiptLayout->addWidget(receiptView, 1);

    QVBoxLayout* leftColumn = new QVBoxLayout();
    leftColumn->setSpacing(12);
    leftColumn->addWidget(formCard);
    leftColumn->addWidget(queueCard, 1);

    QHBoxLayout* columns = new QHBoxLayout();
    columns->setSpacing(14);
    columns->addLayout(leftColumn, 1);
    columns->addWidget(receiptCard, 1);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 16, 18, 14);
    layout->setSpacing(12);
    layout->addWidget(Theme::pageHeader("Pemesanan",
        "Masukkan pesanan ke antrian (Queue), lalu proses satu per satu untuk mendapatkan bukti pemesanan.", this));
    layout->addLayout(columns, 1);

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
    text += "Harga/penumpang : Rp " + Theme::rupiah(r.ticket.price) + "\n";
    text += "Jumlah penumpang: " + QString::number(r.passengers) + "\n";
    text += "Total bayar     : Rp " + Theme::rupiah(r.total) + "\n";
    text += "=====================================";
    receiptView->setPlainText(text);
}