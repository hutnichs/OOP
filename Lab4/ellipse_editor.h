#ifndef ELLIPSE_EDITOR_H
#define ELLIPSE_EDITOR_H

#include "shape_editor.h"
#include "ellipseShape.h"

class EllipseEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override;
public:
    EllipseEditor();
};

#endif // ELLIPSE_EDITOR_H
