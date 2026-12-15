#ifndef RECTANGLESHAPE_H
#define RECTANGLESHAPE_H

#include "supershape.h"

class RectangleShape : public SuperShape {
public:
    RectangleShape() : SuperShape() {}
    void DrawGeometry(QPainter *painter) override;
};

#endif // RECTANGLESHAPE_H
