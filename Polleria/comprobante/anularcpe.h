#ifndef ANULARCPE_H
#define ANULARCPE_H

#include "mylibrary/mylibrary_global.h"
#include "comprobante/fraccionarcp.h"

class FraccionarCP;

namespace Ui {
class AnularCPE;
}

class MYLIBRARYSHARED_EXPORT AnularCPE : public QWidget
{
    Q_OBJECT

public:
    explicit AnularCPE(QWidget *parent = 0);
    ~AnularCPE();

    void set_serie_numero(QString serie, QString numero, QString tipo);

private slots:
    void on_pushButton_ver_clicked();

    void on_lineEdit_motivo_textChanged(const QString &arg1);

    void on_pushButton_ok_clicked();

    void on_pushButton_cancelar_clicked();

    void on_comboBox_responseName_currentTextChanged(const QString &arg1);

    void on_fraccionarCP_closing();

    void insert_venta();

    void print_epson();

private:
    Ui::AnularCPE *ui;

    QVector<QString> categorias;
    QVector<QString> cantidades;
    QVector<QString> nombres;
    QVector<QString> precios;
    QVector<QString> icbpers;
    QVector<QString> ids;
    QVector<QString> tipo_impuestos;

    QString nro_ticket;

    QString id_doc;
    QString per_nombre;
    QString per_direccion;
    QString per_cod;

    QString telefono;
    QString email;

    QString tipo_impuesto;

    QDateTime dt_fecha_emision;

    QString digestValue;
};

#endif // ANULARCPE_H
