#ifndef EDITOR_H
#define EDITOR_H

#include <QMouseEvent>
#include <QPainter>

class Editor {
public:
    virtual ~Editor() {}

    virtual void OnMousePress(QMouseEvent *event) = 0;
    virtual void OnMouseMove(QMouseEvent *event) = 0;
    virtual void OnMouseRelease(QMouseEvent *event) = 0;
    virtual void OnDraw(QPainter *painter) = 0;
};

#endif // EDITOR_H

