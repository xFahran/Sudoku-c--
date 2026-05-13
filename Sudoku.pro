QT       += widgets
CONFIG   += c++17
TEMPLATE = app
TARGET   = Sudoku
QMAKE_CXXFLAGS_WARN_ON += -Wno-conversion -Wno-sign-conversion

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h \
    qt_silenced_includes.h

FORMS += \
    form.ui \
    mainwindow.ui

QMAKE_CXXFLAGS += -Wall -Wextra -Wpedantic -Wshadow
