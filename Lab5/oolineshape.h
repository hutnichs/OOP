#ifndef OOLINESHAPE_H
#define OOLINESHAPE_H

#include "superShape.h"
#include "lineShape.h"
#include "ellipseShape.h"

class OOLineShape : public LineShape, public EllipseShape
{
private:
    int m_radiusOO = 5;
public:
    OOLineShape() : SuperShape() {}
    void Show(QPainter *painter) override;
    QString GetName() const override;
};

#endif // OOLINESHAPE_H
