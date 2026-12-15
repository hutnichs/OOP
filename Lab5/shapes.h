#ifndef SHAPES_H
#define SHAPES_H

#include <QColor>
#include <QPainter>

// Базовий абстрактний клас фігури
class Shape {
protected:
    long xs1,ys1,xs2,ys2;
public:
    Shape() : xs1(0), ys1(0), xs2(0), ys2(0) {} // конструктор з ініціалізацією
    virtual ~Shape() {}

    void Set(long x1,long y1,long x2,long y2);

    virtual void Draw(QPainter *painter, bool isRubberBanding) = 0;

};

class SuperShape : public Shape {
public:
    void Set_1(long x1, long y1);
    void Set_2(long x2, long y2);
};

class Point : public SuperShape {
protected:
    QPen pointPen, pointRubberPen;
public:
    Point() : pointPen(Qt::black, 3, Qt::SolidLine),
        pointRubberPen(Qt::blue, 5, Qt::SolidLine) {}
    virtual ~Point() {}

    void Draw(QPainter *painter, bool isRubberBanding) override;
};

class Line : public SuperShape {
protected:
    QPen linePen, lineRubberPen;
    bool isCentered;
public:
    Line() : linePen(Qt::black,1,Qt::SolidLine),
        lineRubberPen(Qt::blue, 1, Qt::SolidLine),
        isCentered(false) {}
    virtual ~Line() {}

    void Draw(QPainter *painter, bool isRubberBanding) override;
};

class Rectangle : public SuperShape {
protected:
    QPen rectPen, rectRubberPen;
    QBrush rectBrush, rectRubberBrush;
    bool isCentered;
public:
    Rectangle() : rectPen(Qt::black,1,Qt::SolidLine),
        rectRubberPen(Qt::blue,1,Qt::SolidLine),
        rectBrush(Qt::white,Qt::SolidPattern),
        rectRubberBrush(Qt::NoBrush),
        isCentered(false) {}
    virtual ~Rectangle() {}

    void Draw(QPainter *painter, bool isRubberBanding) override;
};

class Elipse : public SuperShape {
protected:
    QPen elipsePen, elipseRubberPen;
    QBrush elipseBrush, elipseRubberBrush;
    bool isCentered;
public:
    Elipse() : elipsePen(Qt::black, 1, Qt::SolidLine),
        elipseRubberPen(Qt::blue, 1, Qt::SolidLine),
        elipseBrush(Qt::NoBrush),
        elipseRubberBrush(Qt::NoBrush),
        isCentered(true) {}
    virtual ~Elipse() {}

    void Draw(QPainter *painter, bool isRubberBanding) override;
};

#endif // SHAPE_H
