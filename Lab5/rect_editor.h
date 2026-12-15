#ifndef RECT_EDITOR_H
#define RECT_EDITOR_H

#include "shape_editor.h"
#include "rectangleShape.h"

class RectEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override;
public:
    RectEditor();
};

#endif // RECT_EDITOR_H
