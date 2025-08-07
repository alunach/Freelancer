#ifndef COMPROBANTE_H
#define COMPROBANTE_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/widgetevents.h"
#include "mylibrary/sunatconsultaruc.h"
#include "mylibrary/reniecconsultadni.h"
#include "configgeneral.h"
#include "cliente.h"
#include "producto/producto.h"
#include "producto/unidadmenu.h"
#include "persona/persona.h"
#include "mylibrary/adminpass.h"

#include <iostream>
#include <iomanip>
#include <vector>

// Qt
#include <QCoreApplication>
#include <QImage>


#include <stdlib.h>
#include <stdio.h>
#include "QtPng/png.h"
#include <stdbool.h>

#include "comprobante/comprobantepagos.h"
#include "comprobante/cobranza.h"

class MYLIBRARYSHARED_EXPORT CustomTableWidget: public QTableWidget
{
    Q_OBJECT
public:
    explicit CustomTableWidget(QWidget *parent = 0) : QTableWidget(parent){ }
    ~CustomTableWidget(){ }

private:
    void keyPressEvent(QKeyEvent* event)
    {
        if(event->key() == Qt::Key_Escape)
            this->close();
        QWidget::keyPressEvent(event);
    }
};

namespace Ui {
class Comprobante;
}

class MYLIBRARYSHARED_EXPORT Comprobante : public QWidget
{
    Q_OBJECT

public:
    explicit Comprobante(QWidget *parent = 0);
    ~Comprobante();

    bool rutinaDiaria();

    void setTipoComprobante(QString transaccion, QString operacion, QString tipo);

    void clean_categorias();

    void clean_productos();

    void clean_void_categorias();

    void clean_void_productos();

    void select_categorias();

    void select_productos(QString categoria);

    void menuTableItem(QTableWidgetItem* item);

private:
    void select(QString id);

    void selectCom();

    void selectComPer(const QString& binOp);

    enum{CANTIDAD = 0, UNIDAD, NOMBRE, PESO, P_UNIT, P_TOTAL};

    enum{SERIE = 4, NUMERO = 8};

private:
    void addProducto(QString arg1);

    void addProducto(QString arg1, QString unidad, QString peso, QString precio);

    void addColaborador(QString cod, QString nombre, QString direccion);

private slots:
    void on_timer_timeout();        

    void on_spinBox_categoria_filas_valueChanged(int arg1);

    void on_spinBox_categoria_columnas_valueChanged(int arg1);

    void on_spinBox_producto_filas_valueChanged(int arg1);

    void on_spinBox_producto_columnas_valueChanged(int arg1);

    void on_pushButton_buscarComprobante_clicked();

    void on_pushButton_guardar_clicked();

    void on_pushButton_eliminar_clicked();

    void on_pushButton_subir_clicked();

    void on_pushButton_bajar_clicked();

    void on_pushButton_quitar_clicked();

    void on_toolButton_categoria_clicked();

    void on_toolButton_producto_clicked();

    void on_tableWidget_itemChanged(QTableWidgetItem *item);

    void on_doubleSpinBox_pago_valueChanged(double arg1);

    void on_doubleSpinBox_total_valueChanged(double arg1);

    void on_thread_finished();

    void on_myProccess_started();

    void on_myProccess_finished(int, QProcess::ExitStatus);

    void on_configGeneral_closing();

    void on_pushButton_imageLogo_clicked();

    void on_lineEdit_codigo_textChanged(const QString &arg1);

    void on_lineEdit_pago_textEdited(const QString &arg1);

    void on_lineEdit_pago_textChanged(const QString &arg1);

    void on_lineEdit_nombre_textChanged(const QString &arg1);

    void on_completer_buscarNombre_activated(const QString &arg1);

    void on_completer_buscarSerieNumero_activated(const QString& arg1);

    void on_pushButton_buscarSerie_clicked();

    void on_pushButton_buscarCodPer_clicked();

    void on_pushButton_buscarNomPer_clicked();

    void on_lineEdit_serie_textChanged(const QString &arg1);

    void on_tableWidget_itemDoubleClicked(QTableWidgetItem *item);

    void on_pushButton_imprimir_clicked();

    void on_unidad_closing_clicked();

    void on_pushButton_limpiarDatos_clicked();   

    void on_pushButton_reporteVentas_clicked();

    void on_threadCommand_finished();

    void on_pushButton_pararReloj_clicked();

    void on_pushButton_buscarComPer_clicked();

    void on_pushButton_izqComPer_clicked();

    void on_pushButton_derComPer_clicked();

    void on_dateTimeEdit_fechaEmision_dateChanged(const QDate &date);

    void on_pushButton_disparar_clicked();

    void on_pushButton_pagos_clicked();

    void on_pushButton_izqCom_clicked();

    void on_pushButton_derCom_clicked();

    void on_pushButton_liberarCola_clicked();

    void on_myProccessLiberarColaImpresion_finished(int exitCode, QProcess::ExitStatus exitStatus);

    void on_pushButton_generarCobranza_clicked();

    void on_lineEdit_nombre_textEdited(const QString &arg1);

private:
    void print_caja();

protected:
    void showEvent(QShowEvent *event);

    void closeEvent(QCloseEvent *event);

    bool eventFilter(QObject *watched, QEvent *event);

public:
    const static QString str_compra;
    const static QString str_venta;

    const static QString str_salida;
    const static QString str_npedido;
    const static QString str_boleta;
    const static QString str_factura;

private:
    Ui::Comprobante *ui;

    double totalDebe;
    QString id;

    int addCom;

    int pos;

    int corrector;

    QTimer* timer;

    QString str_transaccion_item;
    QString str_operacion_item;
    QString str_tipo_item;

    SunatConsultaRUC sunat_consultaRUC;
    ReniecConsultaDNI reniec_consultDNI;

    bool personaModified;
    QString currPersona;

    int filasCategoria;
    int columnasCategoria;

    int filasProducto;
    int columnasProducto;

    QString currentCategoria;

    QString clave;

    bool afterShow;
    bool firstShow;

    bool hasSunatReniec;

    QTcpSocket* m_pSocket;
    bool m_ConnectStatus;

    QString pago;
    QString nro_ticket;
    //QWebEngineView* view_mapa;

    QByteArray blockWritten;

    int countPrintComanda;

    QString fondoTapiz;
};

#endif // COMPROBANTE_H
