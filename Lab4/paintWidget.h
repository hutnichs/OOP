#ifndef PAINTWIDGET_H
#define PAINTWIDGET_H

#include <QWidget>
#include "my_editor.h"

class PaintWidget : public QWidget {
    Q_OBJECT
private:
    MyEditor* m_editor;

protected:
    void paintEvent(QPaintEvent *) override;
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
