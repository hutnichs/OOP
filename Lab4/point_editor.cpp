#include "point_editor.h"

PointEditor::PointEditor()
{
    m_toolConfig = ShapeConfig::Point; // Зчитує налаштування з shape_config.h
}

PointEditor::~PointEditor() {}

SuperShape* PointEditor::CreateCurrentShape()
{
    return new PointShape();
}

Shape* PointEditor::OnMousePress(QMouseEvent *event)
{
    Shape* createdPoint = ShapeEditor::OnMousePress(event);
    if (!m_toolConfig.inputFromCenter) {
        m_activeShape = nullptr;
    }
    return createdPoint;
}

void PointEditor::OnMouseMove(QMouseEvent *event)
{
    if (m_activeShape == nullptr) return;
    m_activeShape->Set_1(event->x(), event->y());
}

