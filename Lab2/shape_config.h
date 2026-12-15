#ifndef SHAPE_CONFIG_H
#define SHAPE_CONFIG_H

#include <QColor>
#include <Qt>

struct ShapeStyle {
    QColor penColor;
    int penWidth;
    Qt::PenStyle penStyle;
    QColor brushColor;
    Qt::BrushStyle brushStyle;
};

struct ToolConfig {
    bool inputFromCenter;
    ShapeStyle normalStyle;
    ShapeStyle rubberStyle;
};

namespace ShapeConfig {

const ToolConfig Point = {
    false,
    { Qt::black, 3, Qt::SolidLine, Qt::transparent, Qt::NoBrush },
    { Qt::blue,  5, Qt::SolidLine, Qt::transparent, Qt::NoBrush }
};

const ToolConfig Line = {
    true,
    { Qt::black, 1, Qt::SolidLine, Qt::transparent, Qt::NoBrush },
    { Qt::blue,  1, Qt::SolidLine, Qt::transparent, Qt::NoBrush }
};

const ToolConfig Rectangle = {
    false,
    { Qt::black, 1, Qt::SolidLine, Qt::white,       Qt::SolidPattern },
    { Qt::blue,  1, Qt::SolidLine, Qt::transparent, Qt::NoBrush }
};

const ToolConfig Ellipse = {
    true,
    { Qt::black, 1, Qt::SolidLine, Qt::transparent, Qt::NoBrush },
    { Qt::blue,  1, Qt::SolidLine, Qt::transparent, Qt::NoBrush }
};
}

#endif // SHAPE_CONFIG_H
