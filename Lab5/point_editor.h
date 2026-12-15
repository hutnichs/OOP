#ifndef POINT_EDITOR_H
#define POINT_EDITOR_H

#include "shape_editor.h"
#include "pointShape.h"

class PointEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override;
public:
    PointEditor();
    ~PointEditor();
    void OnMouseMove(QMouseEvent *event) override;
    Shape* OnMousePress(QMouseEvent *event) override;
};

#endif // POINT_EDITOR_H
