#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QTabWidget;
class QWidget;
class QString;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

    // Menambahkan tab fitur baru (dipakai saat integrasi modul anggota lain).
    void addFeatureTab(QWidget* tab, const QString& title);

private:
    QTabWidget* tabs;
};

#endif
