#ifndef SHAPETYPES_H
#define SHAPETYPES_H

#include <QMetaType>

enum class ShapeType {
    None,
    Point,
    Line,
    Rectangle,
    Ellipse,
    OOLine,
    Paralelepiped
};

Q_DECLARE_METATYPE(ShapeType)

#endif // SHAPETYPES_H
