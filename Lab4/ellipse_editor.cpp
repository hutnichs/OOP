#include "ellipse_editor.h"

EllipseEditor::EllipseEditor()
{
    m_toolConfig = ShapeConfig::Ellipse;
}

SuperShape* EllipseEditor::CreateCurrentShape()
{
    return new EllipseShape();
}
