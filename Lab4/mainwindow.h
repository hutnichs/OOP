#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QActionGroup>
#include "paintWidget.h"

#define isCheckable true

class MainWindow : public QMainWindow{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onSelectPoint();
    void onSelectLine();
    void onSelectRectangle();
    void onSelectEllipse();
    void onSelectOOLine();
    void onSelectCube();

private:
    PaintWidget* paintWidget;
    QActionGroup* toolGroup;

    QAction* pointAction;
    QAction* lineAction;
    QAction* rectAction;
    QAction* ellAction;
    QAction* oolineAction;
    QAction* cubeAction;
};
#endif // MAINWINDOW_H
