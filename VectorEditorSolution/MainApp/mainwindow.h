#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenu>
#include <QAction>
#include "paintwidget.h"
#include "my_table.h"
#include "coord_dialog.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
private:
    PaintWidget* m_paintWidget;
    MyTable* m_tableWindow;
    CoordDialog* m_coordDialog;

    QMenu* m_shapesMenu;
    QAction* m_tableAction;
    QAction* m_coordAction;

private slots:
    void onPrepareShapesMenu();
    void onLoadFromFile();
    void onToggleTable(bool checked);
    void onToggleCoordDialog(bool checked);

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
};

#endif // MAINWINDOW_H
