#ifndef PISO_H
#define PISO_H

#include "mylibrary_global.h"
#include "mylibrary/share_static_include.h"

namespace Ui {
class Piso;
}

class MYLIBRARYSHARED_EXPORT Piso : public QWidget
{
    Q_OBJECT

public:
    explicit Piso(QWidget *parent = 0);
    ~Piso();

    void set_x_y_fviaje_hviaje(int x, int y, QDate fviaje, QTime hviaje);

    QString get_placa();

private slots:
    void on_pushButton_aceptar_clicked();

    void on_pushButton_salir_clicked();

    void on_lineEdit_placa_textChanged(const QString &arg1);

protected:
    void closeEvent(QCloseEvent *event);

signals:
    void closing();

private:
    Ui::Piso *ui;

    int x;
    int y;

    bool esAceptar;
};

#endif // PISO_H
