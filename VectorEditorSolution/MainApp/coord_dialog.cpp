#include "coord_dialog.h"
#include <QFormLayout>

CoordDialog::CoordDialog(QWidget *parent) : QDialog(parent), m_currentIndex(-1) {
    setWindowTitle("Редактор координат");
    setFixedSize(260, 220);

    m_shapeNameLabel = new QLabel("Фігуру не обрано", this);
    auto makeSpin = [this]() {
        QSpinBox* sb = new QSpinBox(this);
        sb->setRange(-5000, 5000);
        sb->setEnabled(false);
        return sb;
    };

    m_x1Spin = makeSpin();
    m_y1Spin = makeSpin();
    m_x2Spin = makeSpin();
    m_y2Spin = makeSpin();

    m_applyBtn = new QPushButton("Застосувати", this);
    m_applyBtn->setEnabled(false);

    QFormLayout* form = new QFormLayout(this);
    form->addRow("Об'єкт:", m_shapeNameLabel);
    form->addRow("X1:", m_x1Spin);
    form->addRow("Y1:", m_y1Spin);
    form->addRow("X2:", m_x2Spin);
    form->addRow("Y2:", m_y2Spin);
    form->addRow(m_applyBtn);
    setLayout(form);

    connect(m_applyBtn, &QPushButton::clicked, this, &CoordDialog::onApplyClicked);
}

CoordDialog::~CoordDialog() {}

void CoordDialog::setShapeData(int index, const QString& name, long x1, long y1, long x2, long y2) {
    m_currentIndex = index;
    bool active = (index >= 0);

    m_x1Spin->setEnabled(active);
    m_y1Spin->setEnabled(active);
    m_x2Spin->setEnabled(active);
    m_y2Spin->setEnabled(active);
    m_applyBtn->setEnabled(active);

    if (active) {
        m_shapeNameLabel->setText(QString("%1 [%2]").arg(name).arg(index));
        m_x1Spin->setValue(x1);
        m_y1Spin->setValue(y1);
        m_x2Spin->setValue(x2);
        m_y2Spin->setValue(y2);
    } else {
        m_shapeNameLabel->setText("Фігуру не обрано");
        m_x1Spin->setValue(0); m_y1Spin->setValue(0);
        m_x2Spin->setValue(0); m_y2Spin->setValue(0);
    }
}

void CoordDialog::onApplyClicked() {
    if (m_currentIndex >= 0) {
        emit coordsChanged(m_currentIndex, m_x1Spin->value(), m_y1Spin->value(), m_x2Spin->value(), m_y2Spin->value());
    }
}

void CoordDialog::closeEvent(QCloseEvent *event) {
    emit windowClosed();
    QDialog::closeEvent(event);
}
