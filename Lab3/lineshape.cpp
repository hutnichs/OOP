#include "lineShape.h"

void LineShape::DrawGeometry(QPainter *painter) {
    painter->drawLine(xs1, ys1, xs2, ys2);
}
