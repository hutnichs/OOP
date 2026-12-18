#include "my_editor.h"
#include "editors.h"
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <new>

MyEditor* MyEditor::m_instance = nullptr;

MyEditor* MyEditor::getInstance() {
    if (m_instance == nullptr) {
        m_instance = new (std::nothrow) MyEditor();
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
    : m_currentTool(nullptr), m_currentType(ShapeType::None),
      m_pendingShapeIndex(-1), m_selectedShapeIndex(-1)
{
    for (int i = 0; i < SHAPE_COUNT; ++i) m_shapes[i] = nullptr;
}

MyEditor::~MyEditor() {
    delete m_currentTool;
    clearShapesArray();
}

void MyEditor::clearShapesArray() {
    for (int i = 0; i < SHAPE_COUNT; ++i) {
        delete m_shapes[i];
        m_shapes[i] = nullptr;
    }
}

void MyEditor::setShapeType(ShapeType type) {
    delete m_currentTool;
    m_currentTool = nullptr;
    m_currentType = type;

    switch (type) {
        case ShapeType::Point:     m_currentTool = new PointEditor(); break;
        case ShapeType::Line:      m_currentTool = new LineEditor(); break;
        case ShapeType::Rectangle: m_currentTool = new RectEditor(); break;
        case ShapeType::Ellipse:   m_currentTool = new EllipseEditor(); break;
        case ShapeType::OOLine:    m_currentTool = new OOLineEditor(); break;
        case ShapeType::Paralelepiped:      m_currentTool = new ParalelepipedEditor(); break;
        default: m_currentType = ShapeType::None; break;
    }
}

void MyEditor::appendShapeToFile(Shape* shape) const {
    SuperShape* s = dynamic_cast<SuperShape*>(shape);
    if (!s) return;

    QFile file(m_logFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Append)) return;

    long x1, y1, x2, y2;
    s->GetCoords(x1, y1, x2, y2);

    QTextStream out(&file);
    out.setCodec("UTF-8");
    out << s->GetName() << "\t" << x1 << "\t" << y1 << "\t" << x2 << "\t" << y2 << "\n";
}

void MyEditor::notifyShapeAdded(int index) {
    if (index < 0 || index >= SHAPE_COUNT || !m_shapes[index]) return;

    appendShapeToFile(m_shapes[index]);

    if (m_onShapeAdded) {
        SuperShape* s = dynamic_cast<SuperShape*>(m_shapes[index]);
        if (s) {
            long x1, y1, x2, y2;
            s->GetCoords(x1, y1, x2, y2);
            m_onShapeAdded(index, s->GetName(), x1, y1, x2, y2);
        }
    }
}

bool MyEditor::getShapeInfo(int index, QString& name, long& x1, long& y1, long& x2, long& y2) const {
    if (index < 0 || index >= SHAPE_COUNT || !m_shapes[index]) return false;
    SuperShape* s = dynamic_cast<SuperShape*>(m_shapes[index]);
    if (!s) return false;

    name = s->GetName();
    s->GetCoords(x1, y1, x2, y2);
    return true;
}

void MyEditor::updateShapeCoords(int index, long x1, long y1, long x2, long y2) {
    if (index < 0 || index >= SHAPE_COUNT || !m_shapes[index]) return;
    SuperShape* s = dynamic_cast<SuperShape*>(m_shapes[index]);
    if (s) {
        s->Set_1(x1, y1);
        s->Set_2(x2, y2);
    }
}

void MyEditor::removeShapeAt(int index) {
    if (index < 0 || index >= SHAPE_COUNT) return;
    delete m_shapes[index];
    m_shapes[index] = nullptr;
    if (m_selectedShapeIndex == index) m_selectedShapeIndex = -1;
}

bool MyEditor::loadFromFile(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;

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

        SuperShape* restored = nullptr;
        if (name == "Крапка") { restored = new PointShape(); restored->SetConfig(ShapeConfig::Point); }
        else if (name == "Лінія") { restored = new LineShape(); restored->SetConfig(ShapeConfig::Line); }
        else if (name == "Прямокутник") { restored = new RectangleShape(); restored->SetConfig(ShapeConfig::Rectangle); }
        else if (name == "Еліпс") { restored = new EllipseShape(); restored->SetConfig(ShapeConfig::Ellipse); }
        else if (name == "Гантель") { restored = new OOLineShape(); restored->SetConfig(ShapeConfig::OOLine); }
        else if (name == "Паралелепіпед") { restored = new ParalelepipedShape(); restored->SetConfig(ShapeConfig::Paralelepiped); }

        if (restored) {
            restored->Set_1(x1, y1);
            restored->Set_2(x2, y2);
            m_shapes[idx] = restored;
            if (m_onShapeAdded) m_onShapeAdded(idx, restored->GetName(), x1, y1, x2, y2);
            idx++;
        }
    }
    return true;
}

void MyEditor::onMousePress(QMouseEvent *event) {
    m_selectedShapeIndex = -1;
    if (!m_currentTool || event->button() != Qt::LeftButton) return;

    int freeIdx = -1;
    for (int i = 0; i < SHAPE_COUNT; ++i) {
        if (m_shapes[i] == nullptr) { freeIdx = i; break; }
    }
    if (freeIdx == -1) {
        QMessageBox::warning(nullptr, "Масив заповнено", "Досягнуто ліміт кількості фігур!");
        return;
    }

    Shape* created = m_currentTool->OnMousePress(event);
    if (created) {
        m_shapes[freeIdx] = created;
        if (m_currentTool->getActiveShape() == nullptr) {
            notifyShapeAdded(freeIdx);
            m_pendingShapeIndex = -1;
        } else {
            m_pendingShapeIndex = freeIdx;
        }
    }
}

void MyEditor::onMouseMove(QMouseEvent *event) {
    if (m_currentTool) m_currentTool->OnMouseMove(event);
}

void MyEditor::onMouseRelease(QMouseEvent *event) {
    if (m_currentTool) m_currentTool->OnMouseRelease(event);
    if (m_pendingShapeIndex != -1) {
        notifyShapeAdded(m_pendingShapeIndex);
        m_pendingShapeIndex = -1;
    }
}

void MyEditor::onDraw(QPainter *painter) {
    Shape* activeRubber = m_currentTool ? m_currentTool->getActiveShape() : nullptr;
    for (int i = 0; i < SHAPE_COUNT; ++i) {
        if (m_shapes[i]) {
            bool isRubber = (m_shapes[i] == activeRubber) || (i == m_selectedShapeIndex);
            m_shapes[i]->Draw(painter, isRubber);
        }
    }
}
