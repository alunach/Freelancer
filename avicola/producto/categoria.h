#ifndef CATEGORIA_H
#define CATEGORIA_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/adminpass.h"

namespace Ui {
class Categoria;
}

class MYLIBRARYSHARED_EXPORT Categoria : public QWidget
{
    Q_OBJECT

public:
    explicit Categoria(QWidget *parent = 0);
    ~Categoria();

    bool isEliminar() { return is_eliminar; }

    QString getCategoria() { return current_categoria; }

    void setCategoria(QString nombre, int x, int y);

signals:
    void closing();

protected:
    void closeEvent(QCloseEvent *event);

private slots:
    void on_pushButton_guardar_clicked();

    void on_pushButton_salir_clicked();

    void on_pushButton_eliminar_clicked();

    void on_pushButton_buscarNombre_clicked();

    void on_completer_buscarNombre_activated(const QString& arg1);

private:
    Ui::Categoria *ui;

    QString current_categoria;

    int val_x;
    int val_y;

    bool is_eliminar;
};

#endif // CATEGORIA_H
