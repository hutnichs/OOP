#include "mainwindow.h"
#include <QToolBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(800, 600);
    setWindowTitle("Лаб.№ 3");

    paintWidget = new PaintWidget(this);
    this->setCentralWidget(paintWidget);

    QMenuBar* mainMenuBar = this->menuBar();

    QMenu *fileMenu = mainMenuBar->addMenu("Файл");
    QMenu *objMenu = mainMenuBar->addMenu("Об’єкти");
    QMenu *helpMenu = mainMenuBar->addMenu("Довідка");

    QToolBar* mainToolBar = this->addToolBar("Панель інструментів");
    mainToolBar->setIconSize(QSize(24, 24));
    mainToolBar->setMovable(false);

    pointAction = new QAction(QIcon(":/icons/point.png"), "Крапка", this);
    lineAction  = new QAction(QIcon(":/icons/line.png"), "Лінія", this);
    rectAction  = new QAction(QIcon(":/icons/rectangle.png"), "Прямокутник", this);
    ellAction   = new QAction(QIcon(":/icons/ellipse.png"), "Еліпс", this);

    pointAction->setCheckable(isCheckable);
    lineAction->setCheckable(isCheckable);
    rectAction->setCheckable(isCheckable);
    ellAction->setCheckable(isCheckable);

    if(isCheckable){
        toolGroup = new QActionGroup(this);
        toolGroup->setExclusive(true);
        toolGroup->addAction(pointAction);
        toolGroup->addAction(lineAction);
        toolGroup->addAction(rectAction);
        toolGroup->addAction(ellAction);
    }

    objMenu->addAction(pointAction);
    objMenu->addAction(lineAction);
    objMenu->addAction(rectAction);
    objMenu->addAction(ellAction);

    mainToolBar->addAction(pointAction);
    mainToolBar->addAction(lineAction);
    mainToolBar->addAction(rectAction);
    mainToolBar->addAction(ellAction);

    connect(pointAction, &QAction::triggered, this, &MainWindow::onSelectPoint);
    connect(lineAction,  &QAction::triggered, this, &MainWindow::onSelectLine);
    connect(rectAction,  &QAction::triggered, this, &MainWindow::onSelectRectangle);
    connect(ellAction,   &QAction::triggered, this, &MainWindow::onSelectEllipse);
}

MainWindow::~MainWindow()
{
}

void MainWindow::onSelectPoint() {
    paintWidget->setShapeType(ShapeType::Point);
    setWindowTitle("Крапка");
}

void MainWindow::onSelectLine() {
    paintWidget->setShapeType(ShapeType::Line);
    setWindowTitle("Лінія");
}

void MainWindow::onSelectRectangle() {
    paintWidget->setShapeType(ShapeType::Rectangle);
    setWindowTitle("Прямокутник");
}

void MainWindow::onSelectEllipse() {
    paintWidget->setShapeType(ShapeType::Ellipse);
    setWindowTitle("Елліпс");
}
