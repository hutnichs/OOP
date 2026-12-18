#ifndef MY_EDITOR_H
#define MY_EDITOR_H

#include <QMouseEvent>
#include <QPainter>
#include <QString>
#include <functional>
#include "shapetypes.h"
#include "shape_editor.h"
#include "shape.h"

class MyEditor {
public:
    using ShapeAddedCallback = std::function<void(int, const QString&, long, long, long, long)>;

private:
    static MyEditor* m_instance;
    static const int SHAPE_COUNT = 20;
    Shape* m_shapes[SHAPE_COUNT];

    ShapeEditor* m_currentTool;
    ShapeType m_currentType;
    ShapeAddedCallback m_onShapeAdded;

    int m_pendingShapeIndex;
    int m_selectedShapeIndex;
    QString m_logFilePath = "shapes_data.txt";

    MyEditor();
    ~MyEditor();
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

    void clearShapesArray();
    void notifyShapeAdded(int index);
    void appendShapeToFile(Shape* shape) const;

public:
    static MyEditor* getInstance();
    static void destroyInstance();

    void setShapeAddedCallback(ShapeAddedCallback cb) { m_onShapeAdded = cb; }
    void setShapeType(ShapeType type);
    ShapeType getShapeType() const { return m_currentType; }
    void setSelectedShapeIndex(int index) { m_selectedShapeIndex = index; }

    bool getShapeInfo(int index, QString& name, long& x1, long& y1, long& x2, long& y2) const;
    void updateShapeCoords(int index, long x1, long y1, long x2, long y2);
    void removeShapeAt(int index);

    bool loadFromFile(const QString& filePath);

    void onMousePress(QMouseEvent *event);
    void onMouseMove(QMouseEvent *event);
    void onMouseRelease(QMouseEvent *event);
    void onDraw(QPainter *painter);
};

#endif // MY_EDITOR_H
