#ifndef PAINTWIDGET_H
#define PAINTWIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <QPaintEvent>

class PaintWidget : public QWidget {
    Q_OBJECT
protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

public:
    explicit PaintWidget(QWidget *parent = nullptr);
    ~PaintWidget() override;

signals:
    void canvasClicked();
};

#endif // PAINTWIDGET_H
