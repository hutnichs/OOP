QT += core gui widgets

TARGET = MainApp
TEMPLATE = app

INCLUDEPATH += $$PWD/../ShapesLib

# ??????????? ??????????? ?????????????? ShapesLib.dll ? Subdirs-???????
win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../ShapesLib/release/ -lShapesLib
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../ShapesLib/debug/ -lShapesLib

# ??????????? ?????????? ShapesLib.dll ? ????? ? MainApp.exe ????? ????????
win32 {
    CONFIG(release, debug|release) {
        QMAKE_POST_LINK += $$QMAKE_COPY $$shell_path($$OUT_PWD/../ShapesLib/release/ShapesLib.dll) $$shell_path($$OUT_PWD/release/)
    } else {
        QMAKE_POST_LINK += $$QMAKE_COPY $$shell_path($$OUT_PWD/../ShapesLib/debug/ShapesLib.dll) $$shell_path($$OUT_PWD/debug/)
    }
}

HEADERS += \
    my_editor.h \
    my_table.h \
    coord_dialog.h \
    paintwidget.h \
    mainwindow.h

SOURCES += \
    main.cpp \
    my_editor.cpp \
    my_table.cpp \
    coord_dialog.cpp \
    paintwidget.cpp \
    mainwindow.cpp
