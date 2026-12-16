#include "mainwindow.h"
#include <QGuiApplication>
#include <QScreen>
#include <QClipboard>
#include <QRandomGenerator>
#include <QHeaderView>
#include <cmath>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    SetWindowTextW((HWND)winId(), TITLE_OBJ2);

    QRect screen = QGuiApplication::primaryScreen()->availableGeometry();
    int w = screen.width() / 2 - 20;
    int h = screen.height() - 230;
    setGeometry(10, 220, w, h);

    tableWidget = new QTableWidget(this);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    setCentralWidget(tableWidget);
}

bool MainWindow::nativeEvent(const QByteArray &eventType, void *message, long *result) {
    if (eventType == "windows_generic_MSG") {
        MSG *msg = static_cast<MSG*>(message);
        if (msg->message == WM_COPYDATA) {
            COPYDATASTRUCT *cds = reinterpret_cast<COPYDATASTRUCT*>(msg->lParam);
            if (cds->cbData == sizeof(TaskParams)) {
                TaskParams params;
                memcpy(&params, cds->lpData, sizeof(TaskParams));
                processTask(params, (HWND)msg->wParam);
                *result = 1;
                return true;
            }
        }
    }
    return QMainWindow::nativeEvent(eventType, message, result);
}

void MainWindow::processTask(const TaskParams &params, HWND senderHwnd) {
    QVector<double> data;
    data.reserve(params.n);

    QStringList clipboardLines;
    auto *rng = QRandomGenerator::global();

    for (int i = 0; i < params.n; ++i) {
        double r = rng->generateDouble(); // [0.0, 1.0)
        double val = params.minVal + r * (params.maxVal - params.minVal);
        data.append(val);
        clipboardLines.append(QString::number(val, 'f', 4));
    }

    QClipboard *clipboard = QGuiApplication::clipboard();
    clipboard->setText(clipboardLines.join("\n"));

    int cols = 5;
    int rows = std::ceil(static_cast<double>(params.n) / cols);
    tableWidget->clear();
    tableWidget->setRowCount(rows);
    tableWidget->setColumnCount(cols);

    for (int i = 0; i < params.n; ++i) {
        int r = i / cols;
        int c = i % cols;
        tableWidget->setItem(r, c, new QTableWidgetItem(QString::number(data[i], 'f', 4)));
    }

    if (senderHwnd) {
        PostMessageW(senderHwnd, WM_OBJ2_READY, 0, 0);
    }
}
