#ifndef RECTANGLESHAPE_H
#define RECTANGLESHAPE_H

#include "superShape.h"

class RectangleShape : virtual public SuperShape {
public:
    RectangleShape() : SuperShape() {}
    void Show(QPainter *painter) override;
};

#endif // RECTANGLESHAPE_H
