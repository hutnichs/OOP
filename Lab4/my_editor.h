#ifndef MY_EDITOR_H
#define MY_EDITOR_H

#include <QMouseEvent>
#include <QPainter>
#include "shapeTypes.h"
#include "shape.h"
#include "shape_editor.h"

class MyEditor {
private:
    static const int SHAPE_COUNT = 100+10+1;
    static Shape* m_shapes[SHAPE_COUNT];

    ShapeEditor* m_currentTool;
    ShapeType m_currentType;

    void clearShapesArray();

public:
    MyEditor();
    ~MyEditor();

    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

    void setShapeType(ShapeType type);
    ShapeType getShapeType() const;

    void onMousePress(QMouseEvent *event);
    void onMouseMove(QMouseEvent *event);
    void onMouseRelease(QMouseEvent *event);
    void onDraw(QPainter *painter);
};

#endif // MY_EDITOR_H
