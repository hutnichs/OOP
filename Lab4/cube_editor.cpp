#include "cube_editor.h"
#include "math.h"

CubeEditor::CubeEditor()
{
    m_toolConfig = ShapeConfig::Cube;
}

SuperShape* CubeEditor::CreateCurrentShape()
{
    return new CubeShape();
}

void CubeEditor::OnMouseMove(QMouseEvent *event)
{
    if (m_activeShape == nullptr) return;

    long x2 = event->x();
    long y2 = event->y();

    long grDiag = sqrt((x2-m_startX)*(x2-m_startX)+(y2-m_startY)*(y2-m_startY));
    long grDgPrX = grDiag/sqrt(2);
    long grDgPrY = grDgPrX;

    if((x2-m_startX)-(y2-m_startY)>0) {
    }
    else {
        grDgPrX = -grDgPrX;
        grDgPrY = -grDgPrY;
    }

    x2 = m_startX + grDgPrX;
    y2 = m_startY - grDgPrY;

    if (m_toolConfig.inputFromCenter) {
        //від центру
        long x1_new = m_startX - grDgPrX;
        long y1_new = m_startY + grDgPrY;
        m_activeShape->Set_1(x1_new, y1_new);
        m_activeShape->Set_2(x2, y2);
    } else {
        //за діагоналлю
        m_activeShape->Set_2(x2, y2);
    }
}
