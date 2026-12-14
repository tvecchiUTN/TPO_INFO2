#ifndef DIALOGPUERTO_H
#define DIALOGPUERTO_H

#include <QDialog>
#include <QtSerialPort>
#include <QString>
#include <QEvent>
#include <QPropertyAnimation>

QT_BEGIN_NAMESPACE
namespace Ui {
class DialogPuerto;
}
QT_END_NAMESPACE

class DialogPuerto : public QDialog
{
    Q_OBJECT

public:
    explicit DialogPuerto(QWidget *parent = nullptr);
    ~DialogPuerto();

    QString obtenerPuertoSeleccionado() const;

    QSerialPort* obtenerPuertoSerial() const;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void onConectarClicked();

    void leerHandshake();

private:

    void moverBotonAleatoriamente();
    Ui::DialogPuerto *ui;

    QPropertyAnimation *m_animBoton = nullptr;
    int m_escapes = 0;
    const int m_maxEscapes = 3;

    QSerialPort *m_serial = nullptr;
    QByteArray m_bufferRecepcion;
};

#endif // DIALOGPUERTO_H
