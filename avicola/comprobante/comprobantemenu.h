#ifndef COMPROBANTEMENU_H
#define COMPROBANTEMENU_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/menutransaccion.h"

#include "comprobante.h"

namespace Ui {
class ComprobanteMenu;
}

class MYLIBRARYSHARED_EXPORT ComprobanteMenu : public QWidget
{
    Q_OBJECT

public:
    explicit ComprobanteMenu(QWidget *parent = 0);
    ~ComprobanteMenu();

private slots:
    void on_pushButton_compraFactura_clicked();    

    void on_pushButton_ventaNPedido_clicked();

    void on_pushButton_ventaBoleta_clicked();

    void on_pushButton_ventaFactura_clicked();

    void on_menuTransaccion_closing();

    void on_pushButton_compraPedido_clicked();

    void on_pushButton_salida_clicked();

protected:
    void showEvent(QShowEvent *event);

    void closeEvent(QCloseEvent *event);

private:
    Ui::ComprobanteMenu *ui;

    QString str_operacion_item;
    QString str_comprobante_item;

};

#endif // COMPROBANTEMENU_H
