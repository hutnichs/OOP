#include "paintWidget.h"
#include "point_editor.h"
#include "line_editor.h"
#include "rect_editor.h"
#include "ellipse_editor.h"
#include <QPaintEvent>
#include <QApplication>

PaintWidget::PaintWidget(QWidget *parent)
    : QWidget(parent), currentEditor(nullptr)
{
    QPalette pal = this->palette();

    pal.setColor(QPalette::Window, qApp->palette().color(QPalette::Window));

    this->setPalette(pal);
    this->setAutoFillBackground(true);
}

PaintWidget::~PaintWidget() {
    if (currentEditor) delete currentEditor;
}

void PaintWidget::setShapeType(ShapeType type) {
    if (currentEditor) {
        delete currentEditor;
        currentEditor = nullptr;
    }

    m_currentType = type;

    switch (type) {
        case ShapeType::Point:      currentEditor = new PointEditor(); break;
        case ShapeType::Line:       currentEditor = new LineEditor(); break;
        case ShapeType::Rectangle:  currentEditor = new RectEditor(); break;
        case ShapeType::Ellipse:    currentEditor = new EllipseEditor(); break;
        default: break;
    }
    this->update();
}

ShapeType PaintWidget::getShapeType() const {
    return m_currentType;
}

void PaintWidget::mousePressEvent(QMouseEvent *event) {
    if (currentEditor) { currentEditor->OnMousePress(event); this->update(); }
}

void PaintWidget::mouseMoveEvent(QMouseEvent *event) {
    if (currentEditor) { currentEditor->OnMouseMove(event); this->update(); }
}

void PaintWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (currentEditor) { currentEditor->OnMouseRelease(event); this->update(); }
}

void PaintWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    if (currentEditor) {
        currentEditor->OnDraw(&painter);
    }
}

