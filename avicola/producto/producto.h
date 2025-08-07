#ifndef PRODUCTO_H
#define PRODUCTO_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/adminpass.h"

namespace Ui {
class Producto;
}

class MYLIBRARYSHARED_EXPORT Producto : public QWidget
{
    Q_OBJECT

public:
    explicit Producto(QWidget *parent = 0);
    ~Producto();

    void setTipoProducto(QString transaccion, QString tipo);

    void setPos(int x, int y) { val_x = x; val_y = y; }

    QString getProducto() { return current_producto; }
    bool isEliminar() { return is_eliminar; }

    void set_categoria(QString categoria, QString producto);

signals:
    void closing();

protected:
    void closeEvent(QCloseEvent *event);

private slots:
    void on_pushButton_eliminar_clicked();

    void on_pushButton_guardar_clicked();

    void on_pushButton_salir_clicked();

    void on_pushButton_buscarNombre_clicked();

    void on_completer_buscarNombre_activated(const QString& arg1);

public:
    const static QString str_insumo;

    const static QString str_familia;
    const static QString str_producto;

private:
    Ui::Producto *ui;

    int val_x;
    int val_y;

    QString str_transaccion_item;
    QString str_tipo_item;

    QString categoria;

    QString current_producto;

    bool is_eliminar;
};

#endif // PRODUCTO_H
