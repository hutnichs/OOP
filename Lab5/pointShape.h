#ifndef POINTSHAPE_H
#define POINTSHAPE_H

#include "superShape.h"

class PointShape : public SuperShape {
public:
    PointShape() : SuperShape() {}
    void Show(QPainter *painter) override;
    QString GetName() const override;
};

#endif // POINTSHAPE_H
