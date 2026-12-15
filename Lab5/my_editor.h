#ifndef MY_EDITOR_H
#define MY_EDITOR_H

#include <QMouseEvent>
#include <QPainter>
#include "shapeTypes.h"
#include "shape.h"
#include "shape_editor.h"
#include <functional>

class MyEditor {
public:
    using ShapeAddedCallback = std::function<void(int, const QString&, long, long, long, long)>;
private:
    static MyEditor* m_instance;
    static const int SHAPE_COUNT = 100+10+1;
    static Shape* m_shapes[SHAPE_COUNT];
    ShapeEditor* m_currentTool;
    ShapeType m_currentType;

    MyEditor();
    ~MyEditor();

    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

    void clearShapesArray();
    ShapeAddedCallback m_onShapeAdded;
    int m_pendingShapeIndex;

    void notifyShapeAdded(int index);

    QString m_logFilePath = "shapes_data.txt";
    void appendShapeToFile(Shape* shape) const;

    int m_selectedShapeIndex;
public:
    void setSelectedShapeIndex(int index) { m_selectedShapeIndex = index; }
    void setFilePath(const QString& path) { m_logFilePath = path; }
    void setShapeAddedCallback(ShapeAddedCallback cb) { m_onShapeAdded = cb; }
    void removeShapeAt(int index);
    bool loadFromFile(const QString& filePath);
    static MyEditor* getInstance();
    static void destroyInstance();
    void setShapeType(ShapeType type);
    ShapeType getShapeType() const;
    void onMousePress(QMouseEvent *event);
    void onMouseMove(QMouseEvent *event);
    void onMouseRelease(QMouseEvent *event);
    void onDraw(QPainter *painter);
};

#endif // MY_EDITOR_H


