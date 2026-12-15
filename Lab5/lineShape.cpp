#include "lineShape.h"

void LineShape::Show(QPainter *painter) {
    painter->drawLine(xs1, ys1, xs2, ys2);
}

QString LineShape::GetName() const
{
    return "Лінія";
}
