#ifndef POINTSHAPE_H
#define POINTSHAPE_H

#include "supershape.h"

class PointShape : public SuperShape {
public:
    PointShape() : SuperShape() {}
    void DrawGeometry(QPainter *painter) override;
};

#endif // POINTSHAPE_H
