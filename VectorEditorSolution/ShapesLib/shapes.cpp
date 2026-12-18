#include "shapes.h"

void PointShape::DrawGeometry(QPainter *painter) {
    painter->drawPoint(xs1, ys1);
}

void LineShape::DrawGeometry(QPainter *painter) {
    painter->drawLine(xs1, ys1, xs2, ys2);
}

void RectangleShape::DrawGeometry(QPainter *painter) {
    painter->drawRect(xs1, ys1, xs2 - xs1, ys2 - ys1);
}

void EllipseShape::DrawGeometry(QPainter *painter) {
    painter->drawEllipse(xs1, ys1, xs2 - xs1, ys2 - ys1);
}

void OOLineShape::DrawGeometry(QPainter *painter) {
    LineShape::DrawGeometry(painter);

    long ox1 = xs1, oy1 = ys1, ox2 = xs2, oy2 = ys2;

    Shape::xs1 = ox1 - RADIUS; Shape::ys1 = oy1 - RADIUS;
    Shape::xs2 = ox1 + RADIUS; Shape::ys2 = oy1 + RADIUS;
    EllipseShape::DrawGeometry(painter);

    Shape::xs1 = ox2 - RADIUS; Shape::ys1 = oy2 - RADIUS;
    Shape::xs2 = ox2 + RADIUS; Shape::ys2 = oy2 + RADIUS;
    EllipseShape::DrawGeometry(painter);

    Shape::xs1 = ox1; Shape::ys1 = oy1;
    Shape::xs2 = ox2; Shape::ys2 = oy2;
}

void ParalelepipedShape::DrawGeometry(QPainter *painter) {
    long ox1 = xs1, oy1 = ys1, ox2 = xs2, oy2 = ys2;
    long dx = (ox2 - ox1) / 3;
    long dy = (oy2 - oy1) / 3;

    RectangleShape::DrawGeometry(painter);

    Shape::xs1 = ox1 + dx; Shape::ys1 = oy1 - dy;
    Shape::xs2 = ox2 + dx; Shape::ys2 = oy2 - dy;
    RectangleShape::DrawGeometry(painter);

    Shape::xs1 = ox1; Shape::ys1 = oy1; Shape::xs2 = ox1 + dx; Shape::ys2 = oy1 - dy;
    LineShape::DrawGeometry(painter);

    Shape::xs1 = ox2; Shape::ys1 = oy1; Shape::xs2 = ox2 + dx; Shape::ys2 = oy1 - dy;
    LineShape::DrawGeometry(painter);

    Shape::xs1 = ox1; Shape::ys1 = oy2; Shape::xs2 = ox1 + dx; Shape::ys2 = oy2 - dy;
    LineShape::DrawGeometry(painter);

    Shape::xs1 = ox2; Shape::ys1 = oy2; Shape::xs2 = ox2 + dx; Shape::ys2 = oy2 - dy;
    LineShape::DrawGeometry(painter);

    Shape::xs1 = ox1; Shape::ys1 = oy1;
    Shape::xs2 = ox2; Shape::ys2 = oy2;
}
