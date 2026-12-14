# Project qmake (alternatif CMakeLists.txt) untuk Qt Creator.
QT += core gui widgets

TARGET = tiket_gui
TEMPLATE = app

# Qt 6 membutuhkan C++17; Qt 5 cukup C++11.
greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG += c++17
} else {
    CONFIG += c++11
}

INCLUDEPATH += src gui

# Semua src/*.cpp kecuali src/main.cpp (entry point konsol lama).
SOURCES += \
    gui/main.cpp \
    gui/mainwindow.cpp \
    gui/graphtab.cpp \
    gui/stacktab.cpp \
    gui/searchtab.cpp \
    gui/bookingtab.cpp \
    gui/heaptab.cpp \
    src/ticket.cpp \
    src/search.cpp \
    src/validation.cpp \
    src/booking.cpp \
    src/bookingqueue.cpp \
    src/ticketheap.cpp \
    gui/tickettab.cpp \
    gui/theme.cpp \
    gui/headerbanner.cpp \
    src/graph.cpp

HEADERS += \
    gui/mainwindow.h \
    gui/graphtab.h \
    gui/stacktab.h \
    gui/searchtab.h \
    gui/bookingtab.h \
    gui/heaptab.h \
    src/ticket.h \
    src/search.h \
    src/validation.h \
    src/booking.h \
    src/bookingqueue.h \
    src/ticketheap.h \
    gui/tickettab.h \
    gui/theme.h \
    gui/headerbanner.h \
    src/graph.h
