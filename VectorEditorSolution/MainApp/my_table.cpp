#include "my_table.h"
#include <QVBoxLayout>
#include <QHeaderView>

MyTable::MyTable(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Список фігур");
    resize(500, 300);

    m_tableWidget = new QTableWidget(0, 5, this);
    m_tableWidget->setHorizontalHeaderLabels({ "Назва", "x1", "y1", "x2", "y2" });
    m_tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);

    m_deleteBtn = new QPushButton("Видалити виділену фігуру", this);
    m_deleteBtn->setEnabled(false);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(m_tableWidget);
    layout->addWidget(m_deleteBtn);
    setLayout(layout);

    connect(m_deleteBtn, &QPushButton::clicked, this, &MyTable::onDeleteClicked);

    connect(m_tableWidget, &QTableWidget::itemSelectionChanged, this, [this]() {
        QList<QTableWidgetItem*> selected = m_tableWidget->selectedItems();
        if (selected.isEmpty()) {
            m_deleteBtn->setEnabled(false);
            emit shapeSelected(-1);
            return;
        }
        m_deleteBtn->setEnabled(true);
        int row = selected.first()->row();
        QTableWidgetItem* item = m_tableWidget->item(row, 0);
        if (item) emit shapeSelected(item->data(Qt::UserRole).toInt());
    });
}

MyTable::~MyTable() {}

void MyTable::addShapeRecord(int shapeIndex, const QString& shapeName, long x1, long y1, long x2, long y2) {
    int row = m_tableWidget->rowCount();
    m_tableWidget->insertRow(row);

    QTableWidgetItem* nameItem = new QTableWidgetItem(shapeName);
    nameItem->setData(Qt::UserRole, shapeIndex);

    m_tableWidget->setItem(row, 0, nameItem);
    m_tableWidget->setItem(row, 1, new QTableWidgetItem(QString::number(x1)));
    m_tableWidget->setItem(row, 2, new QTableWidgetItem(QString::number(y1)));
    m_tableWidget->setItem(row, 3, new QTableWidgetItem(QString::number(x2)));
    m_tableWidget->setItem(row, 4, new QTableWidgetItem(QString::number(y2)));
    m_tableWidget->scrollToBottom();
}

void MyTable::updateShapeRecord(int shapeIndex, long x1, long y1, long x2, long y2) {
    for (int row = 0; row < m_tableWidget->rowCount(); ++row) {
        QTableWidgetItem* item = m_tableWidget->item(row, 0);
        if (item && item->data(Qt::UserRole).toInt() == shapeIndex) {
            m_tableWidget->item(row, 1)->setText(QString::number(x1));
            m_tableWidget->item(row, 2)->setText(QString::number(y1));
            m_tableWidget->item(row, 3)->setText(QString::number(x2));
            m_tableWidget->item(row, 4)->setText(QString::number(y2));
            break;
        }
    }
}

void MyTable::clearTable() {
    m_tableWidget->setRowCount(0);
    m_deleteBtn->setEnabled(false);
}

void MyTable::clearSelection() {
    m_tableWidget->clearSelection();
}

void MyTable::onDeleteClicked() {
    QList<QTableWidgetItem*> selected = m_tableWidget->selectedItems();
    if (selected.isEmpty()) return;

    int row = selected.first()->row();
    QTableWidgetItem* item = m_tableWidget->item(row, 0);
    if (item) {
        int idx = item->data(Qt::UserRole).toInt();
        m_tableWidget->removeRow(row);
        emit shapeDeleted(idx);
    }
}

void MyTable::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Delete) {
        onDeleteClicked();
        return;
    }
    QDialog::keyPressEvent(event);
}

void MyTable::closeEvent(QCloseEvent *event) {
    emit windowClosed();
    QDialog::closeEvent(event);
}
