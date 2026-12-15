#include "superShape.h"

void SuperShape::Set_1(long x1, long y1)
{
    xs1 = x1;
    ys1 = y1;
}

void SuperShape::Set_2(long x2, long y2)
{
    xs2 = x2;
    ys2 = y2;
}

void SuperShape::SetConfig(const ToolConfig& tempVarConfig)
{
    m_shapeVisualizeConfig = tempVarConfig;
}

void SuperShape::Draw(QPainter *painter, bool isRubberBanding)
{
        ShapeStyle style = isRubberBanding ? m_shapeVisualizeConfig.rubberStyle : m_shapeVisualizeConfig.normalStyle;
        painter->setPen(QPen(style.penColor, style.penWidth, style.penStyle));
        painter->setBrush(QBrush(style.brushColor, style.brushStyle));

        Show(painter);
}
