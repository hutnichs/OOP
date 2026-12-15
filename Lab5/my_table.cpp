#include "my_table.h"
#include <QHeaderView>

MyTable::MyTable(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Список фігур");
    resize(520, 300);

    m_tableWidget = new QTableWidget(0, 5, this);

    QStringList headers = { "Назва", "x1", "y1", "x2", "y2" };
    m_tableWidget->setHorizontalHeaderLabels(headers);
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
        QList<QTableWidgetItem*> selectedItems = m_tableWidget->selectedItems();
        if (selectedItems.isEmpty()) {
            m_deleteBtn->setEnabled(false);
            emit shapeSelected(-1);
            return;
        }

        m_deleteBtn->setEnabled(true);
        int row = selectedItems.first()->row();
        QTableWidgetItem* firstColItem = m_tableWidget->item(row, 0);
        if (firstColItem != nullptr) {
            emit shapeSelected(firstColItem->data(Qt::UserRole).toInt());
        }
    });
}
void MyTable::onDeleteClicked() {
    QList<QTableWidgetItem*> selectedItems = m_tableWidget->selectedItems();
    if (selectedItems.isEmpty()) return;

    int row = selectedItems.first()->row();
    QTableWidgetItem* firstColItem = m_tableWidget->item(row, 0);
    if (firstColItem != nullptr) {
        int shapeIndex = firstColItem->data(Qt::UserRole).toInt();
        m_tableWidget->removeRow(row);
        emit shapeDeleted(shapeIndex);
    }
}

void MyTable::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Delete) {
        onDeleteClicked();
        return;
    }
    QDialog::keyPressEvent(event);
}

void MyTable::clearSelection() {
    m_tableWidget->clearSelection();
}

void MyTable::clearTable() {
    m_tableWidget->setRowCount(0);
    m_deleteBtn->setEnabled(false);
}


MyTable::~MyTable() {}

void MyTable::addShapeRecord(int shapeIndex, const QString& shapeName, long x1, long y1, long x2, long y2) {
    int newRow = m_tableWidget->rowCount();
    m_tableWidget->insertRow(newRow);

    QTableWidgetItem* nameItem = new QTableWidgetItem(shapeName);
    nameItem->setData(Qt::UserRole, shapeIndex);

    m_tableWidget->setItem(newRow, 0, nameItem);
    m_tableWidget->setItem(newRow, 1, new QTableWidgetItem(QString::number(x1)));
    m_tableWidget->setItem(newRow, 2, new QTableWidgetItem(QString::number(y1)));
    m_tableWidget->setItem(newRow, 3, new QTableWidgetItem(QString::number(x2)));
    m_tableWidget->setItem(newRow, 4, new QTableWidgetItem(QString::number(y2)));
    m_tableWidget->scrollToBottom();
}

void MyTable::closeEvent(QCloseEvent *event) {
    emit windowClosed();
    QDialog::closeEvent(event);
}
