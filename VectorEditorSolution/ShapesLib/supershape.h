#ifndef SUPERSHAPE_H
#define SUPERSHAPE_H

#include "shape.h"
#include "shape_config.h"

class SHAPESLIB_EXPORT SuperShape : virtual public Shape {
protected:
    ToolConfig m_visualStyle;
public:
    SuperShape() : Shape() {}
    virtual ~SuperShape() {}

    virtual void Set_1(long x1, long y1) { xs1 = x1; ys1 = y1; }
    virtual void Set_2(long x2, long y2) { xs2 = x2; ys2 = y2; }
    void SetConfig(const ToolConfig& cfg) { m_visualStyle = cfg; }

    void GetCoords(long& x1, long& y1, long& x2, long& y2) const {
        x1 = xs1; y1 = ys1; x2 = xs2; y2 = ys2;
    }

    void Draw(QPainter *painter, bool isRubberBanding) override {
        ShapeStyle style = isRubberBanding ? m_visualStyle.rubberStyle : m_visualStyle.normalStyle;
        painter->setPen(QPen(style.penColor, style.penWidth, style.penStyle));
        painter->setBrush(QBrush(style.brushColor, style.brushStyle));
        DrawGeometry(painter);
    }

    virtual void DrawGeometry(QPainter *painter) = 0;
};

#endif // SUPERSHAPE_H
