#ifndef PRODUCTOMENU_H
#define PRODUCTOMENU_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/menutransaccion.h"

#include "producto.h"
#include "categoria.h"

namespace Ui {
class ProductoMenu;
}

class MYLIBRARYSHARED_EXPORT ProductoMenu : public QWidget
{
    Q_OBJECT

public:
    explicit ProductoMenu(QWidget *parent = 0);
    ~ProductoMenu();

private slots:
    void on_pushButton_insumo_clicked();

    void on_pushButton_familia_clicked();

    void on_pushButton_producto_clicked();

private:
    Ui::ProductoMenu *ui;

    QString str_transaccion_item;
    QString str_persona_item;
};

#endif // PRODUCTOMENU_H
