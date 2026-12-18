#include "mainwindow.h"
#include "my_editor.h"
#include <QMenuBar>
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    resize(850, 600);
    setWindowTitle("Векторний редактор (ShapesLib.dll + Немодальні діалоги)");

    m_paintWidget = new PaintWidget(this);
    setCentralWidget(m_paintWidget);

    m_tableWindow = new MyTable(this);
    m_coordDialog = new CoordDialog(this);

    QMenu* fileMenu = menuBar()->addMenu("Файл");
    QAction* loadAct = new QAction("Завантажити з файлу...", this);
    loadAct->setShortcut(QKeySequence::Open);
    fileMenu->addAction(loadAct);
    connect(loadAct, &QAction::triggered, this, &MainWindow::onLoadFromFile);

    m_shapesMenu = menuBar()->addMenu("Фігури");
    connect(m_shapesMenu, &QMenu::aboutToShow, this, &MainWindow::onPrepareShapesMenu);

    auto addShapeAction = [this](const QString& title, ShapeType type) {
        QAction* act = new QAction(title, this);
        act->setCheckable(true);
        act->setData(QVariant::fromValue(type));
        m_shapesMenu->addAction(act);
        connect(act, &QAction::triggered, this, [type]() {
            if (MyEditor::getInstance()) MyEditor::getInstance()->setShapeType(type);
        });
    };

    addShapeAction("Крапка", ShapeType::Point);
    addShapeAction("Лінія", ShapeType::Line);
    addShapeAction("Прямокутник", ShapeType::Rectangle);
    addShapeAction("Еліпс", ShapeType::Ellipse);
    addShapeAction("Гантель", ShapeType::OOLine);
    addShapeAction("Паралелепіпед", ShapeType::Paralelepiped);

    QMenu* windowsMenu = menuBar()->addMenu("Вікна");
    m_tableAction = new QAction("Таблиця фігур", this);
    m_tableAction->setCheckable(true);
    windowsMenu->addAction(m_tableAction);

    m_coordAction = new QAction("Редактор координат", this);
    m_coordAction->setCheckable(true);
    windowsMenu->addAction(m_coordAction);

    connect(m_tableAction, &QAction::toggled, this, &MainWindow::onToggleTable);
    connect(m_tableWindow, &MyTable::windowClosed, this, [this]() {
        m_tableAction->blockSignals(true);
        m_tableAction->setChecked(false);
        m_tableAction->blockSignals(false);
    });

    connect(m_coordAction, &QAction::toggled, this, &MainWindow::onToggleCoordDialog);
    connect(m_coordDialog, &CoordDialog::windowClosed, this, [this]() {
        m_coordAction->blockSignals(true);
        m_coordAction->setChecked(false);
        m_coordAction->blockSignals(false);
    });

    MyEditor::getInstance()->setShapeAddedCallback(
        [this](int idx, const QString& name, long x1, long y1, long x2, long y2) {
            m_tableWindow->addShapeRecord(idx, name, x1, y1, x2, y2);
        }
    );

    connect(m_paintWidget, &PaintWidget::canvasClicked, m_tableWindow, &MyTable::clearSelection);

    connect(m_tableWindow, &MyTable::shapeSelected, this, [this](int idx) {
        MyEditor::getInstance()->setSelectedShapeIndex(idx);
        m_paintWidget->update();

        QString name;
        long x1, y1, x2, y2;
        if (MyEditor::getInstance()->getShapeInfo(idx, name, x1, y1, x2, y2)) {
            m_coordDialog->setShapeData(idx, name, x1, y1, x2, y2);
        } else {
            m_coordDialog->setShapeData(-1, "", 0, 0, 0, 0);
        }
    });

    connect(m_tableWindow, &MyTable::shapeDeleted, this, [this](int idx) {
        MyEditor::getInstance()->removeShapeAt(idx);
        m_coordDialog->setShapeData(-1, "", 0, 0, 0, 0);
        m_paintWidget->update();
    });

    connect(m_coordDialog, &CoordDialog::coordsChanged, this, [this](int idx, long x1, long y1, long x2, long y2) {
        MyEditor::getInstance()->updateShapeCoords(idx, x1, y1, x2, y2);
        m_tableWindow->updateShapeRecord(idx, x1, y1, x2, y2);
        m_paintWidget->update();
    });
}

MainWindow::~MainWindow() {}

void MainWindow::onPrepareShapesMenu() {
    if (!MyEditor::getInstance()) return;
    ShapeType active = MyEditor::getInstance()->getShapeType();
    for (QAction* act : m_shapesMenu->actions()) {
        if (!act->data().isNull()) {
            act->setChecked(act->data().value<ShapeType>() == active);
        }
    }
}

void MainWindow::onLoadFromFile() {
    QString fileName = QFileDialog::getOpenFileName(this, "Завантажити фігури", "", "Текстові файли (*.txt);;Усі файли (*.*)");
    if (fileName.isEmpty()) return;

    m_tableWindow->clearTable();
    m_coordDialog->setShapeData(-1, "", 0, 0, 0, 0);

    if (MyEditor::getInstance()->loadFromFile(fileName)) {
        m_paintWidget->update();
    } else {
        QMessageBox::critical(this, "Помилка", "Не вдалося відкрити файл!");
    }
}

void MainWindow::onToggleTable(bool checked) {
    if (checked) { m_tableWindow->show(); m_tableWindow->raise(); }
    else m_tableWindow->hide();
}

void MainWindow::onToggleCoordDialog(bool checked) {
    if (checked) { m_coordDialog->show(); m_coordDialog->raise(); }
    else m_coordDialog->hide();
}
