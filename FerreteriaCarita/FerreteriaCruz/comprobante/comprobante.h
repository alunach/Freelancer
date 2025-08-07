#ifndef COMPROBANTE_H
#define COMPROBANTE_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/sunatconsultaruc.h"
#include "mylibrary/reniecconsultadni.h"
#include "configgeneral.h"
#include "familia.h"
#include "plato.h"
#include "mylibrary/adminpass.h"
#include "persona/persona.h"
#include "persona/personabuscar.h"
#include "comprobante/pagar.h"
#include "comprobante/productocomprobante.h"
#include <QSslKey>

namespace Ui {
class Comprobante;
}

class MYLIBRARYSHARED_EXPORT Comprobante : public QWidget
{
    Q_OBJECT

public:
    explicit Comprobante(QWidget *parent = 0);
    ~Comprobante();

    static QString compra;
    static QString venta;
    static QString egresos;

    enum COLUMNAS{CODIGO = 0, NOMBRE = 1, UNIDAD = 2, CANTIDAD = 3, P_UNIT = 4, PRECIO = 5, DESCRIPCION = 6, ID = 7, FAMILIA = 8, NOMBRE_2 = 9};
    enum TRANSACION_TYPE{INGRESAR = 0, MODIFICAR = 1};

    void when_detalleModified();

    void delayedPopup();

    void insert_venta();

    bool insert_cliente(QString opc_operacion, QString opc_documento);

    void insert_productos();

    void enviarCorreo(QString id);

    void setProducto(QString codigo, QString nombre, QString descripcion, QString unidad,
                     QString cantidad, QString precio, QString id, QString familia_nombre, QString nombre_2);

private slots:    
    void on_pushButton_efectivo_clicked();

    void on_pushButton_masterCard_clicked();

    void on_pushButton_visa_clicked();

    void on_pushButton_aTituloGratuito_clicked();

    void on_cliente_closing();

    void on_pushButton_edit_cliente_clicked();

    void on_pushButton_subir_clicked();

    void on_pushButton_bajar_clicked();

    void on_pushButton_quitar_clicked();

    void on_tableWidget_itemChanged(QTableWidgetItem *item);

    void on_doubleSpinBox_pago_valueChanged(double arg1);

    void on_doubleSpinBox_total_valueChanged(double arg1);

    void on_configGeneral_closing();

    void on_pushButton_imageLogo_clicked();

    void on_lineEdit_pago_textEdited(const QString &arg1);

    void on_lineEdit_pago_textChanged(const QString &arg1);

    void on_pushButton_liberarColaImpresion_clicked();

    void on_checkBox_habilitarEdicion_stateChanged(int arg1);

    void on_comboBox_operacion_currentTextChanged(const QString &arg1);

    void on_pushButton_pagar_clicked();

    void on_checkBox_switch_caja_clicked();

    void on_comboBox_documento_currentTextChanged(const QString &arg1);

    void on_lineEdit_numero_textChanged(const QString &arg1);

    void on_pushButton_limpiar_clicked();

    void on_comboBox_modalidad_currentIndexChanged(int index);

    void on_pushButton_nuevoArticulo_clicked();

    void on_lineEdit_buscarNombre_textEdited(const QString &arg1);

    void on_completer_buscarNombre_activated(const QString &arg1);

    void on_tableWidget_itemDoubleClicked(QTableWidgetItem *item);

    void on_productoComprobante_closing();

    void on_lineEdit_buscarCodigo_textChanged(const QString &arg1);

    void on_lineEdit_buscarDescripcion_textChanged(const QString &arg1);

    void on_tableWidget_listaProductos_itemDoubleClicked(QTableWidgetItem *item);

    void on_pushButton_addProductByCodigo_clicked();

    void on_radioButton_necag_toggled(bool checked);

    void on_radioButton_gomez_toggled(bool checked);

    void on_lineEdit_direccion_textChanged(const QString &arg1);

    void on_lineEdit_nombre_textChanged(const QString &arg1);

private:
    void print_pdf();

    void clear_form();

    void checkServices();
protected:
    void showEvent(QShowEvent *event);

    void closeEvent(QCloseEvent *event);

    bool eventFilter(QObject *watched, QEvent *event);

signals:
    void closing();

private:
    Ui::Comprobante *ui;

    SunatConsultaRUC sunat_consultaRUC;
    ReniecConsultaDNI reniec_consultDNI;

    QString clave;

    QString digestValue;
    QString signatureValue;

    bool afterShow;
    bool firstShow;

    QString pago;
    QString nro_ticket;

    QString fondoTapiz;

    QString tipo_persona;

    int transactionType;
};

#endif // COMPROBANTE_H
