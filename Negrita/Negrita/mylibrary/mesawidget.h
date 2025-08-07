#ifndef MESAWIDGET_H
#define MESAWIDGET_H

#include "mylibrary_global.h"

namespace Ui {
class MesaWidget;
}

class MYLIBRARYSHARED_EXPORT MesaWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MesaWidget(QWidget *parent = 0);
    ~MesaWidget();

    void set_idComprobante(QString str);
    void set_mesaTitulo(QString str);
    void set_mesaTituloStyleSheet(QString styleSheet);
    void set_nombreZona(QString str);
    void set_numeroMesa(QString str);    
    void set_nombreCliente(QString str);
    void set_nombreMozo(QString str);
    void set_nombreMozos(QVector<QString> v_str);
    void set_montoTotal(QString str);

    void set_documentos_mesas();

    void cancelVenta();

private slots:
    void on_pushButton_addMozo_clicked();

    void on_pushButton_minusMozo_clicked();

    void on_pushButton_nuevo_mesa_clicked();

    void on_pushButton_imprimir_mesa_clicked();

    void on_pushButton_efectivo_mesa_clicked();

    void on_pushButton_editar_mesa_clicked();    

private:
    Ui::MesaWidget *ui;
};

#endif // MESAWIDGET_H
