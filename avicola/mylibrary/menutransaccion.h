#ifndef MENUTRANSACCION_H
#define MENUTRANSACCION_H

#include "mylibrary_global.h"

namespace Ui {
class MenuTransaccion;
}

class MYLIBRARYSHARED_EXPORT MenuTransaccion : public QWidget
{
    Q_OBJECT

public:
    explicit MenuTransaccion(QWidget *parent = 0);
    ~MenuTransaccion();

    QString get_transaccionItem() { return str_transaccion_item; }

private slots:
    void on_pushButton_ingresar_clicked();

    void on_pushButton_modificar_clicked();

    void on_pushButton_eliminar_clicked();

    void on_pushButton_buscar_clicked();

signals:
    void closing();

protected:
    void closeEvent(QCloseEvent *event);

private:
    Ui::MenuTransaccion *ui;

    QString str_transaccion_item;
};

#endif // MENUTRANSACCION_H
