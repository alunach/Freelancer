#ifndef FRACCIONARCP_H
#define FRACCIONARCP_H

#include "mylibrary/mylibrary_global.h"

namespace Ui {
class FraccionarCP;
}

class MYLIBRARYSHARED_EXPORT FraccionarCP : public QWidget
{
    Q_OBJECT

public:
    explicit FraccionarCP(QWidget *parent = 0);
    ~FraccionarCP();

    void setProducts(QVector<QString> cantidades, QVector<QString> nombres, QVector<QString> ids);

    void select_CPE(QString serie, QString numero, bool isAll);

    QVector<QString> getCategorias(){ return categorias; }
    QVector<QString> getCantidades(){ return cantidades; }
    QVector<QString> getNombres(){ return nombres; }
    QVector<QString> getPrecios(){ return precios; }
    QVector<QString> getIcbpers(){ return icbpers; }
    QVector<QString> getTipoImpuestos(){ return tipo_impuestos; }
    QVector<QString> getIDs(){ return ids; }

    QString get_id_doc(){ return id_doc; }
    QString get_per_nombre(){ return per_nombre; }
    QString get_per_direccion(){ return per_direccion; }
    QString get_per_cod(){ return per_cod; }
    QString get_tipo_impuesto(){ return tipo_impuesto; }
    QString get_fecha_emision(){ return fecha_emision; }

private slots:
    void on_pushButton_derecha_clicked();

    void on_pushButton_izquierda_clicked();

public slots:
    void on_pushButton_ok_clicked();

private slots:
    void on_pushButton_cancelar_clicked();

protected:
    void closeEvent(QCloseEvent *event);

signals:
    void closing();

private:
    Ui::FraccionarCP *ui;

    QVector<QString> categorias;
    QVector<QString> cantidades;
    QVector<QString> nombres;
    QVector<QString> ids;
    QVector<QString> precios;
    QVector<QString> icbpers;
    QVector<QString> tipo_impuestos;

    QString id_doc;
    QString per_nombre;
    QString per_direccion;
    QString per_cod;
    QString tipo_impuesto;
    QString fecha_emision;
};

#endif // FRACCIONARCP_H
