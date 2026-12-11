#include "bookingtab.h"
#include "booking.h"
#include "ticket.h"

#include <QFormLayout>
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

    QPushButton* bookButton = new QPushButton("Pesan Tiket", this);

    receiptView = new QTextEdit(this);
    receiptView->setReadOnly(true);

    QFormLayout* form = new QFormLayout();
    form->addRow("ID Tiket:", idInput);
    form->addRow("Jumlah Penumpang:", passengerInput);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(bookButton);
    layout->addWidget(receiptView);

    connect(bookButton, &QPushButton::clicked, this, &BookingTab::onBookClicked);
}

void BookingTab::onBookClicked() {
    BookingResult r = createBooking(idInput->value(), passengerInput->value());

    if (!r.success) {
        QMessageBox::warning(this, "Pemesanan Gagal",
                             QString::fromStdString(r.errorMessage));
        return;
    }

    QString text;
    text += "========== BUKTI PEMESANAN ==========\n";
    text += "ID Tiket        : " + QString::number(r.ticket.id) + "\n";
    text += "Transportasi    : " + QString::fromStdString(r.ticket.transport) + "\n";
    text += "Rute            : " + QString::fromStdString(r.ticket.origin) + " - "
            + QString::fromStdString(r.ticket.destination) + "\n";
    text += "Berangkat       : " + QString::fromStdString(r.ticket.departure) + "\n";
    text += "Harga/penumpang : Rp " + QString::number(r.ticket.price) + "\n";
    text += "Jumlah penumpang: " + QString::number(r.passengers) + "\n";
    text += "Total bayar     : Rp " + QString::number(r.total) + "\n";
    text += "=====================================";
    receiptView->setPlainText(text);
}