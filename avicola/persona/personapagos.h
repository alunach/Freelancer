#ifndef PERSONAPAGOS_H
#define PERSONAPAGOS_H

#include <QWidget>

namespace Ui {
class PersonaPagos;
}

class PersonaPagos : public QWidget
{
    Q_OBJECT

public:
    explicit PersonaPagos(QWidget *parent = 0);
    ~PersonaPagos();

private slots:
    void on_pushButton_buscarNombre_clicked();

    void on_pushButton_buscarPago_clicked();

    void on_pushButton_izqPago_clicked();

    void on_pushButton_derPago_clicked();

    void on_pushButton_eliminar_clicked();

    void on_pushButton_guardar_clicked();

    void on_pushButton_limpiarDatos_clicked();

    void on_pushButton_3_clicked();

private:
    Ui::PersonaPagos *ui;
};

#endif // PERSONAPAGOS_H
