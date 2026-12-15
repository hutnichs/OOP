#ifndef LINESHAPE_H
#define LINESHAPE_H

#include "superShape.h"

class LineShape : virtual public SuperShape {
public:
    LineShape() : SuperShape() {}
    void Show(QPainter *painter) override;
    QString GetName() const override;
};

#endif // LINESHAPE_H
