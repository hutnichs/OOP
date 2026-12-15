#include "mainwindow.h"
#include "my_editor.h"
#include <QToolBar>
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(800, 600);
    setWindowTitle("Лаб.№ 5");

    paintWidget = new PaintWidget(this);
    this->setCentralWidget(paintWidget);

     m_tableWindow = new MyTable(this);

    QMenuBar* mainMenuBar = this->menuBar();

    QMenu *fileMenu = mainMenuBar->addMenu("Файл");
    QMenu *objMenu = mainMenuBar->addMenu("Об’єкти");
    QMenu *helpMenu = mainMenuBar->addMenu("Довідка");
    QMenu* tableMenu = mainMenuBar->addMenu("Таблиця");

    QAction* loadAction = new QAction("Завантажити з файлу...", this);
    loadAction->setShortcut(QKeySequence::Open);
    fileMenu->addAction(loadAction);
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoadFromFile);


    QToolBar* mainToolBar = this->addToolBar("Панель інструментів");
    mainToolBar->setIconSize(QSize(24, 24));
    mainToolBar->setMovable(false);

    pointAction = new QAction(QIcon(":/icons/point.png"), "Крапка", this);
    lineAction  = new QAction(QIcon(":/icons/line.png"), "Лінія", this);
    rectAction  = new QAction(QIcon(":/icons/rectangle.png"), "Прямокутник", this);
    ellAction   = new QAction(QIcon(":/icons/ellipse.png"), "Еліпс", this);
    oolineAction= new QAction(QIcon(":/icons/ooline.png"), "Гантеля", this);
    cubeAction  = new QAction(QIcon(":/icons/cube.png"), "Куб", this);

    m_tableAction = new QAction("Таблиця фігур", this);

    pointAction->setToolTip("Це КРАПКА!!!");
    ellAction  ->setToolTip("Ооо! Еліпс!!!");
    cubeAction ->setToolTip("То є Куб!");

    pointAction->setCheckable(isCheckable);
    lineAction ->setCheckable(isCheckable);
    rectAction ->setCheckable(isCheckable);
    ellAction  ->setCheckable(isCheckable);
    oolineAction->setCheckable(isCheckable);
    cubeAction ->setCheckable(isCheckable);

    m_tableAction->setCheckable(true);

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

    tableMenu->addAction(m_tableAction);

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

    connect(m_tableAction, &QAction::toggled, this, &MainWindow::onToggleTable);
    connect(m_tableWindow, &MyTable::windowClosed, this, &MainWindow::onTableClosed);

    MyEditor::getInstance()->setShapeAddedCallback(
        [this](int index, const QString& name, long x1, long y1, long x2, long y2) {
            if (m_tableWindow) {
                m_tableWindow->addShapeRecord(index, name, x1, y1, x2, y2);
            }
        }
    );

    connect(m_tableWindow, &MyTable::shapeSelected, this, [this](int index) {
        MyEditor::getInstance()->setSelectedShapeIndex(index);
        if (paintWidget != nullptr) {
            paintWidget->update();
        }
    });

    connect(m_tableWindow, &MyTable::shapeDeleted, this, [this](int index) {
        MyEditor::getInstance()->removeShapeAt(index);
        if (paintWidget != nullptr) {
            paintWidget->update();
        }
    });

}

MainWindow::~MainWindow()
{
}

void MainWindow::onSelectPoint() {
    if (MyEditor::getInstance()) {
        MyEditor::getInstance()->setShapeType(ShapeType::Point);
        setWindowTitle("Ставимо Крапки");
    }
}

void MainWindow::onSelectLine() {
    if (MyEditor::getInstance()) {
        MyEditor::getInstance()->setShapeType(ShapeType::Line);
        setWindowTitle("Проводимо Лінії");
    }
}

void MainWindow::onSelectRectangle() {
    if (MyEditor::getInstance()) {
        MyEditor::getInstance()->setShapeType(ShapeType::Rectangle);
        setWindowTitle("Креслимо Прямокутники");
    }
}

void MainWindow::onSelectEllipse() {
    if (MyEditor::getInstance()) {
        MyEditor::getInstance()->setShapeType(ShapeType::Ellipse);
        setWindowTitle("Зображаємо Еліпси");
    }
}

void MainWindow::onSelectOOLine(){
    if (MyEditor::getInstance()) {
        MyEditor::getInstance()->setShapeType(ShapeType::OOLine);
        setWindowTitle("Малюємо Гантелі");
    }
}

void MainWindow::onSelectCube(){
    if (MyEditor::getInstance()) {
        MyEditor::getInstance()->setShapeType(ShapeType::Cube);
        setWindowTitle("Створюємо Куб");
    }
}

void MainWindow::onToggleTable(bool checked) {
    if (checked) {
        m_tableWindow->show();
        m_tableWindow->raise();
        m_tableWindow->activateWindow();
    } else {
        m_tableWindow->hide();
    }
}

void MainWindow::onTableClosed() {
    m_tableAction->blockSignals(true);
    m_tableAction->setChecked(false);
    m_tableAction->blockSignals(false);
}

void MainWindow::onLoadFromFile() {
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Завантажити фігури з файлу",
        "",
        "Текстові файли (*.txt);;Усі файли (*.*)"
    );

    if (fileName.isEmpty()) return;
    if (m_tableWindow != nullptr) {
        m_tableWindow->clearTable();
    }
    if (MyEditor::getInstance()->loadFromFile(fileName)) {
        if (paintWidget != nullptr) {
            paintWidget->update();
        }
    } else {
        QMessageBox::critical(this, "Помилка", "Не вдалося відкрити файл для читання!");
    }
}



