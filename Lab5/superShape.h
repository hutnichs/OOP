#ifndef SUPERSHAPE_H
#define SUPERSHAPE_H

#include "shape.h"
#include "shape_config.h"

class SuperShape : public Shape {
protected:
    ToolConfig m_shapeVisualizeConfig;

public:
    SuperShape() : Shape() {}
    virtual ~SuperShape() {}

    void Set_1(long x1, long y1);
    void Set_2(long x2, long y2);
    void GetCoords(long& x1, long& y1, long& x2, long& y2) const {
        x1 = xs1; y1 = ys1; x2 = xs2; y2 = ys2;
    }
    void SetConfig(const ToolConfig& tempVarConfig);

    void Draw(QPainter *painter, bool isRubberBanding) override;

    virtual void Show(QPainter *painter) = 0;
};

#endif // SUPERSHAPE_H
