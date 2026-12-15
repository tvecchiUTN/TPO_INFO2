#include "dialogpuerto.h"
#include "ui_dialogpuerto.h"
#include <QSerialPortInfo>
#include <QRandomGenerator>
#include <QMessageBox>
//#include <algorithm>
#include <QSerialPort>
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

QSerialPort* DialogPuerto::obtenerPuertoSerial() const
{
    return m_serial;
}

void DialogPuerto::onConectarClicked()
{
    QString puertoElegido = ui->comboBoxPuertos->currentText();
    if(puertoElegido.isEmpty())
    {
        return;
    }

    m_serial = new QSerialPort(this);
    m_serial->setPortName(puertoElegido);
    m_serial->setBaudRate(QSerialPort::Baud9600);
    m_serial->setDataBits(QSerialPort::Data8);
    m_serial->setParity(QSerialPort::NoParity);
    m_serial->setStopBits(QSerialPort::OneStop);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);

    connect(m_serial, &QSerialPort::readyRead, this, &DialogPuerto::leerHandshake);

    if(m_serial->open(QIODevice::ReadWrite))
    {
        qDebug() << "Puerto abierto, esperando handshake ['&', '0', '4', '#']";

        ui->comboBoxPuertos->setEnabled(false);

        ui->btnConectar->setEnabled(false);

        ui->label_2->setText("Esperando handshake");
    }
    else
    {
        qDebug() << "Error al abrir puerto" << m_serial->errorString();
        QMessageBox::warning(this, "Error de puerto serie", // Muestra aviso si el puerto está ocupado o inaccesible
                             "No se pudo abrir " + puertoElegido + ":\n" + m_serial->errorString());
        delete m_serial;    // Libera el objeto fallido
        m_serial = nullptr;
    }
}

void DialogPuerto::leerHandshake()
{
    m_bufferRecepcion.append(m_serial->readAll());

    while (m_bufferRecepcion.size() >= 4) {
        int idxInicio = m_bufferRecepcion.indexOf('&'); // Localiza la cabecera '&'

        if (idxInicio == -1) {         // Si no existe ningún '&' en el buffer
            m_bufferRecepcion.clear(); // Descarta bytes basura
            break;                     // Sale del bucle esperando nuevos bytes
        }

        if (idxInicio > 0) {                        // Si hay basura antes de '&'
            m_bufferRecepcion.remove(0, idxInicio); // Alinea '&' en la posición 0
        }

        if (m_bufferRecepcion.size() < 4) { // Si tras alinear quedaron menos de 4 bytes
            break;                          // Espera el resto de la trama en el próximo readyRead
        }

        // Comprueba si los 4 bytes coinciden exactamente con ['&', '0', '4', '#']
        if (m_bufferRecepcion.at(1) == '0' &&
            m_bufferRecepcion.at(2) == '4' &&
            m_bufferRecepcion.at(3) == '#') {

            m_bufferRecepcion.remove(0, 4); // Limpia los 4 bytes del handshake del buffer

            // Construye la trama de confirmación ['&', 'O', 'K', '#']
            QByteArray tramaOK;
            tramaOK.append('&'); // Byte 0: inicio de trama
            tramaOK.append('O'); // Byte 1: carácter 'O'
            tramaOK.append('K'); // Byte 2: carácter 'K'
            tramaOK.append('#'); // Byte 3: fin de trama

            m_serial->write(tramaOK); // Envía ['&', 'O', 'K', '#'] al microcontrolador
            qDebug() << "Handshake recibido ['&', '0', '4', '#']. Respuesta enviada:" << tramaOK;

            // Desconecta este diálogo de readyRead para que MainWindow tome el control exclusivo
            disconnect(m_serial, &QSerialPort::readyRead, this, &DialogPuerto::leerHandshake);

            accept(); // Cierra DialogPuerto con resultado QDialog::Accepted para abrir MainWindow
            return;   // Sale del método inmediatamente
        } else {
            // Si el paquete de 4 bytes no era ['&', '0', '4', '#'], descarta el primer byte y sigue buscando
            m_bufferRecepcion.remove(0, 1);
        }
    }
}
