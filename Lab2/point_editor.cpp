#include "point_editor.h"
#include "point_editor.h"

PointEditor::PointEditor() {
    m_config = ShapeConfig::Point;
}

PointEditor::~PointEditor() {}

void PointEditor::OnMousePress(QMouseEvent *event)
{
    ShapeEditor::OnMousePress(event);
    if (!m_config.inputFromCenter) {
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

