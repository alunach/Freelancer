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

    void set_x_y(int x, int y);

    int get_numero();

private slots:
    void on_pushButton_aceptar_clicked();

    void on_pushButton_salir_clicked();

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
