#include "paintwidget.h"
#include "my_editor.h"
#include <QApplication>
#include <QPainter>

PaintWidget::PaintWidget(QWidget *parent) : QWidget(parent) {
    QPalette pal = this->palette();
    pal.setColor(QPalette::Window, qApp->palette().color(QPalette::Window));
    this->setPalette(pal);
    this->setAutoFillBackground(true);
}

PaintWidget::~PaintWidget() {
    MyEditor::destroyInstance();
}

void PaintWidget::mousePressEvent(QMouseEvent *event) {
    emit canvasClicked();
    if (MyEditor::getInstance()) {
        MyEditor::getInstance()->onMousePress(event);
        this->update();
    }
}

void PaintWidget::mouseMoveEvent(QMouseEvent *event) {
    if (MyEditor::getInstance()) {
        MyEditor::getInstance()->onMouseMove(event);
        this->update();
    }
}

void PaintWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (MyEditor::getInstance()) {
        MyEditor::getInstance()->onMouseRelease(event);
        this->update();
    }
}

void PaintWidget::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    if (MyEditor::getInstance()) {
        MyEditor::getInstance()->onDraw(&painter);
    }
}
