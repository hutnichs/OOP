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
    true,
    { Qt::black, 3, Qt::SolidLine, Qt::transparent, Qt::NoBrush },
    { Qt::black,  5, Qt::DashLine, Qt::transparent, Qt::NoBrush }
};

const ToolConfig Line = {
    true,
    { Qt::black, 1, Qt::SolidLine, Qt::transparent, Qt::NoBrush },
    { Qt::black,  1, Qt::DashLine, Qt::transparent, Qt::NoBrush }
};

const ToolConfig Rectangle = {
    true,
    { Qt::black, 1, Qt::SolidLine, Qt::gray,       Qt::SolidPattern },
    { Qt::black,  1, Qt::DashLine, Qt::transparent, Qt::NoBrush }
};

const ToolConfig Ellipse = {
    false,
    { Qt::black, 1, Qt::SolidLine, Qt::white, Qt::SolidPattern },
    { Qt::black,  1, Qt::DashLine, Qt::transparent, Qt::NoBrush }
};

const ToolConfig OOLine = {
    true,
    {Qt::red, 1, Qt::SolidLine, Qt::white, Qt::SolidPattern},
    {Qt::black, 1, Qt::DashLine, Qt::white, Qt::SolidPattern}
};

const ToolConfig Cube = {
    false,
    {Qt::darkGreen, 1, Qt::SolidLine, Qt::white, Qt::NoBrush},
    {Qt::black, 1, Qt::DashLine, Qt::white,      Qt::NoBrush}
};
}
#endif // SHAPE_CONFIG_H
