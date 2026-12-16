#include "mainwindow.h"
#include <QGuiApplication>
#include <QScreen>
#include <QClipboard>
#include <QRegularExpression>
#include <QHeaderView>
#include <algorithm>
#include <cmath>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    SetWindowTextW((HWND)winId(), TITLE_OBJ3);

    QRect screen = QGuiApplication::primaryScreen()->availableGeometry();
    int w = screen.width() / 2 - 20;
    int h = screen.height() - 230;
    setGeometry(screen.width() / 2 + 10, 220, w, h);

    tableWidget = new QTableWidget(this);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    setCentralWidget(tableWidget);
}

bool MainWindow::nativeEvent(const QByteArray &eventType, void *message, long *result) {
    if (eventType == "windows_generic_MSG") {
        MSG *msg = static_cast<MSG*>(message);
        if (msg->message == WM_OBJ3_START) {
            processClipboard((HWND)msg->wParam);
            *result = 0;
            return true;
        }
    }
    return QMainWindow::nativeEvent(eventType, message, result);
}

void MainWindow::processClipboard(HWND senderHwnd) {
    QClipboard *clipboard = QGuiApplication::clipboard();
    QString text = clipboard->text();

    QStringList tokens = text.split(QRegularExpression("\\s+"), QString::SkipEmptyParts);
    QVector<double> data;
    data.reserve(tokens.size());

    for (const QString &tok : tokens) {
        bool ok = false;
        double val = tok.toDouble(&ok);
        if (ok) data.append(val);
    }

    std::sort(data.begin(), data.end());

    int cols = 5;
    int rows = std::ceil(static_cast<double>(data.size()) / cols);
    tableWidget->clear();
    tableWidget->setRowCount(rows);
    tableWidget->setColumnCount(cols);

    for (int i = 0; i < data.size(); ++i) {
        int r = i / cols;
        int c = i % cols;
        tableWidget->setItem(r, c, new QTableWidgetItem(QString::number(data[i], 'f', 4)));
    }

    if (senderHwnd) {
        PostMessageW(senderHwnd, WM_OBJ3_READY, 0, 0);
    }
}

