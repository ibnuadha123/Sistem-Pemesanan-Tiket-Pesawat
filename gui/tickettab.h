#ifndef TICKETTAB_H
#define TICKETTAB_H

#include <QWidget>

class QComboBox;
class QLabel;
class QPushButton;
class QTableWidget;

// Tab "Daftar Tiket dan Sorting" (modul Ezer).
// Menampilkan vector global `tickets` di QTableWidget dan mengurutkannya
// dengan Merge Sort sesuai kriteria yang dipilih di QComboBox.
class TicketTab : public QWidget {
    Q_OBJECT

public:
    explicit TicketTab(QWidget* parent = nullptr);

public slots:
    // Isi ulang tabel dari vector `tickets` (aman dipanggil dari tab lain).
    void refreshTable();

signals:
    // Dipancarkan setelah urutan `tickets` berubah, agar tab lain bisa menyegarkan diri.
    void ticketsChanged();

private slots:
    void onSortClicked();

private:
    QTableWidget* table;
    QComboBox* criteriaBox;
    QPushButton* sortButton;
    QLabel* statusLabel;
};

#endif
