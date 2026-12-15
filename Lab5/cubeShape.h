#ifndef CUBESHAPE_H
#define CUBESHAPE_H

#include "lineShape.h"
#include "rectangleShape.h"

class CubeShape : public LineShape, public RectangleShape {
public:
    CubeShape() : SuperShape() {}
    void Show(QPainter *painter) override;
    QString GetName() const override;
};

#endif // CUBESHAPE_H
