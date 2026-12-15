#include "point_editor.h"
#include "point_editor.h"

PointEditor::PointEditor() {
    m_editConfig = ShapeConfig::Point; // Зчитує налаштування з shape_config.h
}

PointEditor::~PointEditor() {}

void PointEditor::OnMousePress(QMouseEvent *event)
{
    ShapeEditor::OnMousePress(event);
    if (!m_editConfig.inputFromCenter) {
        isDrawing = false;
        currentShapeIndex = -1;
    }
}

void PointEditor::OnMouseMove(QMouseEvent *event)
{
    if (!isDrawing || currentShapeIndex == -1 || shapes[currentShapeIndex] == nullptr) return;

    SuperShape* active = dynamic_cast<SuperShape*>(shapes[currentShapeIndex]);
    if (!active) return;

    active->Set_1(event->x(), event->y());
}

