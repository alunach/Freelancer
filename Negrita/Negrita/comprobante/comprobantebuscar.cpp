#include "comprobantebuscar.h"
#include "ui_comprobantebuscar.h"
#include "xlsxdocument.h"
#include "xlsxrichstring.h"
#include "xlsxworkbook.h"
#include "xlsxformat.h"

#include <QtXml>
#include "smtpclient.h"
#include "mimemessage.h"
#include "mimetext.h"
#include "mimehtml.h"
#include "mimeattachment.h"
#include "SoapSunatCall.h"

ComprobanteBuscar::ComprobanteBuscar(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ComprobanteBuscar)
{
    ui->setupUi(this);

    ui->dateEdit_exportar->setDate(QDate::currentDate());

    ui->tableWidget->setAlternatingRowColors(true);

    ui->pushButton_exportar_conta->hide();
    ui->pushButton_enviarReporte->hide();
    //ui->pushButton->hide();
    //ui->pushButton_deliverys->hide();

    QDateTime dt_ini = QDateTime::currentDateTime();
    dt_ini.setTime(QTime(0, 0, 0));
    disconnect(ui->dateTimeEdit_ini, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_ini_dateTimeChanged(QDateTime)));
    ui->dateTimeEdit_ini->setDateTime(dt_ini);
    connect(ui->dateTimeEdit_ini, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_ini_dateTimeChanged(QDateTime)));
    QDateTime dt_fin = QDateTime::currentDateTime();
    dt_fin.setTime(QTime(23, 59, 59));
    disconnect(ui->dateTimeEdit_fin, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_fin_dateTimeChanged(QDateTime)));
    ui->dateTimeEdit_fin->setDateTime(dt_fin);
    connect(ui->dateTimeEdit_fin, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_fin_dateTimeChanged(QDateTime)));
    firstShow = false;
    afterShow = false;

    pos = 0;
    size_query = 1000;

    cod = "";
    nombre = "";
    direccion = "";

    ui->tableWidget->setColumnWidth(0, 0);
    ui->tableWidget->setColumnWidth(1, 100);
    ui->tableWidget->setColumnWidth(2, 130);
    ui->tableWidget->setColumnWidth(3, 300);
    ui->tableWidget->setColumnWidth(4, 100);
    ui->tableWidget->setColumnWidth(5, 500);
    ui->tableWidget->setColumnWidth(6, 100);
    ui->tableWidget->setColumnWidth(7, 180);

/*
    disconnect(ui->lineEdit_codigo, SIGNAL(returnPressed())
                , this, SLOT(on_lineEdit_codigo_returnPressed()));
    disconnect(ui->lineEdit_descripcion_buscar, SIGNAL(returnPressed())
                , this, SLOT(on_lineEdit_descripcion_buscar_returnPressed()));
    disconnect(ui->lineEdit_marca_buscar, SIGNAL(returnPressed())
                , this, SLOT(on_lineEdit_marca_buscar_returnPressed()));
    disconnect(ui->lineEdit_tipo_buscar, SIGNAL(returnPressed())
                , this, SLOT(on_lineEdit_tipo_buscar_returnPressed()));
    disconnect(ui->lineEdit_unidad_buscar, SIGNAL(returnPressed())
                , this, SLOT(on_lineEdit_unidad_buscar_returnPressed()));
*/
    QScrollBar* bar = ui->tableWidget->verticalScrollBar();
    connect(bar, SIGNAL(valueChanged(int)), this, SLOT(on_verticalScrollBar_valueChanged(int)));
    connect(bar, SIGNAL(actionTriggered(int)), this, SLOT(on_verticalScrollBar_actionTriggered(int)));

    ui->tableWidget->hideColumn(0);
    ui->tableWidget->hideColumn(8);
    ui->tableWidget->hideColumn(9);

    this->installEventFilter(this);        

    ui->tableWidget->installEventFilter(this);
    ui->lineEdit_buscar->installEventFilter(this);
    ui->pushButton_salir->installEventFilter(this);
}

ComprobanteBuscar::~ComprobanteBuscar()
{
    qDebug()<<"delete cliente";
    delete ui;
}

void ComprobanteBuscar::on_verticalScrollBar_actionTriggered(int value)
{
    QScrollBar* bar = ui->tableWidget->verticalScrollBar();

    /*
    qDebug()<<"activation value: "<<value;
    qDebug()<<"activation bar maximum: "<<bar->maximum();
    qDebug()<<"activation bar value: "<<bar->value();
    */
    if(bar->value() == bar->maximum()) {
        set_buscar();
    }
}
void ComprobanteBuscar::on_verticalScrollBar_valueChanged(int value)
{
    /*
    QScrollBar* bar = ui->tableWidget->verticalScrollBar();

    if(value == bar->maximum())
        set_buscar();
*/
}

void ComprobanteBuscar::on_tableWidget_itemDoubleClicked(QTableWidgetItem *item)
{
    //if(widget_previous){
        //on_pushButton_ingresar_clicked();
    //}else{
        //editarItem(item);
    //}

}

