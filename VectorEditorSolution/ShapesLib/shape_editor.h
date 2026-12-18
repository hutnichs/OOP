#ifndef SHAPE_EDITOR_H
#define SHAPE_EDITOR_H

#include "editor.h"
#include "supershape.h"
#include "shape_config.h"

class SHAPESLIB_EXPORT ShapeEditor : public Editor {
protected:
    SuperShape* m_activeShape;
    long m_startX;
    long m_startY;
    ToolConfig m_toolConfig;

    virtual SuperShape* CreateCurrentShape() = 0;

public:
    ShapeEditor();
    virtual ~ShapeEditor() override;

    Shape* getActiveShape() const { return m_activeShape; }

    Shape* OnMousePress(QMouseEvent *event) override;
    void OnMouseMove(QMouseEvent *event) override;
    void OnMouseRelease(QMouseEvent *event) override;
};

#endif // SHAPE_EDITOR_H
