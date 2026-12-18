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
        { Qt::red, 5, Qt::SolidLine, Qt::transparent, Qt::NoBrush },
        { Qt::blue, 8, Qt::SolidLine, Qt::transparent, Qt::NoBrush }
    };
    const ToolConfig Line = {
        false,
        { Qt::black, 2, Qt::SolidLine, Qt::transparent, Qt::NoBrush },
        { Qt::darkCyan, 1, Qt::DashLine, Qt::transparent, Qt::NoBrush }
    };
    const ToolConfig Rectangle = {
        false,
        { Qt::darkGreen, 2, Qt::SolidLine, QColor(255, 255, 255, 255), Qt::SolidPattern },
        { Qt::darkGreen, 1, Qt::DashLine, Qt::transparent, Qt::NoBrush }
    };
    const ToolConfig Ellipse = {
        true,
        { Qt::darkMagenta, 2, Qt::SolidLine, QColor(255, 255, 255, 255), Qt::SolidPattern },
        { Qt::darkMagenta, 1, Qt::DashLine, Qt::transparent, Qt::NoBrush }
    };
    const ToolConfig OOLine = {
        false,
        { Qt::darkBlue, 2, Qt::SolidLine, QColor(255, 255, 255, 255), Qt::SolidPattern },
        { Qt::darkBlue, 1, Qt::DashLine, Qt::transparent, Qt::NoBrush }
    };
    const ToolConfig Paralelepiped = {
        false,
        { Qt::darkRed, 2, Qt::SolidLine, Qt::transparent, Qt::NoBrush },
        { Qt::darkRed, 1, Qt::DashLine, Qt::transparent, Qt::NoBrush }
    };
}

#endif // SHAPE_CONFIG_H
