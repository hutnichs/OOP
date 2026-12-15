#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QActionGroup>
#include "paintWidget.h"
#include "my_table.h"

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
private slots:
    void onToggleTable(bool checked);
    void onTableClosed();
    void onLoadFromFile();

private:
    PaintWidget* paintWidget;
    QActionGroup* toolGroup;

    QAction* pointAction;
    QAction* lineAction;
    QAction* rectAction;
    QAction* ellAction;
    QAction* oolineAction;
    QAction* cubeAction;
private:
    MyTable* m_tableWindow;
    QAction* m_tableAction;
};
#endif // MAINWINDOW_H
