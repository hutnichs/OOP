#include "my_editor.h"
#include "point_editor.h"
#include "line_editor.h"
#include "rect_editor.h"
#include "ellipse_editor.h"
#include "ooline_editor.h"
#include "cube_editor.h"
#include "shape_config.h"
#include <new> // Для std::nothrow
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QStringList>

Shape* MyEditor::m_shapes[MyEditor::SHAPE_COUNT] = { nullptr };

MyEditor* MyEditor::m_instance = nullptr;

MyEditor* MyEditor::getInstance() {
    if (m_instance == nullptr) {
        m_instance = new (std::nothrow) MyEditor();
        if (m_instance == nullptr) {
            QMessageBox::critical(nullptr, "Критична помилка", "Не вдалося створити MyEditor!");
        }
    }
    return m_instance;
}

void MyEditor::destroyInstance() {
    if (m_instance != nullptr) {
        delete m_instance;
        m_instance = nullptr;
    }
}

MyEditor::MyEditor()
    : m_currentTool(nullptr), m_currentType(ShapeType::None), m_pendingShapeIndex(-1)
{
    for (int i = 0; i < SHAPE_COUNT; ++i) {
        m_shapes[i] = nullptr;
    }
}

MyEditor::~MyEditor() {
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
    if (m_currentTool != nullptr) {
        m_currentTool->OnMouseRelease(event);
    }

    if (m_pendingShapeIndex != -1) {
        notifyShapeAdded(m_pendingShapeIndex);
        m_pendingShapeIndex = -1;
    }
}

void MyEditor::onMousePress(QMouseEvent *event) {
    m_selectedShapeIndex = -1;

    if (m_currentTool == nullptr || event->button() != Qt::LeftButton) return;

    int freeIdx = -1;
    for (int i = 0; i < SHAPE_COUNT; ++i) {
        if (m_shapes[i] == nullptr) { freeIdx = i; break; }
    }
    if (freeIdx == -1) {
        QMessageBox::warning(nullptr, "Масив заповнено", "Досягнуто ліміт кількості фігур!");
        return;
    }

    Shape* created = m_currentTool->OnMousePress(event);
    if (created != nullptr) {
        m_shapes[freeIdx] = created;
        if (m_currentTool->getActiveShape() == nullptr) {
            notifyShapeAdded(freeIdx);
            m_pendingShapeIndex = -1;
        } else {
            m_pendingShapeIndex = freeIdx;
        }
    }
}

void MyEditor::onDraw(QPainter *painter) {
    Shape* activeRubberShape = (m_currentTool != nullptr) ? m_currentTool->getActiveShape() : nullptr;
    for (int i = 0; i < SHAPE_COUNT; ++i) {
        if (m_shapes[i] != nullptr) {
            bool isRubber = (m_shapes[i] == activeRubberShape) || (i == m_selectedShapeIndex);
            m_shapes[i]->Draw(painter, isRubber);
        }
    }
}

void MyEditor::notifyShapeAdded(int index) {
    if (index < 0 || index >= SHAPE_COUNT || m_shapes[index] == nullptr) {
        return;
    }
    appendShapeToFile(m_shapes[index]);
    if (m_onShapeAdded) {
        SuperShape* s = dynamic_cast<SuperShape*>(m_shapes[index]);
        if (s != nullptr) {
            long x1, y1, x2, y2;
            s->GetCoords(x1, y1, x2, y2);
            m_onShapeAdded(index, s->GetName(), x1, y1, x2, y2);
        }
    }
}


void MyEditor::appendShapeToFile(Shape* shape) const {
    if (shape == nullptr) return;

    SuperShape* s = dynamic_cast<SuperShape*>(shape);
    if (s == nullptr) return;

    QFile file(m_logFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Append)) {
        return;
    }

    long x1, y1, x2, y2;
    s->GetCoords(x1, y1, x2, y2);

    QTextStream out(&file);
    out.setCodec("UTF-8");
    out << s->GetName() << "\t"
        << x1 << "\t"
        << y1 << "\t"
        << x2 << "\t"
        << y2 << "\n";

    file.close();
}

void MyEditor::removeShapeAt(int index) {
    if (index < 0 || index >= SHAPE_COUNT) return;

    if (m_shapes[index] != nullptr) {
        delete m_shapes[index];
        m_shapes[index] = nullptr;
    }
    if (m_selectedShapeIndex == index) {
        m_selectedShapeIndex = -1;
    }
}

bool MyEditor::loadFromFile(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }
    clearShapesArray();
    m_selectedShapeIndex = -1;
    m_pendingShapeIndex = -1;

    QTextStream in(&file);
    in.setCodec("UTF-8");

    int idx = 0;
    while (!in.atEnd() && idx < SHAPE_COUNT) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        QStringList parts = line.split('\t');
        if (parts.size() != 5) continue;

        QString name = parts[0];
        bool ok1, ok2, ok3, ok4;
        long x1 = parts[1].toLong(&ok1);
        long y1 = parts[2].toLong(&ok2);
        long x2 = parts[3].toLong(&ok3);
        long y2 = parts[4].toLong(&ok4);

        if (!ok1 || !ok2 || !ok3 || !ok4) continue;
        SuperShape* restoredShape = nullptr;
        if (name == "Крапка") {
            restoredShape = new PointShape();
            restoredShape->SetConfig(ShapeConfig::Point);
        } else if (name == "Лінія") {
            restoredShape = new LineShape();
            restoredShape->SetConfig(ShapeConfig::Line);
        } else if (name == "Прямокутник") {
            restoredShape = new RectangleShape();
            restoredShape->SetConfig(ShapeConfig::Rectangle);
        } else if (name == "Еліпс") {
            restoredShape = new EllipseShape();
            restoredShape->SetConfig(ShapeConfig::Ellipse);
        } else if (name == "Гантеля") {
            restoredShape = new OOLineShape();
            restoredShape->SetConfig(ShapeConfig::OOLine);
        } else if (name == "Куб") {
            restoredShape = new CubeShape();
            restoredShape->SetConfig(ShapeConfig::Cube);
        }


        if (restoredShape != nullptr) {
            restoredShape->Set_1(x1, y1);
            restoredShape->Set_2(x2, y2);
            m_shapes[idx] = restoredShape;
            if (m_onShapeAdded) {
                m_onShapeAdded(idx, restoredShape->GetName(), x1, y1, x2, y2);
            }
            idx++;
        }
    }

    file.close();
    return true;
}
