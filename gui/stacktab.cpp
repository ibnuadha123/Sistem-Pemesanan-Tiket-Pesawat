#include "stacktab.h"
#include "theme.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QMessageBox>

StackTab::StackTab(QWidget *parent) : QWidget(parent) {
    inputEdit = new QLineEdit(this);
    inputEdit->setPlaceholderText("Contoh: Medan - Jakarta");
    addButton = new QPushButton("Tambah", this);
    undoButton = new QPushButton("Undo", this);
    clearButton = new QPushButton("Hapus Semua", this);

    listWidget = new QListWidget(this);
    infoLabel = new QLabel(this);

    Theme::setRole(addButton, "primary");
    Theme::setRole(clearButton, "danger");
    infoLabel->setObjectName("status");

    QFrame *topCard = Theme::card(this);
    QHBoxLayout *topLayout = new QHBoxLayout(topCard);
    topLayout->setContentsMargins(14, 12, 14, 12);
    topLayout->setSpacing(10);
    topLayout->addWidget(new QLabel("Riwayat:", this));
    topLayout->addWidget(inputEdit, 1);
    topLayout->addWidget(addButton);
    topLayout->addWidget(undoButton);
    topLayout->addWidget(clearButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(18, 16, 18, 14);
    mainLayout->setSpacing(12);
    mainLayout->addWidget(Theme::pageHeader("Riwayat (Stack)",
        "Riwayat pencarian disimpan dalam Stack: yang terakhir masuk berada paling atas dan bisa di-Undo.", this));
    mainLayout->addWidget(topCard);
    mainLayout->addWidget(listWidget, 1);
    mainLayout->addWidget(infoLabel);

    connect(addButton, &QPushButton::clicked, this, &StackTab::onAdd);
    connect(inputEdit, &QLineEdit::returnPressed, this, &StackTab::onAdd);
    connect(undoButton, &QPushButton::clicked, this, &StackTab::onUndo);
    connect(clearButton, &QPushButton::clicked, this, &StackTab::onClear);

    refresh();
}

void StackTab::pushHistory(const QString &item) {
    history.push(item);
    refresh();
}

void StackTab::onAdd() {
    QString text = inputEdit->text().trimmed();
    if (text.isEmpty()) {
        QMessageBox::warning(this, "Input tidak valid", "Teks riwayat tidak boleh kosong.");
        return;
    }
    pushHistory(text);
    inputEdit->clear();
}

void StackTab::onUndo() {
    if (history.isEmpty()) {
        QMessageBox::information(this, "Undo", "Riwayat kosong, tidak ada yang bisa di-undo.");
        return;
    }
    QString item = history.pop();
    refresh();
    emit undone(item);
}

void StackTab::onClear() {
    history.clear();
    refresh();
}

void StackTab::refresh() {
    listWidget->clear();

    std::vector<QString> items = history.toVector(); // paling baru di atas
    for (size_t i = 0; i < items.size(); i++) {
        listWidget->addItem(items[i]);
    }

    undoButton->setEnabled(!history.isEmpty());
    clearButton->setEnabled(!history.isEmpty());
    infoLabel->setText(QString("Jumlah riwayat: %1 (LIFO: yang terakhir masuk, yang pertama di-undo)")
                           .arg(history.size()));
}