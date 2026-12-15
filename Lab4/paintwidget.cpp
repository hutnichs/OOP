#include "paintWidget.h"
#include <QApplication>
#include <QMessageBox>
#include <new>

PaintWidget::PaintWidget(QWidget *parent)
    : QWidget(parent), m_editor(nullptr)
{
    QPalette pal = this->palette();
    pal.setColor(QPalette::Window, qApp->palette().color(QPalette::Window));
    this->setPalette(pal);
    this->setAutoFillBackground(true);
    m_editor = new (std::nothrow) MyEditor();
    if (m_editor == nullptr) {
        QMessageBox::critical(this, "Критична помилка", "Не вдалося виділити пам'ять для графічного редактора!");
    }
}

PaintWidget::~PaintWidget()
{
    if (m_editor != nullptr) {
        delete m_editor;
        m_editor = nullptr;
    }
}

void PaintWidget::setShapeType(ShapeType type) {
    if (m_editor != nullptr) {
        m_editor->setShapeType(type);
        this->update();
    }
}

ShapeType PaintWidget::getShapeType() const {
    return (m_editor != nullptr) ? m_editor->getShapeType() : ShapeType::None;
}

void PaintWidget::mousePressEvent(QMouseEvent *event) {
    if (m_editor != nullptr) { m_editor->onMousePress(event); this->update(); }
}

void PaintWidget::mouseMoveEvent(QMouseEvent *event) {
    if (m_editor != nullptr) { m_editor->onMouseMove(event); this->update(); }
}

void PaintWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (m_editor != nullptr) { m_editor->onMouseRelease(event); this->update(); }
}

void PaintWidget::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    if (m_editor != nullptr) {
        m_editor->onDraw(&painter);
    }
}
