#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPolygonF>
#include <QRegion>
#include <QDebug>
#include <QMessageBox>

MainWindow::MainWindow(QSerialPort* puertoSerial, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_serial = puertoSerial;
    if(m_serial)
    {
        m_serial->setParent(this);
        setWindowTitle("Control de Ascensor - Puerto: " + m_serial->portName());
        connect(m_serial, &QSerialPort::readyRead, this, &MainWindow::leerDatosSerial);
    }
    else
    {
        setWindowTitle("Control de Ascensor - Sin conexión"); // Título de respaldo si no hubiera puerto
        QMessageBox::warning(this, "Error de puerto serie", "No se recibió un puerto serie válido.");
    }

////////////////////////////////  BOTONERA DE MUSICA ///////////////////////
    QPolygonF trianguloDerecho;
    trianguloDerecho << QPointF(0,0)    // Punta superior (centro X, arriba Y)
                    << QPointF(0,20)    // Esquina inferior izquierda
                    << QPointF(20,10);   // Esquina inferior derecha

    // Creamos la región (máscara) y se la aplicamos al botón
    QRegion regionDerecho(trianguloDerecho.toPolygon());
    ui->pushButton_7->setMask(regionDerecho);

    QPolygonF trianguloIzquierdo;
    trianguloIzquierdo << QPointF(20,0)    // Punta superior (centro X, arriba Y)
                     << QPointF(20,20)    // Esquina inferior izquierda
                     << QPointF(0,10);   // Esquina inferior derecha

    // Creamos la región (máscara) y se la aplicamos al botón
    QRegion regionIzquierdo(trianguloIzquierdo.toPolygon());
    ui->pushButton_9->setMask(regionIzquierdo);

    // Habilitar para que el botón de pausa/play funcione como un interruptor
    ui->pushButton_8->setCheckable(true);

    // Texto inicial (Play)
    ui->pushButton_8->setText("▶");

    //Boton de pausar/reproducir
    // Conectar la señal toggled (se dispara cada vez que cambia su estado de presionado/liberado)
    connect(ui->pushButton_8, &QPushButton::toggled, this, [this](bool checked){
        if (checked) {
            // Cuando está "hundido" / activado
            ui->pushButton_8->setText("⏸"); // Cambia a pausa
            qDebug() << "Música de ascensor pausada.";
            enviarComandoMusica('0'); // ACÁ LLAMAS A TU FUNCIÓN DE PAUSAR LA MÚSICA
        } else {
            // Cuando vuelve a su estado normal
            ui->pushButton_8->setText("▶"); // Cambia a play
            qDebug() << "Reproduciendo música de ascensor...";
            // ACÁ LLAMAS A TU FUNCIÓN DE REPRODUCIR LA MÚSICA
            enviarComandoMusica('1');
        }
    });

    //Boton siguiente cancion
    connect(ui->pushButton_7, &QPushButton::clicked, this, [this](){
        qDebug() << "Comando musica: Siguiente musica";
        enviarComandoMusica('2');
    });

    //Boton anterior cancion
    connect(ui->pushButton_9, &QPushButton::clicked, this, [this](){
        qDebug() << "Comando musica: Anterior musica";
        enviarComandoMusica('3');
    });
//////////////////////////////////////////////////////////////////////////////////////////
///
///
///
///////////////////////CONFIGURACION DE PULSADORES///////////////////////////////////////
    // Nota: En mainwindow.ui los botones están asignados como:
    // pushButton_4 = "PB" (0), pushButton_6 = "P1" (1), pushButton_3 = "P2" (2), pushButton_5 = "P3" (3)
    connect(ui->pushButton_4, &QPushButton::clicked, this, [this](){enviarSeleccionPiso(0);});
    connect(ui->pushButton_6, &QPushButton::clicked, this, [this](){enviarSeleccionPiso(1);});
    connect(ui->pushButton_3, &QPushButton::clicked, this, [this](){enviarSeleccionPiso(2);});
    connect(ui->pushButton_5, &QPushButton::clicked, this, [this](){enviarSeleccionPiso(3);});

///////////////////////////////////////////////////////////////////////////////////////
///
///
///
///
///////////////////////MOVIMIENTO DEL ASCENSOR/////////////////////////
/**
    // --- CUANDO EL ASCENSOR SUBE ---
    // Enciende la flecha de arriba y apaga la de abajo
    ui->lblFlechaArriba->setStyleSheet("background-color: #00FF66; color: black; border-radius: 4px; font-weight: bold;"); // Luz verde encendida
    ui->lblFlechaAbajo->setStyleSheet("background-color: #222222; color: #444444; border-radius: 4px;"); // Apagada

    // --- CUANDO EL ASCENSOR BAJA ---
    // Enciende la flecha de abajo y apaga la de arriba
    ui->lblFlechaArriba->setStyleSheet("background-color: #222222; color: #444444; border-radius: 4px;"); // Apagada
    ui->lblFlechaAbajo->setStyleSheet("background-color: #00FF66; color: black; border-radius: 4px; font-weight: bold;"); // Luz verde encendida

    // --- CUANDO EL ASCENSOR LLEGA A DESTINO (Detenido) ---
    // Ambas apagadas
    ui->lblFlechaArriba->setStyleSheet("background-color: #222222; color: #444444; border-radius: 4px;");
    ui->lblFlechaAbajo->setStyleSheet("background-color: #222222; color: #444444; border-radius: 4px;");


    // --- ESTADO APAGADO (Triángulo gris oscuro) ---
    QString estiloApagado = "background-color: transparent; color: #3a3a3a; font-size: 48px;";

    // --- ESTADO ENCENDIDO (Triángulo verde neón brillante) ---
    QString estiloEncendido = "background-color: transparent; color: #00ff66; font-size: 48px;";

    // --- ESTADO INICIAL / REPOSO ---
    ui->lblFlechaArriba->setStyleSheet(estiloApagado);
    ui->lblFlechaAbajo->setStyleSheet(estiloEncendido); //Sino es estiloEncendido

    //texto inicial del piso actual en reposo
    ui->label_2->setText("Piso N°PB");
**/
    m_estiloApagado = "background-color: transparent; color: #3a3a3a; font-size: 48px;"
                      "qproperty-alignment: 'AlignHCenter | AlignVCenter';";

    m_estiloEncendido = "background-color: transparent; color: #00ff66; font-size: 48px;"
                        "qproperty-alignment: 'AlignHCenter | AlignVCenter';";

    m_pisoActual = 0;
    m_pisoDestino = 0;


    actualizarInterfazAscensor();
    ///////////////////////////////////////////////////////////////////////////////////////
}

