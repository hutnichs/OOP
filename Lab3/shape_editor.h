#ifndef SHAPE_EDITOR_H
#define SHAPE_EDITOR_H

#include "editor.h"
#include "supershape.h"

class ShapeEditor : public Editor {
protected:
    static const int SHAPE_COUNT = 100+10+1;
    static Shape* shapes[SHAPE_COUNT];
    static int currentShapeIndex;
    static bool isDrawing;    

    long m_startX;
    long m_startY;

    ToolConfig m_editConfig;
    int FindFreeIndex();
    virtual SuperShape* CreateCurrentShape() = 0;

public:
    ShapeEditor();
    virtual ~ShapeEditor();

    void OnMousePress(QMouseEvent *event) override;
    void OnMouseMove(QMouseEvent *event) override;
    void OnMouseRelease(QMouseEvent *event) override;
    void OnDraw(QPainter *painter) override;
};

#endif // SHAPE_EDITOR_H


