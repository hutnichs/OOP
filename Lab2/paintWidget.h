#ifndef PAINTWIDGET_H
#define PAINTWIDGET_H

#include <QWidget>
#include "editor.h"
#include "shapeTypes.h"

class PaintWidget : public QWidget {
    Q_OBJECT
private:
    Editor* currentEditor; // Поліморфний вказівник на поточний режим інструменту
    ShapeType m_currentType;

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

public:
    explicit PaintWidget(QWidget *parent = nullptr);
    ~PaintWidget() override;

    void setShapeType(ShapeType type);
    ShapeType getShapeType() const;
};

#endif // PAINTWIDGET_H

