#ifndef EDITOR_H
#define EDITOR_H

#include <QMouseEvent>
#include "ShapesLib_global.h"
#include "shape.h"

class SHAPESLIB_EXPORT Editor {
public:
    virtual ~Editor() {}
    virtual Shape* OnMousePress(QMouseEvent *event) = 0;
    virtual void OnMouseMove(QMouseEvent *event) = 0;
    virtual void OnMouseRelease(QMouseEvent *event) = 0;
};

#endif // EDITOR_H
