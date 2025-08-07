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
    size_query = 10000;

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

    str_query += " FROM comprobante c";

    str_query += " LEFT JOIN comprobante_has_persona c_h_per ON c.id = c_h_per.comprobante_id";
    str_query += " LEFT JOIN persona per ON c_h_per.persona_cod = per.cod";
    str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";

    str_query += " WHERE c.fecha_emision BETWEEN '" + dt_buscar_ini.toString("yyyy-MM-dd hh:mm:ss") + "' AND '" + dt_buscar_fin.toString("yyyy-MM-dd hh:mm:ss") + "'";
    str_query += " GROUP BY c.id";
    str_query += " ORDER BY c.numero DESC";

    str_query += " LIMIT " + QString().setNum(pos) + ", " + QString().setNum(size_query) + "";

    QSqlQuery query;
    qDebug() << str_query ;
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
                    if(documento.compare("Boleta_Contingencia") == 0){

                    }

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
    qDebug() << str_query ;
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
        return;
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
    DatosModifcables* w = new DatosModifcables(this);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowFlag(Qt::Dialog);
    w->setWindowModality(Qt::WindowModal);

    connect(w, SIGNAL(closing()), this, SLOT(on_datosModificables_closing()));
    w->show();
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
void ComprobanteBuscar::on_myProccess_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    bool siGenerar = false;
    {
        QString str_query = "SELECT fecha, id FROM modificables";
        str_query += " WHERE estado_item_nombre = 'KardexAcumulativo'";
        str_query += " AND DATE(fecha) = '"+ui->dateEdit_exportar->date().addDays(-1).toString("yyyy-MM-dd")+"'";

        QSqlQuery query;
        //qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){                
                QMessageBox msgBox(this);
                msgBox.setIcon(QMessageBox::Warning);                

                QFont font;
                font.setFamily("MS Shell Dlg 2");
                font.setBold(false);
                font.setPointSize(11);
                msgBox.setFont(font);

                QPushButton* bt_guardar = new QPushButton("Si, nuevamente(Enter)");
                QPushButton* bt_cancelar = new QPushButton("No(Esc)");

                bt_guardar->setFont(font);
                bt_cancelar->setFont(font);

                msgBox.addButton(bt_guardar, QMessageBox::NoRole);
                msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
                msgBox.setDefaultButton(bt_guardar);
                msgBox.setEscapeButton(bt_cancelar);

                msgBox.setWindowTitle("Advertencia");
                msgBox.setText("¿Va a generar nuevamente el reporte?");

                int ret = msgBox.exec();
                //qDebug()<<"ret: "<<ret;
                switch(ret){
                case 0:{
                    siGenerar = true;
                    str_query = "DELETE FROM modificables WHERE id="+query.value(1).toString();
                    if(query.exec(str_query)){

                    }else{
                        return;
                    }
                }break;
                case 1:{

                }break;
                }
            }else{                
                siGenerar = true;
            }
            if(siGenerar){
                str_query = "SELECT dinero_inicial, venta_otros_conceptos";
                str_query += ", SUM(ingreso_pollo), SUM(personal_pollo), SUM(baja_pollo)";
                str_query += ", SUM(chicharron_pollo), SUM(cortesia_pollo)";
                str_query += ", SUM(ingreso_otro_motivo), SUM(salida), SUM(ingreso_broaster), COUNT(*), '', '' FROM modificables";
                str_query += " WHERE DATE(fecha) < '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";
                str_query += " AND estado_item_nombre = '"+QString(ACTIVO)+"'";

                //qDebug()<<str_query;
                //qDebug()<<ui->dateEdit_exportar->date();
                if(query.exec(str_query)){
                    if(query.next()){
                        QString dinero_inicial = QString().setNum(query.value(0).toDouble(), ' ', 3);
                        QString venta_otros_conceptos = QString().setNum(query.value(1).toDouble(), ' ', 3);
                        QString ingreso_pollo = QString().setNum(query.value(2).toDouble(), ' ', 3);
                        QString personal_pollo = QString().setNum(query.value(3).toDouble(), ' ', 3);
                        QString baja_pollo = QString().setNum(query.value(4).toDouble(), ' ', 3);
                        QString chicharron_pollo = QString().setNum(query.value(5).toDouble(), ' ', 3);
                        QString cortesia_pollo = QString().setNum(query.value(6).toDouble(), ' ', 3);
                        QString ingreso_otro_motivo = QString().setNum(query.value(7).toDouble(), ' ', 3);
                        QString salida = QString().setNum(query.value(8).toDouble(), ' ', 3);
                        QString ingreso_broaster = QString().setNum(query.value(9).toDouble(), ' ', 3);
                        str_query = "INSERT INTO modificables(fecha, dinero_inicial"
                                    ", venta_otros_conceptos, ingreso_pollo, personal_pollo"
                                    ", baja_pollo, chicharron_pollo, cortesia_pollo, ingreso_otro_motivo"
                                    ", salida, ingreso_broaster, estado_item_nombre)VALUES('"+ui->dateEdit_exportar->date().addDays(-1).toString("yyyy-MM-dd")+"'"
                                    ", '"+dinero_inicial+"'"+", '"+venta_otros_conceptos+"'"
                                    ", '"+ingreso_pollo+"'"+", '"+personal_pollo+"'"", '"+baja_pollo+"'"
                                    ", '"+chicharron_pollo+"'"+", '"+cortesia_pollo+"'"+", '"+ingreso_otro_motivo+"'"
                                    ", '"+salida+"'"+", '"+ingreso_broaster+"'"
                                    ", 'KardexAcumulativo')";
                        //qDebug()<<str_query;
                        if(query.exec(str_query)){

                        }else{
                            return;
                        }
                    }
                }
            }

        }else{
            return;
        }
    }
    {
        QString str_query = "SELECT c.fecha_emision, c.id FROM comprobante c WHERE c.estado_item_nombre = 'KardexAcumulativo'";
        str_query += " AND DATE(c.fecha_emision) = '"+ui->dateEdit_exportar->date().addDays(-1).toString("yyyy-MM-dd")+"'";

        QSqlQuery query;
        //qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){
                if(siGenerar){
                    str_query = "DELETE FROM comprobante WHERE id="+query.value(1).toString();
                    if(query.exec(str_query)){

                    }else{
                        return;
                    }
                }
            }else{

            }
            if(siGenerar){
                str_query = "SELECT producto_id, SUM(cantidad*-1), SUM(precio), SUM(icbper) FROM";
                str_query += " ((SELECT prod.nombre AS producto_nombre, c_h_prod.producto_id AS producto_id";
                str_query += ", SUM(IF(c.tipo_item_nombre = '"+QString(NCREDITO)+"', c_h_prod.cantidad, -c_h_prod.cantidad)) AS cantidad";
                str_query += ", SUM(IF(c.tipo_item_nombre = '"+QString(NCREDITO)+"', -c_h_prod.precio, c_h_prod.precio)) AS precio";
                str_query += ", SUM(IF(c.tipo_item_nombre = '"+QString(NCREDITO)+"', -c_h_prod.icbper, c_h_prod.icbper)) AS icbper";
                str_query += " FROM comprobante c";
                str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
                str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
                str_query += " WHERE DATE(c.fecha_emision) < '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";
                str_query += " AND c.estado_item_nombre = '"+QString(ACTIVO)+"'";
                str_query += " AND c.operacion_item_nombre = '"+QString(VENTA)+"'";
                str_query += " GROUP BY prod.nombre)";

                str_query += "UNION ALL";

                str_query += "(SELECT prod.nombre, c_h_prod.producto_id";
                str_query += ", SUM(IF(c.tipo_item_nombre = '"+QString(NCREDITO)+"', -c_h_prod.cantidad, c_h_prod.cantidad))";
                str_query += ", SUM(IF(c.tipo_item_nombre = '"+QString(NCREDITO)+"', c_h_prod.precio, -c_h_prod.precio))";
                str_query += ", SUM(IF(c.tipo_item_nombre = '"+QString(NCREDITO)+"', c_h_prod.icbper, -c_h_prod.icbper))";
                str_query += " FROM comprobante c";
                str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
                str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
                str_query += " WHERE DATE(c.fecha_emision) < '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";
                str_query += " AND c.estado_item_nombre = '"+QString(ACTIVO)+"'";
                str_query += " AND c.operacion_item_nombre = '"+QString(COMPRA)+"'";
                str_query += " GROUP BY prod.nombre)) AS t GROUP BY t.producto_nombre";

                //qDebug()<<str_query;
                if(query.exec(str_query)){
                    //qDebug()<<"exec";
                    if(query.next()){
                        //qDebug()<<"next";
                        str_query = "INSERT INTO comprobante(serie, numero, fecha_emision";
                        str_query += ", anulado, pago_item_nombre, estado_item_nombre, estado_sunat, estado_nube";
                        str_query += ", operacion_item_nombre, tipo_item_nombre, nombre, direccion, delivery";
                        str_query += ", delivery_estado_item_nombre, pago, vuelto)";
                        str_query += "VALUES(";
                        str_query += QString() + "'T001'";

                        str_query += QString() + ", (SELECT IFNULL((SELECT t.numero FROM comprobante t";
                        str_query += QString() + " WHERE t.operacion_item_nombre = 'Venta' AND t.tipo_item_nombre = 'KardexAcumulativo' ORDER BY numero DESC LIMIT 1), 0)+1 )";

                        str_query += ", '" + ui->dateEdit_exportar->dateTime().addDays(-1).toString("yyyy-MM-dd hh:mm:ss") + "'";
                        //str_query += ", '2018-07-23'";
                        str_query += QString() + ", '" + "1" + "'";
                        str_query += QString() + ", 'Efectivo'";
                        str_query += QString() + ", '" + "KardexAcumulativo" + "'";

                        str_query += QString() + ", '" + "Pendiente" + "'";
                        str_query += QString() + ", '" + "Pendiente" + "'";

                        str_query += QString() + ", 'Venta'";
                        str_query += QString() + ", 'Ticket'";
                        str_query += ", 'KARDEX "+ui->dateEdit_exportar->dateTime().addDays(-1).toString("yyyy-MM-dd hh:mm:ss")+"'";
                        str_query += ", ''";
                        str_query += ", '0.0'";
                        str_query += ", 'Inactivo'";
                        str_query += ", '0.0'";
                        str_query += ", '0.0'";
                        str_query += ")";

                        str_query += "&&END_QUERY&&";

                        str_query += "INSERT INTO comprobante_has_persona(persona_cod, comprobante_id)";
                        str_query += "VALUES(";
                        str_query += "'00000002'";
                        str_query += ", (SELECT MAX(t.id) FROM comprobante AS t)";
                        str_query += ")";
                        str_query += "&&END_QUERY&&";

                        query.seek(-1);
                        while(query.next()){
                            str_query += "INSERT INTO comprobante_has_producto(comprobante_id, producto_id";
                            str_query += ", cantidad, precio, icbper)";
                            str_query += "VALUES(";
                            str_query += "(SELECT MAX(t.id) FROM comprobante AS t)";
                            str_query += ", '" + query.value(0).toString() + "'";
                            str_query += ", '" + QString().setNum(query.value(1).toDouble(), ' ', 3) + "'";
                            str_query += ", '" + QString().setNum(query.value(2).toDouble(), ' ', 2) + "'";
                            str_query += ", '" + QString().setNum(query.value(3).toDouble(), ' ', 2) + "'";
                            str_query += ")";
                            str_query += "&&END_QUERY&&";
                        }
                        str_query = SYSTEM->multiple_query(str_query);
                        //qDebug()<<str_query;
                        SYSTEM->start_transaction();
                        if(query.exec(str_query)){
                            SYSTEM->commit();
                        }else{
                            SYSTEM->rollback();
                            return;
                        }
                    }
                }
            }
        }else{
            return;
        }
    }
    
    QSqlQuery query;
    QString str_query;
    QXlsx::Document xlsx;
    int i=1;
    QXlsx::Format format3;

    //xlsx.renameSheet("Sheet1", "Pollo a la Brasa");

    xlsx.addSheet("Pollo a la Brasa");

    i = 1;
    double total_pollo_brasa = 0.0, real_brasa = 0.0;
    // POLLO A LA BRASA
    {
        str_query = "(SELECT dinero_inicial, venta_otros_conceptos";
        str_query += ", ingreso_pollo, personal_pollo, baja_pollo";
        str_query += ", chicharron_pollo, cortesia_pollo";
        str_query += ", ingreso_otro_motivo, salida, ingreso_broaster, COUNT(*), '', '', '', '' FROM modificables";
        str_query += " WHERE DATE(fecha) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";

        str_query += ")UNION ALL(";

        str_query += "SELECT dinero_inicial, venta_otros_conceptos";
        str_query += ", ingreso_pollo, personal_pollo, baja_pollo";
        str_query += ", chicharron_pollo, cortesia_pollo";
        str_query += ", ingreso_otro_motivo, salida, ingreso_broaster, COUNT(*), '', '', '', '' FROM modificables";
        str_query += " WHERE estado_item_nombre = 'KardexAcumulativo'";
        str_query += " AND DATE(fecha) = '"+ui->dateEdit_exportar->date().addDays(-1).toString("yyyy-MM-dd")+"'";

        str_query += ")UNION ALL(";

        str_query += "SELECT COUNT(*), SUM(c.delivery), '', '', '', '', '', '', '', '', '', '', '', '', '' FROM comprobante ct";
        str_query += " JOIN (SELECT * FROM comprobante c WHERE DATE(c.fecha_emision) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'"+") AS c ON ct.id = c.id";
        str_query += " WHERE (c.delivery_estado_item_nombre='Activo' OR c.delivery_estado_item_nombre='Pagado')";
        //str_query += " AND DATE(fecha_emision) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";

        str_query += ")UNION ALL(";

        str_query += "SELECT prod.nombre, SUM(prod.medida*c_h_prod.cantidad)";
        str_query += ", SUM(c_h_prod.cantidad)";
        str_query += ", prod.precio";
        str_query += ", SUM(c_h_prod.precio), DATE(c.fecha_emision), c.operacion_item_nombre";
        str_query += ", c.tipo_item_nombre, fam.id, prod.id, fam.nombre, c.nombre, c.pago_item_nombre";
        str_query += ", SUM(c_h_prod.icbper), prod.estado_item_nombre";
        str_query += " FROM";
        str_query += " (SELECT * FROM comprobante c WHERE DATE(c.fecha_emision) = '"+ui->dateEdit_exportar->date().addDays(-1).toString("yyyy-MM-dd")+"'";
        str_query += " AND c.estado_item_nombre = 'KardexAcumulativo') AS c";
        str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
        str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
        str_query += " JOIN familia fam ON fam.id = prod.familia_id";
        str_query += " GROUP BY fam.id, prod.id, c.operacion_item_nombre, DATE(c.fecha_emision)"
                     ", c.nombre, c.tipo_item_nombre, c.pago_item_nombre";

        str_query += ")UNION ALL(";

        str_query += "SELECT prod.nombre, SUM(prod.medida*c_h_prod.cantidad)";
        str_query += ", SUM(c_h_prod.cantidad)";
        str_query += ", prod.precio";
        str_query += ", SUM(c_h_prod.precio), DATE(c.fecha_emision), c.operacion_item_nombre";
        str_query += ", c.tipo_item_nombre, fam.id, prod.id, fam.nombre, c.nombre, c.pago_item_nombre";
        str_query += ", SUM(c_h_prod.icbper), prod.estado_item_nombre";
        str_query += " FROM";
        str_query += " (SELECT * FROM comprobante c WHERE DATE(c.fecha_emision) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";
        str_query += " AND c.estado_item_nombre = '" + QString(ACTIVO) + "'" + ") AS c";
        str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
        str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
        str_query += " JOIN familia fam ON fam.id = prod.familia_id";
        str_query += " GROUP BY fam.id, prod.id, c.operacion_item_nombre, DATE(c.fecha_emision)"
                     ", c.nombre, c.tipo_item_nombre, c.pago_item_nombre";

        str_query += ")";

        //qDebug()<<str_query;

        if(query.exec(str_query)){
            xlsx.setColumnWidth(1, 40);
            xlsx.setColumnWidth(2, 20);
            xlsx.setColumnWidth(3, 20);
            xlsx.setColumnWidth(4, 20);
            xlsx.setColumnWidth(5, 20);

            // /////////////////////////////

            QXlsx::Format format1;
            format1.setPatternBackgroundColor(QColor(255, 255, 0));
            format1.setFontColor(QColor(Qt::black));
            format1.setFontSize(12);
            format1.setFontBold(true);
            format1.setFontUnderline(QXlsx::Format::FontUnderlineSingle);
            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

            xlsx.mergeCells("A"+QString().setNum(i)+":E"+QString().setNum(i));

            xlsx.write("A" + QString().setNum(i), "Pollo a la Brasa", format1);
            xlsx.write("B" + QString().setNum(i), "", format1);
            xlsx.write("C" + QString().setNum(i), "", format1);
            xlsx.write("D" + QString().setNum(i), "", format1);
            xlsx.write("E" + QString().setNum(i), "", format1);

            //  ///////////////////////////////////////////////////////////
            format1.setFontUnderline(QXlsx::Format::FontUnderlineNone);
            format1.setFontBold(false);
            i++;

            xlsx.write("A" + QString().setNum(i), "Nombre", format1);
            xlsx.write("B" + QString().setNum(i), "Real", format1);
            xlsx.write("C" + QString().setNum(i), "Cantidad", format1);
            xlsx.write("D" + QString().setNum(i), "P. Unit", format1);
            xlsx.write("E" + QString().setNum(i), "P. Total", format1);

            i++;

            format1.setPatternBackgroundColor(QColor(200, 255, 150));

            double real_total = 0.0, cantidad_total = 0.0, total = 0.0;
            QString producto_nombre;
            QMap<QString, QVector<double>> valores;
            query.seek(2);
            while(query.next()){
                QString real, cantidad, p_unit, p_total;
                producto_nombre = query.value(0).toString();
                real = QString().setNum(query.value(1).toDouble(), ' ', 3);
                cantidad = QString().setNum(query.value(2).toDouble(), ' ', 3);
                p_unit = QString().setNum(query.value(3).toDouble(), ' ', 2);
                p_total = QString().setNum(query.value(4).toDouble(), ' ', 2);
                QDate fecha_emision = query.value(5).toDate();
                QString operacion = query.value(6).toString();
                QString tipo = query.value(7).toString();
                int familia_id = query.value(8).toInt();                
                //producto_id = query_hoy.value(9).toInt();

                if(familia_id != 6) continue;
                if(fecha_emision != ui->dateEdit_exportar->date()) continue;
                if(operacion.compare(VENTA) != 0) continue;

                if(valores[producto_nombre].size() != 4){
                    valores[producto_nombre] = QVector<double>(4);
                    //temp_producto_nombre = producto_nombre;
                }

                if(tipo.compare(NCREDITO) == 0){
                    //valores[nombre] = QVector<double>();
                    valores[producto_nombre][0] -= real.toDouble();
                    valores[producto_nombre][1] -= cantidad.toDouble();
                    valores[producto_nombre][2] = p_unit.toDouble();
                    valores[producto_nombre][3] -= p_total.toDouble();
                }else{
                    valores[producto_nombre][0] += real.toDouble();
                    valores[producto_nombre][1] += cantidad.toDouble();
                    valores[producto_nombre][2] = p_unit.toDouble();
                    valores[producto_nombre][3] += p_total.toDouble();
                }
            }
            QMapIterator<QString, QVector<double>> it(valores);

            while (it.hasNext()) {
                it.next();
                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

                xlsx.write("A" + QString().setNum(i), it.key(), format1);

                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

                xlsx.write("B" + QString().setNum(i), it.value().at(0), format1);

                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);

                xlsx.write("C" + QString().setNum(i), it.value()[1], format1);

                xlsx.write("D" + QString().setNum(i), it.value()[2], format1);

                xlsx.write("E" + QString().setNum(i)
                           , QString().setNum(it.value()[3], ' ', 2), format1);

                real_total += it.value().at(0);
                cantidad_total += it.value()[1];
                total += it.value()[3];

                i++;
                //qDebug() << it.key() << ": " << it.value() ;
            }
            real_brasa = real_total;
            total_pollo_brasa = total;
            format1.setPatternBackgroundColor(QColor(255, 0, 0));
            format1.setFontColor(QColor(Qt::white));

            xlsx.write("B" + QString().setNum(i), real_total, format1);

            format1.setPatternBackgroundColor(QColor(200, 255, 150));
            format1.setFontColor(QColor(Qt::black));

            xlsx.write("E" + QString().setNum(i), total, format1);
        }else{
            return;
        }
    }

    xlsx.addSheet("Pollo Broaster");

    i = 1;
    double total_pollo_broaster = 0.0, real_broaster = 0.0, queda_manana_broaster = 0.0;
    double total_ingresos = 0.0, total_egresos = 0.0, total_visa = 0.0, total_icbper = 0.0, total_pollo_atg = 0.0;
    double real_brasa_ayer = 0.0, real_broaster_ayer = 0.0;
    double dinero_inicial_ayer = 0.0, venta_otros_conceptos_ayer = 0.0
            , ingreso_pollo_ayer = 0.0, personal_pollo_ayer = 0.0, baja_pollo_ayer = 0.0
            , chicharron_pollo_ayer = 0.0, cortesia_pollo_ayer = 0.0
            , ingreso_otro_motivo_ayer = 0.0, salida_ayer = 0.0
            , ingreso_broaster_ayer = 0.0;
    double dinero_inicial = 0.0, venta_otros_conceptos = 0.0
            , ingreso_pollo = 0.0, personal_pollo = 0.0, baja_pollo = 0.0
            , chicharron_pollo = 0.0, cortesia_pollo = 0.0
            , ingreso_otro_motivo = 0.0, salida = 0.0
            , ingreso_broaster = 0.0;
    // POLLO BROASTER
    {
        double venta_ayer = 0.0;
        //qDebug()<<str_query;
        query.seek(-1);
        if(1){
            query.next();
            dinero_inicial = query.value(0).toDouble();
            venta_otros_conceptos = query.value(1).toDouble();
            ingreso_pollo = query.value(2).toDouble();
            personal_pollo = query.value(3).toDouble();
            baja_pollo = query.value(4).toDouble();
            chicharron_pollo = query.value(5).toDouble();
            cortesia_pollo = query.value(6).toDouble();
            ingreso_otro_motivo = query.value(7).toDouble();
            salida = query.value(8).toDouble();
            ingreso_broaster = query.value(9).toDouble();

            query.next();

            dinero_inicial_ayer = query.value(0).toDouble();
            venta_otros_conceptos_ayer = query.value(1).toDouble();
            ingreso_pollo_ayer = query.value(2).toDouble();
            personal_pollo_ayer = query.value(3).toDouble();
            baja_pollo_ayer = query.value(4).toDouble();
            chicharron_pollo_ayer = query.value(5).toDouble();
            cortesia_pollo_ayer = query.value(6).toDouble();
            ingreso_otro_motivo_ayer = query.value(7).toDouble();
            salida_ayer = query.value(8).toDouble();
            ingreso_broaster_ayer = query.value(9).toDouble();

            query.seek(2);
            while(query.next()){
                QString real, cantidad, p_unit, p_total;
                real = QString().setNum(query.value(1).toDouble(), ' ', 3);
                cantidad = QString().setNum(query.value(2).toDouble(), ' ', 3);
                p_unit = QString().setNum(query.value(3).toDouble(), ' ', 2);
                p_total = QString().setNum(query.value(4).toDouble(), ' ', 2);
                QDate fecha_emision = query.value(5).toDate();
                QString operacion = query.value(6).toString();
                QString tipo = query.value(7).toString();
                int familia_id = query.value(8).toInt();
                //producto_id = query_hoy.value(9).toInt();

                if(familia_id != 5) continue;
                if(fecha_emision >= ui->dateEdit_exportar->date()) continue;
                if(operacion.compare(VENTA) != 0) continue;

                if(tipo.compare(NCREDITO) == 0){
                    //valores[nombre] = QVector<double>();
                    venta_ayer -= real.toDouble();
                }else{
                    venta_ayer += real.toDouble();
                }
            }

            /*
            while(query_ayer.next()){
                int familia_id = query_ayer.value(1).toInt();
                if(familia_id == 5){
                    venta_ayer = query_ayer.value(0).toDouble();
                    break;
                }
            }*/


            xlsx.setColumnWidth(1, 40);
            xlsx.setColumnWidth(2, 20);
            xlsx.setColumnWidth(3, 20);
            xlsx.setColumnWidth(4, 20);
            xlsx.setColumnWidth(5, 20);

            // /////////////////////////////

            QXlsx::Format format1;
            format1.setPatternBackgroundColor(QColor(255, 255, 0));
            format1.setFontColor(QColor(Qt::black));
            format1.setFontSize(12);
            format1.setFontBold(true);
            format1.setFontUnderline(QXlsx::Format::FontUnderlineSingle);
            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

            xlsx.mergeCells("A"+QString().setNum(i)+":E"+QString().setNum(i));

            xlsx.write("A" + QString().setNum(i), "Pollo Broaster", format1);
            xlsx.write("B" + QString().setNum(i), "", format1);
            xlsx.write("C" + QString().setNum(i), "", format1);
            xlsx.write("D" + QString().setNum(i), "", format1);
            xlsx.write("E" + QString().setNum(i), "", format1);

            //  ///////////////////////////////////////////////////////////
            format1.setFontUnderline(QXlsx::Format::FontUnderlineNone);
            format1.setFontBold(false);
            i++;

            xlsx.write("A" + QString().setNum(i), "Nombre", format1);
            xlsx.write("B" + QString().setNum(i), "Real", format1);
            xlsx.write("C" + QString().setNum(i), "Cantidad", format1);
            xlsx.write("D" + QString().setNum(i), "P. Unit", format1);
            xlsx.write("E" + QString().setNum(i), "P. Total", format1);

            i++;

            format1.setPatternBackgroundColor(QColor(200, 255, 150));

            double real_total = 0.0, cantidad_total = 0.0, total = 0.0;
            QString producto_nombre;
            QMap<QString, QVector<double>> valores;
            query.seek(2);
            while(query.next()){
                QString real, cantidad, p_unit, p_total;
                producto_nombre = query.value(0).toString();                
                real = QString().setNum(query.value(1).toDouble(), ' ', 3);
                cantidad = QString().setNum(query.value(2).toDouble(), ' ', 3);
                p_unit = QString().setNum(query.value(3).toDouble(), ' ', 2);
                p_total = QString().setNum(query.value(4).toDouble(), ' ', 2);
                QDate fecha_emision = query.value(5).toDate();
                QString operacion = query.value(6).toString();
                QString tipo = query.value(7).toString();
                int familia_id = query.value(8).toInt();
                //producto_id = query_hoy.value(9).toInt();

                if(familia_id != 5) continue;
                if(fecha_emision != ui->dateEdit_exportar->date()) continue;
                if(operacion.compare(VENTA) != 0) continue;

                if(valores[producto_nombre].size() != 4){
                    valores[producto_nombre] = QVector<double>(4);
                    //temp_producto_nombre = producto_nombre;
                }

                if(tipo.compare(NCREDITO) == 0){
                    //valores[nombre] = QVector<double>();
                    valores[producto_nombre][0] -= real.toDouble();
                    valores[producto_nombre][1] -= cantidad.toDouble();
                    valores[producto_nombre][2] = p_unit.toDouble();
                    valores[producto_nombre][3] -= p_total.toDouble();
                }else{
                    valores[producto_nombre][0] += real.toDouble();
                    valores[producto_nombre][1] += cantidad.toDouble();
                    valores[producto_nombre][2] = p_unit.toDouble();
                    valores[producto_nombre][3] += p_total.toDouble();
                }
            }
            QMapIterator<QString, QVector<double>> it(valores);

            while (it.hasNext()) {
                it.next();
                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

                xlsx.write("A" + QString().setNum(i), it.key(), format1);

                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

                xlsx.write("B" + QString().setNum(i), it.value().at(0), format1);

                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);

                xlsx.write("C" + QString().setNum(i), it.value()[1], format1);

                xlsx.write("D" + QString().setNum(i), it.value()[2], format1);

                xlsx.write("E" + QString().setNum(i)
                           , QString().setNum(it.value()[3], ' ', 2), format1);

                real_total += it.value().at(0);
                cantidad_total += it.value()[1];
                total += it.value()[3];

                i++;
                //qDebug() << it.key() << ": " << it.value() ;
            }
            real_broaster = real_total;
            total_pollo_broaster = total;
            format1.setPatternBackgroundColor(QColor(255, 0, 0));
            format1.setFontColor(QColor(Qt::white));

            xlsx.write("B" + QString().setNum(i), real_total, format1);

            format1.setPatternBackgroundColor(QColor(200, 255, 150));
            format1.setFontColor(QColor(Qt::black));

            xlsx.write("E" + QString().setNum(i), total, format1);

            format1.setPatternBackgroundColor(QColor(255, 0, 0));
            format1.setFontColor(QColor(Qt::white));

            i+=2;
            xlsx.write("A" + QString().setNum(i), "Queda (Ayer)", format1);
            xlsx.write("A" + QString().setNum(i+1), "Ingreso", format1);
            xlsx.write("A" + QString().setNum(i+2), "Venta", format1);
            xlsx.write("A" + QString().setNum(i+3), "Queda (Mañana)", format1);

            xlsx.write("B" + QString().setNum(i), QString().setNum(ingreso_broaster_ayer-venta_ayer, ' ', 3), format1);
            xlsx.write("B" + QString().setNum(i+1), QString().setNum(ingreso_broaster, ' ', 3), format1);
            xlsx.write("B" + QString().setNum(i+2), QString().setNum(real_total, ' ', 3), format1);
            queda_manana_broaster = ingreso_broaster_ayer
                    -venta_ayer+ingreso_broaster-real_total;
            xlsx.write("B" + QString().setNum(i+3), QString().setNum(queda_manana_broaster, ' ', 3), format1);
        }else{
            return;
        }
    }

    i = 1;
    double total_gaseosas = 0.0, total_jarraChicha = 0.0, total_vasoChicha = 0.0;
    // BEBIDAS
    {
        //qDebug()<<str_query;
        if(1){
            double total_costo = 0.0, total = 0.0;
            QXlsx::Format format1;
            QString temp_categoria;
            i=1;

            QString producto_nombre;
            QHash<QString, QHash<QString, QVector<double> > > valores;
            query.seek(2);

            while(query.next()){
                QString real, cantidad, p_unit, p_total;
                producto_nombre = query.value(0).toString();
                real = QString().setNum(query.value(1).toDouble(), ' ', 3);
                cantidad = QString().setNum(query.value(2).toDouble(), ' ', 3);
                p_unit = QString().setNum(query.value(3).toDouble(), ' ', 2);
                p_total = QString().setNum(query.value(4).toDouble(), ' ', 2);
                QDate fecha_emision = query.value(5).toDate();
                QString operacion = query.value(6).toString();
                QString tipo = query.value(7).toString();
                int familia_id = query.value(8).toInt();
                QString familia_nombre = query.value(10).toString();
                QString producto_estado = query.value(14).toString();
                //producto_id = query_hoy.value(9).toInt();

                if(operacion.compare(COMPRA) != 0 && operacion.compare(VENTA) != 0){

                    continue;
                }
                if(familia_nombre.compare("Pollo a la Brasa") == 0 || familia_nombre.compare("Pollo Broaster") == 0){
                    //qDebug()<<familia_nombre;
                    continue;
                }
                if(producto_estado.compare(ACTIVO) != 0)continue;

                //if(fecha_emision != ui->dateEdit_exportar->date()) continue;
                //if(operacion.compare(VENTA) != 0) continue;

                if(valores[familia_nombre][producto_nombre].size() != 12){
                    valores[familia_nombre][producto_nombre] = QVector<double>(12);
                    //temp_producto_nombre = producto_nombre;
                }

                if(operacion.compare(COMPRA) == 0){
                    if(fecha_emision < ui->dateEdit_exportar->date()){
                        valores[familia_nombre][producto_nombre][0] += real.toDouble();
                        valores[familia_nombre][producto_nombre][1] += cantidad.toDouble();
                        valores[familia_nombre][producto_nombre][2] = p_unit.toDouble();
                        valores[familia_nombre][producto_nombre][3] -= p_total.toDouble();
                    }
                    if(fecha_emision == ui->dateEdit_exportar->date()){
                        valores[familia_nombre][producto_nombre][4] += real.toDouble();
                        valores[familia_nombre][producto_nombre][5] += cantidad.toDouble();
                        valores[familia_nombre][producto_nombre][6] = p_unit.toDouble();
                        valores[familia_nombre][producto_nombre][7] -= p_total.toDouble();
                    }

                }
                if(operacion.compare(VENTA) == 0){
                    if(tipo.compare(NCREDITO) == 0){
                        //valores[nombre] = QVector<double>();
                        if(fecha_emision < ui->dateEdit_exportar->date()){
                            valores[familia_nombre][producto_nombre][0] += real.toDouble();
                            valores[familia_nombre][producto_nombre][1] += cantidad.toDouble();
                            valores[familia_nombre][producto_nombre][2] = p_unit.toDouble();
                            valores[familia_nombre][producto_nombre][3] -= p_total.toDouble();
                        }
                        if(fecha_emision == ui->dateEdit_exportar->date()){
                            valores[familia_nombre][producto_nombre][4] += real.toDouble();
                            valores[familia_nombre][producto_nombre][5] += cantidad.toDouble();
                            valores[familia_nombre][producto_nombre][6] = p_unit.toDouble();
                            valores[familia_nombre][producto_nombre][7] -= p_total.toDouble();
                        }

                    }else{
                        if(fecha_emision < ui->dateEdit_exportar->date()){
                            valores[familia_nombre][producto_nombre][0] -= real.toDouble();
                            valores[familia_nombre][producto_nombre][1] -= cantidad.toDouble();
                            valores[familia_nombre][producto_nombre][2] = p_unit.toDouble();
                            valores[familia_nombre][producto_nombre][3] += p_total.toDouble();
                        }
                        if(fecha_emision == ui->dateEdit_exportar->date()){
                            valores[familia_nombre][producto_nombre][8] += real.toDouble();
                            valores[familia_nombre][producto_nombre][9] += cantidad.toDouble();
                            valores[familia_nombre][producto_nombre][10] = p_unit.toDouble();
                            valores[familia_nombre][producto_nombre][11] += p_total.toDouble();
                        }
                    }
                }
            }
            //QList<QPair<QString, QList<QPair<QString, QVector<double> > > > > elements;
            QHashIterator<QString, QHash<QString, QVector<double> > > it(valores);

            while(it.hasNext()){
                it.next();
                QString categoria = it.key();
                //qDebug()<<i;
                if(temp_categoria.compare(categoria) != 0){
                    total_costo = 0.0;
                    total= 0.0;
                    i=1;
                    temp_categoria = categoria;
                    xlsx.addSheet(categoria);

                    xlsx.setColumnWidth(1, 40);
                    xlsx.setColumnWidth(2, 20);
                    xlsx.setColumnWidth(3, 20);
                    xlsx.setColumnWidth(4, 20);
                    xlsx.setColumnWidth(5, 20);
                    xlsx.setColumnWidth(6, 20);
                    xlsx.setColumnWidth(7, 20);
                    xlsx.setColumnWidth(8, 20);
                    xlsx.setColumnWidth(9, 20);

                    format1.setPatternBackgroundColor(QColor(255, 255, 0));
                    format1.setFontColor(QColor(Qt::black));
                    format1.setFontSize(12);
                    format1.setFontBold(true);
                    format1.setFontUnderline(QXlsx::Format::FontUnderlineSingle);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

                    xlsx.mergeCells("A"+QString().setNum(i)+":I"+QString().setNum(i));

                    xlsx.write("A" + QString().setNum(i), categoria, format1);
                    xlsx.write("B" + QString().setNum(i), "", format1);
                    xlsx.write("C" + QString().setNum(i), "", format1);
                    xlsx.write("D" + QString().setNum(i), "", format1);
                    xlsx.write("E" + QString().setNum(i), "", format1);
                    xlsx.write("F" + QString().setNum(i), "", format1);
                    xlsx.write("G" + QString().setNum(i), "", format1);
                    xlsx.write("H" + QString().setNum(i), "", format1);
                    xlsx.write("I" + QString().setNum(i), "", format1);

                    //  ///////////////////////////////////////////////////////////

                    i++;

                    format1.setPatternBackgroundColor(QColor(255, 255, 0));
                    format1.setFontColor(QColor(Qt::black));
                    format1.setFontSize(12);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    xlsx.write("A" + QString().setNum(i), "Nombre", format1);

                    format1.setPatternBackgroundColor(QColor(255, 0, 0));
                    format1.setFontColor(QColor(Qt::white));

                    xlsx.write("B" + QString().setNum(i), "Queda(Ayer)", format1);
                    xlsx.write("C" + QString().setNum(i), "Ingreso", format1);
                    xlsx.write("D" + QString().setNum(i), "Venta", format1);
                    xlsx.write("E" + QString().setNum(i), "Queda(Mañana)", format1);

                    format1.setPatternBackgroundColor(QColor(255, 255, 0));
                    format1.setFontColor(QColor(Qt::black));

                    xlsx.write("F" + QString().setNum(i), "Costo Unit.", format1);
                    xlsx.write("G" + QString().setNum(i), "Costo", format1);
                    xlsx.write("H" + QString().setNum(i), "P. Unit.", format1);
                    xlsx.write("I" + QString().setNum(i), "P. Total", format1);

                    format1.setPatternBackgroundColor(QColor(255, 255, 255));

                    i++;

                    format1.setFontUnderline(QXlsx::Format::FontUnderlineNone);
                    format1.setFontBold(false);

                    format1.setPatternBackgroundColor(QColor(200, 255, 150));
                    format1.setFontColor(QColor(Qt::black));

                    //qDebug()<<categoria;

                }

                QString nombre, saldo_ayer, hoy_ent, hoy_sal, costo_unit, costo, p_unit, p_total;
                QHashIterator<QString, QVector<double> > it_familia(it.value());
                while(it_familia.hasNext()){
                    it_familia.next();

                    nombre = it_familia.key();
                    saldo_ayer = QString().setNum(it_familia.value()[1], ' ', 6);
                    hoy_ent = QString().setNum(it_familia.value()[5], ' ', 6);
                    hoy_sal = QString().setNum(it_familia.value()[9], ' ', 6);
                    costo = "0.0";
                    if(hoy_ent.toDouble() == 0.0){
                        costo_unit = QString().setNum(0.0, ' ', 3);
                    }else{
                        costo_unit = QString().setNum(costo.toDouble()/hoy_ent.toDouble(), ' ', 3);
                    }
                    p_total = QString().setNum(it_familia.value()[11]+it_familia.value()[7], ' ', 2);
                    if(hoy_sal.toDouble() == 0.0){
                        p_unit = QString().setNum(0.0, ' ', 2);
                    }else{
                        //p_unit = QString().setNum(p_unittotal.toDouble()/hoy_sal.toDouble(), ' ', 2);
                        p_unit = QString().setNum(QString().setNum(it_familia.value()[2], ' ', 6).toDouble(), ' ', 2);
                    }

                    total_costo += costo.toDouble();
                    total+= p_total.toDouble();

                    if(categoria.compare("Bebidas") == 0){
                        if(nombre.compare("Jarra de Chicha", Qt::CaseInsensitive) == 0){
                            total_jarraChicha += p_total.toDouble();
                        }
                        if(nombre.compare("Vaso de Chicha", Qt::CaseInsensitive) == 0){
                            total_vasoChicha += p_total.toDouble();
                        }
                        total_gaseosas += p_total.toDouble();
                    }

                    format1.setPatternBackgroundColor(QColor(200, 255, 150));
                    format1.setFontColor(QColor(Qt::black));
                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
                    xlsx.write("A" + QString().setNum(i), nombre, format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    format3.setBorderStyle(QXlsx::Format::BorderThin);

                    format1.setPatternBackgroundColor(QColor(255, 0, 0));
                    format1.setFontColor(QColor(Qt::white));


                    if(categoria.compare("Guarnicion") == 0){
                        //xlsx.write("B" + QString().setNum(i), QString().setNum(0.0, ' ', 3), format1);
                        //xlsx.write("C" + QString().setNum(i), QString().setNum(0.0, ' ', 3), format1);
                        xlsx.write("D" + QString().setNum(i), QString().setNum(hoy_sal.toDouble(), ' ', 3), format1);
                        //xlsx.write("E" + QString().setNum(i)
                        //           , QString().setNum(0.0, ' ', 3), format1);
                    }else{
                        if(categoria.compare("Bebidas") == 0){
                            if(nombre.compare("Jarra de Chicha") == 0 || nombre.compare("Vaso de Chicha") == 0){
                                xlsx.write("B" + QString().setNum(i), QString().setNum(0.0, ' ', 3), format1);
                                xlsx.write("C" + QString().setNum(i), QString().setNum(0.0, ' ', 3), format1);
                                xlsx.write("D" + QString().setNum(i), QString().setNum(hoy_sal.toDouble(), ' ', 3), format1);
                                xlsx.write("E" + QString().setNum(i), QString().setNum(0.0, ' ', 3), format1);
                            }else{
                                xlsx.write("B" + QString().setNum(i), QString().setNum(saldo_ayer.toDouble(), ' ', 3), format1);
                                xlsx.write("C" + QString().setNum(i), QString().setNum(hoy_ent.toDouble(), ' ', 3), format1);
                                xlsx.write("D" + QString().setNum(i), QString().setNum(hoy_sal.toDouble(), ' ', 3), format1);
                                xlsx.write("E" + QString().setNum(i)
                                           , QString().setNum(saldo_ayer.toDouble()+(hoy_ent.toDouble()-hoy_sal.toDouble()), ' ', 3), format1);
                            }

                        }else{
                            if(categoria.compare("Criollo") == 0){
                                if(nombre.compare("Milanesa de Pollo") == 0 || nombre.compare("Mollejita Frita") == 0
                                        || nombre.compare("Chicharron de Pollo") == 0){
                                    xlsx.write("B" + QString().setNum(i), QString().setNum(0.0, ' ', 3), format1);
                                    xlsx.write("C" + QString().setNum(i), QString().setNum(0.0, ' ', 3), format1);
                                    xlsx.write("D" + QString().setNum(i), QString().setNum(hoy_sal.toDouble(), ' ', 3), format1);
                                    xlsx.write("E" + QString().setNum(i), QString().setNum(0.0, ' ', 3), format1);
                                }else{
                                    xlsx.write("B" + QString().setNum(i), QString().setNum(saldo_ayer.toDouble(), ' ', 3), format1);
                                    xlsx.write("C" + QString().setNum(i), QString().setNum(hoy_ent.toDouble(), ' ', 3), format1);
                                    xlsx.write("D" + QString().setNum(i), QString().setNum(hoy_sal.toDouble(), ' ', 3), format1);
                                    xlsx.write("E" + QString().setNum(i)
                                               , QString().setNum(saldo_ayer.toDouble()+(hoy_ent.toDouble()-hoy_sal.toDouble()), ' ', 3), format1);
                                }
                            }else{
                                if(categoria.compare("Parrilladas") == 0){
                                    if(nombre.compare("Brocheta de Pollo") == 0 || nombre.compare("Pechuga a la Parrilla") == 0
                                            ){
                                        xlsx.write("B" + QString().setNum(i), QString().setNum(0.0, ' ', 3), format1);
                                        xlsx.write("C" + QString().setNum(i), QString().setNum(0.0, ' ', 3), format1);
                                        xlsx.write("D" + QString().setNum(i), QString().setNum(hoy_sal.toDouble(), ' ', 3), format1);
                                        xlsx.write("E" + QString().setNum(i), QString().setNum(0.0, ' ', 3), format1);
                                    }else{
                                        xlsx.write("B" + QString().setNum(i), QString().setNum(saldo_ayer.toDouble(), ' ', 3), format1);
                                        xlsx.write("C" + QString().setNum(i), QString().setNum(hoy_ent.toDouble(), ' ', 3), format1);
                                        xlsx.write("D" + QString().setNum(i), QString().setNum(hoy_sal.toDouble(), ' ', 3), format1);
                                        xlsx.write("E" + QString().setNum(i)
                                                   , QString().setNum(saldo_ayer.toDouble()+(hoy_ent.toDouble()-hoy_sal.toDouble()), ' ', 3), format1);
                                    }
                                }else{
                                    xlsx.write("B" + QString().setNum(i), QString().setNum(saldo_ayer.toDouble(), ' ', 3), format1);
                                    xlsx.write("C" + QString().setNum(i), QString().setNum(hoy_ent.toDouble(), ' ', 3), format1);
                                    xlsx.write("D" + QString().setNum(i), QString().setNum(hoy_sal.toDouble(), ' ', 3), format1);
                                    xlsx.write("E" + QString().setNum(i)
                                               , QString().setNum(saldo_ayer.toDouble()+(hoy_ent.toDouble()-hoy_sal.toDouble()), ' ', 3), format1);

                                }

                            }
                        }
                    }
                    format1.setPatternBackgroundColor(QColor(200, 255, 150));
                    format1.setFontColor(QColor(Qt::black));

                    xlsx.write("F" + QString().setNum(i), QString().setNum(costo_unit.toDouble(), ' ', 2), format1);
                    xlsx.write("G" + QString().setNum(i), QString().setNum(costo.toDouble(), ' ', 2), format1);
                    xlsx.write("H" + QString().setNum(i), QString().setNum(p_unit.toDouble(), ' ', 2), format1);
                    xlsx.write("I" + QString().setNum(i), QString().setNum(p_total.toDouble(), ' ', 2), format1);

                    i++;
                }
                format1.setPatternBackgroundColor(QColor(200, 255, 150));
                format1.setFontColor(QColor(Qt::black));

                xlsx.write("G" + QString().setNum(i), total_costo, format1);

                format1.setPatternBackgroundColor(QColor(200, 255, 150));
                format1.setFontColor(QColor(Qt::black));

                xlsx.write("I" + QString().setNum(i), total, format1);
            }


            // CHANGE ORDER BEBIDAS
            xlsx.selectSheet("Bebidas");
            QVector<QVector<QString> > rows;
            int i=0;
            while(xlsx.read(i+3, 1).toString().compare("") != 0){
                rows.push_back(QVector<QString>());
                for(int j=1; j<11; ++j){
                    rows[i].push_back(xlsx.read(i+3, j).toString());
                }
                ++i;
                qDebug()<<"rows: "<<rows;
            }
            QList<QString> myOrderedList = QList<QString>()
                             << "Personal"
                             << "Personal Escocesa"
                             << "Litro Escocesa"
                             << "Litro Inca/Coca"                             
                             << "1/2 Escocesa"
                             << "1 1/2 Litro Escocesa"
                             << "2 Litros Inca/Coca"
                             << "2 Litros Escocesa"
                             << "Agua"
                             << "Litro Oro"
                             << "1/2 Litro Oro"
                             << "Personal KR"
                             //<< "FRUGO"
                             << "Jarra de Chicha"
                             << "Vaso de Chicha";

            qDebug()<<"rows length: "<<rows.length();
            qDebug()<<"my length: "<<myOrderedList.length();
            for(int i=0; i < myOrderedList.length(); ++i){
                for(int ii=0; ii < rows.length(); ++ii){
                    if(rows[ii][0].compare(myOrderedList[i], Qt::CaseInsensitive) == 0){
                        //qDebug()<<"move ii: "<<ii<<" to i: "<<i;
                        if(i < rows.length())
                            rows.move(ii, i);
                        //qDebug()<<"success";
                    }
                }
            }
            qDebug()<<rows;
            i=0;
            while(i < rows.length()){
                format1.setPatternBackgroundColor(QColor(200, 255, 150));
                format1.setFontColor(QColor(Qt::black));
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
                xlsx.write('A' + QString().setNum(i+3), rows[i][0], format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                format3.setBorderStyle(QXlsx::Format::BorderThin);

                format1.setPatternBackgroundColor(QColor(255, 0, 0));
                format1.setFontColor(QColor(Qt::white));

                xlsx.write("B" + QString().setNum(i+3), QString().setNum(rows[i][1].toDouble(), ' ', 3), format1);
                xlsx.write("C" + QString().setNum(i+3), QString().setNum(rows[i][2].toDouble(), ' ', 3), format1);
                xlsx.write("D" + QString().setNum(i+3), QString().setNum(rows[i][3].toDouble(), ' ', 3), format1);
                xlsx.write("E" + QString().setNum(i+3), QString().setNum(rows[i][4].toDouble(), ' ', 3), format1);

                format1.setPatternBackgroundColor(QColor(200, 255, 150));
                format1.setFontColor(QColor(Qt::black));

                xlsx.write("F" + QString().setNum(i+3), QString().setNum(rows[i][5].toDouble(), ' ', 2), format1);
                xlsx.write("G" + QString().setNum(i+3), QString().setNum(rows[i][6].toDouble(), ' ', 2), format1);
                xlsx.write("H" + QString().setNum(i+3), QString().setNum(rows[i][7].toDouble(), ' ', 2), format1);
                xlsx.write("I" + QString().setNum(i+3), QString().setNum(rows[i][8].toDouble(), ' ', 2), format1);
                ++i;
            }

        }else{
            return;
        }
    }

    xlsx.addSheet("R. Ingresos y Egresos");
    i = 1;

    // Ingresos y Egresos
    {
        if(1){
            query.seek(2);
            while(query.next()){
                QString real, cantidad;

                real = QString().setNum(query.value(1).toDouble(), ' ', 3);
                //cantidad = QString().setNum(query_hoy.value(2).toDouble(), ' ', 3);

                QDate fecha_emision = query.value(5).toDate();
                QString operacion = query.value(6).toString();
                QString tipo = query.value(7).toString();
                int familia_id = query.value(8).toInt();

                if(familia_id != 6) continue;
                if(fecha_emision >= ui->dateEdit_exportar->date()) continue;
                if(operacion.compare(VENTA) != 0) continue;

                if(tipo.compare(NCREDITO) == 0){
                    //valores[nombre] = QVector<double>();
                    real_brasa_ayer -= real.toDouble();
                }else{
                    real_brasa_ayer += real.toDouble();
                }
            }

            query.seek(2);
            while(query.next()){
                QString real, cantidad;

                real = QString().setNum(query.value(1).toDouble(), ' ', 3);
                //cantidad = QString().setNum(query_hoy.value(2).toDouble(), ' ', 3);

                QDate fecha_emision = query.value(5).toDate();
                QString operacion = query.value(6).toString();
                QString tipo = query.value(7).toString();
                int familia_id = query.value(8).toInt();

                if(familia_id != 5) continue;
                if(fecha_emision >= ui->dateEdit_exportar->date()) continue;
                if(operacion.compare(VENTA) != 0) continue;

                if(tipo.compare(NCREDITO) == 0){
                    //valores[nombre] = QVector<double>();
                    real_broaster_ayer -= real.toDouble();
                }else{
                    real_broaster_ayer += real.toDouble();
                }
            }

            xlsx.setColumnWidth(1, 40);
            xlsx.setColumnWidth(2, 20);
            xlsx.setColumnWidth(3, 50);

            xlsx.setColumnWidth(4, 20);
            // /////////////////////////////

            QXlsx::Format format1;
            format1.setPatternBackgroundColor(QColor(255, 255, 0));
            format1.setFontColor(QColor(Qt::black));
            format1.setFontSize(12);
            format1.setFontBold(true);
            format1.setFontUnderline(QXlsx::Format::FontUnderlineSingle);
            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

            xlsx.mergeCells("A"+QString().setNum(i)+":B"+QString().setNum(i));

            xlsx.write("A" + QString().setNum(i), "Ingresos", format1);
            xlsx.write("B" + QString().setNum(i), "", format1);

            xlsx.mergeCells("C"+QString().setNum(i)+":D"+QString().setNum(i));

            xlsx.write("C" + QString().setNum(i), "Egresos", format1);
            xlsx.write("D" + QString().setNum(i), "", format1);
            //  ///////////////////////////////////////////////////////////
            format1.setFontUnderline(QXlsx::Format::FontUnderlineNone);
            format1.setFontBold(false);
            i++;
            xlsx.write("A" + QString().setNum(i), "Nombre", format1);
            xlsx.write("B" + QString().setNum(i), "Monto", format1);

            xlsx.write("C" + QString().setNum(i), "Nombre", format1);
            xlsx.write("D" + QString().setNum(i), "Monto", format1);

            i++;

            format1.setPatternBackgroundColor(QColor(200, 255, 150));
            format1.setFontColor(QColor(Qt::black));
            format1.setFontSize(12);
            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

            xlsx.write("A" + QString().setNum(i), "Pollo a la Brasa", format1);

            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);

            xlsx.write("B"+ QString().setNum(i), QString().setNum(total_pollo_brasa, ' ', 2), format1);

            i++;

            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            xlsx.write("A" + QString().setNum(i), "Pollo Broaster", format1);

            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("B"+ QString().setNum(i), QString().setNum(total_pollo_broaster, ' ', 2), format1);

            i++;

            double real_total = 0.0, cantidad_total = 0.0, total = 0.0, total_bolsas = 0.0;
            QString producto_nombre;
            QMap<QString, QVector<double>> valores;
            query.seek(2);
            while(query.next()){
                QString real, cantidad, p_unit, p_total;
                producto_nombre = query.value(0).toString();
                real = QString().setNum(query.value(1).toDouble(), ' ', 3);
                cantidad = QString().setNum(query.value(2).toDouble(), ' ', 3);
                p_unit = QString().setNum(query.value(3).toDouble(), ' ', 2);
                p_total = QString().setNum(query.value(4).toDouble(), ' ', 2);
                QDate fecha_emision = query.value(5).toDate();
                QString operacion = query.value(6).toString();
                QString tipo = query.value(7).toString();
                int familia_id = query.value(8).toInt();
                QString pago = query.value(12).toString();
                QString icbper = query.value(13).toString();

                if(operacion.compare(VENTA) == 0 && pago.compare("Visa") == 0
                        && fecha_emision == ui->dateEdit_exportar->date()){
                    if(tipo.compare(NCREDITO) == 0)
                        total_visa -= p_total.toDouble();
                    else
                        total_visa += p_total.toDouble();
                }

                if(operacion.compare(VENTA) == 0
                        && fecha_emision == ui->dateEdit_exportar->date()){
                    if(tipo.compare(NCREDITO) == 0)
                        total_icbper -= icbper.toDouble();
                    else
                        total_icbper += icbper.toDouble();
                }

                if(operacion.compare(VENTA) == 0
                        && fecha_emision == ui->dateEdit_exportar->date()
                        && producto_nombre.compare("Bolsa") == 0){
                    if(tipo.compare(NCREDITO) == 0)
                        total_bolsas -= p_total.toDouble();
                    else
                        total_bolsas += p_total.toDouble();
                }

                if(operacion.compare(VENTA) == 0 && (tipo.compare(BOLETA) == 0
                        || tipo.compare(FACTURA) == 0 || tipo.compare(NCREDITO) == 0)
                        && pago.compare("A Titulo Gratuito") == 0
                        && fecha_emision == ui->dateEdit_exportar->date()
                        && (familia_id == 5 || familia_id == 6))
                {
                    qDebug() <<"hola";
                    if(tipo.compare(NCREDITO) == 0)
                        total_pollo_atg -= real.toDouble();
                    else
                        total_pollo_atg += real.toDouble();
                }
                //producto_id = query_hoy.value(9).toInt();

                if(familia_id == 1 || familia_id == 5 || familia_id == 6) continue;
                if(fecha_emision != ui->dateEdit_exportar->date()) continue;
                if(operacion.compare(VENTA) != 0) continue;

                if(valores[producto_nombre].size() != 1){
                    valores[producto_nombre] = QVector<double>(1);
                    //temp_producto_nombre = producto_nombre;
                }

                if(tipo.compare(NCREDITO) == 0){
                    valores[producto_nombre][0] -= p_total.toDouble();
                }else{
                    valores[producto_nombre][0] += p_total.toDouble();
                }
            }
            QMapIterator<QString, QVector<double>> it(valores);

            while (it.hasNext()) {
                it.next();
                QString nombre, precio;
                nombre = it.key();
                precio = QString().setNum(it.value().at(0), ' ', 2);

                total += precio.toDouble();

                format1.setPatternBackgroundColor(QColor(200, 255, 150));
                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

                xlsx.write("A" + QString().setNum(i), nombre, format1);

                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);

                xlsx.write("B"+ QString().setNum(i), precio, format1);

                i++;
            }

            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            xlsx.write("A" + QString().setNum(i), "Bebidas", format1);



            if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
                // LEAL MMELGAR
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("B"+ QString().setNum(i), QString().setNum(total_gaseosas, ' ', 2), format1);
            }else{
                // LEAL MIRAFLORES
                if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("B"+ QString().setNum(i), QString().setNum(total_gaseosas-total_jarraChicha-total_vasoChicha, ' ', 1), format1);

                    i++;

                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    xlsx.write("A" + QString().setNum(i), "Jarra de Chicha", format1);

                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("B"+ QString().setNum(i), QString().setNum(total_jarraChicha, ' ', 1), format1);

                    i++;

                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    xlsx.write("A" + QString().setNum(i), "Vaso de Chicha", format1);

                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("B"+ QString().setNum(i), QString().setNum(total_vasoChicha, ' ', 1), format1);
                }else{
                    // ?

                }
            }

            i++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            xlsx.write("A" + QString().setNum(i), "Otros Conceptos", format1);

            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("B"+ QString().setNum(i), QString().setNum(venta_otros_conceptos, ' ', 2), format1);

            i++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            total = total+total_pollo_brasa+total_pollo_broaster
                    +total_gaseosas+venta_otros_conceptos;
            xlsx.write("B"+ QString().setNum(i), QString().setNum(total, ' ', 2), format1);

            total_ingresos = total;

            int ii = 2;
            str_query = "SELECT prod.nombre, SUM(c_h_prod.precio), c.nombre";
            str_query += " FROM comprobante c";
            str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
            str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
            str_query += " JOIN familia fam ON fam.id = prod.familia_id";
            str_query += " WHERE c.estado_item_nombre = '" + QString(ACTIVO) + "'";
            str_query += " AND c.operacion_item_nombre = '" + QString(EGRESOS) + "'";
            str_query += " AND DATE(c.fecha_emision) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";
            str_query += " AND prod.nombre IS NOT NULL";
            str_query += " GROUP BY c.id";
            //str_query += " ORDER BY c.operacion_item_nombre, prod.nombre)";

            qDebug()<<str_query;
            if(1){
                QXlsx::Format format1;

                ii++;

                format1.setPatternBackgroundColor(QColor(150, 150, 255));
                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
                total = 0.0;

                double real_total = 0.0, cantidad_total = 0.0, total = 0.0;
                QString producto_nombre;
                QMap<QString, QVector<double>> valores;
                query.seek(2);
                while(query.next()){
                    QString real, cantidad, p_unit, p_total;
                    producto_nombre = query.value(0).toString();
                    real = QString().setNum(query.value(1).toDouble(), ' ', 3);
                    cantidad = QString().setNum(query.value(2).toDouble(), ' ', 3);
                    p_unit = QString().setNum(query.value(3).toDouble(), ' ', 2);
                    p_total = QString().setNum(query.value(4).toDouble(), ' ', 2);
                    QDate fecha_emision = query.value(5).toDate();
                    QString operacion = query.value(6).toString();
                    QString tipo = query.value(7).toString();
                    int familia_id = query.value(8).toInt();
                    //producto_id = query_hoy.value(9).toInt();
                    QString nombre_comprobante = query.value(11).toString();

                    //if(familia_id == 1 || familia_id == 5 || familia_id == 6) continue;
                    if(fecha_emision != ui->dateEdit_exportar->date()) continue;
                    if(operacion.compare(EGRESOS) != 0) continue;

                    if(valores[nombre_comprobante].size() != 1){
                        valores[nombre_comprobante] = QVector<double>(1);
                        //temp_producto_nombre = producto_nombre;
                    }

                    //if(tipo.compare(NCREDITO) == 0){
                        //valores[producto_nombre][0] -= p_total.toDouble();
                    //}else{
                        valores[nombre_comprobante][0] += p_total.toDouble();
                    //}

                }
                QMapIterator<QString, QVector<double>> it(valores);

                while (it.hasNext()) {
                    it.next();
                    QString nombre_comprobante, precio;
                    nombre_comprobante = it.key();
                    precio = QString().setNum(it.value().at(0), ' ', 2);

                    total += precio.toDouble();

                    format1.setPatternBackgroundColor(QColor(150, 150, 255));
                    format1.setFontColor(QColor(Qt::black));
                    format1.setFontSize(12);
                    format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    xlsx.write("C" + QString().setNum(ii), nombre+" - "+nombre_comprobante, format1);

                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("D"+ QString().setNum(ii), precio, format1);


                    ii++;
                }

                total_egresos = total;
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("D"+ QString().setNum(ii), QString().setNum(total, ' ', 2), format1);
            }
            double queda_ayer = ingreso_pollo_ayer
                    -real_brasa_ayer-ingreso_broaster_ayer//-real_broaster_ayer
                    -baja_pollo_ayer-personal_pollo_ayer+ingreso_otro_motivo_ayer-salida_ayer
                    -chicharron_pollo_ayer-cortesia_pollo_ayer;

            qDebug()<<"queda ayer: "<<queda_ayer;
            qDebug()<<"ingreso pollo_ayer: "<<ingreso_pollo_ayer;
            qDebug()<<"real brasa_ayer: "<<real_brasa_ayer;
            qDebug()<<"ingreso broaster_ayer: "<<ingreso_broaster_ayer;
            qDebug()<<"baja pollo_ayer: "<<baja_pollo_ayer;
            qDebug()<<"personal pollo_ayer: "<<personal_pollo_ayer;
            qDebug()<<"chicharron pollo_ayer: "<<chicharron_pollo_ayer;
            qDebug()<<"cortesia pollo_ayer: "<<cortesia_pollo_ayer;
            qDebug()<<"ingreso_otro_motivo_ayer: "<<ingreso_otro_motivo_ayer;
            qDebug()<<"salida_ayer: "<<salida_ayer;

            int i_mayor = 0;
            if(i > ii)
                i_mayor = i;
            else
                i_mayor = ii;

            i_mayor++;

            format1.setPatternBackgroundColor(QColor(255, 255, 0));
            format1.setFontColor(QColor(Qt::black));
            format1.setFontSize(12);
            format1.setFontBold(true);
            format1.setFontUnderline(QXlsx::Format::FontUnderlineSingle);
            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

            xlsx.mergeCells("C"+QString().setNum(i_mayor)+":D"+QString().setNum(i_mayor));

            xlsx.write("C" + QString().setNum(i_mayor), "KARDEX DE POLLO", format1);
            xlsx.write("D" + QString().setNum(i_mayor), "", format1);

            i_mayor++;
            format1.setPatternBackgroundColor(QColor(255, 0, 0));
            format1.setFontColor(QColor(Qt::white));
            format1.setFontSize(12);
            format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
            format1.setFontBold(false);
            format1.setFontUnderline(QXlsx::Format::FontUnderlineNone);

            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Queda(Ayer)", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(queda_ayer, ' ', 3), format1);

            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Ingreso", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(ingreso_pollo, ' ', 3), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Pollo a la Brasa", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(real_brasa, ' ', 3), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Ingreso Broaster", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(ingreso_broaster, ' ', 3), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Baja", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(baja_pollo, ' ', 3), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Personal", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(personal_pollo, ' ', 3), format1);

            /*
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Chicharron", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(chicharron_pollo, ' ', 3), format1);*/
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Cortesia", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(cortesia_pollo, ' ', 3), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Ingreso otro motivo", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(ingreso_otro_motivo, ' ', 3), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Pollo, regalo(sorteo)", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(total_pollo_atg, ' ', 3), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Salida", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(salida, ' ', 3), format1);
            double queda_manana = queda_ayer+ingreso_pollo
                    -real_brasa-ingreso_broaster
                    -baja_pollo-personal_pollo+ingreso_otro_motivo-salida
                    -chicharron_pollo-cortesia_pollo;

            qDebug()<<"queda ayer: "<<queda_ayer;
            qDebug()<<"ingreso pollo: "<<ingreso_pollo;
            qDebug()<<"real brasa: "<<real_brasa;
            qDebug()<<"ingreso broaster: "<<ingreso_broaster;
            qDebug()<<"baja pollo: "<<baja_pollo;
            qDebug()<<"personal pollo: "<<personal_pollo;
            qDebug()<<"chicharron pollo: "<<chicharron_pollo;
            qDebug()<<"cortesia pollo: "<<cortesia_pollo;
            qDebug()<<"ingreso_otro_motivo: "<<ingreso_otro_motivo;
            qDebug()<<"salida: "<<salida;
            //double queda_manana_brasa = queda_manana-queda_manana_broaster;
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Queda(Mañana) Brasa", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(queda_manana, ' ', 3), format1);
            /*
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Queda(Mañana) Broaster", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(queda_manana_broaster, ' ', 3), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("C" + QString().setNum(i_mayor), "Queda(Mañana)", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("D" + QString().setNum(i_mayor), QString().setNum(queda_manana, ' ', 3), format1);*/

            if(i > ii)
                i_mayor = i;
            else
                i_mayor = ii;

            i_mayor++;

            format1.setPatternBackgroundColor(QColor(255, 255, 0));
            format1.setFontColor(QColor(Qt::black));
            format1.setFontSize(12);
            format1.setFontBold(true);
            format1.setFontUnderline(QXlsx::Format::FontUnderlineSingle);
            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

            xlsx.mergeCells("A"+QString().setNum(i_mayor)+":B"+QString().setNum(i_mayor));

            xlsx.write("A" + QString().setNum(i_mayor), "TOTALES", format1);
            xlsx.write("B" + QString().setNum(i_mayor), "", format1);

            format1.setPatternBackgroundColor(QColor(200, 255, 150));
            format1.setFontColor(QColor(Qt::black));
            format1.setFontSize(12);
            format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
            format1.setFontBold(false);
            format1.setFontUnderline(QXlsx::Format::FontUnderlineNone);


            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("A" + QString().setNum(i_mayor), "Valor de Bolsas", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("B" + QString().setNum(i_mayor), QString().setNum(total_bolsas, ' ', 2), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("A" + QString().setNum(i_mayor), "ICBPER", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("B" + QString().setNum(i_mayor), QString().setNum(total_icbper, ' ', 2), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("A" + QString().setNum(i_mayor), "T. Ingresos", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            total_ingresos -= total_bolsas;
            xlsx.write("B" + QString().setNum(i_mayor), QString().setNum(total_ingresos, ' ', 2), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("A" + QString().setNum(i_mayor), "T. Egresos", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("B" + QString().setNum(i_mayor), QString().setNum(total_egresos, ' ', 2), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("A" + QString().setNum(i_mayor), "Tarjetas", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("B" + QString().setNum(i_mayor), QString().setNum(total_visa, ' ', 2), format1);

            i_mayor++;
            //format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            //xlsx.write("A" + QString().setNum(i_mayor), "Total", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("B" + QString().setNum(i_mayor), QString().setNum(total_ingresos-total_egresos-total_visa, ' ', 2), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("A" + QString().setNum(i_mayor), "Dinero Inicial", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("B" + QString().setNum(i_mayor), QString().setNum(dinero_inicial, ' ', 2), format1);
            i_mayor++;
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("A" + QString().setNum(i_mayor), "Total", format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
            xlsx.write("B" + QString().setNum(i_mayor), QString().setNum(dinero_inicial+total_ingresos-total_egresos-total_visa, ' ', 2), format1);

            str_query = "SELECT COUNT(*), SUM(c.delivery) FROM comprobante ct";
            str_query += " JOIN (SELECT * FROM comprobante c WHERE DATE(c.fecha_emision) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'"+") AS c ON ct.id = c.id";
            str_query += " WHERE (c.delivery_estado_item_nombre='Activo' OR c.delivery_estado_item_nombre='Pagado')";
            //str_query += " AND DATE(fecha_emision) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";
            qDebug()<<str_query;
            if(1){
                query.seek(1);
                query.next();
                double cantidad = query.value(0).toDouble();
                double suma_delivery = query.value(1).toDouble();

                format1.setPatternBackgroundColor(QColor(255, 255, 0));
                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setFontBold(true);
                format1.setFontUnderline(QXlsx::Format::FontUnderlineSingle);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);

                i_mayor++;
                xlsx.mergeCells("A"+QString().setNum(i_mayor)+":B"+QString().setNum(i_mayor));

                xlsx.write("A" + QString().setNum(i_mayor), "DELIVERYS", format1);
                xlsx.write("B" + QString().setNum(i_mayor), "", format1);

                format1.setPatternBackgroundColor(QColor(200, 255, 150));
                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
                format1.setFontBold(false);
                format1.setFontUnderline(QXlsx::Format::FontUnderlineNone);

                i_mayor++;
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("A" + QString().setNum(i_mayor), QString().setNum(cantidad, ' ', 0)+"(S/5.00)", format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignLeft);
                xlsx.write("B" + QString().setNum(i_mayor), QString().setNum(suma_delivery, ' ', 2), format1);
            }
        }else{
            return;
        }
    }

    xlsx.selectSheet("R. Ingresos y Egresos");
    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
        // LEAL MMELGAR
        name_reporte = "reporte_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
    }else{
        // LEAL MIRAFLORES
        if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
            name_reporte = "mayta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
        }else{
            // LEAL MIRAFLORES
            if(SYSTEM->sistema == SYSTEM->LEAL_SANCHEZ){
                name_reporte = "sanchez_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
            }
        }
    }


    if(xlsx.saveAs(directory + "/" + name_reporte))
    {
        QProcess process;
        if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
            // LEAL MMELGAR
            process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                  + directory + "/" + name_reporte + "\"");
        }else{
            // LEAL MIRAFLORES
            if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\Office16\\EXCEL.exe\" \""
                                     + directory + "/" + name_reporte + "\"");
            }else{
                process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\Office16\\EXCEL.exe\" \""
                                     + directory + "/" + name_reporte + "\"");
            }
        }

        //QDesktopServices::openUrl(QUrl(directory + "/reporte.xlsx"));
    }else{
        on_myProccess_finished(0, QProcess::NormalExit);
    }

        //QMessageBox::information(this, "Información", "Felicidades. Finalizo la operacion sin errores.", "Ok");

    /*else {
        QMessageBox::critical(this, "Error", "No finalizo corretamente.");
    }
*/
    //delete sender();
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

