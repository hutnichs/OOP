#include "ooline_editor.h"

OOLineEditor::OOLineEditor()
{
    m_toolConfig = ShapeConfig::OOLine;
}

SuperShape* OOLineEditor::CreateCurrentShape()
{
    return new OOLineShape();
}
