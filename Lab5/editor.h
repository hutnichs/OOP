#ifndef EDITOR_H
#define EDITOR_H

#include <QMouseEvent>
#include <QPainter>
#include "shape.h"

class Editor {
public:
    virtual ~Editor() {}
    virtual Shape* OnMousePress(QMouseEvent *event) = 0;
    virtual void OnMouseMove(QMouseEvent *event) = 0;
    virtual void OnMouseRelease(QMouseEvent *event) = 0;
};

#endif // EDITOR_H

