#include "theme.h"

#include <QApplication>
#include <QBrush>
#include <QDir>
#include <QLocale>
#include <QPolygonF>
#include <QFrame>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPalette>
#include <QPen>
#include <QPixmap>
#include <QPushButton>
#include <QStyle>
#include <QStyleFactory>
#include <QVBoxLayout>

namespace {

const QColor kBlue(27, 127, 204);     // biru langit utama
const QColor kOrange(255, 138, 31);   // aksen oranye

const char* kStyleSheet = R"QSS(
QWidget {
    color: #12304D;
    font-size: 10pt;
    font-family: "Segoe UI", "Noto Sans", "Helvetica Neue", Arial, sans-serif;
}
QMainWindow, QWidget#pageRoot { background: #EEF5FB; }
QStatusBar { background: #FFFFFF; color: #4B6A88; border-top: 1px solid #D6E6F3; }

QTabWidget::pane { border: none; background: transparent; top: 0px; }
QTabBar { background: transparent; }
QTabBar::tab {
    background: transparent; color: #4B6A88; font-weight: 600;
    padding: 10px 16px; margin-right: 2px;
    border-bottom: 3px solid transparent;
    border-top-left-radius: 8px; border-top-right-radius: 8px;
}
QTabBar::tab:hover { color: #0B5FA5; background: #DCEBF8; }
QTabBar::tab:selected { color: #0B5FA5; background: #FFFFFF; border-bottom: 3px solid #FF8A1F; }

QFrame#card { background: #FFFFFF; border: 1px solid #D6E6F3; border-radius: 12px; }
QLabel#pageTitle { font-size: 16pt; font-weight: 700; color: #0A2A4A; }
QLabel#pageSubtitle { color: #5B7791; }
QLabel#cardTitle { font-weight: 700; color: #0B5FA5; }
QLabel#status { color: #0B5FA5; font-weight: 600; }
QLabel#muted { color: #6B849B; }

QPushButton {
    background: #FFFFFF; color: #0B5FA5; font-weight: 600;
    border: 1px solid #9CC9EC; border-radius: 8px;
    padding: 6px 16px; min-height: 22px;
}
QPushButton:hover { background: #E8F3FC; }
QPushButton:pressed { background: #D3E8F8; }
QPushButton:disabled { color: #9AAFC2; background: #F4F8FB; border-color: #D5E2EC; }
QPushButton[role="primary"] { background: #FF8A1F; color: #FFFFFF; border: 1px solid #F07800; }
QPushButton[role="primary"]:hover { background: #FF9A3D; }
QPushButton[role="primary"]:pressed { background: #E57A12; }
QPushButton[role="primary"]:disabled { background: #F6CFA5; border-color: #F0C090; color: #FFFFFF; }
QPushButton[role="danger"] { color: #C62828; border: 1px solid #EDB3B3; }
QPushButton[role="danger"]:hover { background: #FDECEC; }

QLineEdit, QComboBox, QSpinBox {
    background: #FFFFFF; border: 1px solid #B9D5EA; border-radius: 8px;
    padding: 4px 10px; min-height: 22px;
    selection-background-color: #1B7FCC; selection-color: #FFFFFF;
}
QLineEdit:focus, QComboBox:focus, QSpinBox:focus { border: 1px solid #1B7FCC; }
QLineEdit:disabled, QComboBox:disabled, QSpinBox:disabled { background: #EEF3F7; color: #9AAFC2; }
QComboBox QAbstractItemView {
    background: #FFFFFF; border: 1px solid #B9D5EA; outline: 0;
    selection-background-color: #D3E8F8; selection-color: #0A2A4A;
}

QTableWidget, QListWidget, QTextEdit {
    background: #FFFFFF; alternate-background-color: #F3F9FE;
    border: 1px solid #CFE2F1; border-radius: 10px; gridline-color: #E3EEF7;
    selection-background-color: #CFE6F8; selection-color: #0A2A4A;
}
QTableWidget::item { padding: 4px; }
QListWidget::item { padding: 6px 8px; }
QHeaderView::section {
    background: #0B5FA5; color: #FFFFFF; font-weight: 600;
    padding: 8px; border: none; border-right: 1px solid #2F7FBF;
}
QHeaderView::section:first { border-top-left-radius: 9px; }
QHeaderView::section:last { border-top-right-radius: 9px; border-right: none; }
QTableCornerButton::section { background: #0B5FA5; border: none; }
QGraphicsView { border: 1px solid #CFE2F1; border-radius: 10px; }

QScrollBar:vertical { background: transparent; width: 11px; margin: 2px; }
QScrollBar::handle:vertical { background: #B9D5EA; border-radius: 4px; min-height: 28px; }
QScrollBar::handle:vertical:hover { background: #8FBFE4; }
QScrollBar:horizontal { background: transparent; height: 11px; margin: 2px; }
QScrollBar::handle:horizontal { background: #B9D5EA; border-radius: 4px; min-width: 28px; }
QScrollBar::handle:horizontal:hover { background: #8FBFE4; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0px; height: 0px; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }

QComboBox::drop-down { subcontrol-origin: padding; subcontrol-position: center right; width: 26px; border: none; }
QComboBox::down-arrow { image: url("%DOWN%"); width: 12px; height: 8px; }
QSpinBox::up-button { subcontrol-origin: border; subcontrol-position: top right; width: 24px; border: none; background: transparent; }
QSpinBox::down-button { subcontrol-origin: border; subcontrol-position: bottom right; width: 24px; border: none; background: transparent; }
QSpinBox::up-button:hover, QSpinBox::down-button:hover { background: #E8F3FC; border-radius: 6px; }
QSpinBox::up-arrow { image: url("%UP%"); width: 10px; height: 7px; }
QSpinBox::down-arrow { image: url("%DOWN%"); width: 10px; height: 7px; }

QToolTip { background: #0A2A4A; color: #FFFFFF; border: none; padding: 4px 8px; }
)QSS";

// Panah kecil untuk combo box dan spin box. Stylesheet hanya bisa memakai gambar
// dari file, jadi panahnya digambar lalu disimpan di folder sementara.
QString writeArrow(bool up) {
    QPixmap pm(24, 16);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(kBlue);
    QPolygonF tri;
    if (up) {
        tri << QPointF(3, 12) << QPointF(21, 12) << QPointF(12, 3);
    } else {
        tri << QPointF(3, 4) << QPointF(21, 4) << QPointF(12, 13);
    }
    p.drawPolygon(tri);
    p.end();

    const QString path = QDir::tempPath() + (up ? "/tiket_ui_arrow_up.png" : "/tiket_ui_arrow_down.png");
    pm.save(path, "PNG");
    return path;
}

} // namespace

namespace Theme {

QString rupiah(long long value) {
    QLocale indo(QLocale::Indonesian, QLocale::Indonesia);
    return indo.toString(value);
}

void apply(QApplication& app) {
    // Fusion + palet eksplisit: tampilan sama di Windows/Linux/macOS dan tidak
    // ikut mode gelap sistem (stylesheet dirancang untuk tema terang).
    app.setStyle(QStyleFactory::create("Fusion"));

    QPalette pal;
    pal.setColor(QPalette::Window, QColor("#EEF5FB"));
    pal.setColor(QPalette::WindowText, QColor("#12304D"));
    pal.setColor(QPalette::Base, QColor("#FFFFFF"));
    pal.setColor(QPalette::AlternateBase, QColor("#F3F9FE"));
    pal.setColor(QPalette::Text, QColor("#12304D"));
    pal.setColor(QPalette::Button, QColor("#FFFFFF"));
    pal.setColor(QPalette::ButtonText, QColor("#12304D"));
    pal.setColor(QPalette::Highlight, kBlue);
    pal.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));
    pal.setColor(QPalette::ToolTipBase, QColor("#0A2A4A"));
    pal.setColor(QPalette::ToolTipText, QColor("#FFFFFF"));
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
    pal.setColor(QPalette::PlaceholderText, QColor("#8AA3B8"));
#endif
    pal.setColor(QPalette::Disabled, QPalette::Text, QColor("#9AAFC2"));
    pal.setColor(QPalette::Disabled, QPalette::ButtonText, QColor("#9AAFC2"));
    app.setPalette(pal);

    QString css = QString::fromUtf8(kStyleSheet);
    css.replace("%DOWN%", writeArrow(false));
    css.replace("%UP%", writeArrow(true));
    app.setStyleSheet(css);
}

QIcon icon(IconKind kind) {
    const int S = 64;
    QPixmap pm(S, S);
    pm.fill(Qt::transparent);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    QPen blue(kBlue, 5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    QPen orange(kOrange, 5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(blue);
    p.setBrush(Qt::NoBrush);

    switch (kind) {
    case IconList:
        p.drawRoundedRect(QRectF(8, 8, 48, 48), 9, 9);
        p.drawLine(QPointF(18, 24), QPointF(46, 24));
        p.drawLine(QPointF(18, 34), QPointF(46, 34));
        p.setPen(orange);
        p.drawLine(QPointF(18, 44), QPointF(34, 44));
        break;
    case IconSearch:
        p.drawEllipse(QPointF(28, 28), 17, 17);
        p.setPen(QPen(kOrange, 7, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(41, 41), QPointF(55, 55));
        break;
    case IconGraph:
        p.drawLine(QPointF(14, 46), QPointF(32, 14));
        p.drawLine(QPointF(32, 14), QPointF(52, 40));
        p.drawLine(QPointF(14, 46), QPointF(52, 40));
        p.setBrush(kOrange);
        p.setPen(QPen(Qt::white, 3));
        p.drawEllipse(QPointF(14, 46), 8, 8);
        p.drawEllipse(QPointF(32, 14), 8, 8);
        p.drawEllipse(QPointF(52, 40), 8, 8);
        break;
    case IconBooking: {
        QPainterPath ticket;
        ticket.addRoundedRect(QRectF(5, 14, 54, 36), 7, 7);
        QPainterPath notch;
        notch.addEllipse(QPointF(5, 32), 7, 7);
        notch.addEllipse(QPointF(59, 32), 7, 7);
        p.drawPath(ticket.subtracted(notch));
        QPen dashed(kOrange, 4, Qt::DashLine, Qt::RoundCap);
        p.setPen(dashed);
        p.drawLine(QPointF(40, 20), QPointF(40, 44));
        p.setPen(blue);
        p.drawLine(QPointF(14, 28), QPointF(30, 28));
        p.drawLine(QPointF(14, 38), QPointF(26, 38));
        break;
    }
    case IconHistory:
        p.drawEllipse(QPointF(32, 32), 23, 23);
        p.setPen(orange);
        p.drawLine(QPointF(32, 32), QPointF(32, 17));
        p.drawLine(QPointF(32, 32), QPointF(43, 39));
        break;
    case IconHeap:
        p.setPen(Qt::NoPen);
        p.setBrush(kOrange);
        p.drawRoundedRect(QRectF(22, 8, 20, 13), 4, 4);
        p.setBrush(kBlue);
        p.drawRoundedRect(QRectF(13, 25, 38, 13), 4, 4);
        p.drawRoundedRect(QRectF(4, 42, 56, 13), 4, 4);
        break;
    }
    p.end();
    return QIcon(pm);
}

QWidget* pageHeader(const QString& title, const QString& subtitle, QWidget* parent) {
    QWidget* box = new QWidget(parent);
    QVBoxLayout* lay = new QVBoxLayout(box);
    lay->setContentsMargins(2, 0, 2, 0);
    lay->setSpacing(2);

    QLabel* t = new QLabel(title, box);
    t->setObjectName("pageTitle");
    QLabel* s = new QLabel(subtitle, box);
    s->setObjectName("pageSubtitle");
    s->setWordWrap(true);

    lay->addWidget(t);
    lay->addWidget(s);
    return box;
}

QFrame* card(QWidget* parent) {
    QFrame* f = new QFrame(parent);
    f->setObjectName("card");
    return f;
}

void setRole(QPushButton* button, const char* role) {
    button->setProperty("role", role);
    button->style()->unpolish(button);
    button->style()->polish(button);
}

} // namespace Theme
