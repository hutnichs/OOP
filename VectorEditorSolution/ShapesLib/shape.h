#ifndef SHAPE_H
#define SHAPE_H

#include <QPainter>
#include <QString>
#include "ShapesLib_global.h"

class SHAPESLIB_EXPORT Shape {
protected:
    long xs1, ys1, xs2, ys2;
public:
    Shape() : xs1(0), ys1(0), xs2(0), ys2(0) {}
    virtual ~Shape() {}
    virtual void Draw(QPainter *painter, bool isRubberBanding) = 0;
    virtual QString GetName() const = 0;
};

#endif // SHAPE_H
