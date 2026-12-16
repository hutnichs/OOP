#include "mainwindow.h"
#include "paramdialog.h"
#include "common.h"
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QProcess>
#include <QCoreApplication>
#include <QThread>
#include <QMessageBox>
#include <QGuiApplication>
#include <QScreen>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    SetWindowTextW((HWND)winId(), TITLE_LAB6);

    QRect screen = QGuiApplication::primaryScreen()->availableGeometry();
    setGeometry(screen.width() / 2 - 200, 30, 400, 150);

    QMenu *workMenu = menuBar()->addMenu("Робота");
    QAction *startAct = new QAction("Виконати завдання...", this);
    workMenu->addAction(startAct);
    connect(startAct, &QAction::triggered, this, &MainWindow::onStartTask);

    statusLabel = new QLabel("Очікування запуску завдання через меню...", this);
    statusLabel->setAlignment(Qt::AlignCenter);
    setCentralWidget(statusLabel);
}

MainWindow::~MainWindow() {}

void MainWindow::onStartTask() {
    ParamDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        if (dlg.getMin() > dlg.getMax()) {
            QMessageBox::warning(this, "Помилка", "Min не може бути більшим за Max!");
            return;
        }
        currentParams.n = dlg.getN();
        currentParams.minVal = dlg.getMin();
        currentParams.maxVal = dlg.getMax();

        statusLabel->setText("Пошук / запуск Object2...");

        HWND hwndObj2 = ensureProcessRunning(TITLE_OBJ2, "Object2.exe");
        if (hwndObj2) {
            sendParamsToObject2(hwndObj2);
        } else {
            statusLabel->setText("Помилка запуску Object2.exe!");
        }
    }
}

HWND MainWindow::ensureProcessRunning(const wchar_t* windowTitle, const QString& exeName) {
    HWND hwnd = FindWindowW(nullptr, windowTitle);
    if (hwnd != nullptr) {
        return hwnd;
    }

    QString path = QCoreApplication::applicationDirPath() + "/" + exeName;
    if (!QProcess::startDetached(path)) {
        return nullptr;
    }

    for (int i = 0; i < 30; ++i) {
        QThread::msleep(100);
        hwnd = FindWindowW(nullptr, windowTitle);
        if (hwnd != nullptr) return hwnd;
    }
    return nullptr;
}

void MainWindow::sendParamsToObject2(HWND hwndObj2) {
    COPYDATASTRUCT cds;
    cds.dwData = 1;
    cds.cbData = sizeof(TaskParams);
    cds.lpData = &currentParams;

    statusLabel->setText("Передача параметрів в Object2...");
    SendMessageW(hwndObj2, WM_COPYDATA, (WPARAM)winId(), (LPARAM)&cds);
}

bool MainWindow::nativeEvent(const QByteArray &eventType, void *message, long *result) {
    if (eventType == "windows_generic_MSG") {
        MSG *msg = static_cast<MSG*>(message);

        if (msg->message == WM_OBJ2_READY) {
            statusLabel->setText("Object2 завершив роботу. Запуск Object3...");

            HWND hwndObj3 = ensureProcessRunning(TITLE_OBJ3, "Object3.exe");
            if (hwndObj3) {
                PostMessageW(hwndObj3, WM_OBJ3_START, (WPARAM)winId(), 0);
            } else {
                statusLabel->setText("Помилка запуску Object3.exe!");
            }
            *result = 0;
            return true;
        }
        else if (msg->message == WM_OBJ3_READY) {
            statusLabel->setText("Сеанс успішно завершено! Можна повторити.");
            activateWindow();
            raise();
            *result = 0;
            return true;
        }
    }
    return QMainWindow::nativeEvent(eventType, message, result);
}

void MainWindow::closeEvent(QCloseEvent *event) {
    HWND hwndObj2 = FindWindowW(nullptr, TITLE_OBJ2);
    if (hwndObj2) PostMessageW(hwndObj2, WM_CLOSE, 0, 0);

    HWND hwndObj3 = FindWindowW(nullptr, TITLE_OBJ3);
    if (hwndObj3) PostMessageW(hwndObj3, WM_CLOSE, 0, 0);

    event->accept();
}
