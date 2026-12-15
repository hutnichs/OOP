#ifndef ELLIPSESHAPE_H
#define ELLIPSESHAPE_H

#include "superShape.h"

class EllipseShape : virtual public SuperShape {
public:
    EllipseShape() : SuperShape() {}
    void Show(QPainter *painter) override;
};

#endif // ELLIPSESHAPE_H
