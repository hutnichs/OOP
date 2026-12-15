#ifndef POINT_EDITOR_H
#define POINT_EDITOR_H

#include "shape_editor.h"
#include "pointShape.h"

class PointEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override { return new PointShape(); }
public:
    PointEditor(); //{ m_config = ShapeConfig::Point; }
    ~PointEditor();
    void OnMouseMove(QMouseEvent *event) override;
    void OnMousePress(QMouseEvent *event) override;
};

#endif // POINT_EDITOR_H
