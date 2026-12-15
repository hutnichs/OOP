#ifndef ELLIPSESHAPE_H
#define ELLIPSESHAPE_H

#include "supershape.h"

class EllipseShape : public SuperShape {
public:
    EllipseShape() : SuperShape() {}
    void DrawGeometry(QPainter *painter) override;
};

#endif // ELLIPSESHAPE_H
