#include "oolineshape.h"

void OOLineShape::Show(QPainter *painter) {

    long origX1 = xs1, origY1 = ys1, origX2 = xs2, origY2 = ys2;

    LineShape::Show(painter);

    Shape::Set(origX1 - m_radiusOO, origY1 - m_radiusOO, origX1 + m_radiusOO, origY1 + m_radiusOO);
    EllipseShape::Show(painter);

    Shape::Set(origX2 - m_radiusOO, origY2 - m_radiusOO, origX2 + m_radiusOO, origY2 + m_radiusOO);
    EllipseShape::Show(painter);

    Shape::Set(origX1, origY1, origX2, origY2);
}

QString OOLineShape::GetName() const
{
    return "Гантеля";
}
