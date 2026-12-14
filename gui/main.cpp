#include <QApplication>
#include "mainwindow.h"
#include "theme.h"
#include "../src/ticket.h"

// Entry point versi GUI (Qt). Versi konsol tetap ada di src/main.cpp.
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    Theme::apply(app);

    initTickets();

    MainWindow window;
    window.show();

    return app.exec();
}
