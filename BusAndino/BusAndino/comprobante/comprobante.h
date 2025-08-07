#ifndef COMPROBANTE_H
#define COMPROBANTE_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/sunatconsultaruc.h"
#include "mylibrary/reniecconsultadni.h"
#include "configgeneral.h"
#include "familia.h"
#include "plato.h"
#include "mylibrary/adminpass.h"
#include "mylibrary/piso.h"
#include "mylibrary/mesa.h"
#include "persona/persona.h"
#include "persona/personabuscar.h"
#include "comprobante/pagar.h"
#include "comprobante/dragwidget.h"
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

    void setInfoBuses();
    
    void when_detalleModified();

    void delayedPopup();

    void menuButtonPopup();

    void clean_familias();

    void clean_platos();

    void select_familias();

    void select_platos(QString familia);    

    void insert_venta(QString estado_item_nombre);

    void select_bus();

    void select_buses();

private slots:    
    void on_familia_closing();

    void on_plato_closing();    

    void on_comboBox_familia_activated(const QString &arg1);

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

    void on_pushButton_limpiar_clicked();

    void on_checkBox_icbper_toggled(bool checked);

    void on_pushButton_croquis_clicked();

    void on_comboBox_fviaje_currentTextChanged(const QString &arg1);

    void on_dateEdit_fviaje_dateChanged(const QDate &date);

    void on_comboBox_hviaje_currentTextChanged(const QString &arg1);

    void on_timeEdit_hviaje_timeChanged(const QTime &time);

    void on_comboBox_placa_currentTextChanged(const QString &arg1);

    void on_comboBox_origen_currentTextChanged(const QString &arg1);

    void on_comboBox_destino_currentTextChanged(const QString &arg1);

    void setAsientos();    

    void on_comboBox_fviaje_activated(const QString &arg1);

    void on_comboBox_hviaje_activated(const QString &arg1);

    void on_comboBox_placa_activated(const QString &arg1);

    void on_comboBox_origen_activated(const QString &arg1);

    void on_comboBox_destino_activated(const QString &arg1);

    void on_pushButton_borrar_todo_clicked();

    void on_comboBox_asiento_currentTextChanged(const QString &arg1);

    void on_pushButton_edit_emisor_clicked();

    void on_pushButton_edit_consignatario_clicked();

    void on_pushButton_edit_conductor1_clicked();

    void on_pushButton_edit_conductor2_clicked();

    void on_checkBox_tipoBoleto_toggled(bool checked);

    void on_lineEdit_codigo_consignatario_textChanged(const QString &arg1);

    void on_checkBox_exo_toggled(bool checked);

    void on_spinBox_fil_pisos_valueChanged(int arg1);

    void on_spinBox_col_pisos_valueChanged(int arg1);

    void on_spinBox_fil_mesas_valueChanged(int arg1);

    void on_spinBox_col_mesas_valueChanged(int arg1);

private:
    void print_machelo();    

    void print_epson();

    void clear_form();

    void print_pdf();

protected:
    void showEvent(QShowEvent *event);

    void closeEvent(QCloseEvent *event);

    bool eventFilter(QObject *watched, QEvent *event);

private:
    void fill_pisos();
    void fill_mesas();

private slots:
    void on_piso_escogerAct_triggered(QAction* action);

    void on_piso_nuevoAct_triggered(QAction* action);

    void on_mesa_venderAct_triggered(QAction* action);

    void on_mesa_reservarAct_triggered(QAction* action);

    void on_mesa_nuevoAct_triggered(QAction* action);

    void on_closing_piso();

    void on_closing_mesa();
    void on_pushButton_imprimir_clicked();

private:
    Ui::Comprobante *ui;

    SunatConsultaRUC sunat_consultaRUC;
    ReniecConsultaDNI reniec_consultDNI1;
    ReniecConsultaDNI reniec_consultDNI2;

    QString clave;

    QString digestValue;
    QString signatureValue;

    bool afterShow;
    bool firstShow;

    QTcpSocket* m_pSocket;
    bool m_ConnectStatus;

    QString pago;
    QString nro_ticket;

    QByteArray blockWritten;

    int countPrintComanda;

    QString fondoTapiz;

    int index_persona;

    QString tipo_persona1;
    QString tipo_persona2;
    QString tipo_persona3;
    QString tipo_persona4;
};

#endif // COMPROBANTE_H
