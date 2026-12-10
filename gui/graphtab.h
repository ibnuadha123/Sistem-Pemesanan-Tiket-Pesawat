#ifndef GRAPHTAB_H
#define GRAPHTAB_H

#include <QWidget>
#include <string>
#include <vector>

class QComboBox;
class QPushButton;
class QListWidget;
class QLabel;
class QGraphicsView;
class QGraphicsScene;

// Tab Graph: mencari rute biaya minimum (Dijkstra) dan menggambar graph rute.
class GraphTab : public QWidget {
    Q_OBJECT

public:
    explicit GraphTab(QWidget* parent = nullptr);

public slots:
    // Memuat ulang daftar kota dan gambar graph dari data tiket terbaru.
    void reloadCities();

private slots:
    void findRoute();

private:
    // Menggambar seluruh kota dan rute; jalur pada highlightPath disorot.
    void drawGraph(const std::vector<std::string>& highlightPath);
    void showMessage(const QString& message);

    QComboBox* originBox;
    QComboBox* destinationBox;
    QPushButton* searchButton;
    QPushButton* refreshButton;
    QListWidget* resultList;
    QLabel* totalLabel;
    QGraphicsView* view;
    QGraphicsScene* scene;
};

#endif
