#include "headerbanner.h"

#include <QFont>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPolygonF>
#include <QSizePolicy>

namespace {

void drawCloud(QPainter& p, qreal cx, qreal cy, qreal s, int alpha) {
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(255, 255, 255, alpha));
    p.drawEllipse(QPointF(cx - 22 * s, cy + 4 * s), 16 * s, 11 * s);
    p.drawEllipse(QPointF(cx, cy - 4 * s), 20 * s, 15 * s);
    p.drawEllipse(QPointF(cx + 24 * s, cy + 3 * s), 17 * s, 12 * s);
    p.drawRoundedRect(QRectF(cx - 34 * s, cy + 2 * s, 78 * s, 14 * s), 7 * s, 7 * s);
}

void drawPlane(QPainter& p, const QPointF& pos, qreal scale, qreal angleDeg) {
    p.save();
    p.translate(pos);
    p.rotate(angleDeg);
    p.scale(scale, scale);

    p.setPen(QPen(Qt::white, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(QColor(255, 138, 31));

    // Sayap atas dan bawah.
    p.drawPolygon(QPolygonF() << QPointF(-4, -2) << QPointF(-20, -28) << QPointF(-9, -28) << QPointF(14, -2));
    p.drawPolygon(QPolygonF() << QPointF(-4, 2) << QPointF(-20, 28) << QPointF(-9, 28) << QPointF(14, 2));
    // Ekor.
    p.drawPolygon(QPolygonF() << QPointF(-26, -1) << QPointF(-34, -13) << QPointF(-27, -13) << QPointF(-16, -1));
    p.drawPolygon(QPolygonF() << QPointF(-26, 1) << QPointF(-34, 13) << QPointF(-27, 13) << QPointF(-16, 1));
    // Badan pesawat.
    p.drawEllipse(QRectF(-32, -6, 66, 12));

    p.restore();
}

} // namespace

HeaderBanner::HeaderBanner(const QString& title, const QString& subtitle, QWidget* parent)
    : QWidget(parent), titleText(title), subtitleText(subtitle) {
    setFixedHeight(100);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

QSize HeaderBanner::sizeHint() const {
    return QSize(600, 100);
}

void HeaderBanner::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const qreal w = width();
    const qreal h = height();

    // Latar gradien langit.
    QLinearGradient sky(0, 0, w, 0);
    sky.setColorAt(0.0, QColor(10, 79, 143));
    sky.setColorAt(0.55, QColor(27, 127, 204));
    sky.setColorAt(1.0, QColor(77, 184, 245));
    p.fillRect(rect(), sky);

    // Awan.
    drawCloud(p, w * 0.50, h * 0.72, 0.9, 38);
    drawCloud(p, w * 0.68, h * 0.30, 0.7, 50);
    drawCloud(p, w * 0.86, h * 0.78, 1.0, 42);

    // Jalur terbang putus-putus menuju pesawat.
    QPointF start(w * 0.42, h * 0.88);
    QPointF end(w - 90, h * 0.36);
    QPainterPath path(start);
    path.cubicTo(QPointF(w * 0.58, h * 1.05), QPointF(w * 0.74, h * 0.62), end);
    QPen dash(QColor(255, 255, 255, 170), 2.2, Qt::DashLine, Qt::RoundCap);
    p.setBrush(Qt::NoBrush);
    p.setPen(dash);
    p.drawPath(path);

    // Pesawat searah ujung jalur.
    drawPlane(p, end, 0.62, -24);

    // Judul dan keterangan.
    QFont titleFont = font();
    titleFont.setPointSize(21);
    titleFont.setBold(true);
    p.setFont(titleFont);
    p.setPen(Qt::white);
    p.drawText(QRectF(26, 14, w * 0.6, 40), Qt::AlignLeft | Qt::AlignVCenter, titleText);

    QFont subFont = font();
    subFont.setPointSize(10);
    p.setFont(subFont);
    p.setPen(QColor(255, 255, 255, 215));
    p.drawText(QRectF(28, 56, w * 0.6, 28), Qt::AlignLeft | Qt::AlignTop, subtitleText);

    // Garis aksen oranye di dasar banner.
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(255, 138, 31));
    p.drawRect(QRectF(0, h - 4, w, 4));
}