void ComprobanteBuscar::on_pushButton_salir_clicked()
{
    cod = "";
    this->close();
}
void ComprobanteBuscar::set_buscar()
{
    QString nombre = ui->lineEdit_buscar->text();
    nombre = nombre.trimmed();

    QString producto = ui->lineEdit_buscarProducto->text();
    producto = producto.trimmed();

    QString fecha_ini = ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString fecha_fin = ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString check_efectivo, check_visa, check_masterCard;
    QString check_compra, check_venta, check_egresos;
    QString check_boleta, check_factura, check_pre_venta, check_ncredito, check_ndebito;
    if(ui->checkBox_compra->isChecked()){
        check_compra = COMPRA;
    }
    if(ui->checkBox_venta->isChecked()){
        check_venta = VENTA;
    }
    if(ui->checkBox_egresos->isChecked()){
        check_egresos = EGRESOS;
    }
    if(ui->checkBox_efectivo->isChecked()){
        check_efectivo = EFECTIVO;
    }
    if(ui->checkBox_visa->isChecked()){
        check_visa = VISA;
    }
    if(ui->checkBox_masterCard->isChecked()){
        check_masterCard = MASTER_CARD;
    }
    if(ui->checkBox_boleta->isChecked()){
        check_boleta = BOLETA;
    }
    if(ui->checkBox_factura->isChecked()){
        check_factura = FACTURA;
    }
    if(ui->checkBox_ticket->isChecked()){
        check_pre_venta = TICKET;
    }
    if(ui->checkBox_ncredito->isChecked()){
        check_ncredito = NCREDITO;
    }
    if(ui->checkBox_ndebito->isChecked()){
        check_ndebito = NDEBITO;
    }
    QString str_query = "SELECT c.id, c.estado_item_nombre, CONCAT(c.serie,'-',c.numero)";
    str_query += ", GROUP_CONCAT(concat(c_h_prod.cantidad, ' | ', c_h_prod.nombre) SEPARATOR '\\n'), SUM(c_h_prod.precio)";
    str_query += ", c.nombre, c.pago_item_nombre, c.fecha_emision, c.operacion_item_nombre, c.tipo_item_nombre";
    //str_query += " FROM (SELECT * FROM comprobante c";
    str_query += " FROM comprobante c";

    /*
    dt_buscar_ini.setDate(QDate(dt_buscar_fin.date().year(), dt_buscar_fin.date().month(), dt_buscar_fin.date().day()));

    if(dt_buscar_ini.date() > ui->dateTimeEdit_ini->date())
        dt_buscar_ini.setTime(QTime(0,0,0));
    else
        dt_buscar_ini.setTime(QTime(ui->dateTimeEdit_ini->dateTime().time().hour()
                                    , ui->dateTimeEdit_ini->dateTime().time().hour()
                                    , ui->dateTimeEdit_ini->dateTime().time().second()));
    */


    /*
    str_query += " JOIN (SELECT c.id AS c3_id from comprobante c JOIN (SELECT c.id AS c2_id FROM comprobante c";
    str_query += " WHERE 1";
    QString operacion_item = "";
    if(check_compra.compare("") != 0){
        operacion_item += "c.operacion_item_nombre = '" + check_compra + "'";
    }

    if(check_venta.compare("") != 0){
        if(operacion_item.compare("") != 0){
            operacion_item += " OR c.operacion_item_nombre = '" + check_venta + "'";
        }else{
            operacion_item += "c.operacion_item_nombre = '" + check_venta + "'";
        }
    }
    if(check_egresos.compare("") != 0){
        if(operacion_item.compare("") != 0){
            operacion_item += " OR c.operacion_item_nombre = '" + check_egresos + "'";
        }else{
            operacion_item += "c.operacion_item_nombre = '" + check_egresos + "'";
        }
    }
    // FIRST
    if(operacion_item.compare("") != 0){
        str_query += " AND (" + operacion_item + ")";
    }

    QString pago_item = "";
    if(check_efectivo.compare("") != 0){
        pago_item += "c.pago_item_nombre = '" + check_efectivo + "'";
    }

    if(check_visa.compare("") != 0){
        if(pago_item.compare("") != 0){
            pago_item += " OR c.pago_item_nombre = '" + check_visa + "'";
        }else{
            pago_item += "c.pago_item_nombre = '" + check_visa + "'";
        }
    }
    if(check_masterCard.compare("") != 0){
        if(pago_item.compare("") != 0){
            pago_item += " OR c.pago_item_nombre = '" + check_masterCard + "'";
        }else{
            pago_item += "c.pago_item_nombre = '" + check_masterCard + "'";
        }
    }
    if(pago_item.compare("") != 0){
        str_query += " AND (" + pago_item + ")";
    }

    QString tipo_item = "";
    if(check_boleta.compare("") != 0){
        tipo_item += "c.tipo_item_nombre = '" + check_boleta + "'";
    }

    if(check_factura.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_factura + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_factura + "'";
        }
    }
    if(check_pre_venta.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_pre_venta + "'";
        }else{

            tipo_item += "c.tipo_item_nombre = '" + check_pre_venta + "'";
        }
    }
    if(check_ncredito.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_ncredito + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_ncredito + "'";
        }
    }
    if(check_ndebito.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_ndebito + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_ndebito + "'";
        }
    }    
    if(tipo_item.compare("") != 0){
        str_query += " AND (" + tipo_item + ")";
    }
    str_query += ") AS c2 ON c.id = c2.c2_id";
    str_query += " WHERE";

    str_query += " c.nombre LIKE '%"+nombre+"%'";
    str_query += ") AS c3 ON c3.c3_id = c.id";
    */
    str_query += " LEFT JOIN comprobante_has_persona c_h_per ON c.id = c_h_per.comprobante_id";
    str_query += " LEFT JOIN persona per ON c_h_per.persona_cod = per.cod";
    str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
    //str_query += " JOIN producto";

    //str_query += " WHERE nombre LIKE '%" + producto + "%')";
    //str_query += " AS prod ON prod.id = c_h_prod.producto_id";
    str_query += " WHERE c.fecha_emision BETWEEN '" + dt_buscar_ini.toString("yyyy-MM-dd hh:mm:ss") + "' AND '" + dt_buscar_fin.toString("yyyy-MM-dd hh:mm:ss") + "'";

    /*
    if(SYSTEM->tipo_persona.compare("Cajero") == 0)
        str_query += " AND c.cajero_usuario_id = '"+SYSTEM->id_usuario+"'";
    else
        str_query += "";*/
    str_query += " GROUP BY c.id";
    str_query += " ORDER BY c.numero DESC";

    str_query += " LIMIT " + QString().setNum(pos) + ", " + QString().setNum(size_query) + "";

    QSqlQuery query;
    qDebug() << str_query << endl;
    if (query.exec(str_query)) {
        qDebug()<<query.size();
        /*
        if(query.size() == 0){
            if(dt_buscar_ini.date() == ui->dateTimeEdit_ini->date())
                return;
            pos = 0;
            dt_buscar_fin = dt_buscar_fin.addDays(-1);
            dt_buscar_fin.setTime(QTime(23, 59, 59));
            return;
        }*/
        int rowCount = ui->tableWidget->rowCount();
        //ui->tableWidget->setRowCount(rowCount + query.size());
        //ui->tableWidget->setRowCount(rowCount + query.size());
        //ui->tableWidget->verticalHeader();
        //int columnCount = query.record().count();
        //ui->tableWidget->setColumnCount(columnCount);

        //ui->tableWidget->setHorizontalHeaderLabels(QStringList() << "ID" << "Estado" << "Numero" << "Descripción"
        //                                           << "Total" << "Nombre" << "Pago" << "Fecha");


        //ui->tableWidget->setColumnWidth(8, 150);
        int i = rowCount;
        while (query.next()) {
            ++pos;
            QString id = query.value(0).toString();
            QString estado = query.value(1).toString();
            QString s_nro = query.value(2).toString();
            //int n = 7 - nro_ticket.length();
            //nro_ticket = SYSTEM->zeros(n) + nro_ticket;
            //QString numero = nro_ticket;
            //QString cantidad = query.value(3).toString();
            QString descripcion = query.value(3).toString();
            QString total = QString().setNum(query.value(4).toString().toDouble(), ' ', 2);
            QString nombre = query.value(5).toString();
            QString pago = query.value(6).toString();
            QString fecha = query.value(7).toDateTime().toString("dd-MM-yyyy hh:mm:ss");
            QString operacion = query.value(8).toString();
            QString documento = query.value(9).toString();
            if(check_compra.compare("") == 0 && check_venta.compare("") == 0 && check_egresos.compare("") == 0){
            }else{
                if(operacion.compare(check_compra) == 0) {

                }else{
                    if(operacion.compare(check_venta) == 0) {

                    }else{
                        if(operacion.compare(check_egresos) == 0) {

                        }else{
                            continue;
                        }
                    }
                }
            }
            if(check_boleta.compare("") == 0 && check_factura.compare("") == 0 && check_ncredito.compare("") == 0
                    && check_ndebito.compare("") == 0 && check_pre_venta.compare("") == 0){
            }else{
                if(documento.compare(check_boleta) == 0) {

                }else{
                    if(documento.compare(check_factura) == 0) {

                    }else{
                        if(documento.compare(check_ncredito) == 0) {

                        }else{
                            if(documento.compare(check_ndebito) == 0) {

                            }else{
                                if(documento.compare(check_pre_venta) == 0) {

                                }else{
                                    continue;
                                }
                            }
                        }
                    }
                }
            }
            if(check_efectivo.compare("") == 0 && check_visa.compare("") == 0 && check_masterCard.compare("") == 0){

            }else{
                if(pago.compare(check_efectivo) == 0) {

                }else{
                    if(pago.compare(check_visa) == 0) {

                    }else{
                        if(pago.compare(check_masterCard) == 0) {

                        }else{
                            continue;
                        }
                    }
                }
            }

            if(ui->lineEdit_buscar->text().compare("") == 0) {

            }else{
                if(nombre.indexOf(ui->lineEdit_buscar->text(), 0, Qt::CaseInsensitive) == -1) {
                    continue;
                }
            }

            if(ui->lineEdit_buscarProducto->text().compare("") == 0) {

            }else{
                if(descripcion.indexOf(ui->lineEdit_buscarProducto->text(), 0, Qt::CaseInsensitive) == -1) {
                    qDebug()<<descripcion;
                    qDebug()<<ui->lineEdit_buscarProducto->text();
                    continue;
                }
            }
            int rowCount = ui->tableWidget->rowCount();
            //ui->tableWidget->setRowCount(rowCount + query.size());
            ui->tableWidget->setRowCount(rowCount + 1);

            ui->tableWidget->setRowHeight(i, 50);

            QTableWidgetItem* item_id = new QTableWidgetItem(id);
            item_id->setToolTip(id);
            QTableWidgetItem* item_estado = new QTableWidgetItem(estado);
            item_estado->setToolTip(estado);
            QTableWidgetItem* item_s_nro = new QTableWidgetItem(s_nro);
            item_s_nro->setToolTip(s_nro);
            item_s_nro->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            //descripcion = descripcion.mid(0, 50) + "\n" + descripcion.mid(50, descripcion.length()-50);
            QTableWidgetItem* item_descripcion = new QTableWidgetItem(descripcion);
            item_descripcion->setToolTip(descripcion);
            QTableWidgetItem* item_total = new QTableWidgetItem(total);
            item_total->setToolTip(total);
            item_total->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            QTableWidgetItem* item_nombre = new QTableWidgetItem(nombre);
            item_nombre->setToolTip(nombre);
            QTableWidgetItem* item_pago = new QTableWidgetItem(pago);
            item_pago->setToolTip(pago);
            QTableWidgetItem* item_fecha = new QTableWidgetItem(fecha);
            item_fecha->setToolTip(fecha);
            QTableWidgetItem* item_operacion = new QTableWidgetItem(operacion);
            item_operacion->setToolTip(operacion);
            QTableWidgetItem* item_documento = new QTableWidgetItem(documento);
            item_documento->setToolTip(documento);


            //cantidad = QString().setNum(cantidad.toDouble(), ' ', 3);
            total = QString().setNum(total.toDouble(), ' ', 2);
            ui->tableWidget->setItem(i, 0, item_id);
            ui->tableWidget->setItem(i, 1, item_estado);
            ui->tableWidget->setItem(i, 2, item_s_nro);
            //ui->tableWidget->setItem(pos, 3, new QTableWidgetItem(cantidad));
            ui->tableWidget->setItem(i, 3, item_descripcion);
            ui->tableWidget->setItem(i, 4, item_total);
            ui->tableWidget->setItem(i, 5, item_nombre);
            ui->tableWidget->setItem(i, 6, item_pago);
            ui->tableWidget->setItem(i, 7, item_fecha);
            ui->tableWidget->setItem(i, 8, item_operacion);
            ui->tableWidget->setItem(i, 9, item_documento);

            if(ui->tableWidget->item(i, 1)->text().compare("Anulado") == 0){
                for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
                    ui->tableWidget->item(i, j)->setTextColor(QColor(255, 0, 0));
                    ui->tableWidget->item(i, j)->setBackgroundColor(QColor(200, 255, 255));
                }
            }
            for(int j=0; j < ui->tableWidget->columnCount(); j++)
                ui->tableWidget->item(i, j)->setFlags(Qt::ItemIsEnabled
                                                             | Qt::ItemIsSelectable);
            ++i;

        }

        //SYSTEM->table_resize_to_contents(0, ui->tableWidget, size_query);
        //set_total();
    }else{

    }
}
void ComprobanteBuscar::set_buscarOrder()
{
    QString nombre = ui->lineEdit_buscar->text();
    nombre = nombre.trimmed();

    QString producto = ui->lineEdit_buscarProducto->text();
    producto = producto.trimmed();

    QString fecha_ini = ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString fecha_fin = ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString check_efectivo, check_visa, check_masterCard;
    QString check_compra, check_venta, check_egresos;
    QString check_boleta, check_factura, check_pre_venta, check_ncredito, check_ndebito;
    if(ui->checkBox_compra->isChecked()){
        check_compra = COMPRA;
    }
    if(ui->checkBox_venta->isChecked()){
        check_venta = VENTA;
    }
    if(ui->checkBox_egresos->isChecked()){
        check_egresos = EGRESOS;
    }
    if(ui->checkBox_efectivo->isChecked()){
        check_efectivo = EFECTIVO;
    }
    if(ui->checkBox_visa->isChecked()){
        check_visa = VISA;
    }
    if(ui->checkBox_masterCard->isChecked()){
        check_masterCard = MASTER_CARD;
    }
    if(ui->checkBox_boleta->isChecked()){
        check_boleta = BOLETA;
    }
    if(ui->checkBox_factura->isChecked()){
        check_factura = FACTURA;
    }
    if(ui->checkBox_ticket->isChecked()){
        check_pre_venta = TICKET;
    }
    if(ui->checkBox_ncredito->isChecked()){
        check_ncredito = NCREDITO;
    }
    if(ui->checkBox_ndebito->isChecked()){
        check_ndebito = NDEBITO;
    }
    QString str_query = "SELECT c.id, c.estado_item_nombre, CONCAT(c.serie,'-',c.numero)";
    str_query += ", GROUP_CONCAT(concat(c_h_prod.cantidad, ' | ', prod.nombre) SEPARATOR '\\n'), SUM(c_h_prod.precio)";
    str_query += ", c.nombre, c.pago_item_nombre, c.fecha_emision, c.operacion_item_nombre, c.tipo_item_nombre";
    str_query += " FROM (SELECT * FROM comprobante c";

    dt_buscar_ini.setDate(QDate(dt_buscar_fin.date().year(), dt_buscar_fin.date().month(), dt_buscar_fin.date().day()));

    if(dt_buscar_ini.date() > ui->dateTimeEdit_ini->date())
        dt_buscar_ini.setTime(QTime(0,0,0));
    else
        dt_buscar_ini.setTime(QTime(ui->dateTimeEdit_ini->dateTime().time().hour()
                                    , ui->dateTimeEdit_ini->dateTime().time().hour()
                                    , ui->dateTimeEdit_ini->dateTime().time().second()));
    str_query += " WHERE c.fecha_emision BETWEEN '" + dt_buscar_ini.toString("yyyy-MM-dd hh:mm:ss") + "' AND '" + dt_buscar_fin.toString("yyyy-MM-dd hh:mm:ss") + "') AS c";

    str_query += " JOIN (SELECT c.id AS c3_id from comprobante c JOIN (SELECT c.id AS c2_id FROM comprobante c";
    str_query += " WHERE 1";
    QString operacion_item = "";
    if(check_compra.compare("") != 0){
        operacion_item += "c.operacion_item_nombre = '" + check_compra + "'";
    }

    if(check_venta.compare("") != 0){
        if(operacion_item.compare("") != 0){
            operacion_item += " OR c.operacion_item_nombre = '" + check_venta + "'";
        }else{
            operacion_item += "c.operacion_item_nombre = '" + check_venta + "'";
        }
    }
    if(check_egresos.compare("") != 0){
        if(operacion_item.compare("") != 0){
            operacion_item += " OR c.operacion_item_nombre = '" + check_egresos + "'";
        }else{
            operacion_item += "c.operacion_item_nombre = '" + check_egresos + "'";
        }
    }
    // FIRST
    if(operacion_item.compare("") != 0){
        str_query += " AND (" + operacion_item + ")";
    }

    QString pago_item = "";
    if(check_efectivo.compare("") != 0){
        pago_item += "c.pago_item_nombre = '" + check_efectivo + "'";
    }

    if(check_visa.compare("") != 0){
        if(pago_item.compare("") != 0){
            pago_item += " OR c.pago_item_nombre = '" + check_visa + "'";
        }else{
            pago_item += "c.pago_item_nombre = '" + check_visa + "'";
        }
    }
    if(check_masterCard.compare("") != 0){
        if(pago_item.compare("") != 0){
            pago_item += " OR c.pago_item_nombre = '" + check_masterCard + "'";
        }else{
            pago_item += "c.pago_item_nombre = '" + check_masterCard + "'";
        }
    }
    if(pago_item.compare("") != 0){
        str_query += " AND (" + pago_item + ")";
    }

    QString tipo_item = "";
    if(check_boleta.compare("") != 0){
        tipo_item += "c.tipo_item_nombre = '" + check_boleta + "'";
    }

    if(check_factura.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_factura + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_factura + "'";
        }
    }
    if(check_pre_venta.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_pre_venta + "'";
        }else{

            tipo_item += "c.tipo_item_nombre = '" + check_pre_venta + "'";
        }
    }
    if(check_ncredito.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_ncredito + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_ncredito + "'";
        }
    }
    if(check_ndebito.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_ndebito + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_ndebito + "'";
        }
    }
    if(tipo_item.compare("") != 0){
        str_query += " AND (" + tipo_item + ")";
    }
    str_query += ") AS c2 ON c.id = c2.c2_id";
    str_query += " WHERE";

    str_query += " c.nombre LIKE '%"+nombre+"%'";
    str_query += ") AS c3 ON c3.c3_id = c.id";
    str_query += " LEFT JOIN comprobante_has_persona c_h_per ON c.id = c_h_per.comprobante_id";
    str_query += " LEFT JOIN persona per ON c_h_per.persona_cod = per.cod";
    str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
    str_query += " JOIN (SELECT * FROM producto";
    str_query += " WHERE nombre LIKE '%" + producto + "%')";
    str_query += " AS prod ON prod.id = c_h_prod.producto_id";
    str_query += " GROUP BY c.id";
    str_query += " ORDER BY c.fecha_emision DESC";

    str_query += " LIMIT " + QString().setNum(pos) + ", " + QString().setNum(size_query) + "";

    QSqlQuery query;
    qDebug() << str_query << endl;
    if (query.exec(str_query)) {
        qDebug()<<query.size();
        if(query.size() == 0){
            if(dt_buscar_ini.date() == ui->dateTimeEdit_ini->date())
                return;
            pos = 0;
            dt_buscar_fin = dt_buscar_fin.addDays(-1);
            dt_buscar_fin.setTime(QTime(23, 59, 59));
            return;
        }
        int rowCount = ui->tableWidget->rowCount();
        ui->tableWidget->setRowCount(rowCount + query.size());
        //ui->tableWidget->verticalHeader();
        //int columnCount = query.record().count();
        //ui->tableWidget->setColumnCount(columnCount);

        //ui->tableWidget->setHorizontalHeaderLabels(QStringList() << "ID" << "Estado" << "Numero" << "Descripción"
        //                                           << "Total" << "Nombre" << "Pago" << "Fecha");


        //ui->tableWidget->setColumnWidth(8, 150);
        int i = rowCount;
        while (query.next()) {
            ui->tableWidget->setRowHeight(i, 50);

            QString id = query.value(0).toString();
            QString estado = query.value(1).toString();
            QString s_nro = query.value(2).toString();
            //int n = 7 - nro_ticket.length();
            //nro_ticket = SYSTEM->zeros(n) + nro_ticket;
            //QString numero = nro_ticket;
            //QString cantidad = query.value(3).toString();
            QString descripcion = query.value(3).toString();
            QString total = QString().setNum(query.value(4).toString().toDouble(), ' ', 2);
            QString nombre = query.value(5).toString();
            QString pago = query.value(6).toString();
            QString fecha = query.value(7).toDateTime().toString("dd-MM-yyyy hh:mm:ss");
            QString operacion = query.value(8).toString();
            QString documento = query.value(9).toString();

            QTableWidgetItem* item_id = new QTableWidgetItem(id);
            item_id->setToolTip(id);
            QTableWidgetItem* item_estado = new QTableWidgetItem(estado);
            item_estado->setToolTip(estado);
            QTableWidgetItem* item_s_nro = new QTableWidgetItem(s_nro);
            item_s_nro->setToolTip(s_nro);
            item_s_nro->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            //descripcion = descripcion.mid(0, 50) + "\n" + descripcion.mid(50, descripcion.length()-50);
            QTableWidgetItem* item_descripcion = new QTableWidgetItem(descripcion);
            item_descripcion->setToolTip(descripcion);
            QTableWidgetItem* item_total = new QTableWidgetItem(total);
            item_total->setToolTip(total);
            item_total->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            QTableWidgetItem* item_nombre = new QTableWidgetItem(nombre);
            item_nombre->setToolTip(nombre);
            QTableWidgetItem* item_pago = new QTableWidgetItem(pago);
            item_pago->setToolTip(pago);
            QTableWidgetItem* item_fecha = new QTableWidgetItem(fecha);
            item_fecha->setToolTip(fecha);
            QTableWidgetItem* item_operacion = new QTableWidgetItem(operacion);
            item_operacion->setToolTip(operacion);
            QTableWidgetItem* item_documento = new QTableWidgetItem(documento);
            item_documento->setToolTip(documento);


            //cantidad = QString().setNum(cantidad.toDouble(), ' ', 3);
            total = QString().setNum(total.toDouble(), ' ', 2);
            ui->tableWidget->setItem(i, 0, item_id);
            ui->tableWidget->setItem(i, 1, item_estado);
            ui->tableWidget->setItem(i, 2, item_s_nro);
            //ui->tableWidget->setItem(pos, 3, new QTableWidgetItem(cantidad));
            ui->tableWidget->setItem(i, 3, item_descripcion);
            ui->tableWidget->setItem(i, 4, item_total);
            ui->tableWidget->setItem(i, 5, item_nombre);
            ui->tableWidget->setItem(i, 6, item_pago);
            ui->tableWidget->setItem(i, 7, item_fecha);
            ui->tableWidget->setItem(i, 8, item_operacion);
            ui->tableWidget->setItem(i, 9, item_documento);

            if(ui->tableWidget->item(i, 1)->text().compare("Anulado") == 0){
                for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
                    ui->tableWidget->item(i, j)->setTextColor(QColor(255, 0, 0));
                    ui->tableWidget->item(i, j)->setBackgroundColor(QColor(200, 255, 255));
                }
            }
            for(int j=0; j < ui->tableWidget->columnCount(); j++)
                ui->tableWidget->item(i, j)->setFlags(Qt::ItemIsEnabled
                                                             | Qt::ItemIsSelectable);
            ++i;
            ++pos;
        }

        //SYSTEM->table_resize_to_contents(0, ui->tableWidget, size_query);
        //set_total();
    }else{

    }
}
void ComprobanteBuscar::set_total()
{
    QSqlQuery query;
    QString str_query;
    str_query  = "SELECT c.operacion_item_nombre, SUM(c_h_prod.precio), c.pago_item_nombre";
    str_query += " FROM comprobante c";
    str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
    str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
    str_query += " WHERE c.estado_item_nombre = '" + QString(ACTIVO) + "'";
    str_query += " AND DATE(c.fecha_emision) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";
    str_query += " GROUP BY c.operacion_item_nombre, prod.id, c_h_prod.precio, c.pago_item_nombre";
    str_query += " ORDER BY c.operacion_item_nombre DESC, c.pago_item_nombre, prod.nombre";

    qDebug()<<str_query;
    if(query.exec(str_query)){
        double val_ventas_efectivo = 0.0, val_compras_efectivo = 0.0, val_egresos_efectivo = 0.0
                , val_ventas_masterCard = 0.0, val_compras_masterCard = 0.0, val_egresos_masterCard = 0.0
                , val_ventas_visa = 0.0, val_compras_visa = 0.0, val_egresos_visa = 0.0;

        while(query.next()){
            QString operacion, precio, pago;

            operacion = query.value(0).toString();
            precio = QString().setNum(query.value(1).toDouble(), ' ', 2);
            pago = query.value(2).toString();

            if(operacion.compare(VENTA) == 0){
                if(pago.compare(EFECTIVO) == 0){
                    val_ventas_efectivo += precio.toDouble();
                }
                if(pago.compare(MASTER_CARD) == 0){
                    val_ventas_masterCard += precio.toDouble();
                }
                if(pago.compare(VISA) == 0){
                    val_ventas_visa += precio.toDouble();
                }
            }
            if(operacion.compare(COMPRA) == 0){
                if(pago.compare(EFECTIVO) == 0){
                    val_compras_efectivo += precio.toDouble();
                }
                if(pago.compare(MASTER_CARD) == 0){
                    val_compras_masterCard += precio.toDouble();
                }
                if(pago.compare(VISA) == 0){
                    val_compras_visa += precio.toDouble();
                }
            }
            if(operacion.compare(EGRESOS) == 0){
                if(pago.compare(EFECTIVO) == 0){
                    val_egresos_efectivo += precio.toDouble();
                }
                if(pago.compare(MASTER_CARD) == 0){
                    val_egresos_masterCard += precio.toDouble();
                }
                if(pago.compare(VISA) == 0){
                    val_egresos_visa += precio.toDouble();
                }
            }
        }
        QString total = QString().setNum(((val_ventas_efectivo)
                                                - (val_compras_efectivo)
                                                - (val_egresos_efectivo)), ' ', 2);
        ui->lineEdit_totalDown->setText(total);
        ui->lineEdit_totalUp->setText(total);
    }
}

void ComprobanteBuscar::on_lineEdit_buscar_textChanged(const QString& arg)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    //ui->tableWidget->setColumnCount(0);


    set_buscar();
}
void ComprobanteBuscar::on_lineEdit_buscar_returnPressed()
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    qDebug()<<"return pressed";
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    //ui->tableWidget->setColumnCount(0);


    set_buscar();
}
void ComprobanteBuscar::showEvent(QShowEvent *se)
{
    se->accept();

    afterShow = true;

    if(!firstShow){
        on_lineEdit_buscar_textChanged(ui->lineEdit_buscar->text());
        //on_lineEdit_descripcion_buscar_returnPressed();
        firstShow = true;
    }else{
        //on_lineEdit_buscar_textChanged(ui->lineEdit_buscar->text());
    }
}
void ComprobanteBuscar::closeEvent(QCloseEvent *ce)
{
    ce->accept();
    emit closing();
}
bool ComprobanteBuscar::eventFilter(QObject *obj, QEvent *e)
{
    QWidget* w_temp;
    w_temp = this;
    if(obj == w_temp){
        if(e->type() == QEvent::MouseButtonPress){
            if(focusWidget()){
                focusWidget()->setFocus();
            }
            return true;
        }
        if(e->type() == QEvent::MouseButtonDblClick){
            if(focusWidget()){
                focusWidget()->setFocus();
            }
            return true;
        }
        if(e->type() == QEvent::Paint){
            if(afterShow) {
                if(focusWidget()){
                    ui->lineEdit_buscar->setFocus();
                    ui->lineEdit_buscar->setCursorPosition(ui->lineEdit_buscar->text().length());
                }
                afterShow = false;
            }
            return true;
        }
        if(e->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)e;

            switch(KeyEvent->key())
            {
            case Qt::Key_Escape:
                ui->pushButton_salir->click();
                return true;
            case Qt::Key_Up: {
                if (this->focusWidget() != ui->tableWidget) {
                    ui->tableWidget->setFocus(Qt::TabFocusReason);
                    if (ui->tableWidget->currentItem())
                        ui->tableWidget->currentItem()->setSelected(true);
                    return true;
                }
            }break;
            case Qt::Key_Down: {
                if (this->focusWidget() != ui->tableWidget) {
                    ui->tableWidget->setFocus(Qt::TabFocusReason);
                    if (ui->tableWidget->currentItem())
                        ui->tableWidget->currentItem()->setSelected(true);
                    return true;
                }
            }break;
            }
        }else{

        }
        return false;
    }
    w_temp = ui->tableWidget;
    if (obj == w_temp) {
        if (e->type() == QEvent::KeyPress) {
            QKeyEvent *KeyEvent = (QKeyEvent*)e;

            switch (KeyEvent->key())
            {
            case Qt::Key_Return:
                //ui->pushButton_ingresar->click();
                return true;
            case Qt::Key_Enter:{
                QKeyEvent* key = new QKeyEvent(QEvent::KeyPress, Qt::Key_Return, Qt::NoModifier);
                QApplication::sendEvent(w_temp, key);
                return true;
            }break;
            case Qt::Key_Up: {
                QTableWidgetItem* item = ui->tableWidget->item(ui->tableWidget->currentRow()-1, ui->tableWidget->currentColumn());
                if(item)
                    on_tableWidget_itemClicked(item);
                return false;

            }
            case Qt::Key_Down: {
                QTableWidgetItem* item = ui->tableWidget->item(ui->tableWidget->currentRow()+1, ui->tableWidget->currentColumn());
                if(item)
                    on_tableWidget_itemClicked(item);

                int index = ui->tableWidget->currentRow();
                if (index == ui->tableWidget->rowCount() - 1) {
                    set_buscar();
                    return true;
                }
            }break;
            }

        } else {

        }
        return false;
    }
    w_temp = ui->lineEdit_buscar;
    if (obj == w_temp) {
        if (e->type() == QEvent::KeyPress) {
            QKeyEvent *KeyEvent = (QKeyEvent*)e;

            switch (KeyEvent->key())
            {
            case Qt::Key_Return: {
                on_lineEdit_buscar_returnPressed();
                return true;
            }break;
            case Qt::Key_Enter:{
                QKeyEvent* key = new QKeyEvent(QEvent::KeyPress, Qt::Key_Return, Qt::NoModifier);
                QApplication::sendEvent(w_temp, key);
                return true;
            }break;
            }

        } else {

        }
        return false;
    }

    w_temp = ui->pushButton_salir;
    if (obj == w_temp) {
        if (e->type() == QEvent::KeyPress) {
            QKeyEvent *KeyEvent = (QKeyEvent*)e;

            switch (KeyEvent->key())
            {
            case Qt::Key_Tab:{
                this->setFocus();
            }break;
            case Qt::Key_Return: {
                ui->pushButton_salir->click();
                return true;
            }break;
            case Qt::Key_Enter:{
                QKeyEvent* key = new QKeyEvent(QEvent::KeyPress, Qt::Key_Return, Qt::NoModifier);
                QApplication::sendEvent(w_temp, key);
                return true;
            }break;
            }

        } else {

        }
        return false;
    }

    return eventFilter(obj, e);
}

