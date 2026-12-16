#ifndef PARAMDIALOG_H
#define PARAMDIALOG_H

#include <QDialog>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QFormLayout>
#include <QHBoxLayout>

class ParamDialog : public QDialog {
    Q_OBJECT
public:
    ParamDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Введення параметрів");

        spinN = new QSpinBox(this);
        spinN->setRange(1, 10000);
        spinN->setValue(20);

        spinMin = new QDoubleSpinBox(this);
        spinMin->setRange(-100000.0, 100000.0);
        spinMin->setValue(-50.0);

        spinMax = new QDoubleSpinBox(this);
        spinMax->setRange(-100000.0, 100000.0);
        spinMax->setValue(50.0);

        QPushButton *btnRun = new QPushButton("Виконати", this);
        QPushButton *btnCancel = new QPushButton("Escape", this);

        connect(btnRun, &QPushButton::clicked, this, &QDialog::accept);
        connect(btnCancel, &QPushButton::clicked, this, &QDialog::reject);

        QFormLayout *form = new QFormLayout;
        form->addRow("Кількість чисел (n):", spinN);
        form->addRow("Мінімум (Min):", spinMin);
        form->addRow("Максимум (Max):", spinMax);

        QHBoxLayout *btns = new QHBoxLayout;
        btns->addWidget(btnRun);
        btns->addWidget(btnCancel);
        form->addRow(btns);

        setLayout(form);
    }

    int getN() const { return spinN->value(); }
    double getMin() const { return spinMin->value(); }
    double getMax() const { return spinMax->value(); }

private:
    QSpinBox *spinN;
    QDoubleSpinBox *spinMin;
    QDoubleSpinBox *spinMax;
};
#endif // PARAMDIALOG_H

