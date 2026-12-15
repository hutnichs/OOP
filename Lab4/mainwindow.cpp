#include "mainwindow.h"
#include <QToolBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(800, 600);
    setWindowTitle("Лаб.№ 4");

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
    oolineAction= new QAction(QIcon(":/icons/ooline.png"), "Гантеля", this);
    cubeAction  = new QAction(QIcon(":/icons/cube.png"), "Куб", this);

    pointAction->setToolTip("Це КРАПКА!!!");
    ellAction  ->setToolTip("Ооо! Еліпс!!!");
    cubeAction ->setToolTip("То є Куб!");

    pointAction->setCheckable(isCheckable);
    lineAction ->setCheckable(isCheckable);
    rectAction ->setCheckable(isCheckable);
    ellAction  ->setCheckable(isCheckable);
    oolineAction->setCheckable(isCheckable);
    cubeAction ->setCheckable(isCheckable);

    if(isCheckable){
        toolGroup = new QActionGroup(this);
        toolGroup->setExclusive(true);
        toolGroup->addAction(pointAction);
        toolGroup->addAction(lineAction);
        toolGroup->addAction(rectAction);
        toolGroup->addAction(ellAction);
        toolGroup->addAction(oolineAction);
        toolGroup->addAction(cubeAction);
    }

    objMenu->addAction(pointAction);
    objMenu->addAction(lineAction);
    objMenu->addAction(rectAction);
    objMenu->addAction(ellAction);
    objMenu->addAction(oolineAction);
    objMenu->addAction(cubeAction);

    mainToolBar->addAction(pointAction);
    mainToolBar->addAction(lineAction);
    mainToolBar->addAction(rectAction);
    mainToolBar->addAction(ellAction);
    mainToolBar->addAction(oolineAction);
    mainToolBar->addAction(cubeAction);

    connect(pointAction, &QAction::triggered, this, &MainWindow::onSelectPoint);
    connect(lineAction,  &QAction::triggered, this, &MainWindow::onSelectLine);
    connect(rectAction,  &QAction::triggered, this, &MainWindow::onSelectRectangle);
    connect(ellAction,   &QAction::triggered, this, &MainWindow::onSelectEllipse);
    connect(oolineAction,&QAction::triggered, this, &MainWindow::onSelectOOLine);
    connect(cubeAction,  &QAction::triggered, this, &MainWindow::onSelectCube);
}

MainWindow::~MainWindow()
{
}

void MainWindow::onSelectPoint() {
    paintWidget->setShapeType(ShapeType::Point);
    setWindowTitle("Ставимо Крапки");
}

void MainWindow::onSelectLine() {
    paintWidget->setShapeType(ShapeType::Line);
    setWindowTitle("Проводимо Лінії");
}

void MainWindow::onSelectRectangle() {
    paintWidget->setShapeType(ShapeType::Rectangle);
    setWindowTitle("Креслимо Прямокутники");
//    rectAction->setChecked(false);
}

void MainWindow::onSelectEllipse() {
    paintWidget->setShapeType(ShapeType::Ellipse);
    setWindowTitle("Зображаємо Еліпси");
}

void MainWindow::onSelectOOLine(){
    paintWidget->setShapeType(ShapeType::OOLine);
    setWindowTitle("Малюємо Гантелі");
}

void MainWindow::onSelectCube(){
    paintWidget->setShapeType(ShapeType::Cube);
    setWindowTitle("Створюємо Куб");
}
