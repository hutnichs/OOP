#include "rectangleShape.h"

void RectangleShape::Show(QPainter *painter) {
    painter->drawRect(xs1, ys1, xs2 - xs1, ys2 - ys1);
}

QString RectangleShape::GetName() const
{
    return "Прямокутник";
}