void ComprobanteBuscar::on_pushButton_ingresar_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Selecciona un item de la tabla.", "Ok");
        return;
    }

    int row = item->row();
    QTableWidget* tb = ui->tableWidget;

    cod = tb->item(row, 0)->text();
    nombre = tb->item(row, 1)->text();
    direccion = tb->item(row, 2)->text();

    this->close();
}

void ComprobanteBuscar::on_dateTimeEdit_ini_dateTimeChanged(const QDateTime &dateTime)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);        

    set_buscar();
}

void ComprobanteBuscar::on_dateTimeEdit_fin_dateTimeChanged(const QDateTime &dateTime)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);    

    set_buscar();
}

void ComprobanteBuscar::on_checkBox_efectivo_toggled(bool checked)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);        

    set_buscar();
}

void ComprobanteBuscar::on_checkBox_visa_toggled(bool checked)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);    

    set_buscar();
}

void ComprobanteBuscar::on_checkBox_masterCard_toggled(bool checked)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);    

    set_buscar();
}

void ComprobanteBuscar::on_pushButton_anular_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione item", "Aceptar");
        return;
    }
    int ret = QMessageBox::warning(this, "Advertencia", "Ingrese contraseña de Administrador", "Ok", "Cancelar");
    switch(ret){
    case 0:{
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->setModalidad(AdminPass::ADMIN_PASS);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            return;
        }
        delete ap;

    }break;
    case 1:{

    }break;
    }

    /*
    QDate item_date = QDateTime::fromString(ui->tableWidget->item(item->row(), 7)->text(), "dd-MM-yyyy hh:mm:ss").date();
    qDebug()<<item_date;
    if(item_date != QDate::currentDate()){
        if(SYSTEM->tipo_persona.compare(Persona::master) != 0 && SYSTEM->tipo_persona.compare(Persona::administrador) != 0){
            QMessageBox::warning(this, "Advertencia", "Solo puede con fecha de hoy.\nSe requiere al usuario \"Master\" o \"Admin\".", "Aceptar");
            return;
        }
    }*/

    QString estado = ui->tableWidget->item(item->row(), 1)->text();

    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();
    if(operacion.compare(VENTA) == 0 && (documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0)){
        double total = ui->tableWidget->item(item->row(), 4)->text().toDouble();
        if(total == 0.0){
            QMessageBox::warning(this, "Advertencia", "No se puede anular documentos con un total en cero", "Aceptar");
            return;
        }
        QString str_query = "";
        QSqlQuery query;

        QString id = ui->tableWidget->item(item->row(), 0)->text();
        str_query += "SELECT chc.id FROM comprobante_has_comprobante chc JOIN comprobante nc ON nc.id = chc.comprobante_id";
        str_query += " WHERE chc.comprobante_id1 = " + id + " AND nc.tipo_item_nombre = '" + QString(NCREDITO) + "'";

        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next())
                return;
        }
        //if(estado.compare("Anulado") == 0)
        //    return;
        AnularCPE* w = new AnularCPE(this);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowFlag(Qt::Dialog);
        w->setWindowModality(Qt::WindowModal);

        QStringList s_n = ui->tableWidget->item(item->row(), 2)->text().split(QRegularExpression("-"), QString::SkipEmptyParts);
        w->set_serie_numero(s_n[0], s_n[1], documento);

        w->show();
        //QMessageBox::warning(this, "Advertencia", "No se puede anular boletas y facturas aun.", "Aceptar");
        return;
    }
    if(operacion.compare(VENTA) == 0 && (documento.compare(NCREDITO) == 0)){
        //QMessageBox::warning(this, "Advertencia", "No se puede anular boletas y facturas aun.", "Aceptar");
        return;
    }

}

void ComprobanteBuscar::on_pushButton_ver_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Ver item", "Aceptar");
        return;
    }
    PreviewTicket* w = new PreviewTicket;
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowModality(Qt::ApplicationModal);

    QString id = ui->tableWidget->item(item->row(), 0)->text();
    QString estado = ui->tableWidget->item(item->row(), 1)->text();
    QString numero = ui->tableWidget->item(item->row(), 2)->text();
    QString nombre = ui->tableWidget->item(item->row(), 5)->text();
    QString pago = ui->tableWidget->item(item->row(), 6)->text();
    QString fecha = ui->tableWidget->item(item->row(), 7)->text();

    w->set_cabecera(numero, fecha, nombre, pago);

    w->set_detalle(id);

    //w->ver_documento();
    //w->ver_documento_asa();
    w->ver_documento_machelo();

    w->show();

    w->resize(500, 600);
}

void ComprobanteBuscar::on_pushButton_habilitar_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione item", "Aceptar");
        return;
    }
    int ret = QMessageBox::warning(this, "Advertencia", "Ingrese contraseña de Administrador", "Ok", "Cancelar");
    switch(ret){
    case 0:{
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->setModalidad(AdminPass::ADMIN_PASS);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            return;
        }
        delete ap;

    }break;
    case 1:{
        return;
    }break;
    }

    /*
    QDate item_date = QDateTime::fromString(ui->tableWidget->item(item->row(), 7)->text(), "dd-MM-yyyy hh:mm:ss").date();
    qDebug()<<item_date;
    if(item_date != QDate::currentDate()){
        if(SYSTEM->tipo_persona.compare(Persona::master) != 0 || SYSTEM->tipo_persona.compare(Persona::administrador) != 0){
            QMessageBox::warning(this, "Advertencia", "Solo puede con fecha de hoy.\nSe requiere al usuario \"Master\" o \"Administrador\".", "Aceptar");
            return;
        }
    }*/

    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();
    /*
    if(operacion.compare(VENTA) == 0 && (documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0)){

        //QMessageBox::warning(this, "Advertencia", "No se puede anular boletas y facturas aun.", "Aceptar");
        return;
    }
    if(operacion.compare(VENTA) == 0 && (documento.compare(NCREDITO) == 0)){
        //QMessageBox::warning(this, "Advertencia", "No se puede anular boletas y facturas aun.", "Aceptar");
        return;
    }*/

    QString str_query = "";
    QSqlQuery query;

    QString id = ui->tableWidget->item(item->row(), 0)->text();
    str_query += "UPDATE comprobante SET estado_item_nombre = 'Activo'";
    str_query += " WHERE id = " + id;

    if(query.exec(str_query)){
        for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
            ui->tableWidget->item(item->row(), j)->setTextColor(QColor(0, 0, 0));
            ui->tableWidget->item(item->row(), j)->setBackgroundColor(QColor(255, 255, 255));
        }
        ui->tableWidget->item(item->row(), 1)->setText("Activo");

        QString id = ui->tableWidget->item(item->row(), 0)->text();
        for(int i = item->row()-1; i >= 0; i--){
            if(id.compare(ui->tableWidget->item(i, 0)->text()) == 0){
                for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
                    ui->tableWidget->item(i, j)->setTextColor(QColor(0, 0, 0));
                    ui->tableWidget->item(i, j)->setBackgroundColor(QColor(255, 255, 255));
                }
                ui->tableWidget->item(i, 1)->setText("Activo");
            }else{
                break;
            }
        }
        for(int i = item->row()+1; i < ui->tableWidget->rowCount(); i++){
            if(id.compare(ui->tableWidget->item(i, 0)->text()) == 0){
                for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
                    ui->tableWidget->item(i, j)->setTextColor(QColor(0, 0, 0));
                    ui->tableWidget->item(i, j)->setBackgroundColor(QColor(255, 255, 255));
                }
                ui->tableWidget->item(i, 1)->setText("Activo");
            }else{
                break;
            }
        }

        //SYSTEM->table_resize_to_contents(0, ui->tableWidget, size_query);

        set_total();
    }

}

void ComprobanteBuscar::on_pushButton_exportar_clicked()
{
    QString curPath = QDir::currentPath()+"/../reportes";
    QFileDialog dialog(this, "Abrir Archivo", curPath);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    dialog.setFileMode(QFileDialog::Directory);
    //dialog.setNameFilter(tr("Archivo Excel (*.xlsx)"));

    if (dialog.exec()) {
        directory = dialog.directory().absolutePath();
    }
    else {
        return;
    }
    qDebug() << directory << Qt::endl;
    QProcess* process = new QProcess(this);
    process->start("taskkill", QStringList()<<"/F"<<"/IM"<<"EXCEL.exe");
    connect(process, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(on_myProccess_admin_finished(int,QProcess::ExitStatus)));
}

void ComprobanteBuscar::on_lineEdit_buscarProducto_textChanged(const QString &arg1)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    set_buscar();
}


void ComprobanteBuscar::on_thread_timeout_reporte()
{
    QString name_reporte = "reporte_" + ui->dateEdit_exportar->date().toString("dd-MM-yyyy")+ ".xlsx";
    QProcess process;
    process.start("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                  + directory + "/" + name_reporte + "\"");
    if (!process.waitForStarted()) {
        // report error
    }
}
void ComprobanteBuscar::on_checkBox_compra_toggled(bool checked)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    //ui->tableWidget->setColumnCount(0);


    set_buscar();
}

void ComprobanteBuscar::on_checkBox_venta_toggled(bool checked)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    //ui->tableWidget->setColumnCount(0);

    set_buscar();
}

void ComprobanteBuscar::on_checkBox_egresos_toggled(bool checked)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    //ui->tableWidget->setColumnCount(0);

    set_buscar();
}

void ComprobanteBuscar::on_checkBox_boleta_toggled(bool checked)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    //ui->tableWidget->setColumnCount(0);

    set_buscar();
}

void ComprobanteBuscar::on_checkBox_factura_toggled(bool checked)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    //ui->tableWidget->setColumnCount(0);

    set_buscar();
}
/*
void ComprobanteBuscar::on_pushButton_deliverys_clicked()
{
    Delivery* w = new Delivery(this);
    w->setWindowFlag(Qt::Dialog);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowModality(Qt::WindowModal);

    w->show();
}*/
void ComprobanteBuscar::on_datosModificables_closing()
{
    DatosModifcables* w = (DatosModifcables*)sender();

    int opc = w->getOpc();

    if(opc == DatosModifcables::CONTINUAR){
        QString str_query;
        str_query = "SELECT SUM(IF(delivery_estado_item_nombre = 'Activo', 1, 0)) FROM comprobante";
        str_query += " WHERE DATE(fecha_emision) = '"+QDate::currentDate().toString("yyyy-MM-dd")+"'";
        QSqlQuery query;
        qDebug()<<str_query;
        if(query.exec(str_query)){
            query.next();
            int isDelivery = query.value(0).toInt();
            if(isDelivery > 0){
                QMessageBox::warning(this, "Advertencia", "Corrija los gastos en delivery", "Aceptar");
                return;
            }
        }else{
            QMessageBox::critical(this, "Error", ".", "Aceptar");
            return;
        }

        QString curPath = QDir::currentPath();
        QFileDialog dialog(this, "Abrir Archivo", curPath);
        dialog.setAcceptMode(QFileDialog::AcceptOpen);
        dialog.setFileMode(QFileDialog::Directory);
        //dialog.setNameFilter(tr("Archivo Excel (*.xlsx)"));

        if (dialog.exec()) {
            directory = dialog.directory().absolutePath();
        }
        else {
            return;
        }
        qDebug() << directory << endl;

        QProcess* process = new QProcess(this);
        //process->moveToThread(QApplication::instance()->thread());
        process->start("taskkill", QStringList()<<"/F"<<"/IM"<<"EXCEL.exe");
        connect(process, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(on_myProccess_finished(int,QProcess::ExitStatus)));
    }
}

void ComprobanteBuscar::on_checkBox_ticket_toggled(bool checked)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    //ui->tableWidget->setColumnCount(0);

    set_buscar();
}

void ComprobanteBuscar::on_checkBox_ncredito_toggled(bool checked)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    //ui->tableWidget->setColumnCount(0);

    set_buscar();
}
void ComprobanteBuscar::on_checkBox_ndebito_toggled(bool checked)
{
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    //ui->tableWidget->setColumnCount(0);

    set_buscar();
}
void ComprobanteBuscar::on_pushButton_enviarSUNAT_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione item", "Aceptar");
        return;
    }
/*
    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();
    if(operacion.compare(VENTA) == 0 && (documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0)){
        SoapSunatCall obj;
        obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
        obj.set_str_keyfile((char *)"mykey.pem");
        obj.set_str_password((char *)"4t48gWXqdd358Msx");
        obj.set_str_cafile((char *)"myca.pem");
        obj.set_str_certfile((char *)"mycert.pem");
        obj.set_str_sec_username((char *)"20498590587ELBIBAM6");
        obj.set_str_sec_password((char *)"nArputo-");

        QString str_ruc = "20498590587";
        //QString str_razon = "20498590587";
        QString str_serie = ui->lineEdit_serie->text();
        QString str_numero = ui->lineEdit_numero->text();

        std::string fileName_zip = QString(str_ruc+"-"+"03"+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
        std::string fileName_xml = QString(str_ruc+"-"+"03"+"-"+str_serie+"-"+str_numero+".XML").toStdString();


        obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
        obj.set_str_zip_xml_out_filename((char *)"res.zip");
        obj.set_str_xml_file((char *)fileName_xml.c_str());
        obj.set_str_id_signature((char *)"SignatureKG");


        qDebug()<<fileName_xml.c_str();
        if(obj.xmlDSig() < 0){
            QMessageBox::information(this, "Informacion", "No se puede firmar el documento","Aceptar");
            SYSTEM->rollback();
            return;
        }else{
            qDebug() << "Se firmo el doc" << endl;
        }



        QString app_dir = QCoreApplication::applicationDirPath();

        QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
        QString str_rel = "";
        //qDebug() << cmp_release << endl;
        if(cmp_release.compare("/release") == 0){
            str_rel = "/release";
            //qDebug() << str_rel << endl;
        }

        app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
        app_dir.replace("/","\\");
        QString str_zip_dir = "\"" + app_dir + "\\"+QString(fileName_zip.c_str())+"\"";

        QString command = "\"c:\\Program Files\\7-Zip\\7z.exe\" a -tzip"
                          " "+str_zip_dir+" "+QString(fileName_xml.c_str());

        qDebug()<<command;
        QProcess process;
        process.start(command);
        //QProcess::execute(command);
        process.waitForFinished();
        //QMessageBox::warning(this, "Advertencia", "No se puede anular boletas y facturas aun.", "Aceptar");
        return;
    }*/
}