void ComprobanteBuscar::on_pushButton_deliverys_clicked()
{
    Delivery* w = new Delivery(this);
    w->setWindowFlag(Qt::Dialog);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowModality(Qt::WindowModal);

    w->show();
}
void ComprobanteBuscar::on_datosModificables_closing()
{
    DatosModifcables* w = (DatosModifcables*)sender();

    int opc = w->getOpc();

    if(opc == DatosModifcables::CONTINUAR){
        QString str_query;
        str_query = "SELECT SUM(IF(delivery_estado_item_nombre = 'Activo', 1, 0)) FROM comprobante";
        str_query += " WHERE DATE(fecha_emision) = '"+QDate::currentDate().toString("yyyy-MM-dd")+"'";
        str_query += " AND operacion_item_nombre = '"+QString(VENTA)+"'";
        str_query += " AND (tipo_item_nombre = '"+QString(TICKET)+"'";
        str_query += " OR tipo_item_nombre = '"+QString(BOLETA)+"'";
        str_query += " OR tipo_item_nombre = '"+QString(FACTURA)+"')";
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
        qDebug() << directory;

        QProcess* process = new QProcess(this);
        //process->moveToThread(QApplication::instance()->thread());
        process->start("taskkill /F /IM EXCEL.exe");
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

        string fileName_zip = QString(str_ruc+"-"+"03"+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
        string fileName_xml = QString(str_ruc+"-"+"03"+"-"+str_serie+"-"+str_numero+".XML").toStdString();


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
            qDebug() << "Se firmo el doc" ;
        }



        QString app_dir = QCoreApplication::applicationDirPath();

        QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
        QString str_rel = "";
        //qDebug() << cmp_release ;
        if(cmp_release.compare("/release") == 0){
            str_rel = "/release";
            //qDebug() << str_rel ;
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
    if(operacion.compare(VENTA) == 0 && (documento.compare(TICKET) == 0)){

        QString id = ui->tableWidget->item(item->row(), 0)->text();

        QString str_query;
        str_query = "(SELECT serie, numero, fecha_emision, delivery, vuelto, pago_item_nombre, direccion, nombre FROM comprobante WHERE id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT per.cod, per.nombre, per.direccion, per.tipo_item_nombre, '', '', '', '' FROM comprobante_has_persona com_h_per";
        str_query += " JOIN persona per ON per.cod = com_h_per.persona_cod";
        str_query += " WHERE com_h_per.comprobante_id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT com_h_prod.cantidad, 'UND', prod.nombre, com_h_prod.precio, fam.nombre, com_h_prod.icbper, '', '' FROM comprobante_has_producto com_h_prod";
        str_query += " JOIN producto prod ON prod.id = com_h_prod.producto_id";
        str_query += " JOIN familia fam ON fam.id = prod.familia_id";
        str_query += " WHERE com_h_prod.comprobante_id='"+id+"')";
        QSqlQuery query;

        qDebug()<<str_query;
        if(query.exec(str_query)){
            query.next();
            QString serie = query.value(0).toString();
            QString numero = query.value(1).toString();
            QDateTime dt = QDateTime::fromString(query.value(2).toString(), "yyyy-MM-dd hh:mm:ss");
            double delivery_query = query.value(3).toDouble();
            double vuelto_query = query.value(4).toDouble();
            QString pago_query = query.value(5).toString();
            QString direccion_query = query.value(6).toString();
            QString nombre_query = query.value(7).toString();


            query.next();

            QString cod = query.value(0).toString();
            //QString nombre_query = query.value(1).toString();
            //QString direccion_query = query.value(2).toString();
            QString tipo_persona = query.value(3).toString();            

            if(tipo_persona.compare(Persona::cliente_eventual) == 0 || tipo_persona.compare(Persona::cliente_delivery) == 0){
                cod = "";
            }
            double val_icbper = 0.0, total = 0.0;

            bool hay_bebidas = false;
            QVector<QString> categorias, cantidades, unidades
                    , nombres, precios, icbpers;
            while(query.next()){
                QString p_total = QString().setNum(query.value(3).toDouble(), ' ', 2);
                total += p_total.toDouble();

                QString icbper = QString().setNum(query.value(5).toDouble(), ' ', 2);
                val_icbper += icbper.toDouble();

                QString fam_nombre = query.value(4).toString();
                if(fam_nombre.compare("Bebidas", Qt::CaseInsensitive) == 0){
                    hay_bebidas = true;
                }
                categorias.push_back(fam_nombre);
                cantidades.push_back(QString().setNum(query.value(0).toDouble(), ' ', 0));
                unidades.push_back(query.value(1).toString());
                nombres.push_back(query.value(2).toString());
                precios.push_back(p_total);
                icbpers.push_back(icbper);
            }

            QString name_print;
            if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
                // LEAL MMELGAR
                name_print = "\"\\\\localhost\\caja001\"";
            }else{
                // LEAL MIRAFLORES
                if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                    name_print = "\\\\localhost\\caja002";
                }else{
                    name_print = "\"\\\\localhost\\BASIC 230\"";
                }
            }

            SYSTEM->print_ticket(this, nombre_query
                                 , serie, numero
                                 , dt, total
                                 , categorias, cantidades, unidades, nombres, precios, icbpers
                                 , delivery_query, vuelto_query, false
                                 , "", false, name_print);

            SYSTEM->print_bebida_promo(this, nombre_query
                                 , serie, numero
                                 , dt, total
                                 , categorias, cantidades, unidades, nombres, precios, icbpers
                                 , delivery_query, vuelto_query
                                 , "", false, name_print);
        }
    }

    if(operacion.compare(VENTA) == 0 && (documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0
                                         || documento.compare(NCREDITO) == 0)){
        QString id = ui->tableWidget->item(item->row(), 0)->text();

        QString str_query;
        str_query = "(SELECT serie, numero, fecha_emision, delivery, vuelto, pago_item_nombre, direccion, nombre, tipo_impuesto FROM comprobante WHERE id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT per.cod, per.nombre, per.direccion, per.tipo_item_nombre, '', '', '', '', '' FROM comprobante_has_persona com_h_per";
        str_query += " JOIN persona per ON per.cod = com_h_per.persona_cod";
        str_query += " WHERE com_h_per.comprobante_id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT com_h_prod.cantidad, 'UND', prod.nombre, com_h_prod.precio, com_h_prod.icbper, '', '', '', '' FROM comprobante_has_producto com_h_prod";
        str_query += " JOIN producto prod ON prod.id = com_h_prod.producto_id";
        str_query += " WHERE com_h_prod.comprobante_id='"+id+"')";

        QSqlQuery query;

        qDebug()<<str_query;
        if(query.exec(str_query)){
            query.next();
            QString serie = query.value(0).toString();
            QString numero = query.value(1).toString();
            QDateTime dt = QDateTime::fromString(query.value(2).toString(), "yyyy-MM-dd hh:mm:ss");
            double delivery_query = query.value(3).toDouble();
            double vuelto_query = query.value(4).toDouble();
            QString pago_query = query.value(5).toString();
            QString direccion_query = query.value(6).toString();
            QString nombre_query = query.value(7).toString();
            QString tipo_impuesto = query.value(8).toString();

            query.next();
            QString cod = query.value(0).toString();
            //QString nombre_query = query.value(1).toString();
            //QString direccion_query = query.value(2).toString();
            QString tipo_persona = query.value(3).toString();

            if(tipo_persona.compare(Persona::cliente_eventual) == 0 || tipo_persona.compare(Persona::cliente_delivery) == 0){
                cod = "";
            }


            bool hasParrilla = false;
            double val_cantidad = 0.0, val_icbper = 0.0, val_p_total = 0.0, val_p_total_bolsa = 0.0;
            double total = 0.0, igv = 0.18;
            if(tipo_impuesto.compare("EXO") == 0)
                igv = 0.0;
            QVector<QString> categorias, cantidades, unidades
                    , nombres, precios, icbpers;
            while(query.next()){
                categorias.push_back("");
                cantidades.push_back(QString().setNum(query.value(0).toDouble(), ' ', 0));
                unidades.push_back(query.value(1).toString());
                nombres.push_back(query.value(2).toString());
                QString p_total = QString().setNum(query.value(3).toDouble(), ' ', 2);
                //QString icbper = QString().setNum(query.value(4).toDouble(), ' ', 2);
                val_icbper += query.value(4).toDouble();

                total += query.value(3).toDouble();
                precios.push_back(p_total);
                icbpers.push_back(query.value(4).toString());
            }                      
            str_query = "SELECT digestValue FROM comprobante_data WHERE comprobante_id='"+id+"'";

            QString str_digestValue;
            qDebug()<<str_query;
            if(query.exec(str_query)){
                if(query.next()){
                    str_digestValue = query.value(0).toString();
                }
            }

            qDebug()<<"DigestValue: "<<str_digestValue;            

            QString name_print;
            if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
                // LEAL MMELGAR
                name_print = "\"\\\\localhost\\caja001\"";
            }else{
                // LEAL MIRAFLORES
                if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                    name_print = "\"\\\\localhost\\caja002\"";
                }else{
                    name_print = "\"\\\\localhost\\BASIC 230\"";
                }
            }

            SYSTEM->print_epson(this, operacion, documento
                             , cod, nombre_query, direccion_query
                             , serie, numero
                             , dt, total
                             , categorias, cantidades, unidades, nombres, precios, icbpers
                             , delivery_query, vuelto_query
                             , "", false, name_print
                            , pago_query, str_digestValue);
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
    qDebug() << directory ;
    QProcess* process = new QProcess(this);
    process->start("taskkill /F /IM EXCEL.exe");
    connect(process, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(on_myProccess_conta_finished(int,QProcess::ExitStatus)));
}

