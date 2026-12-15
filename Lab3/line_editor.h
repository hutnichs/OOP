#ifndef LINE_EDITOR_H
#define LINE_EDITOR_H

#include "shape_editor.h"
#include "lineShape.h"

class LineEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override { return new LineShape(); }
public:
    LineEditor() { m_editConfig = ShapeConfig::Line; }
};
#endif // LINE_EDITOR_H
