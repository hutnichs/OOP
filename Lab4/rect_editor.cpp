#include "rect_editor.h"

RectEditor::RectEditor()
{
    m_toolConfig = ShapeConfig::Rectangle;
}

SuperShape* RectEditor::CreateCurrentShape()
{
    return new RectangleShape();
}
