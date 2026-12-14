cmake_minimum_required(VERSION 3.16)

project(SistemPemesananTiket LANGUAGES CXX)

# Logika modul (ticket, search, validation, booking, queue, heap, graph) tanpa Qt, C++11.
add_library(tiket_core STATIC
    src/ticket.cpp
    src/search.cpp
    src/validation.cpp
    src/booking.cpp
    src/bookingqueue.cpp
    src/ticketheap.cpp
    src/graph.cpp
)
target_include_directories(tiket_core PUBLIC src)
set_target_properties(tiket_core PROPERTIES CXX_STANDARD 11 CXX_STANDARD_REQUIRED ON)

# Versi konsol lama (src/main.cpp) tetap bisa dibuild selama transisi.
add_executable(tiket_konsol src/main.cpp)
target_link_libraries(tiket_konsol PRIVATE tiket_core)
set_target_properties(tiket_konsol PROPERTIES CXX_STANDARD 11 CXX_STANDARD_REQUIRED ON)

# Versi GUI (Qt Widgets). Mendukung Qt 5 maupun Qt 6.
find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets)
if(QT_FOUND)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTOUIC ON)

    add_executable(tiket_gui WIN32
        gui/main.cpp
        gui/mainwindow.h
        gui/mainwindow.cpp
        gui/graphtab.h
        gui/graphtab.cpp
        gui/stacktab.h
        gui/stacktab.cpp
        gui/searchtab.h
        gui/searchtab.cpp
        gui/bookingtab.h
        gui/bookingtab.cpp
        gui/heaptab.h
        gui/heaptab.cpp
        gui/tickettab.h
        gui/tickettab.cpp
        gui/theme.h
        gui/theme.cpp
        gui/headerbanner.h
        gui/headerbanner.cpp
    )
    target_link_libraries(tiket_gui PRIVATE tiket_core Qt${QT_VERSION_MAJOR}::Widgets)

    # Header Qt 6 membutuhkan C++17; Qt 5 cukup C++11.
    if(QT_VERSION_MAJOR GREATER_EQUAL 6)
        set_target_properties(tiket_gui PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
    else()
        set_target_properties(tiket_gui PROPERTIES CXX_STANDARD 11 CXX_STANDARD_REQUIRED ON)
    endif()
else()
    message(WARNING "Qt Widgets tidak ditemukan: hanya target tiket_konsol yang dibuild.")
endif()
