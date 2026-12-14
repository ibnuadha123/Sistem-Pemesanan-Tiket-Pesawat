#ifndef HEADERBANNER_H
#define HEADERBANNER_H

#include <QString>
#include <QWidget>

// Banner di bagian atas jendela: gradien langit, awan, jalur terbang, dan pesawat.
// Digambar dengan QPainter sehingga tidak membutuhkan file gambar.
class HeaderBanner : public QWidget {
public:
    HeaderBanner(const QString& title, const QString& subtitle, QWidget* parent = nullptr);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QString titleText;
    QString subtitleText;
};

#endif
