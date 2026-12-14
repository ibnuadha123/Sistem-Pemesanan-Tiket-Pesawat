#include "graphtab.h"
#include "../src/graph.h"
#include "theme.h"

#include <QBrush>
#include <QColor>
#include <QComboBox>
#include <QFont>
#include <QFrame>
#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsView>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPen>
#include <QPolygonF>
#include <QPushButton>
#include <QStringList>
#include <QVBoxLayout>

#include <cmath>
#include <map>
#include <set>

static QString toQString(const std::string& text) {
    return QString::fromStdString(text);
}

GraphTab::GraphTab(QWidget* parent)
    : QWidget(parent),
      originBox(new QComboBox(this)),
      destinationBox(new QComboBox(this)),
      searchButton(new QPushButton("Cari Rute", this)),
      refreshButton(new QPushButton("Muat Ulang Data", this)),
      resultList(new QListWidget(this)),
      totalLabel(new QLabel(this)),
      view(new QGraphicsView(this)),
      scene(new QGraphicsScene(this)) {
    // Baris input: kota asal, kota tujuan, tombol.
    Theme::setRole(searchButton, "primary");

    QFrame* inputCard = Theme::card(this);
    QHBoxLayout* inputLayout = new QHBoxLayout(inputCard);
    inputLayout->setContentsMargins(14, 12, 14, 12);
    inputLayout->setSpacing(10);
    inputLayout->addWidget(new QLabel("Kota asal:", this));
    inputLayout->addWidget(originBox, 1);
    inputLayout->addWidget(new QLabel("Kota tujuan:", this));
    inputLayout->addWidget(destinationBox, 1);
    inputLayout->addWidget(searchButton);
    inputLayout->addWidget(refreshButton);

    // Panel kiri: hasil rute. Panel kanan: gambar graph.
    QFrame* resultCard = Theme::card(this);
    QVBoxLayout* resultLayout = new QVBoxLayout(resultCard);
    resultLayout->setContentsMargins(16, 14, 16, 16);
    resultLayout->setSpacing(10);
    QLabel* resultTitle = new QLabel("Rute dengan biaya minimum", resultCard);
    resultTitle->setObjectName("cardTitle");
    resultLayout->addWidget(resultTitle);
    resultLayout->addWidget(resultList, 1);
    totalLabel->setWordWrap(true);
    QFont totalFont = totalLabel->font();
    totalFont.setBold(true);
    totalLabel->setFont(totalFont);
    resultLayout->addWidget(totalLabel);

    view->setScene(scene);
    view->setRenderHint(QPainter::Antialiasing);
    // Latar putih tetap agar gambar graph sama di tema terang maupun gelap.
    view->setBackgroundBrush(Qt::white);

    QHBoxLayout* contentLayout = new QHBoxLayout;
    contentLayout->addWidget(resultCard, 1);
    contentLayout->setSpacing(14);
    contentLayout->addWidget(view, 2);

    QLabel* note = new QLabel(
        "Catatan: data kota dan biaya adalah simulasi, bukan harga aktual. "
        "Rute bersifat berarah sesuai tiket (asal -> tujuan).", this);
    note->setWordWrap(true);
    note->setObjectName("muted");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(18, 16, 18, 14);
    mainLayout->setSpacing(12);
    mainLayout->addWidget(Theme::pageHeader("Graph: Rute Termurah",
        "Kota sebagai simpul dan tiket sebagai sisi berbobot harga. Rute dihitung dengan algoritma Dijkstra.", this));
    mainLayout->addWidget(inputCard);
    mainLayout->addLayout(contentLayout, 1);
    mainLayout->addWidget(note);

    connect(searchButton, SIGNAL(clicked()), this, SLOT(findRoute()));
    connect(refreshButton, SIGNAL(clicked()), this, SLOT(reloadCities()));

    reloadCities();
}

void GraphTab::fitGraph() {
    if (scene->items().isEmpty()) return;
    view->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}

void GraphTab::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    fitGraph();
}

void GraphTab::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    fitGraph();
}

void GraphTab::reloadCities() {
    std::vector<std::string> cities = getCityList();

    originBox->clear();
    destinationBox->clear();
    for (size_t i = 0; i < cities.size(); i++) {
        originBox->addItem(toQString(cities[i]));
        destinationBox->addItem(toQString(cities[i]));
    }

    if (destinationBox->count() > 1) {
        destinationBox->setCurrentIndex(1);
    }

    bool hasCities = !cities.empty();
    searchButton->setEnabled(hasCities);
    resultList->clear();
    totalLabel->clear();

    if (!hasCities) {
        showMessage("Belum ada data tiket untuk membentuk Graph.");
    }

    drawGraph(std::vector<std::string>());
}

void GraphTab::findRoute() {
    std::string from = originBox->currentText().toStdString();
    std::string to = destinationBox->currentText().toStdString();

    std::vector<std::string> path;
    long long totalCost = 0;
    std::string errorMessage;

    resultList->clear();
    totalLabel->clear();

    if (!shortestPath(from, to, path, totalCost, &errorMessage)) {
        showMessage(toQString(errorMessage));
        drawGraph(std::vector<std::string>());
        return;
    }

    // Urutan kota yang dilalui beserta biaya tiap perjalanan.
    for (size_t i = 0; i + 1 < path.size(); i++) {
        long long cost = getDirectCost(path[i], path[i + 1]);
        resultList->addItem(QString("%1. %2 -> %3 : %4")
                                .arg(static_cast<int>(i + 1))
                                .arg(toQString(path[i]))
                                .arg(toQString(path[i + 1]))
                                .arg(toQString(formatRupiah(cost))));
    }

    QStringList names;
    for (size_t i = 0; i < path.size(); i++) {
        names << toQString(path[i]);
    }

    totalLabel->setStyleSheet("");
    totalLabel->setText(QString("Rute: %1\nTotal biaya minimum: %2")
                            .arg(names.join(" -> "))
                            .arg(toQString(formatRupiah(totalCost))));

    drawGraph(path);
}

