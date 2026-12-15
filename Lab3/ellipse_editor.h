#ifndef ELLIPSE_EDITOR_H
#define ELLIPSE_EDITOR_H

#include "shape_editor.h"
#include "ellipseShape.h"

class EllipseEditor : public ShapeEditor {

protected:
    SuperShape* CreateCurrentShape() override { return new EllipseShape(); }
public:
    EllipseEditor() { m_editConfig = ShapeConfig::Ellipse; }
};

#endif // ELLIPSE_EDITOR_H
