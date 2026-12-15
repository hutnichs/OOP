#ifndef LINESHAPE_H
#define LINESHAPE_H

#include "supershape.h"

class LineShape : public SuperShape {
public:
    LineShape() : SuperShape() {}
    void DrawGeometry(QPainter *painter) override;
};

#endif // LINESHAPE_H