void ComprobanteBuscar::on_myProccess_conta_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QDateTime fin = ui->dateTimeEdit_fin->dateTime();
    fin = fin.addDays(fin.date().daysInMonth()-fin.date().day());
    ui->dateTimeEdit_fin->setDateTime(fin);

    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
        // LEAL MMELGAR
        name_reporte = "reporte_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
    }else{
        // LEAL MIRAFLORES
        if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
            name_reporte = "mayta_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
        }else{
            name_reporte = "sanchez_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";

        }
    }

    if(saveAsReporteConta())
    {
        QProcess process;
        if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
            // LEAL MMELGAR
            process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                  + directory + "/" + name_reporte + "\"");
        }else{
            // LEAL MIRAFLORES
            if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\Office16\\EXCEL.exe\" \""
                                     + directory + "/" + name_reporte + "\"");
            }else{
                process.startDetached("\"C:\\Program Files (x86)\\Microsoft Office\\Office16\\EXCEL.exe\" \""
                                     + directory + "/" + name_reporte + "\"");

            }
        }
    }else{

        on_myProccess_conta_finished(0, QProcess::NormalExit);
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
        tipo_item += QString(" OR c.tipo_item_nombre = '")+BOLETA_CONTINGENCIA+"'";
    }

    if(check_factura.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_factura + "'";
            tipo_item += QString(" OR c.tipo_item_nombre = '")+FACTURA_CONTINGENCIA+"'";
        }else{
            tipo_item += "c.tipo_item_nombre = '" + check_factura + "'";
            tipo_item += QString(" OR c.tipo_item_nombre = '")+FACTURA_CONTINGENCIA+"'";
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
    str_query += " GROUP BY c_h_prod.id";
    str_query += " ORDER BY c.fecha_emision ASC, c.numero ASC";


    QSqlQuery query;
    qDebug() << str_query ;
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


        xlsx.write("A" + QString().setNum(i), "documento", format_0);
        xlsx.write("B" + QString().setNum(i), "serie", format_0);
        xlsx.write("C" + QString().setNum(i), "numero", format_0);
        xlsx.write("D" + QString().setNum(i), "fecha_emision", format_0);
        xlsx.write("E" + QString().setNum(i), "cod_per", format_0);
        xlsx.write("F" + QString().setNum(i), "nombre_per", format_0);
        xlsx.write("G" + QString().setNum(i), "", format_0);
        xlsx.write("H" + QString().setNum(i), "pago", format_0);
        xlsx.write("I" + QString().setNum(i), "", format_0);
        xlsx.write("J" + QString().setNum(i), "", format_0);
        xlsx.write("K" + QString().setNum(i), "", format_0);
        xlsx.write("L" + QString().setNum(i), "A/E/I", format_0);
        xlsx.write("M" + QString().setNum(i), "Moneda", format_0);
        xlsx.write("N" + QString().setNum(i), "", format_0);
        xlsx.write("O" + QString().setNum(i), "", format_0);
        xlsx.write("P" + QString().setNum(i), "", format_0);
        xlsx.write("Q" + QString().setNum(i), "", format_0);
        xlsx.write("R" + QString().setNum(i), "", format_0);
        xlsx.write("S" + QString().setNum(i), "codigo", format_0);
        xlsx.write("T" + QString().setNum(i), "nombre", format_0);
        xlsx.write("U" + QString().setNum(i), "cantidad", format_0);
        xlsx.write("V" + QString().setNum(i), "", format_0);
        xlsx.write("W" + QString().setNum(i), "base imponible", format_0);
        xlsx.write("X" + QString().setNum(i), "igv 18%", format_0);
        xlsx.write("Y" + QString().setNum(i), "importe total", format_0);
        xlsx.write("Z" + QString().setNum(i), "", format_0);
        xlsx.write("AA" + QString().setNum(i), "cuenta", format_0);
        //xlsx.write("AB" + QString().setNum(i), "tax", format_0);
        //xlsx.write("AC" + QString().setNum(i), "fecha_pago", format_0);
        //xlsx.write("AD" + QString().setNum(i), "icbper", format_0);
        xlsx.write("AB" + QString().setNum(i), "referencia", format_0);
        xlsx.write("AC" + QString().setNum(i), "operacion", format_0);
        //xlsx.write("AG" + QString().setNum(i), "num_per", format_0);
        xlsx.write("AD" + QString().setNum(i), "estado", format_0);
        xlsx.write("AE" + QString().setNum(i), "estado_sunat", format_0);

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
            if(operacion.compare("Venta") == 0 && documento.compare("NCredito") == 0){
                producto_cantidad = QString().setNum(-query.value(11).toString().toDouble(), ' ', 0);
                producto_precio = QString().setNum(-query.value(12).toString().toDouble(), ' ', 2);
                icbper = QString().setNum(-icbper.toDouble(), ' ', 2);
            }

            if(estado_sunat.compare("Anulado") == 0){
                producto_cantidad = "0.0";
                producto_precio = "0.0";
                icbper = "0.0";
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

                xlsx.write("A" + QString().setNum(i), documento, format1);
                xlsx.write("B" + QString().setNum(i), serie, format1);
                xlsx.write("C" + QString().setNum(i), numero, format1);
                xlsx.write("D" + QString().setNum(i), fecha_emision, format1);
                xlsx.write("E" + QString().setNum(i), cod_per, format1);
                xlsx.write("F" + QString().setNum(i), nombre, format1);
                xlsx.write("G" + QString().setNum(i), "", format1);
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
                xlsx.write("H" + QString().setNum(i), pago, format3);
                xlsx.write("I" + QString().setNum(i), "", format1);
                xlsx.write("J" + QString().setNum(i), "", format1);
                xlsx.write("K" + QString().setNum(i), "", format1);
                if(producto_nombre_original.compare("ICBPER") == 0){
                    xlsx.write("L" + QString().setNum(i), "EXONERADO", format1);
                }else{
                    xlsx.write("L" + QString().setNum(i), "AFECTO /I", format1);
                }
                xlsx.write("M" + QString().setNum(i), "SOLES", format1);
                xlsx.write("N" + QString().setNum(i), "", format1);
                xlsx.write("O" + QString().setNum(i), "", format1);
                xlsx.write("P" + QString().setNum(i), "", format1);
                xlsx.write("Q" + QString().setNum(i), "", format1);
                xlsx.write("R" + QString().setNum(i), "", format1);


            //}
            if(producto_nombre_original.compare("Bolsa") == 0){
                xlsx.write("S" + QString().setNum(i), "213-0118", format1);
            }else{
                xlsx.write("S" + QString().setNum(i), producto_codigo, format1);
            }
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("T" + QString().setNum(i), producto_nombre, format1);

            //if(temp_id.compare(id) != 0){
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("U" + QString().setNum(i), QString().setNum(producto_cantidad.toDouble(), ' ', 2).toDouble(), format1);
                xlsx.write("V" + QString().setNum(i), "", format1);
                if(estado_sunat.compare("Anulado") == 0
                        || estado_sunat.compare("Inactivo") == 0){
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("W" + QString().setNum(i), QString().setNum(producto_precio.toDouble()/1.18, ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("X" + QString().setNum(i), QString().setNum(producto_precio.toDouble()/1.18*0.18, ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("Y" + QString().setNum(i), QString().setNum(producto_precio.toDouble(), ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("Z" + QString().setNum(i), "", format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                }else{
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("W" + QString().setNum(i), QString().setNum(producto_precio.toDouble()/1.18, ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("X" + QString().setNum(i), QString().setNum(producto_precio.toDouble()/1.18*0.18, ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("Y" + QString().setNum(i), QString().setNum(producto_precio.toDouble(), ' ', 2).toDouble(), format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    xlsx.write("Z" + QString().setNum(i), "", format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                }
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);

                if(familia_id == 2 || familia_id == 4 || familia_id == 5 || familia_id == 6){
                    xlsx.write("AA" + QString().setNum(i), "7013100", format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                }else{
                    if(familia_id == 1 || familia_id == 3 || familia_id == 11){
                        if(producto_id == 15 || producto_id == 16 || producto_id == 17 || producto_id == 41){
                            xlsx.write("AA" + QString().setNum(i), "7013100", format1);
                            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                        }else{
                            xlsx.write("AA" + QString().setNum(i), "7011100", format1);
                            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                        }
                    }else{
                        if(familia_id == 18){
                            if(producto_id == 174){
                                xlsx.write("AA" + QString().setNum(i), "7011100", format1);
                                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                            }
                        }
                    }

                }
                /*
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("A" + QString().setNum(i), "", format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                xlsx.write("M" + QString().setNum(i), fecha_pago, format1);
                */
                xlsx.write("AB" + QString().setNum(i), referencia, format1);

                if(operacion.compare(VENTA) == 0){
                    format1.setPatternBackgroundColor(QColor(200, 255, 150));
                }
                if(operacion.compare(COMPRA) == 0){
                    format1.setPatternBackgroundColor(QColor(100, 255, 255));
                }
                if(operacion.compare(EGRESOS) == 0){
                    format1.setPatternBackgroundColor(QColor(150, 150, 255));
                }
                xlsx.write("AC" + QString().setNum(i), operacion, format1);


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
                xlsx.write("AD" + QString().setNum(i), estado, format1);
                xlsx.write("AE" + QString().setNum(i), estado_sunat, format1);

            }
            i++;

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

                xlsx.write("A" + QString().setNum(i), documento, format1);
                xlsx.write("B" + QString().setNum(i), serie, format1);
                xlsx.write("C" + QString().setNum(i), numero, format1);
                xlsx.write("D" + QString().setNum(i), fecha_emision, format1);
                xlsx.write("E" + QString().setNum(i), cod_per, format1);
                xlsx.write("F" + QString().setNum(i), nombre, format1);
                xlsx.write("G" + QString().setNum(i), "", format1);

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
                xlsx.write("H" + QString().setNum(i), pago, format3);
                format1.setFontColor(QColor(Qt::black));
                format1.setFontSize(12);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
                format1.setPatternBackgroundColor(QColor(255, 255, 255));
                xlsx.write("I" + QString().setNum(i), "", format1);
                xlsx.write("J" + QString().setNum(i), "", format1);
                xlsx.write("K" + QString().setNum(i), "", format1);
                xlsx.write("L" + QString().setNum(i), "EXONERADO", format1);
                xlsx.write("M" + QString().setNum(i), "SOLES", format1);
                xlsx.write("N" + QString().setNum(i), "", format1);
                xlsx.write("O" + QString().setNum(i), "", format1);
                xlsx.write("P" + QString().setNum(i), "", format1);
                xlsx.write("Q" + QString().setNum(i), "", format1);
                xlsx.write("R" + QString().setNum(i), "", format1);

                xlsx.write("S" + QString().setNum(i), "213-0119", format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("T" + QString().setNum(i), "0119 ICBPER", format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("U" + QString().setNum(i), QString().setNum(producto_cantidad.toDouble(), ' ', 2).toDouble(), format1);
                xlsx.write("V" + QString().setNum(i), "", format1);

                //if(temp_id.compare(id) != 0){
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    if(estado_sunat.compare("Anulado") == 0
                            || estado_sunat.compare("Inactivo") == 0){
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("W" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("X" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("Y" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("Z" + QString().setNum(i), "", format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    }else{
                        xlsx.write("W" + QString().setNum(i), QString().setNum(icbper.toDouble(), ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("X" + QString().setNum(i), QString().setNum(0.0, ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("Y" + QString().setNum(i), QString().setNum(icbper.toDouble(), ' ', 2).toDouble(), format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                        xlsx.write("Z" + QString().setNum(i), "", format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    }
                    xlsx.write("AA" + QString().setNum(i), "4018900", format1);

                    xlsx.write("AB" + QString().setNum(i), referencia, format1);

                    if(operacion.compare(VENTA) == 0){
                        format1.setPatternBackgroundColor(QColor(200, 255, 150));
                    }
                    if(operacion.compare(COMPRA) == 0){
                        format1.setPatternBackgroundColor(QColor(100, 255, 255));
                    }
                    if(operacion.compare(EGRESOS) == 0){
                        format1.setPatternBackgroundColor(QColor(150, 150, 255));
                    }
                    xlsx.write("AC" + QString().setNum(i), operacion, format3);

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
                    xlsx.write("AD" + QString().setNum(i), estado, format1);
                    xlsx.write("AE" + QString().setNum(i), estado_sunat, format1);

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
        qDebug() << str_query ;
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

    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
        // LEAL MMELGAR
        name_reporte = "reporte_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
    }else{
        // LEAL MIRAFLORES
        if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
            name_reporte = "mayta_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                        + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
        }else{
            if(SYSTEM->sistema == SYSTEM->LEAL_SANCHEZ){
                name_reporte = "sanchez_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
            }
        }
    }


    if(xlsx.saveAs(directory + "/" + name_reporte))
    {
        return true;
    }else{
        return false;
    }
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

    QDateTime fin = ui->dateTimeEdit_fin->dateTime();
    fin = fin.addDays(fin.date().daysInMonth()-fin.date().day());
    ui->dateTimeEdit_fin->setDateTime(fin);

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
        //obj->addRecipient("alunach27@gmail.com");
        obj->addRecipient("el_pollo_leal_1@hotmail.com");
        obj->addRecipient("maveca@hotmail.com");

        QString name_reporte;
        if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
            // LEAL MMELGAR
            name_reporte = "reporte_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
        }else{
            // LEAL MIRAFLORES
            if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                name_reporte = "mayta_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
            }else{
                // LEAL MIRAFLORES
                if(SYSTEM->sistema == SYSTEM->LEAL_SANCHEZ){
                    name_reporte = "sanchez_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
                }else{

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

void ComprobanteBuscar::on_pushButton_clicked()
{
    generateXML();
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
    print_pdf();

    QString s_n = ui->tableWidget->item(item->row(), 2)->text();

    EASendMail* obj = new EASendMail;
    obj->setSubject("EL POLLO LEAL COMPROBANTE ELECTRÓNICO");
    obj->setBodyText(QString("Comprobante Electrónico de Serie y Número: "+s_n).toStdString().c_str());
    obj->setRecipientName(nombre.toStdString().c_str());
    //obj->addRecipient("alunach27@gmail.com");
    obj->addRecipient(ui->lineEdit_correo->text().toStdString().c_str());

    QString code_doc;
    if(documento.compare(BOLETA) == 0)
        code_doc = "03";
    if(documento.compare(FACTURA) == 0)
        code_doc = "01";
    if(documento.compare(NCREDITO) == 0)
        code_doc = "07";
    QString str_ruc;
    if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
        // LEAL MMELGAR
        str_ruc = "20498590587";
    }else{
        // LEAL MIRAFLORES
        if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
            str_ruc = "10467628009";
        }else{
            if(SYSTEM->sistema == SYSTEM->LEAL_SANCHEZ){
                str_ruc = "20498590587";
            }
        }
    }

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
void ComprobanteBuscar::print_pdf()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione item", "Aceptar");
        return;
    }
    QString id = ui->tableWidget->item(item->row(), 0)->text();
    SYSTEM->generatePDF(this, id);

}

void ComprobanteBuscar::on_pushButton_RA_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item) {
        QMessageBox::warning(this, "Advertencia", "Seleccione un item.", "Aceptar");
        return;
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
        QVector<QString> ids, series_numeros;
        qDebug()<<"1";
        while (it.hasNext()){
            int row = it.next();
            comprobantes += ui->tableWidget->item(row, 2)->text()+", ";
            series_numeros.push_back(ui->tableWidget->item(row, 2)->text());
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

        if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
            // LEAL MMELGAR
            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
            obj.set_str_keyfile((char *)"mykey.pem");
            obj.set_str_password((char *)"d755mdaByqzHBV2");
            obj.set_str_cafile((char *)"myca.pem");
            obj.set_str_certfile((char *)"mycert.pem");
            obj.set_str_sec_username((char *)"20498590587POLULURA");
            obj.set_str_sec_password((char *)"Sanchmel2058");
            str_ruc = "20498590587";
        }else{
            // LEAL MIRAFLORES
            if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                obj.set_str_keyfile((char *)"mykey.pem");
                obj.set_str_password((char *)"AsGdfF50AZWYVpOl1");
                obj.set_str_cafile((char *)"myca.pem");
                obj.set_str_certfile((char *)"mycert.pem");
                obj.set_str_sec_username((char *)"10467628009YORCHBAR");
                obj.set_str_sec_password((char *)"Miraflor8590");
                str_ruc = "10467628009";
            }else{
                // LEAL SANCHEZ
                obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                obj.set_str_keyfile((char *)"mykey.pem");
                obj.set_str_password((char *)"d755mdaByqzHBV2");
                obj.set_str_cafile((char *)"myca.pem");
                obj.set_str_certfile((char *)"mycert.pem");
                obj.set_str_sec_username((char *)"20498590587POLULURA");
                obj.set_str_sec_password((char *)"Sanchmel2058");
                str_ruc = "20498590587";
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

            QString s_n = series_numeros[i];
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
        obj.set_str_id_signature((char *)"SignatureKG");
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

void ComprobanteBuscar::on_pushButton_enviarComprobante_clicked()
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

    QString str_query = "";
    QSqlQuery query;

    QString id = ui->tableWidget->item(item->row(), 0)->text();
    str_query += "UPDATE comprobante SET estado_sunat = 'Pendiente'";
    str_query += " WHERE id = " + id;

    if(query.exec(str_query)){
        QMessageBox::information(this, "Info", "Se enviará nuevamente. ¡Verifique en CLAVE SOL!", "Ok");
    }else{
        QMessageBox::critical(this, "Error", "Ocurrio un error inesperado.", "Ok");
    }
}
