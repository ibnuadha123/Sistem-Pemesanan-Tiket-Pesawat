#ifndef SEARCHTAB_H
#define SEARCHTAB_H

#include <QWidget>

class QComboBox;
class QLabel;
class QLineEdit;
class QTableWidget;

class SearchTab : public QWidget {
    Q_OBJECT

public:
    explicit SearchTab(QWidget* parent = nullptr);

signals:
    // Bisa disambungkan ke tab Riwayat (Stack) saat integrasi.
    void searchDone(const QString& text);

private slots:
    void onSearch();
    void onModeChanged(int index);

private:
    QComboBox* modeBox;
    QComboBox* methodBox;
    QLineEdit* originEdit;
    QLineEdit* destinationEdit;
    QTableWidget* table;
    QLabel* infoLabel;
};

#endif