MainWindow::~MainWindow()
{
    if (m_serial && m_serial->isOpen()) {
        m_serial->close();
    }
    delete ui;
}

void MainWindow::enviarSeleccionPiso(int piso)
{
    if(piso < 0 || piso > 3)
    {
        return;
    }

    QByteArray trama;
    trama.append('&');
    trama.append('0');
    trama.append(static_cast<char>('0' + piso));
    trama.append('#');

    if(m_serial && m_serial->isOpen())
    {
        m_serial->write(trama);
        qDebug() << "Trama de piso enviada: " << trama;
    }
    else
    {
        qDebug() << "Puerto cerrado, no se pudo enviar: " << trama;
    }

    m_pisoDestino = piso;
    actualizarInterfazAscensor();
}

void MainWindow::enviarComandoMusica(char comandoMusica)
{
    QByteArray trama;
    trama.append('&');
    trama.append('1');
    trama.append(comandoMusica);
    trama.append('#');

    if(m_serial && m_serial->isOpen())
    {
        m_serial->write(trama);
        qDebug() << "Trama de musica enviada: " << trama;
    }
    else
    {
        qDebug() << "Puerto cerrado, no se pudo enviar: " << trama;
    }
}

void MainWindow::leerDatosSerial()
{
    m_bufferRecepcion.append(m_serial->readAll());

    while (m_bufferRecepcion.size() >= 4) {
        int idxInicio = m_bufferRecepcion.indexOf('&'); // Busca la posición de la primera cabecera '&'

        if (idxInicio == -1) {              // Si no hay ningún '&' en todo el buffer
            m_bufferRecepcion.clear();      // Descarta toda la basura acumulada
            break;                          // Sale del bucle esperando nuevos datos
        }

        if (idxInicio > 0) {                        // Si hay bytes basura antes de la cabecera '&'
            m_bufferRecepcion.remove(0, idxInicio); // Elimina esos bytes previos para alinear '&' en el índice 0
        }

        if (m_bufferRecepcion.size() < 4) { // Si tras alinear quedaron menos de 4 bytes
            break;                          // Espera a que lleguen los bytes restantes en el próximo readyRead
        }

        // Verifica si el cuarto byte (índice 3) corresponde al delimitador de fin '#'
        if (m_bufferRecepcion.at(3) == '#') {
            char cmd = m_bufferRecepcion.at(1); // Extrae el segundo byte (PISO o 'E')
            char arg = m_bufferRecepcion.at(2); // Extrae el tercer byte (DESTINO o 'R')

            m_bufferRecepcion.remove(0, 4);     // Elimina los 4 bytes ya procesados del buffer
            procesarTrama(cmd, arg);            // Envía el comando y argumento extraídos a su manejador
        } else {
            // Si el byte 0 era '&' pero el byte 3 no es '#', hubo ruido o desincronización:
            // eliminamos solo el primer byte para buscar la siguiente cabecera '&' válida
            m_bufferRecepcion.remove(0, 1);
        }
    }
}