void ComprobanteBuscar::on_pushButton_imprimir_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione item", "Aceptar");
        return;
    }
    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();

    if(operacion.compare(VENTA) == 0 && (documento.compare(TICKET) == 0 || documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0
                                         || documento.compare(NCREDITO) == 0)){
        QString id = ui->tableWidget->item(item->row(), 0)->text();

        QString str_query;
        str_query = "(SELECT c.serie, c.numero, c.fecha_emision, c.delivery, c.vuelto, c.pago_item_nombre, c.direccion, c.nombre, c.cajero, c.motivo, c2.serie, c2.numero FROM comprobante";
        str_query += " LEFT JOIN comprobante_has_comprobante ch ON ch.comprobante_id = c.id";
        str_query += " LEFT JOIN comprobante c2 ON ch.comprobante_id1 = c2.id";
        str_query += " WHERE id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT per.cod, per.nombre, per.direccion, per.tipo_item_nombre, '', '', '', '', '', '', '', '' FROM comprobante_has_persona com_h_per";
        str_query += " JOIN persona per ON per.cod = com_h_per.persona_cod";
        str_query += " WHERE com_h_per.comprobante_id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT com_h_prod.cantidad, 'UND', prod.nombre, com_h_prod.precio, com_h_prod.icbper, '', '', '', '', '', '', '' FROM comprobante_has_producto com_h_prod";
        str_query += " JOIN producto prod ON prod.id = com_h_prod.producto_id";
        str_query += " WHERE com_h_prod.comprobante_id='"+id+"')";

        QSqlQuery query;

        qDebug()<<str_query;
        if(query.exec(str_query)){
            query.next();
            QString serie = query.value(0).toString();
            QString numero = query.value(1).toString();
            QDateTime dt = query.value(2).toDateTime();
            double delivery_query = query.value(3).toDouble();
            double vuelto_query = query.value(4).toDouble();
            QString pago_query = query.value(5).toString();
            QString direccion_query = query.value(6).toString();
            QString nombre_query = query.value(7).toString();
            QString cajero = query.value(8).toString();
            QString motivo = query.value(9).toString();
            QString serieRef = query.value(10).toString();
            QString numeroRef = query.value(11).toString();

            query.next();
            QString cod = query.value(0).toString();
            QString tipo_persona = query.value(3).toString();

            if(tipo_persona.compare(Persona::cliente_eventual) == 0 || tipo_persona.compare(Persona::cliente_delivery) == 0){
                cod = "";
            }
            qDebug()<<serie+"-"+numero;
            QFile file("print_epson.dat");
            file.remove();
            if (!file.open(QFile::WriteOnly)) {
                qDebug() << "Could not open file for writing";
                return;
            }
            QDataStream out(&file);
            out.setVersion(QDataStream::Qt_4_8);

            // INITIALIZE PRINTER
            out << (qint64)0x00001B40;

            // DLE ENQ
            out << (qint64)0x00100502;

            SYSTEM->epson_lineFeed(out);

            QVector<QString> centerTexts;
            if(documento.compare("Pre-Venta") == 0){
                //out << (qint64)0x001B4501;
                centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"\"REST. AGUSTINA TRADICION\""+QString(QChar(0x001B))+QString(QChar(0x4500)));
                //out << (qint64)0x001B4500;
                centerTexts.push_back("                                          ");
            }else{
                centerTexts.push_back("RUC: 20605340360");
                //out << (qint64)0x001B4501;
                centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"REST. AGUSTINA TRADICION E.I.R.L."+QString(QChar(0x001B))+QString(QChar(0x4500)));
                //out << (qint64)0x001B4500;
                centerTexts.push_back("Direccion: AV. SAN MARTIN NRO. 701");
                centerTexts.push_back(" (ESQUINA AVENIDA PROGRESO-PARQUE MAYTA CA)");
                centerTexts.push_back(" AREQUIPA - AREQUIPA - MIRAFLORES");
                centerTexts.push_back(" Tel.: 054-418059");
                centerTexts.push_back("                                          ");
            }
            centerTexts.push_back("CAJERO: "+cajero);
            centerTexts.push_back("                                          ");

            if(documento.compare("Pre-Venta") == 0){
                //centerTexts.push_back("");
                //centerTexts.push_back("                                          ");
                //QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
                centerTexts.push_back("Serie-Nro: " + serie + "-" + numero);
                if(cod.length() == 8){
                    centerTexts.push_back("DNI: "+cod);
                }
                if(cod.length() == 11){
                    centerTexts.push_back("RUC: " + cod);
                }
                //ui->radioButton_llevar->isChecked();
                QString nombre = "Nombre: " + nombre_query;
                SYSTEM->epson_vector_text(centerTexts, nombre, 42);
            }
            if(documento.compare("Boleta") == 0){
                centerTexts.push_back("BOLETA ELECTRONICA");
                centerTexts.push_back("                                          ");

                centerTexts.push_back("Serie-Nro: " + serie + "-" + numero);
                if(cod.length() == 8){
                    centerTexts.push_back("DNI: "+cod);
                }
                //ui->radioButton_llevar->isChecked();
                QString nombre = "Nombre: " + nombre_query;
                SYSTEM->epson_vector_text(centerTexts, nombre, 42);
            }
            if(documento.compare("Factura") == 0){
                centerTexts.push_back("FACTURA ELECTRONICA");
                centerTexts.push_back("                                          ");

                centerTexts.push_back("Serie-Nro: " + serie + "-" + numero);

                centerTexts.push_back("RUC: " + cod);

                QString nombre = "Razon S.: " + nombre_query;
                SYSTEM->epson_vector_text(centerTexts, nombre, 42);
            }
            if(documento.compare("NCredito") == 0){
                centerTexts.push_back("NOTDA CREDITO");
                centerTexts.push_back("                                          ");

                centerTexts.push_back("Serie-Nro: " + serie + "-" + numero);
                centerTexts.push_back("Doc. Referencia: " + serieRef + "-" + numeroRef);
                SYSTEM->epson_vector_text(centerTexts, motivo, 42);

                centerTexts.push_back("RUC: " + cod);

                QString nombre = "Razon S.: " + nombre_query;
                SYSTEM->epson_vector_text(centerTexts, nombre, 42);
            }

            QString direccion = "Direccion: " + direccion_query;
            SYSTEM->epson_vector_text(centerTexts, direccion, 42);

            centerTexts.push_back("                                          ");
            centerTexts.push_back("Fecha: " + dt.date().toString("dd/MM/yyyy") + " Hora: " + dt.time().toString("hh:mm:ss"));
            centerTexts.push_back("==========================================");
            centerTexts.push_back("Cant      Unidad  Descripcion             ");
            centerTexts.push_back("                             P.Total      ");
            // Peso 13 P.Unit. 12 P.Total 13
            centerTexts.push_back("------------------------------------------");

            SYSTEM->centerTexts(centerTexts, 42);

            //out << (qint64)0x1D4C0002;

            for(int i = 0; i < centerTexts.size(); i++){
                //SYSTEM->insert_left_spaces(centerTexts[i], 3);
                //SYSTEM->insert_right_spaces(centerTexts[i], 3);

                SYSTEM->epson_printText(out, centerTexts[i]);
                //SYSTEM->epson_lineFeed(out);
            }
            //SYSTEM->epson_lineFeed(out);
            bool hasParrilla = false;
            double val_cantidad = 0.0, val_icbper = 0.0, val_p_total = 0.0, val_p_total_bolsa = 0.0;
            double total = 0.0, igv = 0.18;
            while(query.next()){
                QString cantidad = QString().setNum(query.value(0).toDouble(), ' ', 0);
                QString unidad = query.value(1).toString();
                QString descripcion = query.value(2).toString();
                //QString peso = ui->tableWidget->item(i, 3)->text();
                //QString p_unit = ui->tableWidget->item(i, 4)->text();
                QString p_total = QString().setNum(query.value(3).toDouble(), ' ', 2);
                //QString icbper = QString().setNum(query.value(4).toDouble(), ' ', 2);
                val_icbper += query.value(4).toDouble();

                //int indexPos = descripcion.indexOf("parrilla", Qt::CaseInsensitive);
                if(descripcion.compare("Res a la Parrilla") == 0 || descripcion.compare("Lechon a la Parrilla") == 0
                        || descripcion.compare("Pechuga a la Parrilla") == 0){
                    val_cantidad += cantidad.toDouble();
                    val_p_total += p_total.toDouble();
                    hasParrilla = true;
                    continue;
                }

                total += query.value(3).toDouble();

                SYSTEM->align_left(cantidad, 10);
                SYSTEM->align_left(unidad, 8);
                SYSTEM->align_left(descripcion, 49);
                //SYSTEM->align_left(peso, 13);
                //SYSTEM->align_left(p_unit, 12);
                SYSTEM->justified(p_total, 13);

                QString text = cantidad + unidad
                        + descripcion + "    "
                        + p_total;
                SYSTEM->epson_printText(out, text);

                centerTexts.push_back("                                    ");
            }
            if(hasParrilla){
                QString categoria = "Parrillas";
                QString cantidad = QString().setNum(val_cantidad, ' ', 0);
                QString unidad = "UND";
                QString descripcion = "Parrilla";

                QString p_total = QString().setNum(val_p_total, ' ', 2);

                total += p_total.toDouble();

                SYSTEM->align_left(cantidad, 10);
                SYSTEM->align_left(unidad, 8);
                SYSTEM->align_left(descripcion, 49);
                //SYSTEM->align_left(peso, 13);
                //SYSTEM->align_left(p_unit, 12);
                SYSTEM->justified(p_total, 13);

                QString text = cantidad + unidad
                        + descripcion + "    "
                        + p_total;
                SYSTEM->epson_printText(out, text);

                centerTexts.push_back("                                    ");
            }


            QString str_st = QString().setNum(total / (1.0 + igv), ' ', 2);
            SYSTEM->justified(str_st, 6);
            QString str_i = QString().setNum(total / (1.0 + igv) * igv, ' ', 2);
            SYSTEM->justified(str_i, 6);
            QString str_icbper_valtext = QString().setNum(val_icbper, ' ', 2);
            SYSTEM->justified(str_icbper_valtext, 6);
            QString str_t;
            str_t = QString().setNum(total+val_icbper, ' ', 2);
            SYSTEM->justified(str_t, 6);

            QString str_d = QString().setNum(delivery_query, ' ', 2);
            SYSTEM->justified(str_d, 6);
            QString str_v = QString().setNum(vuelto_query, ' ', 2);
            SYSTEM->justified(str_v, 6);
            SYSTEM->justified(str_t, 13);
            QString str_sub_total = "Sub-Total: " + str_st;
            QString str_igv = "IGV: " + str_i;
            QString str_icbper = "ICBPER: " + str_icbper_valtext;
            QString str_total = "Total: " + str_t;
            QString str_delivery = "Delivery: " + str_d;
            QString str_vuelto = "Vuelto: " + str_v;
            QVector<QString> totales;
            totales.push_back("------------------------");
            //if(documento.compare("Factura") == 0){
                totales.push_back(str_sub_total);
                totales.push_back(str_igv);
                totales.push_back(str_icbper);
            //}
            totales.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+str_total+QString(QChar(0x001B))+QString(QChar(0x4501)));
            totales.push_back("------------------------");
            totales.push_back(str_delivery);
            totales.push_back(str_vuelto);

            QString forma_de_pago = QString("Forma de Pago:" + pago_query.toUpper());
            totales.push_back(SYSTEM->centerText(forma_de_pago, 42));
            totales.push_back(" ");
            QString clave_wifi = "*** Clave Wifi: SIN INTERNET ***";
            totales.push_back(SYSTEM->centerText(clave_wifi, 42));

            SYSTEM->rightTexts(totales, 42);

            SYSTEM->epson_lineFeed(out);

            for(int i = 0; i < totales.size(); i++){
                SYSTEM->epson_printText(out, totales[i]);
                //SYSTEM->epson_lineFeed(out);
            }
            qDebug()<<"ANTES DE DOM";
            //SYSTEM->epson_lineFeed(out);

            //SYSTEM->insertImage(out, "footer.png");

            SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("PAGOS LLAMAR A: CRISS: 967252119")));
            //SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("")));
            str_query = "SELECT digestValue FROM comprobante_data WHERE comprobante_id='"+id+"'";

            QString str_digestValue;
            qDebug()<<str_query;
            if(query.exec(str_query)){
                if(query.next()){
                    str_digestValue = query.value(0).toString();
                }
            }

            qDebug()<<"DigestValue: "<<str_digestValue;

            if(str_digestValue.compare("") != 0)
                SYSTEM->epson_printText(out, SYSTEM->centerText(str_digestValue, 42));


            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_lineFeed(out);


            SYSTEM->epson_paperCut(out);


            file.close();

            QString app_dir = QCoreApplication::applicationDirPath();

            QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
            QString str_rel = "";
            //qDebug() << cmp_release << endl;
            if(cmp_release.compare("/release") == 0){
                str_rel = "/release";
                //qDebug() << str_rel << endl;
            }

            app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
            app_dir.replace("/","\\");
            app_dir = "\"" + app_dir + "\\" + file.fileName() + "\"";

            QString lpt_print = "\"\\\\localhost\\EPSON TM-T88V Receipt\"";

            QString command = "copy /b " + app_dir
                                + " " + lpt_print + " < nul";


            {
                QString app_dir = QCoreApplication::applicationDirPath();

                QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
                QString str_rel = "";
                //qDebug() << cmp_release << endl;
                if(cmp_release.compare("/release") == 0){
                    str_rel = "/release";
                    //qDebug() << str_rel << endl;
                }

                app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
                app_dir = "\""+ app_dir + "\"/chp.exe cmd /c ";
                command = app_dir + command;
            }
            qDebug()<<command;

            //file.setFileName(fileName_xml.c_str());
            //file.remove();
            QProcess::execute(command);

        }

    }
}

void ComprobanteBuscar::on_pushButton_exportar_conta_clicked()
{
    QString curPath = QDir::currentPath()+"/../reportes";
    QFileDialog dialog(this, "Abrir Archivo", curPath);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    dialog.setFileMode(QFileDialog::Directory);
    //dialog.setNameFilter(tr("Archivo Excel (*.xlsx)"));

    if (dialog.exec()) {
        directory = dialog.directory().absolutePath();
    }
    else {
        return;
    }
    qDebug() << directory << endl;
    QProcess* process = new QProcess(this);
    process->start("taskkill", QStringList()<<"/F"<<"/IM"<<"EXCEL.exe");
    connect(process, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(on_myProccess_conta_finished(int,QProcess::ExitStatus)));
}

