#ifndef SHAPE_EDITOR_H
#define SHAPE_EDITOR_H

#include "editor.h"
#include "superShape.h"

class ShapeEditor : public Editor {
protected:
    SuperShape* m_activeShape;
    long m_startX;
    long m_startY;
    ToolConfig m_toolConfig;

    virtual SuperShape* CreateCurrentShape() = 0;

public:
    ShapeEditor() : m_activeShape(nullptr), m_startX(0), m_startY(0) {}
    virtual ~ShapeEditor() override {}
    Shape* getActiveShape() const;

    Shape* OnMousePress(QMouseEvent *event) override;
    void OnMouseMove(QMouseEvent *event) override;
    void OnMouseRelease(QMouseEvent *event) override;
};


#endif // SHAPE_EDITOR_H


