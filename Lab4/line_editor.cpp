#include "line_editor.h"

LineEditor::LineEditor()
{
    m_toolConfig = ShapeConfig::Line;
}

SuperShape* LineEditor::CreateCurrentShape()
{
    return new LineShape();
}
