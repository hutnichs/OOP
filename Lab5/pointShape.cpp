#include "pointShape.h"

void PointShape::Show(QPainter *painter)
{
    painter->drawPoint(xs1, ys1);
}

QString PointShape::GetName() const
{
    return "Крапка";
}