void ComprobanteBuscar::on_myProccess_conta_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        name_reporte = "reporte_conta_benita_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            name_reporte = "reporte_conta_agustina_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                name_reporte = "reporte_conta_morena_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                    name_reporte = "reporte_conta_morena_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                }else{
                    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                        name_reporte = "reporte_conta_benita_cayma_piso2" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                    }else{
                        name_reporte = "reporte_conta_morenita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                    }
                }
            }
        }
    }

    if(saveAsReporteConta())
    {
        QProcess process;
        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
            process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                  + directory + "/" + name_reporte + "\"");            
        }else{
            if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
                process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                      + directory + "/" + name_reporte + "\"");
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                    process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office16\\EXCEL.exe\" \""
                                          + directory + "/" + name_reporte + "\"");
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                        process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                              + directory + "/" + name_reporte + "\"");
                    }else{
                        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                            process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                                  + directory + "/" + name_reporte + "\"");
                        }else{
                            if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                                process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                                      + directory + "/" + name_reporte + "\"");
                            }else{
                                process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                                                              + directory + "/" + name_reporte + "\"");
                            }
                        }
                    }
                }
            }
        }
    }else{

        on_myProccess_conta_finished(0, QProcess::NormalExit);
    }
}
void ComprobanteBuscar::on_myProccess_admin_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        name_reporte = "ventas_benita_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            name_reporte = "ventas_agustina_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                name_reporte = "ventas_morena_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                    name_reporte = "ventas_morena_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                }else{
                    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                        name_reporte = "ventas_benita_cayma_piso2" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                    }else{
                        if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                            name_reporte = "ventas_negrita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                        }else{
                            name_reporte = "ventas_morenita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                        }
                    }
                }
            }
        }
    }


    if(saveAsReporteAdmin())
    {
        QProcess process;
        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
            process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                  + directory + "/" + name_reporte + "\"");
        }else{
            if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
                process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                      + directory + "/" + name_reporte + "\"");
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                    process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office16\\EXCEL.exe\" \""
                                          + directory + "/" + name_reporte + "\"");
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                        process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                              + directory + "/" + name_reporte + "\"");
                    }else{
                        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                            process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                                  + directory + "/" + name_reporte + "\"");
                        }else{
                            if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                                process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                                      + directory + "/" + name_reporte + "\"");
                            }else{
                                process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                                      + directory + "/" + name_reporte + "\"");
                            }
                        }
                    }
                }
            }
        }
    }else{

        on_myProccess_admin_finished(0, QProcess::NormalExit);
    }
}
bool ComprobanteBuscar::saveAsReporteConta()
{
    QXlsx::Document xlsx;

    int i=2;
    QXlsx::Format format3;

    QString nombre = ui->lineEdit_buscar->text();
    nombre = nombre.trimmed();

    QString producto = ui->lineEdit_buscarProducto->text();
    producto = producto.trimmed();

    QString fecha_ini = ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString fecha_fin = ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString check_efectivo, check_visa, check_masterCard;
    QString check_compra, check_venta, check_egresos;
    QString check_boleta, check_factura, check_pre_venta, check_ncredito;
    if(ui->checkBox_compra->isChecked()){
        check_compra = COMPRA;
    }
    if(ui->checkBox_venta->isChecked()){
        check_venta = VENTA;
    }
    if(ui->checkBox_egresos->isChecked()){
        check_egresos = EGRESOS;
    }
    if(ui->checkBox_efectivo->isChecked()){
        check_efectivo = EFECTIVO;
    }
    if(ui->checkBox_visa->isChecked()){
        check_visa = VISA;
    }
    if(ui->checkBox_masterCard->isChecked()){
        check_masterCard = MASTER_CARD;
    }
    if(ui->checkBox_boleta->isChecked()){
        check_boleta = BOLETA;
    }
    if(ui->checkBox_factura->isChecked()){
        check_factura = FACTURA;
    }
    if(ui->checkBox_ticket->isChecked()){
        check_pre_venta = TICKET;
    }
    if(ui->checkBox_ncredito->isChecked()){
        check_ncredito = NCREDITO;
    }
    QString str_query = "SELECT c.estado_item_nombre, c.estado_sunat, c.tipo_item_nombre, c.serie, c.numero";
    str_query += ", c.fecha_emision, per.numero, per.cod, c.nombre";
    str_query += ", prod.codigo, prod.nombre, c_h_prod.cantidad";
    str_query += ", c_h_prod.precio";
    str_query += ", CONCAT(c_ref.serie,'-',c_ref.numero)";
    str_query += ", c.pago_item_nombre, c.operacion_item_nombre, c.tipo_item_nombre, c.id, prod.id, fam.id";
    str_query += ", c_h_prod.icbper";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_comprobante c_h_c ON c.id = c_h_c.comprobante_id";
    str_query += " LEFT JOIN comprobante c_ref ON c_ref.id = c_h_c.comprobante_id1";
    str_query += " LEFT JOIN comprobante_has_persona c_h_per ON c.id = c_h_per.comprobante_id";
    str_query += " LEFT JOIN persona per ON c_h_per.persona_cod = per.cod";
    str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
    str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
    str_query += " JOIN familia fam ON prod.familia_id = fam.id";
    str_query += " WHERE c.nombre LIKE '%" + nombre + "%'";
    str_query += " AND prod.nombre LIKE '%" + producto + "%'";
    str_query += " AND c.fecha_emision BETWEEN '" + fecha_ini + "' AND '" + fecha_fin + "'";
    str_query += " AND c.operacion_item_nombre = 'Venta'";
    //str_query += " AND c.estado_item_nombre = 'Activo'";
    QString operacion_item = "";
    if(check_compra.compare("") != 0){
        operacion_item += "c.operacion_item_nombre = '" + check_compra + "'";
    }

    if(check_venta.compare("") != 0){
        if(operacion_item.compare("") != 0){
            operacion_item += " OR c.operacion_item_nombre = '" + check_venta + "'";
        }else{
            operacion_item += "c.operacion_item_nombre = '" + check_venta + "'";
        }
    }
    if(check_egresos.compare("") != 0){
        if(operacion_item.compare("") != 0){
            operacion_item += " OR c.operacion_item_nombre = '" + check_egresos + "'";
        }else{
            operacion_item += "c.operacion_item_nombre = '" + check_egresos + "'";
        }
    }
    if(operacion_item.compare("") != 0){
        str_query += " AND (" + operacion_item + ")";
    }

    QString pago_item = "";
    if(check_efectivo.compare("") != 0){
        pago_item += "c.pago_item_nombre = '" + check_efectivo + "'";
    }

    if(check_visa.compare("") != 0){
        if(pago_item.compare("") != 0){
            pago_item += " OR c.pago_item_nombre = '" + check_visa + "'";
        }else{
            pago_item += "c.pago_item_nombre = '" + check_visa + "'";
        }
    }
    if(check_masterCard.compare("") != 0){
        if(pago_item.compare("") != 0){
            pago_item += " OR c.pago_item_nombre = '" + check_masterCard + "'";
        }else{
            pago_item += "c.pago_item_nombre = '" + check_masterCard + "'";
        }
    }
    if(pago_item.compare("") != 0){
        str_query += " AND (" + pago_item + ")";
    }

    QString tipo_item = "";
    if(check_boleta.compare("") != 0){
        tipo_item += "c.tipo_item_nombre = '" + check_boleta + "'";
    }

    if(check_factura.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_factura + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_factura + "'";
        }
    }
    if(check_pre_venta.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_pre_venta + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_pre_venta + "'";
        }
    }
    if(check_ncredito.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_ncredito + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_ncredito + "'";
        }
    }
    if(tipo_item.compare("") != 0){
        str_query += " AND (" + tipo_item + ")";
    }
    str_query += " GROUP BY c.tipo_item_nombre, c_h_prod.id";
    str_query += " ORDER BY c.numero DESC, c.fecha_emision DESC, c.nombre ASC";


    QSqlQuery query;
    qDebug() << str_query;
    if (query.exec(str_query)) {
        xlsx.setColumnWidth(1, 20);
        xlsx.setColumnWidth(2, 20);
        xlsx.setColumnWidth(3, 15);
        xlsx.setColumnWidth(4, 15);
        xlsx.setColumnWidth(5, 20);
        xlsx.setColumnWidth(6, 20);
        xlsx.setColumnWidth(7, 20);
        xlsx.setColumnWidth(8, 15);
        xlsx.setColumnWidth(9, 30);
        xlsx.setColumnWidth(10, 15);
        xlsx.setColumnWidth(11, 30);
        xlsx.setColumnWidth(12, 20);
        xlsx.setColumnWidth(13, 20);
        xlsx.setColumnWidth(14, 15);
        // /////////////////////////////
        xlsx.setColumnWidth(15, 15);
        xlsx.setColumnWidth(16, 15);
        xlsx.setColumnWidth(17, 15);
        xlsx.setColumnWidth(18, 20);
        xlsx.setColumnWidth(19, 15);
        xlsx.setColumnWidth(20, 20);
        xlsx.setColumnWidth(21, 15);
        //xlsx.setColumnWidth(19, 15);
        //xlsx.setColumnWidth(20, 15);

        QXlsx::Format format_0;
        format_0.setPatternBackgroundColor(QColor(255, 255, 0));
        format_0.setFontColor(QColor(Qt::black));
        format_0.setFontSize(12);
        format_0.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
        format_0.setBorderStyle(QXlsx::Format::BorderDashDotDot);

        format_0.setHorizontalAlignment(QXlsx::Format::AlignHCenter);

        xlsx.write("A" + QString().setNum(i), "estado", format_0);
        xlsx.write("B" + QString().setNum(i), "estado_sunat", format_0);
        xlsx.write("C" + QString().setNum(i), "documento", format_0);
        xlsx.write("D" + QString().setNum(i), "serie", format_0);
        xlsx.write("E" + QString().setNum(i), "numero", format_0);
        xlsx.write("F" + QString().setNum(i), "fecha_emision", format_0);
        xlsx.write("G" + QString().setNum(i), "num_per", format_0);
        xlsx.write("H" + QString().setNum(i), "cod_per", format_0);
        xlsx.write("I" + QString().setNum(i), "nombre_per", format_0);
        xlsx.write("J" + QString().setNum(i), "codigo", format_0);
        xlsx.write("K" + QString().setNum(i), "nombre", format_0);
        xlsx.write("L" + QString().setNum(i), "tax", format_0);
        xlsx.write("M" + QString().setNum(i), "fecha_pago", format_0);
        xlsx.write("N" + QString().setNum(i), "cuenta", format_0);
        xlsx.write("O" + QString().setNum(i), "cantidad", format_0);
        xlsx.write("P" + QString().setNum(i), "base imponible", format_0);
        xlsx.write("Q" + QString().setNum(i), "igv 18%", format_0);
        xlsx.write("R" + QString().setNum(i), "importe total", format_0);
        xlsx.write("S" + QString().setNum(i), "icbper", format_0);
        xlsx.write("T" + QString().setNum(i), "referencia", format_0);
        xlsx.write("U" + QString().setNum(i), "pago", format_0);
        xlsx.write("v" + QString().setNum(i), "operacion", format_0);

        format_0.setPatternBackgroundColor(QColor(255, 255, 255));

        i++;

        QString temp_id = "";
        while (query.next()) {
            QString estado = query.value(0).toString();
            QString estado_sunat = query.value(1).toString();
            QString documento = query.value(2).toString();
            QString serie = query.value(3).toString();
            QString numero = query.value(4).toString();
            QString fecha_emision = query.value(5).toDateTime().toString("dd-MM-yyyy hh:mm:ss");
            QString num_per = query.value(6).toString();
            QString cod_per = query.value(7).toString();
            QString nombre = query.value(8).toString();
            //QString direccion = query.value(6).toString();
            QString producto_codigo = query.value(9).toString();
            QStringList list = producto_codigo.split("-", QString::SkipEmptyParts);
            if(list.size() == 2)
                producto_codigo = list[1];
            QString producto_nombre_original = query.value(10).toString();
            QString producto_nombre;
            if(producto_nombre_original.compare("Bolsa") == 0){
                producto_nombre = "0118 " + query.value(10).toString();
            }else{
                producto_nombre = producto_codigo + " " + query.value(10).toString();
            }
            QString fecha_pago = query.value(5).toDateTime().toString("dd-MM-yyyy hh:mm:ss");
            QString cuenta = "";
            QString producto_cantidad = QString().setNum(query.value(11).toString().toDouble(), ' ', 0);
            QString producto_precio = QString().setNum(query.value(12).toString().toDouble(), ' ', 2);
            QString referencia = query.value(13).toString();
            QString pago = query.value(14).toString();
            QString operacion = query.value(15).toString();
            QString id = query.value(17).toString();
            int producto_id = query.value(18).toInt();
            int familia_id = query.value(19).toInt();
            QString icbper = query.value(20).toString();
            if(producto_nombre_original.compare("Bolsa") == 0){
                icbper = QString().setNum(icbper.toDouble(), ' ', 2);
            }else{

            }

            if(documento.compare("Boleta") == 0){
                documento = "03BV";
            }
            if(documento.compare("Factura") == 0){
                documento = "01FA";
            }
            if(documento.compare("Ticket") == 0){
                documento = "12TK";
            }
            if(documento.compare(NCREDITO) == 0){
                documento = "07NC";
            }

            {
            QXlsx::Format format1;

            if(estado.compare("Anulado") == 0){
                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
                format1.setFontColor(QColor(255,0,0));
                format1.setPatternBackgroundColor(QColor(200,255,255));
            }else{
                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
            }

            //if(temp_id.compare(id) != 0){
                xlsx.write("A" + QString().setNum(i), estado, format1);
                xlsx.write("B" + QString().setNum(i), estado_sunat, format1);
                xlsx.write("C" + QString().setNum(i), documento, format1);
                xlsx.write("D" + QString().setNum(i), serie, format1);
                xlsx.write("E" + QString().setNum(i), numero, format1);
                xlsx.write("F" + QString().setNum(i), fecha_emision, format1);
                xlsx.write("G" + QString().setNum(i), num_per, format1);
                xlsx.write("H" + QString().setNum(i), cod_per, format1);
                xlsx.write("I" + QString().setNum(i), nombre, format1);
            //}
            if(producto_nombre_original.compare("Bolsa") == 0){
                xlsx.write("J" + QString().setNum(i), "213-0118", format1);
            }else{
                xlsx.write("J" + QString().setNum(i), producto_codigo, format1);
            }
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("K" + QString().setNum(i), producto_nombre, format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("L" + QString().setNum(i), "", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            xlsx.write("M" + QString().setNum(i), fecha_pago, format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            qDebug()<<familia_id;
            if(familia_id == 2 || familia_id == 4 || familia_id == 5 || familia_id == 6){
                xlsx.write("N" + QString().setNum(i), "7013100", format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            }else{
                if(familia_id == 1 || familia_id == 3 || familia_id == 11){
                    if(producto_id == 15 || producto_id == 16 || producto_id == 17 || producto_id == 41){
                        xlsx.write("N" + QString().setNum(i), "7013100", format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    }else{
                        xlsx.write("N" + QString().setNum(i), "7011100", format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    }
                }else{
                    if(familia_id == 18){
                        if(producto_id == 173){
                            xlsx.write("N" + QString().setNum(i), "7011100", format1);
                            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                        }
                    }
                }

            }

            //if(temp_id.compare(id) != 0){
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("O" + QString().setNum(i), QString().setNum(producto_cantidad.toDouble(), ' ', 2).toDouble(), format1);
                if(estado_sunat.compare("Anulado") == 0
                        || estado_sunat.compare("Inactivo") == 0){
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("P" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("Q" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("R" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("S" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                }else{
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("P" + QString().setNum(i), QString().setNum(producto_precio.toDouble()/1.18, ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("Q" + QString().setNum(i), QString().setNum(producto_precio.toDouble()/1.18*0.18, ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("R" + QString().setNum(i), QString().setNum(producto_precio.toDouble(), ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("S" + QString().setNum(i), QString().setNum(icbper.toDouble(), ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                }
                xlsx.write("T" + QString().setNum(i), referencia, format1);

                if(pago.compare(EFECTIVO) == 0){
                    format3.setPatternBackgroundColor(QColor(200, 255, 150));
                    format3.setFontColor(QColor(Qt::black));
                }
                if(pago.compare(VISA) == 0){
                    format3.setPatternBackgroundColor(QColor(200, 255, 255));
                }
                if(pago.compare(MASTER_CARD) == 0){
                    format3.setPatternBackgroundColor(QColor(Qt::yellow));
                    format3.setFontColor(QColor(Qt::red));
                }


                format3.setFontSize(12);
                format3.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format3.setBorderStyle(QXlsx::Format::BorderThin);

                xlsx.write("U" + QString().setNum(i), pago, format3);

                if(operacion.compare(VENTA) == 0){
                    format1.setPatternBackgroundColor(QColor(200, 255, 150));
                }
                if(operacion.compare(COMPRA) == 0){
                    format1.setPatternBackgroundColor(QColor(100, 255, 255));
                }
                if(operacion.compare(EGRESOS) == 0){
                    format1.setPatternBackgroundColor(QColor(150, 150, 255));
                }
                xlsx.write("V" + QString().setNum(i), operacion, format3);

            //}
            }
            i++;
            qDebug()<<producto_nombre;
            if(producto_nombre_original.compare("Bolsa") == 0){
                QXlsx::Format format1;

                if(estado.compare("Anulado") == 0){
                    format1.setFontColor(QColor(Qt::black));
                    format1.setFontSize(12);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
                    format1.setFontColor(QColor(255,0,0));
                    format1.setPatternBackgroundColor(QColor(200,255,255));
                }else{
                    format1.setFontColor(QColor(Qt::black));
                    format1.setFontSize(12);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
                }

                //if(temp_id.compare(id) != 0){
                    xlsx.write("A" + QString().setNum(i), estado, format1);
                    xlsx.write("B" + QString().setNum(i), estado_sunat, format1);
                    xlsx.write("C" + QString().setNum(i), documento, format1);
                    xlsx.write("D" + QString().setNum(i), serie, format1);
                    xlsx.write("E" + QString().setNum(i), numero, format1);
                    xlsx.write("F" + QString().setNum(i), fecha_emision, format1);
                    xlsx.write("G" + QString().setNum(i), num_per, format1);
                    xlsx.write("H" + QString().setNum(i), cod_per, format1);
                    xlsx.write("I" + QString().setNum(i), nombre, format1);
                //}

                xlsx.write("J" + QString().setNum(i), "213-0119", format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("K" + QString().setNum(i), "0119 ICBPER", format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("L" + QString().setNum(i), "EXONERADO", format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                xlsx.write("M" + QString().setNum(i), fecha_pago, format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);

                xlsx.write("N" + QString().setNum(i), "4018900", format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);


                //if(temp_id.compare(id) != 0){
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("O" + QString().setNum(i), QString().setNum(producto_cantidad.toDouble(), ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    if(estado_sunat.compare("Anulado") == 0
                            || estado_sunat.compare("Inactivo") == 0){
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("P" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("Q" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("R" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("S" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    }else{
                        xlsx.write("P" + QString().setNum(i), QString().setNum(icbper.toDouble(), ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("Q" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("R" + QString().setNum(i), QString().setNum(icbper.toDouble(), ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("S" + QString().setNum(i), QString().setNum(icbper.toDouble(), ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    }
                    xlsx.write("T" + QString().setNum(i), referencia, format1);

                    if(pago.compare(EFECTIVO) == 0){
                        format3.setPatternBackgroundColor(QColor(200, 255, 150));
                        format3.setFontColor(QColor(Qt::black));
                    }
                    if(pago.compare(VISA) == 0){
                        format3.setPatternBackgroundColor(QColor(200, 255, 255));
                    }
                    if(pago.compare(MASTER_CARD) == 0){
                        format3.setPatternBackgroundColor(QColor(Qt::yellow));
                        format3.setFontColor(QColor(Qt::red));
                    }


                    format3.setFontSize(12);
                    format3.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    format3.setBorderStyle(QXlsx::Format::BorderThin);

                    xlsx.write("U" + QString().setNum(i), pago, format3);

                    if(operacion.compare(VENTA) == 0){
                        format1.setPatternBackgroundColor(QColor(200, 255, 150));
                    }
                    if(operacion.compare(COMPRA) == 0){
                        format1.setPatternBackgroundColor(QColor(100, 255, 255));
                    }
                    if(operacion.compare(EGRESOS) == 0){
                        format1.setPatternBackgroundColor(QColor(150, 150, 255));
                    }
                    xlsx.write("V" + QString().setNum(i), operacion, format3);

                //}
                    i++;
            }


            if(temp_id.compare(id) != 0){
                temp_id = id;
            }
        }

    }else{

    }
    // GENERAL
    {

    xlsx.renameSheet("Sheet1", "Documentos");

    xlsx.addSheet("Conteo de Pollos");

    {
        int i=2;
        QXlsx::Format format3;

        QString nombre = ui->lineEdit_buscar->text();
        nombre = nombre.trimmed();

        QString producto = ui->lineEdit_buscarProducto->text();
        producto = producto.trimmed();

        QString fecha_ini = ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd hh:mm:ss");
        QString fecha_fin = ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd hh:mm:ss");

        QString str_query;
        str_query  = "SELECT c.operacion_item_nombre, c.tipo_item_nombre, SUM(prod.medida*c_h_prod.cantidad";
        str_query += "*IF(c.tipo_item_nombre = '"+QString(NCREDITO)+"', -1, 1))";
        str_query += " FROM comprobante c";
        str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
        str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
        str_query += " JOIN familia fam ON fam.id = prod.familia_id";
        str_query += " WHERE c.estado_item_nombre = '" + QString(ACTIVO) + "'";
        str_query += " AND c.estado_sunat <> '" + QString(ANULADO) + "'";
        str_query += " AND c.operacion_item_nombre = '"+QString(VENTA)+"'";
        str_query += " AND fam.id IN (5,6)";
        str_query += " AND c.fecha_emision BETWEEN '" + fecha_ini + "' AND '" + fecha_fin + "'";
        str_query += " GROUP BY c.operacion_item_nombre, c.tipo_item_nombre";

        QSqlQuery query;
        qDebug() << str_query << endl;
        if (query.exec(str_query)) {

            xlsx.setColumnWidth(1, 20);
            xlsx.setColumnWidth(2, 20);
            xlsx.setColumnWidth(3, 20);

            QXlsx::Format format_0;
            format_0.setPatternBackgroundColor(QColor(255, 255, 0));
            format_0.setFontColor(QColor(Qt::black));
            format_0.setFontSize(12);
            format_0.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            format_0.setBorderStyle(QXlsx::Format::BorderDashDotDot);

            format_0.setHorizontalAlignment(QXlsx::Format::AlignHCenter);

            xlsx.write("A" + QString().setNum(i), "Operacion", format_0);
            xlsx.write("B" + QString().setNum(i), "Documento", format_0);
            xlsx.write("C" + QString().setNum(i), "Cantidad", format_0);


            format_0.setPatternBackgroundColor(QColor(255, 255, 255));

            i++;
            double d_cantidad = 0.0;
            QXlsx::Format format1;

            while (query.next()) {

                QString operacion = query.value(0).toString();
                QString documento = query.value(1).toString();
                QString cantidad = QString().setNum(query.value(2).toString().toDouble(), ' ', 3);
                qDebug()<<cantidad;
                d_cantidad += cantidad.toDouble();



                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);



                if(operacion.compare(VENTA) == 0){
                    format1.setPatternBackgroundColor(QColor(200, 255, 150));
                }

                xlsx.write("A" + QString().setNum(i), operacion, format1);

                xlsx.write("B" + QString().setNum(i), documento, format1);

                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("C" + QString().setNum(i), cantidad, format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                i++;
            }

            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("B" + QString().setNum(i), "Total:", format1);
            xlsx.write("C" + QString().setNum(i), QString().setNum(d_cantidad, ' ', 3), format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);

        }else{

        }
    }

    xlsx.selectSheet("Documentos");

    QString name_reporte = "reporte_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";

    if(xlsx.saveAs(directory + "/" + name_reporte))
    {
        return true;
    }else{
        return false;
    }
    }
}
bool ComprobanteBuscar::saveAsReporteAdmin()
{
    QXlsx::Document xlsx;

    int i=2;
    QXlsx::Format format3;

    QString nombre = ui->lineEdit_buscar->text();
    nombre = nombre.trimmed();

    QString producto = ui->lineEdit_buscarProducto->text();
    producto = producto.trimmed();

    QString fecha_ini = ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString fecha_fin = ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString check_efectivo, check_visa, check_masterCard;
    QString check_compra, check_venta, check_egresos;
    QString check_boleta, check_factura, check_pre_venta, check_ncredito;
    if(ui->checkBox_compra->isChecked()){
        check_compra = COMPRA;
    }
    if(ui->checkBox_venta->isChecked()){
        check_venta = VENTA;
    }
    if(ui->checkBox_egresos->isChecked()){
        check_egresos = EGRESOS;
    }
    if(ui->checkBox_efectivo->isChecked()){
        check_efectivo = EFECTIVO;
    }
    if(ui->checkBox_visa->isChecked()){
        check_visa = VISA;
    }
    if(ui->checkBox_masterCard->isChecked()){
        check_masterCard = MASTER_CARD;
    }
    if(ui->checkBox_boleta->isChecked()){
        check_boleta = BOLETA;
    }
    if(ui->checkBox_factura->isChecked()){
        check_factura = FACTURA;
    }
    if(ui->checkBox_ticket->isChecked()){
        check_pre_venta = TICKET;
    }
    if(ui->checkBox_ncredito->isChecked()){
        check_ncredito = NCREDITO;
    }
    QString str_query = "SELECT c.tipo_item_nombre, c.serie, c.numero, c.fecha_emision";
    str_query += ", per.cod, c.nombre";
    str_query += ", SUM(c_h_prod.precio)/1.18, SUM(c_h_prod.precio)/1.18*0.18, SUM(c_h_prod.precio)";
    str_query += ", c.estado_item_nombre, c.estado_sunat, c.cajero, u.nombre";
    str_query += ", CONCAT(c_ref.serie,'-',c_ref.numero)";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_comprobante c_h_c ON c.id = c_h_c.comprobante_id";
    str_query += " LEFT JOIN comprobante c_ref ON c_ref.id = c_h_c.comprobante_id1";
    str_query += " LEFT JOIN comprobante_has_persona c_h_per ON c.id = c_h_per.comprobante_id";
    str_query += " LEFT JOIN persona per ON c_h_per.persona_cod = per.cod";
    str_query += " LEFT JOIN usuario u ON c.cajero_usuario_id = u.id";
    str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
    str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
    str_query += " JOIN familia fam ON prod.familia_id = fam.id";
    //str_query += " WHERE c.nombre LIKE '%" + nombre + "%'";
    //str_query += " AND prod.nombre LIKE '%" + producto + "%'";
    str_query += " WHERE c.fecha_emision BETWEEN '" + fecha_ini + "' AND '" + fecha_fin + "'";
    str_query += " AND c.operacion_item_nombre = 'Venta'";
    //str_query += " AND c.estado_item_nombre = 'Activo'";
    QString operacion_item = "";
    if(check_compra.compare("") != 0){
        operacion_item += "c.operacion_item_nombre = '" + check_compra + "'";
    }

    if(check_venta.compare("") != 0){
        if(operacion_item.compare("") != 0){
            operacion_item += " OR c.operacion_item_nombre = '" + check_venta + "'";
        }else{
            operacion_item += "c.operacion_item_nombre = '" + check_venta + "'";
        }
    }
    if(check_egresos.compare("") != 0){
        if(operacion_item.compare("") != 0){
            operacion_item += " OR c.operacion_item_nombre = '" + check_egresos + "'";
        }else{
            operacion_item += "c.operacion_item_nombre = '" + check_egresos + "'";
        }
    }
    if(operacion_item.compare("") != 0){
        str_query += " AND (" + operacion_item + ")";
    }

    QString pago_item = "";
    if(check_efectivo.compare("") != 0){
        pago_item += "c.pago_item_nombre = '" + check_efectivo + "'";
    }

    if(check_visa.compare("") != 0){
        if(pago_item.compare("") != 0){
            pago_item += " OR c.pago_item_nombre = '" + check_visa + "'";
        }else{
            pago_item += "c.pago_item_nombre = '" + check_visa + "'";
        }
    }
    if(check_masterCard.compare("") != 0){
        if(pago_item.compare("") != 0){
            pago_item += " OR c.pago_item_nombre = '" + check_masterCard + "'";
        }else{
            pago_item += "c.pago_item_nombre = '" + check_masterCard + "'";
        }
    }
    if(pago_item.compare("") != 0){
        str_query += " AND (" + pago_item + ")";
    }

    QString tipo_item = "";
    if(check_boleta.compare("") != 0){
        tipo_item += "c.tipo_item_nombre = '" + check_boleta + "'";
    }

    if(check_factura.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_factura + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_factura + "'";
        }
    }
    if(check_pre_venta.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_pre_venta + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_pre_venta + "'";
        }
    }
    if(check_ncredito.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_ncredito + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_ncredito + "'";
        }
    }
    if(tipo_item.compare("") != 0){
        str_query += " AND (" + tipo_item + ")";
    }
    str_query += " GROUP BY c.tipo_item_nombre, c.id";
    str_query += " ORDER BY c.tipo_item_nombre, c.numero DESC, c.fecha_emision DESC, c.nombre ASC";

    QSqlQuery query;
    qDebug() << str_query << endl;
    if (query.exec(str_query)) {

        xlsx.setColumnWidth(1, 10);
        xlsx.setColumnWidth(2, 10);
        xlsx.setColumnWidth(3, 15);
        xlsx.setColumnWidth(4, 20);
        xlsx.setColumnWidth(5, 15);
        xlsx.setColumnWidth(6, 30);
        xlsx.setColumnWidth(7, 15);
        xlsx.setColumnWidth(8, 15);
        xlsx.setColumnWidth(9, 15);
        xlsx.setColumnWidth(10, 15);
        xlsx.setColumnWidth(11, 15);
        xlsx.setColumnWidth(12, 15);
        xlsx.setColumnWidth(13, 15);
        xlsx.setColumnWidth(14, 15);

        QXlsx::Format format_0;
        format_0.setPatternBackgroundColor(QColor(255, 255, 0));
        format_0.setFontColor(QColor(Qt::black));
        format_0.setFontSize(12);
        format_0.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
        format_0.setBorderStyle(QXlsx::Format::BorderDashDotDot);

        format_0.setHorizontalAlignment(QXlsx::Format::AlignHCenter);

        xlsx.write("A" + QString().setNum(i), "Tipo Doc.", format_0);
        xlsx.write("B" + QString().setNum(i), "Serie", format_0);
        xlsx.write("C" + QString().setNum(i), "Numero", format_0);
        xlsx.write("D" + QString().setNum(i), "Fecha Emisión", format_0);
        xlsx.write("E" + QString().setNum(i), "Ruc/DNI/NA", format_0);
        xlsx.write("F" + QString().setNum(i), "Nombre", format_0);
        xlsx.write("G" + QString().setNum(i), "T. Valor Gravado", format_0);
        xlsx.write("H" + QString().setNum(i), "IGV", format_0);
        xlsx.write("I" + QString().setNum(i), "Total", format_0);
        xlsx.write("J" + QString().setNum(i), "Estado", format_0);
        xlsx.write("K" + QString().setNum(i), "Estado en SUNAT", format_0);
        xlsx.write("L" + QString().setNum(i), "Cajero", format_0);
        xlsx.write("M" + QString().setNum(i), "Usuario", format_0);
        xlsx.write("N" + QString().setNum(i), "Doc. Ref.", format_0);

        format_0.setPatternBackgroundColor(QColor(255, 255, 255));

        i++;

        while (query.next()) {
            QString tipo_doc = query.value(0).toString();
            QString serie = query.value(1).toString();
            QString numero = query.value(2).toString();
            QString fecha_emision = query.value(3).toDateTime().toString("dd-MM-yyyy");
            QString cod_per = query.value(4).toString();
            QString nom_per = query.value(5).toString();
            QString valor_gravado = QString().setNum(query.value(6).toDouble(), ' ', 2);
            QString desc = "0.00";
            QString IGV = QString().setNum(query.value(7).toDouble(), ' ', 2);
            QString total = QString().setNum(query.value(8).toDouble(), ' ', 2);
            QString estado = query.value(9).toString();
            QString estado_sunat = query.value(10).toString();
            QString cajero = query.value(11).toString();
            QString usuario = query.value(12).toString();
            QString nota_credito = query.value(13).toString();


            if(tipo_doc.compare("Boleta") == 0){
                tipo_doc = "03";
            }
            if(tipo_doc.compare("Factura") == 0){
                tipo_doc = "01";
            }
            if(tipo_doc.compare("Ticket") == 0){
                tipo_doc = "12";
            }
            if(tipo_doc.compare(NCREDITO) == 0){
                tipo_doc = "07";
            }


            QXlsx::Format format1;

            if(estado.compare("Anulado") == 0){
                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
                format1.setFontColor(QColor(255,0,0));
                format1.setPatternBackgroundColor(QColor(200,255,255));
            }else{
                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
            }

            xlsx.write("A" + QString().setNum(i), tipo_doc, format1);
            xlsx.write("B" + QString().setNum(i), serie, format1);
            xlsx.write("C" + QString().setNum(i), numero, format1);
            xlsx.write("D" + QString().setNum(i), fecha_emision, format1);
            if(cod_per.compare("00000002") == 0)
                xlsx.write("E" + QString().setNum(i), "", format1);
            else
                xlsx.write("E" + QString().setNum(i), cod_per, format1);
            xlsx.write("F" + QString().setNum(i), nom_per, format1);
            xlsx.write("G" + QString().setNum(i), valor_gravado, format1);
            //xlsx.write("Z" + QString().setNum(i), desc, format1);
            xlsx.write("H" + QString().setNum(i), IGV, format1);
            xlsx.write("I" + QString().setNum(i), total, format1);
            xlsx.write("J" + QString().setNum(i), estado, format1);
            xlsx.write("K" + QString().setNum(i), estado_sunat, format1);
            xlsx.write("L" + QString().setNum(i), cajero, format1);
            xlsx.write("M" + QString().setNum(i), usuario, format1);
            xlsx.write("N" + QString().setNum(i), nota_credito, format1);

            i++;
        }
        qDebug()<<"fin";
    }else{

    }

    // GENERAL

    xlsx.renameSheet("Sheet1", "Documentos");


    xlsx.selectSheet("Documentos");

    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        name_reporte = "ventas_benita_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            name_reporte = "ventas_agustina_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                name_reporte = "ventas_morena_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                    name_reporte = "ventas_morena_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                }else{
                    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                        name_reporte = "ventas_benita_cayma_piso2" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                    }else{
                        if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                            name_reporte = "ventas_negrita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                        }else{
                            name_reporte = "ventas_morenita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                        }
                    }
                }
            }
        }
    }

    qDebug()<<directory + "/" + name_reporte;
    if(xlsx.saveAs(directory + "/" + name_reporte))
    {
        return true;
    }else{
        return false;
    }

}
void ComprobanteBuscar::on_checkBox_order_toggled(bool checked)
{
    if(checked == false){
        return;
    }

    int ret = QMessageBox::warning(this, "Advertencia", "Ingrese contraseña de Administrador", "Ok", "Cancelar");
    switch(ret){
    case 0:{
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->setModalidad(AdminPass::CONFIRM_MY_PASS);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            ui->checkBox_order->setChecked(false);
            delete ap;
            return;
        }
        delete ap;

    }break;
    case 1:{
        ui->checkBox_order->setChecked(false);
        return;
    }break;
    }


    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    //ui->tableWidget->setColumnCount(0);

    set_buscarOrder();
}

void ComprobanteBuscar::on_pushButton_anular_i_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione item", "Aceptar");
        return;
    }
    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();

    if(operacion.compare(VENTA) == 0 && documento.compare(TICKET) != 0) return;
    int ret = QMessageBox::warning(this, "Advertencia", "Ingrese contraseña de Administrador", "Ok", "Cancelar");
    switch(ret){
    case 0:{
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->setModalidad(AdminPass::ADMIN_PASS);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            return;
        }
        delete ap;

    }break;
    case 1:{

    }break;
    }

    /*
    QDate item_date = QDateTime::fromString(ui->tableWidget->item(item->row(), 7)->text(), "dd-MM-yyyy hh:mm:ss").date();
    qDebug()<<item_date;
    if(item_date != QDate::currentDate()){
        if(SYSTEM->tipo_persona.compare(Persona::master) != 0 && SYSTEM->tipo_persona.compare(Persona::administrador) != 0){
            QMessageBox::warning(this, "Advertencia", "Solo puede con fecha de hoy.\nSe requiere al usuario \"Master\" o \"Admin\".", "Aceptar");
            return;
        }
    }*/

    QString str_query = "";
    QSqlQuery query;

    QString id = ui->tableWidget->item(item->row(), 0)->text();
    str_query += "UPDATE comprobante SET estado_item_nombre = 'Anulado'";
    str_query += " WHERE id = " + id;

    if(query.exec(str_query)){
        for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
            ui->tableWidget->item(item->row(), j)->setTextColor(QColor(255, 0, 0));
            ui->tableWidget->item(item->row(), j)->setBackgroundColor(QColor(200, 255, 255));
        }
        ui->tableWidget->item(item->row(), 1)->setText("Anulado");

        QString id = ui->tableWidget->item(item->row(), 0)->text();
        for(int i = item->row()-1; i >= 0; i--){
            if(id.compare(ui->tableWidget->item(i, 0)->text()) == 0){
                for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
                    ui->tableWidget->item(i, j)->setTextColor(QColor(255, 0, 0));
                    ui->tableWidget->item(i, j)->setBackgroundColor(QColor(200, 255, 255));
                }
                ui->tableWidget->item(i, 1)->setText("Anulado");
            }else{
                break;
            }
        }
        for(int i = item->row()+1; i < ui->tableWidget->rowCount(); i++){
            if(id.compare(ui->tableWidget->item(i, 0)->text()) == 0){
                for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
                    ui->tableWidget->item(i, j)->setTextColor(QColor(255, 0, 0));
                    ui->tableWidget->item(i, j)->setBackgroundColor(QColor(200, 255, 255));
                }
                ui->tableWidget->item(i, 1)->setText("Anulado");
            }else{
                break;
            }
        }

        //SYSTEM->table_resize_to_contents(0, ui->tableWidget, size_query);

        set_total();
        //on_lineEdit_buscar_textChanged(ui->lineEdit_buscar->text());
    }else{
        QMessageBox::critical(this, "Error", "Ocurrio un error inesperado.", "Ok");
    }
}

void ComprobanteBuscar::on_pushButton_enviarReporte_clicked()
{
    directory = QDir::currentPath();

    /*
    QDateTime dt_ini = ui->dateTimeEdit_ini->dateTime();
    dt_ini.setTime(QTime(0, 0, 0));
    disconnect(ui->dateTimeEdit_ini, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_ini_dateTimeChanged(QDateTime)));
    ui->dateTimeEdit_ini->setDateTime(dt_ini);
    connect(ui->dateTimeEdit_ini, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_ini_dateTimeChanged(QDateTime)));
    QDateTime dt_fin = ui->dateTimeEdit_fin->dateTime();
    dt_fin.setTime(QTime(23, 59, 59));
    disconnect(ui->dateTimeEdit_fin, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_fin_dateTimeChanged(QDateTime)));
    ui->dateTimeEdit_fin->setDateTime(dt_fin);
    connect(ui->dateTimeEdit_fin, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_fin_dateTimeChanged(QDateTime)));
*/
    ui->checkBox_venta->setChecked(true);
    ui->checkBox_compra->setChecked(false);
    ui->checkBox_egresos->setChecked(false);

    ui->checkBox_boleta->setChecked(true);
    ui->checkBox_factura->setChecked(true);
    ui->checkBox_ncredito->setChecked(true);
    ui->checkBox_ticket->setChecked(false);
    ui->checkBox_ndebito->setChecked(false);

    ui->checkBox_efectivo->setChecked(false);
    ui->checkBox_visa->setChecked(false);
    ui->checkBox_masterCard->setChecked(false);
    if(saveAsReporteConta()){

        ::CoInitialize(NULL);
        EASendMail* obj = new EASendMail;
        obj->setSubject("Reporte Contable");
        obj->setBodyText("");
        obj->setRecipientName("Hola");
        obj->addRecipient("efact.agustina@gmail.com");

        QString name_reporte = "reporte_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";

        QString attach = directory.toStdString().c_str();
        attach += "/";
        attach += name_reporte.toStdString().c_str();
        attach = attach.replace('/', '\\');
        qDebug()<<"PATH: "<<attach;
        obj->addAttachment(attach.toStdString().c_str());

        if(obj->DoOauthAndSendEmail()){
            QMessageBox::information(this, "Informacion", "Ya esta", "Aceptar");

        }else{
            QMessageBox::warning(this, "Advertencia", "Hubo algun error y no pude enviar el correo", "Aceptar");
        }
        delete obj;
    }else{
        QMessageBox::warning(this, "ADvertencia", "No se pudo guardar el EXCEL", "Aceptar");
    }
}

void ComprobanteBuscar::on_pushButton_clicked()
{
    generateXML();
    print_pdf(0);
    QFile file;
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione un item", "Aceptar");
        return;
    }
    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();
    QString code_doc;
    if(documento.compare(BOLETA) == 0)
        code_doc = "03";
    if(documento.compare(FACTURA) == 0)
        code_doc = "01";
    if(documento.compare(NCREDITO) == 0)
        code_doc = "07";
    QString str_ruc = "";
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        // BENITA
        str_ruc = "20603780923";
    }else{
        // AGUSTINA MIRAFLORES
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            str_ruc = "20605340360";
        }else{
            // MORENA MIRAFLORES
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                str_ruc = "20603638744";
            }else{
                str_ruc = "";
            }
        }
    }
    QString s_n = ui->tableWidget->item(item->row(), 2)->text();
    QString fileName_pdf = QString(str_ruc+"-"+code_doc+"-"+s_n+".PDF");
    file.setFileName(fileName_pdf);
    if(!file.remove())return;
}
void ComprobanteBuscar::on_pushButton_enviarCorreo_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione un item", "Aceptar");
        return;
    }
    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();
    if(operacion.compare(VENTA) == 0 && (documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0
        || documento.compare(NCREDITO) == 0)){

    }

    generateXML();
    print_pdf(0);

    ::CoInitialize(NULL);
    EASendMail* obj = new EASendMail;

    QString s_n = ui->tableWidget->item(item->row(), 2)->text();

    QString bodyText = "Comprobante Electrónico de Serie y Número: "+s_n;
    obj->setBodyText(bodyText.toStdString().c_str());
    obj->setRecipientName("Hola");
    obj->addRecipient(ui->lineEdit_correo->text().toStdString().c_str());

    QString str_ruc = "";
    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        str_ruc = "20603780923";
        obj->setSubject("RESTAURANT BENITA CAYMA");
    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            str_ruc = "20605340360";
            obj->setSubject("RESTAURANT AGUSTINA TRADICION E.I.R.L.");
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                str_ruc = "20603638744";
                obj->setSubject("RESTAURANT SEÑORA MORENA E.I.R.L.");
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                    str_ruc = "";
                    obj->setSubject("RESTAURANT NEGRITA CAYMA");
                }else{
                    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                        str_ruc = "20603780923";
                        obj->setSubject("RESTAURANT BENITA CAYMA");
                    }else{
                        if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                            str_ruc = "";
                            obj->setSubject("PARRILLAS Y ANTICUCHOS LA NEGRITA");
                        }else{
                            str_ruc = "";
                            obj->setSubject("TRADICION LA MORENA");
                        }
                    }
                }
            }
        }
    }
    QString code_doc;
    if(documento.compare(BOLETA) == 0)
        code_doc = "03";
    if(documento.compare(FACTURA) == 0)
        code_doc = "01";
    if(documento.compare(NCREDITO) == 0)
        code_doc = "07";
    QString fileName_pdf = QString(str_ruc+"-"+code_doc+"-"+s_n+".PDF");
    QString fileName_xml = QString(str_ruc+"-"+code_doc+"-"+s_n+".XML");
    QString fileName_zip = QString(str_ruc+"-"+code_doc+"-"+s_n+".ZIP");

    QString attach1 = fileName_pdf;
    attach1 = attach1.replace('/', '\\');
    qDebug()<<"PATH: "<<attach1;
    obj->addAttachment(attach1.toStdString().c_str());

    QString attach2 = fileName_xml;
    attach2 = attach2.replace('/', '\\');
    qDebug()<<"PATH: "<<attach2;
    obj->addAttachment(attach2.toStdString().c_str());

    if(obj->DoOauthAndSendEmail()){
        QFile file;
        //file.setFileName(fileName_xml);
        //if(!file.remove())return;
        file.setFileName(fileName_zip);
        file.remove();
        //if(!file.remove())return;
        //file.setFileName(fileName_pdf);
        //if(!file.remove())return;
        QString id = ui->tableWidget->item(item->row(), 0)->text();
        QString str_query = "UPDATE comprobante SET email='"+ui->lineEdit_correo->text()+"', enviado_email=1 WHERE id="+id;
        QSqlQuery query;
        if(query.exec(str_query)){
            ui->label_email->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/check.jpg")));
        }
        QMessageBox::information(this, "Informacion", "Ya esta", "Aceptar");
    }else{
        QFile file;
        //file.setFileName(fileName_xml);
        //if(!file.remove())return;
        file.setFileName(fileName_zip);
        file.remove();
        //if(!file.remove())return;
        //file.setFileName(fileName_pdf);
        //if(!file.remove())return;
        QString id = ui->tableWidget->item(item->row(), 0)->text();
        QString str_query = "UPDATE comprobante SET email='"+ui->lineEdit_correo->text()+"', enviado_email=1 WHERE id="+id;
        QSqlQuery query;
        if(query.exec(str_query)){
            ui->label_email->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/check.jpg")));
        }
        QMessageBox::warning(this, "Advertencia", "Hubo algun error y no pude enviar el correo", "Aceptar");
    }
    delete obj;
}
void ComprobanteBuscar::on_tableWidget_itemClicked(QTableWidgetItem *item)
{

    QString id = ui->tableWidget->item(item->row(), 0)->text();
    QString str_query = "SELECT email, enviado_email FROM comprobante WHERE id="+id;
    QSqlQuery query;
    qDebug()<<str_query;
    if(query.exec(str_query)){
        query.next();
        QString email = query.value(0).toString();
        int enviado = query.value(1).toInt();
        ui->lineEdit_correo->setText(email);

        if(enviado == 1)
            ui->label_email->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/check.jpg")));
        else
            ui->label_email->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/uncheck.png")));
    }
}
void ComprobanteBuscar::generateXML()
{
    if(!ui->tableWidget->currentItem()) {
        QMessageBox::warning(this, "Advertencia", "Seleccione un item.", "Aceptar");
        return;
    }
    QTableWidgetItem* curri = ui->tableWidget->currentItem();
    QTableWidget* table = ui->tableWidget;
    QString id = table->item(curri->row(), 0)->text();

    SYSTEM->generateXML(this, id);
}
void ComprobanteBuscar::print_pdf(int preview)
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione item", "Aceptar");
        return;
    }
    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();
    if(operacion.compare(VENTA) == 0 && (documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0
        || documento.compare(NCREDITO) == 0 || documento.compare(TICKET) == 0)){
        QString id = ui->tableWidget->item(item->row(), 0)->text();

        QString str_query;
        str_query = "(SELECT c.serie, c.numero, c.fecha_emision, c.delivery, c.vuelto, c.pago_item_nombre";
        str_query += ", c.direccion, c.nombre, cd.digestValue, c.telefono, 0, '', cd.signatureValue, c.responseCode, c.motivo";
        str_query += " FROM comprobante c LEFT JOIN comprobante_data cd ON c.id = cd.comprobante_id WHERE c.id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT per.cod, per.nombre, per.direccion, per.tipo_item_nombre, '', '', '', '', '', '', '', '', '', '', '' FROM comprobante_has_persona com_h_per";
        str_query += " JOIN persona per ON per.cod = com_h_per.persona_cod";
        str_query += " WHERE com_h_per.comprobante_id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT com_h_prod.cantidad, 'UND', com_h_prod.nombre, com_h_prod.precio, prod.codigo, '', '', '', '', '', '', '', '', '', '' FROM comprobante_has_producto com_h_prod";
        str_query += " JOIN producto prod ON prod.id = com_h_prod.producto_id";
        str_query += " WHERE com_h_prod.comprobante_id='"+id+"')";
        QSqlQuery query;

        qDebug()<<str_query;
        if(query.exec(str_query)){
            query.next();
            QString serie = query.value(0).toString();
            QString numero = query.value(1).toString();
            QDateTime dt = query.value(2).toDateTime();
            double delivery_query = query.value(3).toDouble();
            double vuelto_query = query.value(4).toDouble();
            QString pago_query = query.value(5).toString();
            QString direccion_query = query.value(6).toString();
            QString nombre_query = query.value(7).toString();
            QString digestValue = query.value(8).toString();
            QString contacto = query.value(9).toString();
            int moneda = query.value(10).toInt();
            QString str_placa = query.value(11).toString();
            QString signatureValue = query.value(12).toString();
            QString responseCode = query.value(13).toString();
            QString motivo = query.value(14).toString();

            query.next();
            QString cod = query.value(0).toString();
            //QString nombre_query = query.value(1).toString();
            //QString direccion_query = query.value(2).toString();
            QString tipo_persona = query.value(3).toString();

            if(tipo_persona.compare(Persona::cliente_eventual) == 0 || tipo_persona.compare(Persona::cliente_delivery) == 0){
                cod = "";
            }
            if(cod.compare("00000002") == 0){
                cod = "";
            }
            QVector<QString> nombres, unidades, cantidades, precios;
            double total = 0.0;
            while(query.next()){
                QString nombre = query.value(2).toString();
                QString unidad = query.value(1).toString();
                QString cantidad = QString().setNum(query.value(0).toString().toDouble(), ' ', 0);
                QString precio = QString().setNum(query.value(3).toString().toDouble(), ' ', 2);


                unidades.push_back("UND");
                cantidades.push_back(cantidad);
                precios.push_back(precio);
                //v_id.push_back(id);

                //if(marca.compare("") == 0)
                //QTextEdit et;
                //et.setHtml(nombre);
                //nombre = et.toPlainText();
                    nombres.push_back(nombre);
                //else
                    //nombres.push_back(nombre+ " " + marca);
                total += precio.toDouble();
            }

            SYSTEM->print_pdf(operacion, documento
                              , serie, numero, dt
                              , moneda, cod
                              , nombre_query, direccion_query, contacto
                              , responseCode, motivo
                              , cantidades, unidades, nombres, precios, total, digestValue, signatureValue
                              , str_placa, preview);

        }

    }
}

void ComprobanteBuscar::on_pushButton_sumar_clicked()
{
    double total = 0.0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        QString estado = ui->tableWidget->item(i, 1)->text();
        if(estado.compare(ACTIVO) == 0)
            total += ui->tableWidget->item(i, 4)->text().toDouble();
    }
    ui->lineEdit_totalUp->setText(QString().setNum(total, ' ', 2));
    ui->lineEdit_totalDown->setText(QString().setNum(total, ' ', 2));
}

void ComprobanteBuscar::on_pushButton_enviarResumen_clicked()
{
    directory = QDir::currentPath();

    /*
    QDateTime dt_ini = ui->dateTimeEdit_ini->dateTime();
    dt_ini.setTime(QTime(0, 0, 0));
    disconnect(ui->dateTimeEdit_ini, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_ini_dateTimeChanged(QDateTime)));
    ui->dateTimeEdit_ini->setDateTime(dt_ini);
    connect(ui->dateTimeEdit_ini, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_ini_dateTimeChanged(QDateTime)));
    QDateTime dt_fin = ui->dateTimeEdit_fin->dateTime();
    dt_fin.setTime(QTime(23, 59, 59));
    disconnect(ui->dateTimeEdit_fin, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_fin_dateTimeChanged(QDateTime)));
    ui->dateTimeEdit_fin->setDateTime(dt_fin);
    connect(ui->dateTimeEdit_fin, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_fin_dateTimeChanged(QDateTime)));
*/
    /*
    ui->checkBox_venta->setChecked(true);
    ui->checkBox_compra->setChecked(false);
    ui->checkBox_egresos->setChecked(false);

    ui->checkBox_boleta->setChecked(true);
    ui->checkBox_factura->setChecked(true);
    ui->checkBox_ncredito->setChecked(true);
    ui->checkBox_ticket->setChecked(true);
    ui->checkBox_ndebito->setChecked(false);

    ui->checkBox_efectivo->setChecked(false);
    ui->checkBox_visa->setChecked(false);
    ui->checkBox_masterCard->setChecked(false);*/
    if(saveAsReporteAdmin()){
        ::CoInitialize(NULL);
        EASendMail* obj = new EASendMail;
        obj->setSubject("Reporte Ventas");
        obj->setBodyText("");
        obj->setRecipientName("Hola");
        obj->addRecipient("efact.agustina@gmail.com");

        QString name_reporte;
        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
            name_reporte = "ventas_benita_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
        }else{
            if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
                name_reporte = "ventas_agustina_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                    name_reporte = "ventas_morena_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                        name_reporte = "ventas_morena_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                    }else{
                        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                            name_reporte = "ventas_benita_cayma_piso2" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                        }else{
                            if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                                name_reporte = "ventas_negrita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                            }else{
                                name_reporte = "ventas_morenita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                            }
                        }
                    }
                }
            }
        }

        QString attach = directory.toStdString().c_str();
        attach += "/";
        attach += name_reporte.toStdString().c_str();
        attach = attach.replace('/', '\\');
        qDebug()<<"PATH: "<<attach;
        obj->addAttachment(attach.toStdString().c_str());

        if(obj->DoOauthAndSendEmail()){
            QMessageBox::information(this, "Informacion", "Ya esta", "Aceptar");

        }else{
            QMessageBox::warning(this, "Advertencia", "Hubo algun error y no pude enviar el correo", "Aceptar");
        }
        delete obj;
    }else{
        QMessageBox::warning(this, "Advertencia", "No se pudo guardar el EXCEL", "Aceptar");
    }
}

