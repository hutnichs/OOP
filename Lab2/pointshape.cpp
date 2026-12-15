#include "pointShape.h"

void PointShape::DrawGeometry(QPainter *painter){
    painter->drawPoint(xs1, ys1);
}
