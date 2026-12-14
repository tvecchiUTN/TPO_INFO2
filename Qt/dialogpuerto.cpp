#include "dialogpuerto.h"
#include "ui_dialogpuerto.h"
#include <QSerialPortInfo>
#include <QRandomGenerator>
#include <algorithm>
#include <algorithm>
#include <QEasingCurve>
#include <QPoint>
#include <QRandomGenerator>

DialogPuerto::DialogPuerto(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogPuerto)
{
    ui->setupUi(this);
    ui->btnConectar->installEventFilter(this);
    m_animBoton = new QPropertyAnimation(ui->btnConectar, "pos", this);
    m_animBoton->setDuration(320);
    m_animBoton->setEasingCurve(QEasingCurve::OutCubic);
    setWindowTitle("Configuración de Puerto Serie - Ascensor");


    const auto infos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : infos) {
        ui->comboBoxPuertos->addItem(info.portName());
    }

    connect(ui->btnConectar, &QPushButton::clicked, this, &DialogPuerto::onConectarClicked);
}
bool DialogPuerto::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->btnConectar && event->type() == QEvent::Enter) {
        moverBotonAleatoriamente();
    }
    return QDialog::eventFilter(watched, event);
}

void DialogPuerto::moverBotonAleatoriamente()
{
    if (m_escapes >= m_maxEscapes) {
        return;
    }

    m_escapes++;

    const int margen = 80;
    const int maxX = width() - ui->btnConectar->width() - margen;
    const int maxY = height() - ui->btnConectar->height() - margen;

    if (maxX <= margen || maxY <= margen) {
        return;
    }

    const int nuevoX = QRandomGenerator::global()->bounded(margen, maxX + 1);
    const int nuevoY = QRandomGenerator::global()->bounded(margen, maxY + 1);

    m_animBoton->stop();
    m_animBoton->setStartValue(ui->btnConectar->pos());
    m_animBoton->setEndValue(QPoint(nuevoX, nuevoY));
    m_animBoton->start();

    if (m_escapes >= m_maxEscapes) {
        ui->btnConectar->setText("¡Bueno, dale!");
    }
}

DialogPuerto::~DialogPuerto()
{
    delete ui;
}

QString DialogPuerto::obtenerPuertoSeleccionado() const
{
    return ui->comboBoxPuertos->currentText();
}

void DialogPuerto::onConectarClicked()
{
    if (!ui->comboBoxPuertos->currentText().isEmpty()) {
        accept();
    }
}
