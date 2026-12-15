#include "mainwindow.h"
#include <QToolBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(800, 600);
    setWindowTitle("Лаб.№ 2");
    paintWidget = new PaintWidget(this);
    this->setCentralWidget(paintWidget);

    QMenuBar* mainMenuBar = this->menuBar();
    QMenu *fileMenu = mainMenuBar->addMenu("Файл");
    objMenu = mainMenuBar->addMenu("Об’єкти");
    QMenu *helpMenu = mainMenuBar->addMenu("Довідка");

    QAction* pointAction = new QAction("Крапка", this);
    QAction* lineAction  = new QAction("Лінія", this);
    QAction* rectAction  = new QAction("Прямокутник", this);
    QAction* ellAction   = new QAction("Еліпс", this);

    pointAction->setCheckable(true);
    lineAction->setCheckable(true);
    rectAction->setCheckable(true);
    ellAction->setCheckable(true);

    pointAction->setData(Point);
    lineAction->setData(Line);
    rectAction->setData(Rectangle);
    ellAction->setData(Ellipse);

    objMenu->addAction(pointAction);
    objMenu->addAction(lineAction);
    objMenu->addAction(rectAction);
    objMenu->addAction(ellAction);

    connect(pointAction, &QAction::triggered, this, &MainWindow::onSelectPoint);
    connect(lineAction,  &QAction::triggered, this, &MainWindow::onSelectLine);
    connect(rectAction,  &QAction::triggered, this, &MainWindow::onSelectRectangle);
    connect(ellAction,   &QAction::triggered, this, &MainWindow::onSelectEllipse);

    connect(objMenu, &QMenu::aboutToShow, this, &MainWindow::onPrepareMenu);
}

MainWindow::~MainWindow()
{
}

void MainWindow::onPrepareMenu()
{
    ShapeType activeType = paintWidget->getShapeType();
    QList<QAction*> actions = objMenu->actions();

    for (QAction* action : actions) {
        if (!action->data().isNull()) {
            ShapeType actionType = (ShapeType)action->data().toInt();
            action->setChecked(actionType == activeType);
        }
    }
}

void MainWindow::onSelectPoint() {
    paintWidget->setShapeType(ShapeType::Point);
}

void MainWindow::onSelectLine() {
    paintWidget->setShapeType(ShapeType::Line);
}

void MainWindow::onSelectRectangle() {
    paintWidget->setShapeType(ShapeType::Rectangle);
}

void MainWindow::onSelectEllipse() {
    paintWidget->setShapeType(ShapeType::Ellipse);
}
