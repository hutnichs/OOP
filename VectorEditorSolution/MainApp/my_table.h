#ifndef MY_TABLE_H
#define MY_TABLE_H

#include <QDialog>
#include <QTableWidget>
#include <QPushButton>
#include <QCloseEvent>
#include <QKeyEvent>

class MyTable : public QDialog {
    Q_OBJECT
private:
    QTableWidget* m_tableWidget;
    QPushButton* m_deleteBtn;

protected:
    void closeEvent(QCloseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void onDeleteClicked();

public:
    explicit MyTable(QWidget *parent = nullptr);
    ~MyTable() override;

public slots:
    void addShapeRecord(int shapeIndex, const QString& shapeName, long x1, long y1, long x2, long y2);
    void updateShapeRecord(int shapeIndex, long x1, long y1, long x2, long y2);
    void clearTable();
    void clearSelection();

signals:
    void windowClosed();
    void shapeSelected(int shapeIndex);
    void shapeDeleted(int shapeIndex);
};

#endif // MY_TABLE_H
