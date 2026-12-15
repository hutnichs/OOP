#ifndef RECT_EDITOR_H
#define RECT_EDITOR_H

#include "shape_editor.h"
#include "rectangleShape.h"

class RectEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override { return new RectangleShape(); }
public:
    RectEditor() { m_editConfig = ShapeConfig::Rectangle; }
};

#endif // RECT_EDITOR_H