void ComprobanteBuscar::on_pushButton_kardexProductos_clicked()
{
    QString curPath = QDir::currentPath()+"/../reportes";
    QFileDialog dialog(this, "Abrir Archivo", curPath);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    dialog.setFileMode(QFileDialog::Directory);

    //dialog.setNameFilter(tr("Archivo Excel (*.xlsx)"));

    if (dialog.exec()) {
        directory = dialog.directory().absolutePath();
    }
    else {
        return;
    }
    qDebug() << directory << Qt::endl;
    QProcess* process = new QProcess(this);
    process->start("taskkill", QStringList()<<"/F"<<"/IM"<<"EXCEL.exe");
    connect(process, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(on_myProccess_kardexProductos_finished(int,QProcess::ExitStatus)));
}
void ComprobanteBuscar::on_myProccess_kardexProductos_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        name_reporte = "productos_benita_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            name_reporte = "productos_agustina_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                name_reporte = "productos_morena_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                    name_reporte = "productos_morena_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                }else{
                    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                        name_reporte = "productos_benita_cayma_piso2" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                    }else{
                        if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                            name_reporte = "productos_negrita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                        }else{
                            name_reporte = "productos_morenita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                        }
                    }
                }
            }
        }
    }


    if(saveAsReporteKardexProductos())
    {
        QProcess process;
        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
            process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                  + directory + "/" + name_reporte + "\"");
        }else{
            if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
                process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                      + directory + "/" + name_reporte + "\"");
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                    process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office16\\EXCEL.exe\" \""
                                          + directory + "/" + name_reporte + "\"");
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                        process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                              + directory + "/" + name_reporte + "\"");
                    }else{
                        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                            process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                                  + directory + "/" + name_reporte + "\"");
                        }else{
                            if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                                process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                                      + directory + "/" + name_reporte + "\"");
                            }else{
                                process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                                      + directory + "/" + name_reporte + "\"");
                            }
                        }
                    }
                }
            }
        }

    }else{

        on_myProccess_kardexProductos_finished(0, QProcess::NormalExit);
    }
}
bool ComprobanteBuscar::saveAsReporteKardexProductos()
{
    QXlsx::Document xlsx;

    int i=2;
    QXlsx::Format format3;

    QString nombre = ui->lineEdit_buscar->text();
    nombre = nombre.trimmed();

    QString producto = ui->lineEdit_buscarProducto->text();
    producto = producto.trimmed();

    QString fecha_ini = ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString fecha_fin = ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString check_efectivo, check_visa, check_masterCard;
    QString check_compra, check_venta, check_egresos;
    QString check_boleta, check_factura, check_pre_venta, check_ncredito;
    if(ui->checkBox_compra->isChecked()){
        check_compra = COMPRA;
    }
    if(ui->checkBox_venta->isChecked()){
        check_venta = VENTA;
    }
    if(ui->checkBox_egresos->isChecked()){
        check_egresos = EGRESOS;
    }
    if(ui->checkBox_efectivo->isChecked()){
        check_efectivo = EFECTIVO;
    }
    if(ui->checkBox_visa->isChecked()){
        check_visa = VISA;
    }
    if(ui->checkBox_masterCard->isChecked()){
        check_masterCard = MASTER_CARD;
    }
    if(ui->checkBox_boleta->isChecked()){
        check_boleta = BOLETA;
    }
    if(ui->checkBox_factura->isChecked()){
        check_factura = FACTURA;
    }
    if(ui->checkBox_ticket->isChecked()){
        check_pre_venta = TICKET;
    }
    if(ui->checkBox_ncredito->isChecked()){
        check_ncredito = NCREDITO;
    }
    QString str_query;
    str_query = "SELECT ch.nombre, SUM(IF(c.tipo_item_nombre = 'NCredito', ch.cantidad*-1, ch.cantidad)), SUM(IF(c.tipo_item_nombre = 'NCredito', ch.precio*-1, ch.precio)) FROM comprobante c";
    str_query += " JOIN comprobante_has_producto ch ON ch.comprobante_id = c.id";
    str_query += " WHERE c.fecha_emision BETWEEN '"+fecha_ini+"'";
    str_query += " AND '"+fecha_fin+"'";
    str_query += " AND c.operacion_item_nombre = '"+QString(VENTA)+"'";

    QString tipo_item = "";
    if(check_boleta.compare("") != 0){
        tipo_item += "c.tipo_item_nombre = '" + check_boleta + "'";
    }

    if(check_factura.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_factura + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_factura + "'";
        }
    }
    if(check_pre_venta.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_pre_venta + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_pre_venta + "'";
        }
    }
    if(check_ncredito.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_ncredito + "'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_ncredito + "'";
        }
    }
    if(tipo_item.compare("") != 0){
        str_query += " AND (" + tipo_item + ")";
    }
    str_query += " AND c.estado_item_nombre = '"+QString(ACTIVO)+"'";
    str_query += " GROUP BY ch.nombre";

    QSqlQuery query;
    qDebug() << str_query << endl;
    if (query.exec(str_query)) {

        xlsx.setColumnWidth(1, 35);
        xlsx.setColumnWidth(2, 15);
        xlsx.setColumnWidth(3, 15);


        QXlsx::Format format_0;
        format_0.setPatternBackgroundColor(QColor(255, 255, 0));
        format_0.setFontColor(QColor(Qt::black));
        format_0.setFontSize(12);
        format_0.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
        format_0.setBorderStyle(QXlsx::Format::BorderDashDotDot);

        format_0.setHorizontalAlignment(QXlsx::Format::AlignHCenter);

        xlsx.write("A" + QString().setNum(i), "Producto Nombre", format_0);
        xlsx.write("B" + QString().setNum(i), "Cantidad", format_0);
        xlsx.write("C" + QString().setNum(i), "Monto", format_0);

        format_0.setPatternBackgroundColor(QColor(255, 255, 255));

        i++;

        while (query.next()) {
            QString producto_nombre = query.value(0).toString();
            QString cantidad = QString().setNum(query.value(1).toDouble(), ' ', 0);
            QString precio = QString().setNum(query.value(2).toDouble(), ' ', 2);

            QXlsx::Format format1;

            xlsx.write("A" + QString().setNum(i), producto_nombre, format1);
            xlsx.write("B" + QString().setNum(i), cantidad.toDouble(), format1);
            xlsx.write("C" + QString().setNum(i), precio.toDouble(), format1);

            i++;
        }
        qDebug()<<"fin";
    }else{

    }

    // GENERAL

    xlsx.renameSheet("Sheet1", "Documentos");


    xlsx.selectSheet("Documentos");

    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        name_reporte = "productos_benita_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
    }else{
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            name_reporte = "productos_agustina_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
        }else{
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                name_reporte = "productos_morena_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                    name_reporte = "productos_morena_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                }else{
                    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                        name_reporte = "productos_benita_cayma_piso2" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                    }else{
                        if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                            name_reporte = "productos_negrita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                        }else{
                            name_reporte = "productos_morenita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                        }
                    }
                }
            }
        }
    }

    qDebug()<<directory + "/" + name_reporte<<Qt::endl;
    if(xlsx.saveAs(directory + "/" + name_reporte))
    {
        return true;
    }else{
        return false;
    }

}

