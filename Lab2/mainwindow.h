#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QActionGroup> // Для взаємовиключного натискання кнопок
#include "paintWidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onSelectPoint();
    void onSelectLine();
    void onSelectRectangle();
    void onSelectEllipse();
private slots:
    void onPrepareMenu();

private:
    QMenu* objMenu;    // Зберігаємо вказівник на саме меню фігур
    PaintWidget* paintWidget;
};

#endif // MAINWINDOW_H

