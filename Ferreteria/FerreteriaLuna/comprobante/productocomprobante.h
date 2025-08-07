#ifndef PRODUCTOCOMPROBANTE_H
#define PRODUCTOCOMPROBANTE_H

#include "mylibrary/mylibrary_global.h"

namespace Ui {
class ProductoComprobante;
}

class MYLIBRARYSHARED_EXPORT ProductoComprobante : public QWidget
{
    Q_OBJECT

public:
    explicit ProductoComprobante(QWidget *parent = 0);
    ~ProductoComprobante();

    void setDatos(const QString& id, const QString& codigo, const QString& unidad, const QString& marca, const QString &nombre, const QString &descripcion);
    QString getID() const{
        return id;
    }
    QString getCodigo() const;
    QString getUnidad() const;
    QString getMarca() const;
    QString getNombre() const;
    QString getDescripcion() const;

signals:
    void closing();

protected:
    void closeEvent(QCloseEvent *event);

private slots:
    void on_textEdit_nombre_textChanged();

    void on_textEdit_descripcion_textChanged();

    void on_pushButton_add_marca_clicked();

    void on_pushButton_minus_marca_clicked();

    void on_comboBox_codigo_currentTextChanged(const QString &arg1);

    void on_comboBox_unidad_currentTextChanged(const QString &arg1);

    void on_comboBox_marca_currentTextChanged(const QString &arg1);

    void on_pushButton_guardar_clicked();

private:
    Ui::ProductoComprobante *ui;

    QString id;
};

#endif // PRODUCTOCOMPROBANTE_H