void ComprobanteBuscar::on_pushButton_enviarProductos_clicked()
{
    directory = QDir::currentPath();

    /*
    QDateTime dt_ini = ui->dateTimeEdit_ini->dateTime();
    dt_ini.setTime(QTime(0, 0, 0));
    disconnect(ui->dateTimeEdit_ini, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_ini_dateTimeChanged(QDateTime)));
    ui->dateTimeEdit_ini->setDateTime(dt_ini);
    connect(ui->dateTimeEdit_ini, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_ini_dateTimeChanged(QDateTime)));
    QDateTime dt_fin = ui->dateTimeEdit_fin->dateTime();
    dt_fin.setTime(QTime(23, 59, 59));
    disconnect(ui->dateTimeEdit_fin, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_fin_dateTimeChanged(QDateTime)));
    ui->dateTimeEdit_fin->setDateTime(dt_fin);
    connect(ui->dateTimeEdit_fin, SIGNAL(dateTimeChanged(QDateTime)), this, SLOT(on_dateTimeEdit_fin_dateTimeChanged(QDateTime)));
*/

    ui->checkBox_venta->setChecked(true);
    ui->checkBox_compra->setChecked(false);
    ui->checkBox_egresos->setChecked(false);

    ui->checkBox_boleta->setChecked(true);
    ui->checkBox_factura->setChecked(true);
    ui->checkBox_ncredito->setChecked(true);
    ui->checkBox_ticket->setChecked(true);
    ui->checkBox_ndebito->setChecked(false);

    ui->checkBox_efectivo->setChecked(false);
    ui->checkBox_visa->setChecked(false);
    ui->checkBox_masterCard->setChecked(false);
    if(saveAsReporteKardexProductos()){
        ::CoInitialize(NULL);
        EASendMail* obj = new EASendMail;
        obj->setSubject("Reporte Ventas");
        obj->setBodyText("");
        obj->setRecipientName("Hola");
        obj->addRecipient("efact.agustina@gmail.com");

        QString name_reporte;
        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
            name_reporte = "productos_benita_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
        }else{
            if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
                name_reporte = "productos_agustina_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                    name_reporte = "productos_morena_miraflores" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                        name_reporte = "productos_morena_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                    }else{
                        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA_SEGUNDO_PISO){
                            name_reporte = "productos_benita_cayma_piso2" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                        }else{
                            if(SYSTEM->sistema == SYSTEM->NEGRITA_LAMBRAMANI){
                                name_reporte = "productos_negrita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                            }else{
                                name_reporte = "productos_morenita_lambramani" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                                      + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
                            }
                        }
                    }
                }
            }
        }

        QString attach = directory.toStdString().c_str();
        attach += "/";
        attach += name_reporte.toStdString().c_str();
        attach = attach.replace('/', '\\');
        qDebug()<<"PATH: "<<attach;
        obj->addAttachment(attach.toStdString().c_str());

        if(obj->DoOauthAndSendEmail()){
            QMessageBox::information(this, "Informacion", "Ya esta", "Aceptar");

        }else{
            QMessageBox::warning(this, "Advertencia", "Hubo algun error y no pude enviar el correo", "Aceptar");
        }
        delete obj;
    }else{
        QMessageBox::warning(this, "Advertencia", "No se pudo guardar el EXCEL", "Aceptar");
    }
}

