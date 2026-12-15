#include "my_editor.h"
#include "point_editor.h"
#include "line_editor.h"
#include "rect_editor.h"
#include "ellipse_editor.h"
#include "ooline_editor.h"
#include "cube_editor.h"
#include <new> // Для std::nothrow
#include <QMessageBox>

Shape* MyEditor::m_shapes[MyEditor::SHAPE_COUNT] = { nullptr };

MyEditor::MyEditor()
    : m_currentTool(nullptr), m_currentType(ShapeType::None)
{
}

MyEditor::~MyEditor()
{
    if (m_currentTool != nullptr) {
        delete m_currentTool;
        m_currentTool = nullptr;
    }
    clearShapesArray();
}

void MyEditor::clearShapesArray()
{
    for (int i = 0; i < SHAPE_COUNT; ++i) {
        if (m_shapes[i] != nullptr) {
            delete m_shapes[i];
            m_shapes[i] = nullptr;
        }
    }
}

void MyEditor::setShapeType(ShapeType type)
{
    if (m_currentTool != nullptr) {
        delete m_currentTool;
        m_currentTool = nullptr;
    }

    m_currentType = type;
    switch (type) {
        case ShapeType::Point:     m_currentTool = new (std::nothrow) PointEditor(); break;
        case ShapeType::Line:      m_currentTool = new (std::nothrow) LineEditor(); break;
        case ShapeType::Rectangle: m_currentTool = new (std::nothrow) RectEditor(); break;
        case ShapeType::Ellipse:   m_currentTool = new (std::nothrow) EllipseEditor(); break;
        case ShapeType::OOLine:    m_currentTool = new (std::nothrow) OOLineEditor(); break;
        case ShapeType::Cube:      m_currentTool = new (std::nothrow) CubeEditor(); break;
        default:
            m_currentType = ShapeType::None;
            break;
    }
}

ShapeType MyEditor::getShapeType() const {
    return m_currentType;
}

void MyEditor::onMouseMove(QMouseEvent *event) {
    if (m_currentTool != nullptr) m_currentTool->OnMouseMove(event);
}

void MyEditor::onMouseRelease(QMouseEvent *event) {
    if (m_currentTool != nullptr) m_currentTool->OnMouseRelease(event);
}

void MyEditor::onMousePress(QMouseEvent *event) {
    if (m_currentTool == nullptr || event->button() != Qt::LeftButton) return;
    int freeIdx = -1;
    for (int i = 0; i < SHAPE_COUNT; ++i) {
        if (m_shapes[i] == nullptr) { freeIdx = i; break; }
    }
    if (freeIdx == -1)
    {
        QMessageBox::critical(nullptr, "Фігуру не створено", "Масив вже запонено!");
        return;
    }

    Shape* created = m_currentTool->OnMousePress(event);
    if (created != nullptr) {
        m_shapes[freeIdx] = created;
    }
}

void MyEditor::onDraw(QPainter *painter) {
    Shape* activeRubberShape = (m_currentTool != nullptr) ? m_currentTool->getActiveShape() : nullptr;

    for (int i = 0; i < SHAPE_COUNT; ++i) {
        if (m_shapes[i] != nullptr) {
            bool isRubber = (m_shapes[i] == activeRubberShape);
            m_shapes[i]->Draw(painter, isRubber);
        }
    }
}
