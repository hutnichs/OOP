#ifndef SHAPES_H
#define SHAPES_H

#include "supershape.h"

class SHAPESLIB_EXPORT PointShape : public SuperShape {
public:
    void DrawGeometry(QPainter *painter) override;
    QString GetName() const override { return "Крапка"; }
};

class SHAPESLIB_EXPORT LineShape : virtual public SuperShape {
public:
    void DrawGeometry(QPainter *painter) override;
    QString GetName() const override { return "Лінія"; }
};

class SHAPESLIB_EXPORT RectangleShape : virtual public SuperShape {
public:
    void DrawGeometry(QPainter *painter) override;
    QString GetName() const override { return "Прямокутник"; }
};

class SHAPESLIB_EXPORT EllipseShape : virtual public SuperShape {
public:
    void DrawGeometry(QPainter *painter) override;
    QString GetName() const override { return "Еліпс"; }
};

class SHAPESLIB_EXPORT OOLineShape : public LineShape, public EllipseShape {
private:
    const int RADIUS = 12;
public:
    void DrawGeometry(QPainter *painter) override;
    QString GetName() const override { return "Гантель"; }
};

class SHAPESLIB_EXPORT ParalelepipedShape : public RectangleShape, public LineShape {
public:
    void DrawGeometry(QPainter *painter) override;
    QString GetName() const override { return "Паралелепіпед"; }
};

#endif // SHAPES_H
