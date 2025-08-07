#ifndef COMPROBANTE_H
#define COMPROBANTE_H

#include "mylibrary/mylibrary_global.h"

#include "configgeneral.h"
#include "familia.h"
#include "plato.h"
#include "mylibrary/adminpass.h"
#include "persona/persona.h"
#include "persona/personabuscar.h"
#include "comprobante/pagar.h"
#include "comprobante/reporte.h"
#include "comprobante/anularcpe.h"
#include "mylibrary/piso.h"
#include "mylibrary/mesa.h"
#include "mylibrary/filecomprobante.h"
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

    enum COLUMNAS{NOMBRE = 0, UNIDAD = 1, CANTIDAD = 2, PRECIO = 3, DESCRIPCION_PLATO = 4, ID = 5, CATEGORIA = 6
                 , ICBPER = 7, PUNIT = 8};

    void when_detalleModified();

    void delayedPopup();

    void menuButtonPopup();

    void clean_familias();

    void clean_platos();

    void clean_void_familias();

    void clean_void_platos();

    void clean_pisos();

    void clean_mesas();

    void clean_void_pisos();

    void clean_void_mesas();

    void select_familias();

    void select_platos(QString familia);

    void insert_venta();

    void update_data_venta();

private slots:    
    void on_familia_closing();

    void on_plato_closing();    

    void on_comboBox_familia_activated(const QString &arg1);

    void add_item_table_copia(QString nombre, QString cantidad, QString precio);

    void on_comboBox_plato_activated(const QString &arg1);

    void on_spinBox_familia_filas_valueChanged(int arg1);

    void on_spinBox_familia_columnas_valueChanged(int arg1);

    void on_spinBox_plato_filas_valueChanged(int arg1);

    void on_spinBox_plato_columnas_valueChanged(int arg1);

    void on_pushButton_efectivo_clicked();

    void on_pushButton_masterCard_clicked();

    void on_pushButton_visa_clicked();

    void on_pushButton_aTituloGratuito_clicked();

    void on_cliente_closing();

    void on_pushButton_edit_cliente_clicked();

    void on_pushButton_subir_clicked();

    void on_pushButton_bajar_clicked();

    void on_pushButton_quitar_clicked();

    void on_toolButton_familia_clicked();

    void on_toolButton_plato_clicked();

    void on_tableWidget_itemChanged(QTableWidgetItem *item);

    void on_doubleSpinBox_pago_valueChanged(double arg1);

    void on_doubleSpinBox_total_valueChanged(double arg1);

    void on_comboBox_familia_currentTextChanged(const QString &arg1);

    void on_configGeneral_closing();

    void on_pushButton_imageLogo_clicked();

    void on_lineEdit_pago_textEdited(const QString &arg1);

    void on_lineEdit_pago_textChanged(const QString &arg1);

    void on_pushButton_liberarColaImpresion_clicked();

    void on_checkBox_habilitarEdicion_stateChanged(int arg1);

    void on_comboBox_operacion_currentTextChanged(const QString &arg1);

    void on_pushButton_pagar_clicked();

    void on_pagar_closing();

    void on_doubleSpinBox_delivery_valueChanged(double arg1);

    void on_checkBox_switch_caja_clicked();

    void on_checkBox_switch_caja_toggled(bool checked);

    void on_comboBox_documento_currentTextChanged(const QString &arg1);

    void on_lineEdit_numero_textChanged(const QString &arg1);

    void on_checkBox_delivery_clicked();

    void on_checkBox_delivery_toggled(bool checked);

    void on_radioButton_mesa_toggled(bool checked);

    void on_radioButton_llevar_toggled(bool checked);

    void on_checkBox_icbper_toggled(bool checked);

private:
    void print_epson();

    void print_epson_cocina();

    void print_epson_tm20ii();

    void clear_form();
protected:
    void showEvent(QShowEvent *event);

    void closeEvent(QCloseEvent *event);

    bool eventFilter(QObject *watched, QEvent *event);

private slots:
    void on_pushButton_key_cajero_clicked();

    void on_comboBox_cajero_activated(const QString &arg1);

    void on_pushButton_imprimir_clicked();

    void on_pushButton_reporte_clicked();

    void on_checkBox_modificar_toggled(bool checked);

    void on_pushButton_obtener_clicked();

    void on_pushButton_antComprobante_clicked();

    void on_pushButton_nuevo_clicked();

    void on_pushButton_anular_clicked();

    void on_checkBox_aumentar1_toggled(bool checked);

    void on_lineEdit_buscarNombreProducto_textEdited(const QString &arg1);

    void on_completer_buscarNombreProducto_activated(const QString &arg1);

    void on_pushButton_sunat_clicked();

    void on_tabWidget_comprobante_currentChanged(int index);

    void on_lineEdit_serie_textChanged(const QString &arg1);

    void on_pushButton_imprimir_cocina_clicked();

    void insertar_ventas_de_xmls();

    void on_doubleSpinBox_descuento_valueChanged(double arg1);

    void on_doubleSpinBox_vuelto_valueChanged(double arg1);

    void on_lineEdit_buscarNombreProducto_textChanged(const QString &arg1);

    void on_pushButton_pago_cero_clicked();

private:
    void select_cajero();

    void getID(QString serie, QString numero);
signals:
    void closing();

private:
    Ui::Comprobante *ui;

    QTimer* timer;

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

    QString comprobanteID;
    QString estado_item_nombre{"Pendiente"};
    int countPrints;

    QHash<QString, QHash<QString, QVector<QString> > > hashProducts;
    bool isSignDigital{false};

};

#endif // COMPROBANTE_H