void MainWindow::procesarTrama(char cmd, char arg)
{
    // Caso 1: Trama de error reportada por el microcontrolador ['&', 'E', 'R', '#']
    if (cmd == 'E' && arg == 'R') {
        qDebug() << "Error reportado por el microcontrolador: ['&', 'E', 'R', '#']"; // Solo registra en qDebug
        return; // No realiza ninguna acción adicional en la interfaz
    }

    // Caso 2: Trama de estado del ascensor ['&', 'PISO', 'DESTINO', '#'] con valores ASCII '0'..'3'
    if (cmd >= '0' && cmd <= '3' && arg >= '0' && arg <= '3') {
        m_pisoActual = cmd - '0';   // Convierte el carácter ASCII del piso actual ('0'..'3') a entero (0..3)
        m_pisoDestino = arg - '0';  // Convierte el carácter ASCII del destino ('0'..'3') a entero (0..3)

        qDebug() << "Estado recibido -> Piso actual:" << m_pisoActual << "| Destino:" << m_pisoDestino;
        actualizarInterfazAscensor(); // Actualiza las etiquetas y las flechas de sentido en la pantalla
    } else {
        // Caso 3: Trama con caracteres fuera del protocolo definido
        qDebug() << "Trama desconocida recibida:" << cmd << arg; // Registra la anomalía en consola
    }
}

void MainWindow::actualizarInterfazAscensor()
{
    // Actualiza "label" con el piso destino y "label_2" con el piso actual
    ui->label->setText("Destino: " + formatearPiso(m_pisoDestino));
    ui->label_2->setText("Piso N°" + formatearPiso(m_pisoActual));

    // Compara el piso actual contra el destino para determinar la dirección de movimiento
    if (m_pisoActual < m_pisoDestino) {
        // El ascensor debe subir: enciende flecha arriba y apaga flecha abajo
        ui->lblFlechaArriba->setStyleSheet(m_estiloEncendido);
        ui->lblFlechaAbajo->setStyleSheet(m_estiloApagado);
    } else if (m_pisoActual > m_pisoDestino) {
        // El ascensor debe bajar: apaga flecha arriba y enciende flecha abajo
        ui->lblFlechaArriba->setStyleSheet(m_estiloApagado);
        ui->lblFlechaAbajo->setStyleSheet(m_estiloEncendido);
    } else {
        // PISO == DESTINO (ascensor detenido en destino): apaga ambas flechas
        ui->lblFlechaArriba->setStyleSheet(m_estiloApagado);
        ui->lblFlechaAbajo->setStyleSheet(m_estiloApagado);
    }
}

QString MainWindow::formatearPiso(int piso) const
{
    switch (piso) {
    case 0:  return "PB"; // Piso 0 corresponde a Planta Baja
    case 1:  return "P1"; // Piso 1
    case 2:  return "P2"; // Piso 2
    case 3:  return "P3"; // Piso 3
    default: return "PB"; // Valor por defecto seguro
    }
}