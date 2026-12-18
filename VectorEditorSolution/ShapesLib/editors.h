#ifndef EDITORS_H
#define EDITORS_H

#include "shape_editor.h"
#include "shapes.h"

class SHAPESLIB_EXPORT PointEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override;
public:
    PointEditor();
    ~PointEditor() override;
    Shape* OnMousePress(QMouseEvent *event) override;
    void OnMouseMove(QMouseEvent *event) override;
};

class SHAPESLIB_EXPORT LineEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override;
public:
    LineEditor();
    ~LineEditor() override;
};

class SHAPESLIB_EXPORT RectEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override;
public:
    RectEditor();
    ~RectEditor() override;
};

class SHAPESLIB_EXPORT EllipseEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override;
public:
    EllipseEditor();
    ~EllipseEditor() override;
};

class SHAPESLIB_EXPORT OOLineEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override;
public:
    OOLineEditor();
    ~OOLineEditor() override;
};

class SHAPESLIB_EXPORT ParalelepipedEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override;
public:
    ParalelepipedEditor();
    ~ParalelepipedEditor() override;
};

#endif // EDITORS_H
