#ifndef THEME_H
#define THEME_H

#include <QIcon>
#include <QString>

class QApplication;
class QFrame;
class QPushButton;
class QWidget;

// Tema visual aplikasi (biru langit + oranye). Semua gaya dipusatkan di sini
// supaya kode tab tetap sederhana.
namespace Theme {

enum IconKind { IconList, IconSearch, IconGraph, IconBooking, IconHistory, IconHeap };

// Pasang gaya Fusion, palet warna, dan stylesheet ke seluruh aplikasi.
void apply(QApplication& app);

// Ikon tab yang digambar dengan QPainter (tanpa file gambar).
QIcon icon(IconKind kind);

// Judul halaman + keterangan singkat di bagian atas tiap tab.
QWidget* pageHeader(const QString& title, const QString& subtitle, QWidget* parent);

// Panel putih berpinggir membulat untuk mengelompokkan kontrol.
QFrame* card(QWidget* parent);

// Format angka dengan pemisah ribuan titik, contoh: 1250000 -> "1.250.000".
QString rupiah(long long value);

// Peran tombol: "primary" (oranye) atau "danger" (merah). Tanpa peran = tombol biasa.
void setRole(QPushButton* button, const char* role);

} // namespace Theme

#endif
