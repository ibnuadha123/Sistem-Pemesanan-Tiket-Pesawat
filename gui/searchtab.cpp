#include "searchtab.h"
#include "../src/search.h"
#include "../src/validation.h"
#include "theme.h"

#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStringList>
#include <QTableWidget>
#include <QVBoxLayout>

SearchTab::SearchTab(QWidget* parent)
    : QWidget(parent),
      modeBox(new QComboBox(this)),
      methodBox(new QComboBox(this)),
      originEdit(new QLineEdit(this)),
      destinationEdit(new QLineEdit(this)),
      table(new QTableWidget(this)),
      infoLabel(new QLabel(this)) {
    // Urutan item harus sama dengan enum SearchMode.
    modeBox->addItems(QStringList() << "Kota Asal" << "Kota Tujuan" << "Rute");
    methodBox->addItems(QStringList() << "Linear Search" << "Binary Search");
    originEdit->setPlaceholderText("Kota asal, contoh: Medan");
    destinationEdit->setPlaceholderText("Kota tujuan, contoh: Jakarta");

    QPushButton* searchButton = new QPushButton("Cari", this);

    Theme::setRole(searchButton, "primary");
    infoLabel->setObjectName("status");

    QFrame* inputCard = Theme::card(this);
    QHBoxLayout* inputLayout = new QHBoxLayout(inputCard);
    inputLayout->setContentsMargins(14, 12, 14, 12);
    inputLayout->setSpacing(10);
    inputLayout->addWidget(modeBox);
    inputLayout->addWidget(methodBox);
    inputLayout->addWidget(originEdit);
    inputLayout->addWidget(destinationEdit);
    inputLayout->addWidget(searchButton);

    table->setColumnCount(6);
    table->setHorizontalHeaderLabels(QStringList()
        << "ID" << "Transport" << "Asal" << "Tujuan" << "Harga (Rp)" << "Berangkat");
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setAlternatingRowColors(true);
    table->setShowGrid(false);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->verticalHeader()->setVisible(false);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 16, 18, 14);
    layout->setSpacing(12);
    layout->addWidget(Theme::pageHeader("Searching",
        "Cari tiket berdasarkan kota asal, kota tujuan, atau rute dengan Linear Search atau Binary Search.", this));
    layout->addWidget(inputCard);
    layout->addWidget(table, 1);
    layout->addWidget(infoLabel);

    connect(searchButton, &QPushButton::clicked, this, &SearchTab::onSearch);
    connect(originEdit, &QLineEdit::returnPressed, this, &SearchTab::onSearch);
    connect(destinationEdit, &QLineEdit::returnPressed, this, &SearchTab::onSearch);
    // SIGNAL/SLOT gaya lama supaya jalan di Qt 5 maupun Qt 6.
    connect(modeBox, SIGNAL(currentIndexChanged(int)), this, SLOT(onModeChanged(int)));

    onModeChanged(0);
}

// Matikan kotak input yang tidak dipakai.
void SearchTab::onModeChanged(int index) {
    originEdit->setEnabled(index != BY_DESTINATION);
    destinationEdit->setEnabled(index != BY_ORIGIN);
}

void SearchTab::onSearch() {
    const SearchMode mode = static_cast<SearchMode>(modeBox->currentIndex());
    const QString origin = originEdit->text().trimmed();
    const QString destination = destinationEdit->text().trimmed();

    // Validasi nama kota (modul validation): tidak kosong, hanya huruf dan spasi.
    if (mode != BY_DESTINATION) {
        const string error = cityNameError(origin.toStdString());
        if (!error.empty()) {
            QMessageBox::warning(this, "Input tidak valid",
                                 "Kota asal: " + QString::fromStdString(error));
            return;
        }
    }
    if (mode != BY_ORIGIN) {
        const string error = cityNameError(destination.toStdString());
        if (!error.empty()) {
            QMessageBox::warning(this, "Input tidak valid",
                                 "Kota tujuan: " + QString::fromStdString(error));
            return;
        }
    }

    int comparisons = 0;
    vector<Ticket> results;
    if (methodBox->currentIndex() == 0) {
        results = linearSearch(tickets, mode, origin.toStdString(),
                               destination.toStdString(), comparisons);
    } else {
        results = binarySearch(tickets, mode, origin.toStdString(),
                               destination.toStdString(), comparisons);
    }

    table->setRowCount(static_cast<int>(results.size()));
    for (int row = 0; row < table->rowCount(); row++) {
        const Ticket& t = results[row];
        const QStringList cells = QStringList()
            << QString::number(t.id)
            << QString::fromStdString(t.transport)
            << QString::fromStdString(t.origin)
            << QString::fromStdString(t.destination)
            << QString::number(t.price)
            << QString::fromStdString(t.departure);
        for (int col = 0; col < cells.size(); col++) {
            table->setItem(row, col, new QTableWidgetItem(cells[col]));
        }
    }

    infoLabel->setText(QString("Ditemukan %1 tiket. Jumlah pengecekan: %2")
                           .arg(results.size()).arg(comparisons));

    QString history = modeBox->currentText() + ": ";
    if (mode == BY_ORIGIN) history += origin;
    else if (mode == BY_DESTINATION) history += destination;
    else history += origin + " - " + destination;
    emit searchDone(history);
}
