#include "tickettab.h"
#include "ticket.h"
#include "theme.h"

#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLocale>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

namespace {
// Nomor kolom tabel.
enum Column { ColId, ColTransport, ColOrigin, ColDestination, ColPrice, ColDeparture, ColCount };

QTableWidgetItem* makeItem(const QString& text, Qt::Alignment align = Qt::AlignLeft | Qt::AlignVCenter) {
    QTableWidgetItem* item = new QTableWidgetItem(text);
    item->setFlags(item->flags() & ~Qt::ItemIsEditable); // data hanya dibaca
    item->setTextAlignment(align);
    return item;
}
} // namespace

TicketTab::TicketTab(QWidget* parent)
    : QWidget(parent),
      table(new QTableWidget(this)),
      criteriaBox(new QComboBox(this)),
      sortButton(new QPushButton("Urutkan (Merge Sort)", this)),
      statusLabel(new QLabel(this)) {

    // Pilihan kriteria sorting. Data kedua = arah urutan (true = menaik).
    // Data pertama = SortCriteria; disimpan sebagai int di userData.
    criteriaBox->addItem("Harga: termurah ke termahal", SORT_BY_PRICE);
    criteriaBox->addItem("Harga: termahal ke termurah", -SORT_BY_PRICE - 1);
    criteriaBox->addItem("Jam berangkat: paling awal", SORT_BY_DEPARTURE);
    criteriaBox->addItem("Jam berangkat: paling akhir", -SORT_BY_DEPARTURE - 1);
    criteriaBox->addItem("ID tiket (urutan awal)", SORT_BY_ID);

    // Pengaturan tabel.
    table->setColumnCount(ColCount);
    table->setHorizontalHeaderLabels(
        QStringList() << "ID" << "Transportasi" << "Asal" << "Tujuan" << "Harga (Rp)" << "Berangkat");
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setStretchLastSection(true);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    // Urutan diatur oleh Merge Sort kita, bukan oleh klik header bawaan Qt.
    table->setSortingEnabled(false);

    Theme::setRole(sortButton, "primary");
    statusLabel->setObjectName("status");
    table->setShowGrid(false);

    QFrame* controlCard = Theme::card(this);
    QHBoxLayout* controls = new QHBoxLayout(controlCard);
    controls->setContentsMargins(14, 12, 14, 12);
    controls->setSpacing(10);
    controls->addWidget(new QLabel("Urutkan berdasarkan:", controlCard));
    controls->addWidget(criteriaBox, 1);
    controls->addWidget(sortButton);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 16, 18, 14);
    layout->setSpacing(12);
    layout->addWidget(Theme::pageHeader("Daftar Tiket dan Sorting",
        "Semua tiket yang tersedia. Urutkan dengan Merge Sort berdasarkan harga, jam berangkat, atau ID.", this));
    layout->addWidget(controlCard);
    layout->addWidget(table, 1);
    layout->addWidget(statusLabel);

    connect(sortButton, &QPushButton::clicked, this, &TicketTab::onSortClicked);

    refreshTable();
}

void TicketTab::refreshTable() {
    QLocale indo(QLocale::Indonesian, QLocale::Indonesia); // pemisah ribuan titik: 1.250.000

    table->setRowCount(static_cast<int>(tickets.size()));
    for (size_t i = 0; i < tickets.size(); i++) {
        const Ticket& t = tickets[i];
        int row = static_cast<int>(i);

        table->setItem(row, ColId, makeItem(QString::number(t.id), Qt::AlignCenter));
        table->setItem(row, ColTransport, makeItem(QString::fromStdString(t.transport)));
        table->setItem(row, ColOrigin, makeItem(QString::fromStdString(t.origin)));
        table->setItem(row, ColDestination, makeItem(QString::fromStdString(t.destination)));
        table->setItem(row, ColPrice, makeItem(indo.toString(t.price), Qt::AlignRight | Qt::AlignVCenter));
        table->setItem(row, ColDeparture, makeItem(QString::fromStdString(t.departure), Qt::AlignCenter));
    }

    statusLabel->setText("Menampilkan " + QString::number(tickets.size()) + " tiket.");
}

void TicketTab::onSortClicked() {
    // Nilai negatif pada userData berarti urutan menurun (lihat konstruktor).
    int data = criteriaBox->currentData().toInt();
    bool ascending = data >= 0;
    SortCriteria criteria = static_cast<SortCriteria>(ascending ? data : -data - 1);

    sortTickets(criteria, ascending);
    refreshTable();
    emit ticketsChanged();

    statusLabel->setText("Menampilkan " + QString::number(tickets.size())
                         + " tiket, diurutkan dengan Merge Sort: " + criteriaBox->currentText() + ".");
}
