#ifndef STACKTAB_H
#define STACKTAB_H

#include <QWidget>
#include <QString>
#include "stack.h"

class QListWidget;
class QPushButton;
class QLineEdit;
class QLabel;

class StackTab : public QWidget {
    Q_OBJECT

public:
    explicit StackTab(QWidget *parent = nullptr);

    // Dipanggil dari tab lain (Searching / Pemesanan) untuk mencatat riwayat.
    void pushHistory(const QString &item);

signals:
    // Dikirim saat user menekan Undo, berisi item yang dibatalkan.
    void undone(const QString &item);

private slots:
    void onAdd();
    void onUndo();
    void onClear();

private:
    void refresh();

    Stack<QString> history;
    QLineEdit *inputEdit;
    QPushButton *addButton;
    QPushButton *undoButton;
    QPushButton *clearButton;
    QListWidget *listWidget;
    QLabel *infoLabel;
};

#endif