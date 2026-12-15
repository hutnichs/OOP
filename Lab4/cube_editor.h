#ifndef CUBEEDITOR_H
#define CUBEEDITOR_H

#include "shape_editor.h"
#include "cubeShape.h"

class CubeEditor : public ShapeEditor  {
protected:
    SuperShape* CreateCurrentShape() override;
public:
    CubeEditor();
    void OnMouseMove(QMouseEvent *event) override;
};

#endif // CUBEEDITOR_H
