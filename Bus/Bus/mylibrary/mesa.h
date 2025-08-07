#ifndef MESA_H
#define MESA_H

#include "mylibrary_global.h"
#include "mylibrary/share_static_include.h"

namespace Ui {
class Mesa;
}

class MYLIBRARYSHARED_EXPORT Mesa : public QWidget
{
    Q_OBJECT

public:
    explicit Mesa(QWidget *parent = 0);
    ~Mesa();

    void set_placa_x_y_fviaje_hviaje(QString placa, int x, int y, QDate fviaje, QTime hviaje);

    QString get_numero();

private slots:
    void on_pushButton_aceptar_clicked();

    void on_pushButton_salir_clicked();

protected:
    void closeEvent(QCloseEvent *event);

signals:
    void closing();

private:
    Ui::Mesa *ui;    

    bool esAceptar;
    QDate fviaje;
    QTime hviaje;
};

#endif // MESA_H
