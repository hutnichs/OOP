#ifndef COORD_DIALOG_H
#define COORD_DIALOG_H

#include <QDialog>
#include <QSpinBox>
#include <QLabel>
#include <QPushButton>
#include <QCloseEvent>

class CoordDialog : public QDialog {
    Q_OBJECT
private:
    int m_currentIndex;
    QLabel* m_shapeNameLabel;
    QSpinBox *m_x1Spin, *m_y1Spin, *m_x2Spin, *m_y2Spin;
    QPushButton* m_applyBtn;

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onApplyClicked();

public:
    explicit CoordDialog(QWidget *parent = nullptr);
    ~CoordDialog() override;

public slots:
    void setShapeData(int index, const QString& name, long x1, long y1, long x2, long y2);

signals:
    void windowClosed();
    void coordsChanged(int index, long x1, long y1, long x2, long y2);
};

#endif // COORD_DIALOG_H
