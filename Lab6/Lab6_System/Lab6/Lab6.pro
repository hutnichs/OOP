QT       += core gui widgets
TARGET = Lab6
TEMPLATE = app

LIBS += -luser32

INCLUDEPATH += ../common

DESTDIR = $$PWD/../bin

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    ../common/common.h \
    mainwindow.h \
    paramdialog.h

