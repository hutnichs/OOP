#ifndef SUPERSHAPE_H
#define SUPERSHAPE_H

#include "shape.h"
#include "shape_config.h"

class SuperShape : public Shape {
protected:
    ToolConfig m_config;

public:
    SuperShape() : Shape() {}
    virtual ~SuperShape() {}

    void Set_1(long x1, long y1) { xs1 = x1; ys1 = y1; }
    void Set_2(long x2, long y2) { xs2 = x2; ys2 = y2; }
    void SetConfig(const ToolConfig& cfg) { m_config = cfg; }

    void Draw(QPainter *painter, bool isRubberBanding) override {
            ShapeStyle style = isRubberBanding ? m_config.rubberStyle : m_config.normalStyle;
            painter->setPen(QPen(style.penColor, style.penWidth, style.penStyle));
            painter->setBrush(QBrush(style.brushColor, style.brushStyle));

            DrawGeometry(painter); // Поліморфний виклик геометрії
    }

    virtual void DrawGeometry(QPainter *painter) = 0;
};

#endif // SUPERSHAPE_H
