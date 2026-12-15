#include "ellipseShape.h"

void EllipseShape::Show(QPainter *painter) {
    painter->drawEllipse(xs1, ys1, xs2 - xs1, ys2 - ys1);
}

QString EllipseShape::GetName() const
{
    return "Еліпс";
}
