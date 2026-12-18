QT -= widgets
QT += core gui

TARGET = ShapesLib
TEMPLATE = lib
DEFINES += SHAPESLIB_LIBRARY

HEADERS += \
    ShapesLib_global.h \
    shapetypes.h \
    shape_config.h \
    shape.h \
    supershape.h \
    shapes.h \
    editor.h \
    shape_editor.h \
    editors.h

SOURCES += \
    editors.cpp \
    shapes.cpp \
    shape_editor.cpp
