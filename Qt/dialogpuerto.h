#ifndef DIALOGPUERTO_H
#define DIALOGPUERTO_H

#include <QDialog>
#include <QString>
#include <QEvent>
#include <QPropertyAnimation>

namespace Ui {
class DialogPuerto;
}

class DialogPuerto : public QDialog
{
    Q_OBJECT

public:
    explicit DialogPuerto(QWidget *parent = nullptr);
    ~DialogPuerto();

    QString obtenerPuertoSeleccionado() const;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void onConectarClicked();

private:

    void moverBotonAleatoriamente();
    Ui::DialogPuerto *ui;

    QPropertyAnimation *m_animBoton = nullptr;
    int m_escapes = 0;
    const int m_maxEscapes = 3;
};

#endif // DIALOGPUERTO_H