void ComprobanteBuscar::on_pushButton_doCreditNote_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione item", "Aceptar");
        return;
    }
    int ret = QMessageBox::warning(this, "Advertencia", "Ingrese contraseña de Administrador", "Ok", "Cancelar");
    switch(ret){
    case 0:{
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->setModalidad(AdminPass::ADMIN_PASS);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            return;
        }
        delete ap;

    }break;
    case 1:{

    }break;
    }
    QString estado = ui->tableWidget->item(item->row(), 1)->text();

    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();

    if(operacion.compare(VENTA) == 0 && (documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0)){
        QString str_query = "";
        QSqlQuery query;

        QString id = ui->tableWidget->item(item->row(), 0)->text();
        str_query += "SELECT chc.id FROM comprobante_has_comprobante chc JOIN comprobante nc ON nc.id = chc.comprobante_id";
        str_query += " WHERE chc.comprobante_id1 = " + id + " AND nc.tipo_item_nombre = '" + QString(NCREDITO) + "'";

        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next())
                return;
        }
        if(estado.compare("Anulado") == 0)
            return;
        AnularCPE* w = new AnularCPE(this);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowFlag(Qt::Dialog);
        w->setWindowModality(Qt::WindowModal);

        QStringList s_n = ui->tableWidget->item(item->row(), 2)->text().split(QRegularExpression("-"), QString::SkipEmptyParts);
        w->set_serie_numero(s_n[0], s_n[1], documento);

        w->show();
        //QMessageBox::warning(this, "Advertencia", "No se puede anular boletas y facturas aun.", "Aceptar");
        return;
    }
}

void ComprobanteBuscar::on_pushButton_RA_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item) {
        QMessageBox::warning(this, "Advertencia", "Seleccione un item.", "Aceptar");
        return;
    }
    int ret = QMessageBox::warning(this, "Advertencia", "Ingrese contraseña de Administrador", "Ok", "Cancelar");
    switch(ret){
    case 0:{
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->setModalidad(AdminPass::ADMIN_PASS);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            return;
        }
        delete ap;

    }break;
    case 1:{

    }break;
    }
    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();
    if(operacion.compare(VENTA) == 0 && (documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0
        || documento.compare(NCREDITO) == 0)){

        QTableWidget* table = ui->tableWidget;
        QList<QTableWidgetItem*> items = table->selectedItems();
        int row = table->currentItem()->row();
        QDateTime fecha_emision_curr = QDateTime::fromString(table->item(row, 7)->text(), "dd-MM-yyyy hh:mm:ss");
        qDebug()<<table->item(row, 7)->text();
        QSet<int> rows;
        foreach(QTableWidgetItem* item, items){
            rows.insert(item->row());
            QDateTime fecha_emision_ = QDateTime::fromString(table->item(item->row(), 7)->text(), "dd-MM-yyyy hh:mm:ss");
            qDebug()<<fecha_emision_curr;
            qDebug()<<fecha_emision_;
            if(fecha_emision_curr.date() != fecha_emision_.date()){
                return;
            }
        }
        qDebug()<<rows;
        QSetIterator<int> it(rows);
        QString comprobantes;
        QVector<QString> ids;
        qDebug()<<"1";
        while (it.hasNext()){
            int row = it.next();
            comprobantes += ui->tableWidget->item(row, 2)->text()+", ";
            ids.push_back(ui->tableWidget->item(row, 0)->text());
        }
        qDebug()<<"1";
        if(comprobantes.length()>2){
            qDebug()<<"1";
            comprobantes = comprobantes.mid(0, comprobantes.length()-2);
            qDebug()<<"2";
        }
        QMessageBox msgBox(this);
        msgBox.setIcon(QMessageBox::Warning);
        QFont font;
        font.setFamily("MS Shell Dlg 2");
        font.setBold(false);
        font.setPointSize(11);
        msgBox.setFont(font);
        QPushButton* bt_guardar = new QPushButton("Aceptar(Enter)");
        QPushButton* bt_cancelar = new QPushButton("Cancelar(Esc)");
        font.setBold(true);
        bt_guardar->setFont(font);
        font.setBold(false);
        bt_cancelar->setFont(font);
        msgBox.addButton(bt_guardar, QMessageBox::NoRole);
        msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
        msgBox.setDefaultButton(bt_guardar);
        msgBox.setEscapeButton(bt_cancelar);
        msgBox.setWindowTitle("Advertencia");
        msgBox.setText("Los comprobantes: "+comprobantes+
                       "\nSerán dados de bajo.¿Está seguro de aceptar?");

        int ret = msgBox.exec();
        qDebug()<<"ret: "<<ret;
        switch(ret){
        case 0:{
        }break;
        case 1:{
            qDebug()<<"cancel";
            return;
        }break;
        }
        QString id = table->item(item->row(), 0)->text();
        QDateTime fecha_emision = QDateTime::currentDateTime();
        QDateTime fecha_resumen = QDateTime::fromString(table->item(item->row(), 7)->text(), "dd-MM-yyyy hh:mm:ss");
        //QString str_fecha_resumen = QDateTime::fromString(table->item(item->row(), 7)->text(), "dd-MM-yyyy hh:mm:ss").toString("yyyy-MM-dd");
        QString str_fecha_emision = QDateTime::currentDateTime().toString("yyyyMMdd");

        SoapSunatCall obj;

        QString str_ruc;
        if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
            // BENITA
            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
            obj.set_str_keyfile((char *)"mykey.pem");
            obj.set_str_password((char *)"AAiMwmViHxXh4Kg");
            obj.set_str_cafile((char *)"myca.pem");
            obj.set_str_certfile((char *)"mycert.pem");
            obj.set_str_sec_username((char *)"20603780923ONARLATA");
            obj.set_str_sec_password((char *)"Benita124");
            str_ruc = "20603780923";
        }else{
            // AGUSTINA MIRAFLORES
            if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
                obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                obj.set_str_keyfile((char *)"mykey.pem");
                obj.set_str_password((char *)"Cx5YvUsZpPgvUU");
                obj.set_str_cafile((char *)"myca.pem");
                obj.set_str_certfile((char *)"mycert.pem");
                obj.set_str_sec_username((char *)"20605340360AGUSTINN");
                obj.set_str_sec_password((char *)"Lourdes20");
                str_ruc = "20605340360";
            }else{
                // MORENA MIRAFLORES
                if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                    obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                    obj.set_str_keyfile((char *)"mykey.pem");
                    obj.set_str_password((char *)"36eD8fxHczZbXrQ");
                    obj.set_str_cafile((char *)"myca.pem");
                    obj.set_str_certfile((char *)"mycert.pem");
                    obj.set_str_sec_username((char *)"20603638744ERADENMA");
                    obj.set_str_sec_password((char *)"Toustors4");
                    str_ruc = "20603638744";
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                        obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                        obj.set_str_keyfile((char *)"mykey.pem");
                        obj.set_str_password((char *)"rUwW2BAY2vS5UVa");
                        obj.set_str_cafile((char *)"myca.pem");
                        obj.set_str_certfile((char *)"mycert.pem");
                        obj.set_str_sec_username((char *)"10293274962ALLYELSY");
                        obj.set_str_sec_password((char *)"Lourdes2022");
                        str_ruc = "10293274962";
                    }else{
                        if(SYSTEM->sistema == SYSTEM->MORENITA_LAMBRAMANI){
                            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                            obj.set_str_keyfile((char *)"mykey.pem");
                            obj.set_str_password((char *)"rUwW2BAY2vS5UVa");
                            obj.set_str_cafile((char *)"myca.pem");
                            obj.set_str_certfile((char *)"mycert.pem");
                            obj.set_str_sec_username((char *)"10293274962ALLYELSY");
                            obj.set_str_sec_password((char *)"Lourdes2022");
                            str_ruc = "10293274962";
                        }
                    }
                }
            }
        }

        //QString s_n = ui->tableWidget->item(item->row(), 2)->text();
        //QString serie = s_n.split("-")[0], numero = s_n.split("-")[1];
        QString numero = "1";
        QString str_query = "SELECT IFNULL(MAX(numero), 0)+1 FROM resumen";
        str_query += " WHERE tipo = '1'";
        QSqlQuery query;
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(!query.next()){
                return;
            }
            numero = QString().setNum(query.value(0).toInt());
            qDebug()<<numero;
        }
        QString id_resumen = "";
        str_query = "INSERT INTO resumen(empresa, fecha_emision, fecha_resumen, numero, tipo, estado_sunat) VALUES(";
        str_query += "'"+QString().setNum(Sistema::sistema)+"', ";
        str_query += "'"+fecha_emision.toString("yyyy-MM-dd")+"', ";
        str_query += "'"+fecha_resumen.toString("yyyy-MM-dd")+"', ";
        str_query += "'"+numero+"', ";
        str_query += "'1', ";
        str_query += "'Pendiente')";
        str_query += "&&END_QUERY&&";
        str_query += "SELECT MAX(id) FROM resumen";
        str_query += "&&END_QUERY&&";
        SYSTEM->multiple_query(str_query);
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){

            }else{

            }
            id_resumen = query.value(0).toString();
        }
        if(id_resumen.length() == 0) return;
        str_query = "";
        QVector<QString> v_tipo_codigo, v_serie, v_numero, v_reason;
        for(int i=0; i<ids.size(); ++i){
            str_query += "INSERT INTO resumen_has_comprobante(resumen_id, comprobante_id)";
            str_query += "VALUES(";
            str_query += "'"+id_resumen+"', ";
            str_query += "'" + ids[i] + "'";
            str_query += ")";
            str_query += "&&END_QUERY&&";

            QString s_n = ui->tableWidget->item(item->row(), 2)->text();
            QString serie = s_n.split("-")[0], numero = s_n.split("-")[1];
            QString reason = "ERROR EN EL COMPROBANTE";
            QString tipo_codigo;
            if(documento.compare(BOLETA) == 0) tipo_codigo = "03";
            if(documento.compare(FACTURA) == 0) tipo_codigo = "01";
            if(documento.compare(NCREDITO) == 0) tipo_codigo = "07";
            v_tipo_codigo.push_back(tipo_codigo);
            v_serie.push_back(serie);
            v_numero.push_back(numero);
            v_reason.push_back(reason);
        }
        SYSTEM->multiple_query(str_query);
        qDebug()<<str_query;
        if(query.exec(str_query)){

        }else{
            return;
        }
        std::string fileName_zip = "";
        std::string fileName_xml = "";
        obj.set_str_id_signature((char *)"signatureKG");
        fileName_zip = QString(str_ruc+"-"+"RA"+"-"+str_fecha_emision+"-"+numero+".ZIP").toStdString();
        fileName_xml = QString(str_ruc+"-"+"RA"+"-"+str_fecha_emision+"-"+numero+".XML").toStdString();

        if(!SYSTEM->comunicacion_baja(id, numero, fecha_emision, fecha_resumen, v_tipo_codigo, v_serie, v_numero, v_reason)) return;

        obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
        obj.set_str_zip_xml_out_filename((char *)"res.zip");
        obj.set_str_xml_file((char *)fileName_xml.c_str());

        if(obj.xmlDSig() < 0){
            QMessageBox::information(this, "Informacion", "No se puede firmar el/los documento","Aceptar");
            return;
        }else{
            qDebug() << "Se firmo el doc";
        }
    }
}
