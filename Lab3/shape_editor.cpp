#include "shape_editor.h"

// Ініціалізація статичних членів класу
Shape* ShapeEditor::shapes[ShapeEditor::SHAPE_COUNT] = { nullptr };
int ShapeEditor::currentShapeIndex = -1;
bool ShapeEditor::isDrawing = false;

ShapeEditor::ShapeEditor() : m_startX(0), m_startY(0) {}
ShapeEditor::~ShapeEditor() {}

int ShapeEditor::FindFreeIndex() {
    for (int i = 0; i < SHAPE_COUNT; ++i) {
        if (shapes[i] == nullptr) return i;
    }
    return -1;
}
void ShapeEditor::OnMousePress(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;

    int idx = FindFreeIndex();
    if (idx == -1) return;

    SuperShape* newShape = CreateCurrentShape();
    if (!newShape) return;

    newShape->SetConfig(m_editConfig);

    m_startX = event->x();
    m_startY = event->y();

    newShape->Set_1(m_startX, m_startY);
    newShape->Set_2(m_startX, m_startY);

    shapes[idx] = newShape;
    currentShapeIndex = idx;
    isDrawing = true;
}

void ShapeEditor::OnMouseMove(QMouseEvent *event) {
    if (!isDrawing || currentShapeIndex == -1 || shapes[currentShapeIndex] == nullptr) return;

    SuperShape* active = dynamic_cast<SuperShape*>(shapes[currentShapeIndex]);
    if (!active) return;

    long x2 = event->x();
    long y2 = event->y();

    if (m_editConfig.inputFromCenter) {
        long x1_new = 2 * m_startX - x2;
        long y1_new = 2 * m_startY - y2;

        active->Set_1(x1_new, y1_new);
        active->Set_2(x2, y2);
    } else {
        active->Set_2(x2, y2);
    }
}

void ShapeEditor::OnMouseRelease(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;
    isDrawing = false;
    currentShapeIndex = -1;
}

void ShapeEditor::OnDraw(QPainter *painter) {
    for (int i = 0; i < SHAPE_COUNT; ++i) {
        if (shapes[i] != nullptr) {
            bool isCurrentRubber = (i == currentShapeIndex && isDrawing);
            shapes[i]->Draw(painter, isCurrentRubber);
        }
    }
}
