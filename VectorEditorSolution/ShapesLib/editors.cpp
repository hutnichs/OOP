#include "editors.h"

PointEditor::PointEditor() { m_toolConfig = ShapeConfig::Point; }
PointEditor::~PointEditor() {}
SuperShape* PointEditor::CreateCurrentShape() { return new PointShape(); }
Shape* PointEditor::OnMousePress(QMouseEvent *event) {
    Shape* created = ShapeEditor::OnMousePress(event);
    if (!m_toolConfig.inputFromCenter) m_activeShape = nullptr;
    return created;
}
void PointEditor::OnMouseMove(QMouseEvent *event) {
    if (m_activeShape) m_activeShape->Set_1(event->x(), event->y());
}

LineEditor::LineEditor() { m_toolConfig = ShapeConfig::Line; }
LineEditor::~LineEditor() {}
SuperShape* LineEditor::CreateCurrentShape() { return new LineShape(); }

RectEditor::RectEditor() { m_toolConfig = ShapeConfig::Rectangle; }
RectEditor::~RectEditor() {}
SuperShape* RectEditor::CreateCurrentShape() { return new RectangleShape(); }

EllipseEditor::EllipseEditor() { m_toolConfig = ShapeConfig::Ellipse; }
EllipseEditor::~EllipseEditor() {}
SuperShape* EllipseEditor::CreateCurrentShape() { return new EllipseShape(); }

OOLineEditor::OOLineEditor() { m_toolConfig = ShapeConfig::OOLine; }
OOLineEditor::~OOLineEditor() {}
SuperShape* OOLineEditor::CreateCurrentShape() { return new OOLineShape(); }

ParalelepipedEditor::ParalelepipedEditor() { m_toolConfig = ShapeConfig::Paralelepiped; }
ParalelepipedEditor::~ParalelepipedEditor() {}
SuperShape* ParalelepipedEditor::CreateCurrentShape() { return new ParalelepipedShape(); }
