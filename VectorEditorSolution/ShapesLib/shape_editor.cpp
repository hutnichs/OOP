#include "shape_editor.h"

ShapeEditor::ShapeEditor() : m_activeShape(nullptr), m_startX(0), m_startY(0) {}
ShapeEditor::~ShapeEditor() {}

Shape* ShapeEditor::OnMousePress(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return nullptr;

    m_activeShape = CreateCurrentShape();
    if (!m_activeShape) return nullptr;

    m_activeShape->SetConfig(m_toolConfig);
    m_startX = event->x();
    m_startY = event->y();

    m_activeShape->Set_1(m_startX, m_startY);
    m_activeShape->Set_2(m_startX, m_startY);

    return m_activeShape;
}

void ShapeEditor::OnMouseMove(QMouseEvent *event) {
    if (m_activeShape == nullptr) return;

    long x2 = event->x();
    long y2 = event->y();

    if (m_toolConfig.inputFromCenter) {
        m_activeShape->Set_1(2 * m_startX - x2, 2 * m_startY - y2);
        m_activeShape->Set_2(x2, y2);
    } else {
        m_activeShape->Set_2(x2, y2);
    }
}

void ShapeEditor::OnMouseRelease(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;
    m_activeShape = nullptr;
}
