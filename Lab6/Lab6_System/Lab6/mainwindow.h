#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QCloseEvent>
#include "common.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    bool nativeEvent(const QByteArray &eventType, void *message, long *result) override;
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onStartTask();

private:
    HWND ensureProcessRunning(const wchar_t* windowTitle, const QString& exeName);
    void sendParamsToObject2(HWND hwndObj2);

    QLabel *statusLabel;
    TaskParams currentParams;
};
#endif // MAINWINDOW_H