void GraphTab::showMessage(const QString& message) {
    totalLabel->setStyleSheet("color: #e53935;");
    totalLabel->setText(message);
}

void GraphTab::drawGraph(const std::vector<std::string>& highlightPath) {
    scene->clear();

    std::vector<std::string> cities = getCityList();
    std::vector<GraphEdge> edges = getGraphEdges();
    if (cities.empty()) {
        return;
    }

    // Kota disusun melingkar.
    const double layoutRadius = 220.0;
    const double nodeRadius = 32.0;
    const double pi = 3.14159265358979323846;
    std::map<std::string, QPointF> position;
    for (size_t i = 0; i < cities.size(); i++) {
        double angle = 2.0 * pi * i / cities.size() - pi / 2.0;
        position[cities[i]] = QPointF(layoutRadius * std::cos(angle),
                                      layoutRadius * std::sin(angle));
    }

    // Sisi dan simpul yang termasuk jalur terpendek.
    std::set<std::string> pathNodes(highlightPath.begin(), highlightPath.end());
    std::set<std::pair<std::string, std::string> > pathEdges;
    for (size_t i = 0; i + 1 < highlightPath.size(); i++) {
        pathEdges.insert(std::make_pair(highlightPath[i], highlightPath[i + 1]));
    }

    std::set<std::pair<std::string, std::string> > allEdges;
    for (size_t i = 0; i < edges.size(); i++) {
        allEdges.insert(std::make_pair(edges[i].from, edges[i].to));
    }

    const QColor normalColor(150, 150, 150);
    const QColor highlightColor(255, 138, 31);

    // Gambar sisi berarah (garis + panah + harga).
    for (size_t i = 0; i < edges.size(); i++) {
        QPointF p1 = position[edges[i].from];
        QPointF p2 = position[edges[i].to];

        double dx = p2.x() - p1.x();
        double dy = p2.y() - p1.y();
        double length = std::sqrt(dx * dx + dy * dy);
        if (length < 1.0) {
            continue;
        }

        QPointF dir(dx / length, dy / length);
        QPointF normal(-dir.y(), dir.x());

        // Jika ada rute bolak-balik, garis digeser agar tidak bertumpuk.
        bool hasReverse = allEdges.count(std::make_pair(edges[i].to, edges[i].from)) > 0;
        QPointF shift = hasReverse ? normal * 6.0 : QPointF(0, 0);

        QPointF start = p1 + dir * nodeRadius + shift;
        QPointF end = p2 - dir * nodeRadius + shift;

        bool highlighted = pathEdges.count(std::make_pair(edges[i].from, edges[i].to)) > 0;
        QColor color = highlighted ? highlightColor : normalColor;
        QPen pen(color, highlighted ? 3.0 : 1.5);

        QGraphicsLineItem* line = scene->addLine(QLineF(start, end), pen);
        line->setZValue(highlighted ? 2 : 0);

        QPolygonF arrow;
        arrow << end
              << end - dir * 12.0 + normal * 6.0
              << end - dir * 12.0 - normal * 6.0;
        QGraphicsPolygonItem* head = scene->addPolygon(arrow, pen, QBrush(color));
        head->setZValue(highlighted ? 2 : 0);

        QGraphicsSimpleTextItem* label =
            scene->addSimpleText(toQString(formatRupiah(edges[i].cost)));
        QFont labelFont = label->font();
        labelFont.setPointSize(7);
        labelFont.setBold(highlighted);
        label->setFont(labelFont);
        label->setBrush(highlighted ? highlightColor : QColor(90, 90, 90));

        // Label diletakkan di sepertiga garis dari kota asal (bukan di tengah)
        // agar tidak bertumpuk di pusat lingkaran, dengan latar putih.
        QPointF anchor = start + (end - start) * 0.33 + normal * (hasReverse ? 10.0 : 0.0);
        QRectF box = label->boundingRect();
        label->setPos(anchor - QPointF(box.width() / 2.0, box.height() / 2.0));
        label->setZValue(highlighted ? 7 : 3);

        QGraphicsRectItem* background = scene->addRect(
            box.translated(label->pos()).adjusted(-2, -1, 2, 1),
            QPen(highlighted ? highlightColor : QColor(200, 200, 200), 0.5),
            QBrush(QColor(255, 255, 255, 230)));
        background->setZValue(highlighted ? 6 : 2.5);
    }

    // Gambar simpul kota.
    for (size_t i = 0; i < cities.size(); i++) {
        QPointF center = position[cities[i]];
        bool highlighted = pathNodes.count(cities[i]) > 0;

        QGraphicsEllipseItem* node = scene->addEllipse(
            center.x() - nodeRadius, center.y() - nodeRadius,
            nodeRadius * 2.0, nodeRadius * 2.0,
            QPen(highlighted ? highlightColor : QColor(27, 127, 204), 2.0),
            QBrush(highlighted ? QColor(255, 232, 207) : QColor(220, 236, 250)));
        node->setZValue(4);

        QGraphicsSimpleTextItem* name = scene->addSimpleText(toQString(cities[i]));
        QFont nameFont = name->font();
        nameFont.setPointSize(7);
        nameFont.setBold(highlighted);
        name->setFont(nameFont);
        QRectF box = name->boundingRect();
        name->setPos(center - QPointF(box.width() / 2.0, box.height() / 2.0));
        name->setZValue(5);
    }

    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
    fitGraph();
}
