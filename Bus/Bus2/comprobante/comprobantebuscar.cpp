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
    size_query = 100;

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
    qDebug()<<"delete cliente"<<endl;
    delete ui;
}

void ComprobanteBuscar::on_verticalScrollBar_actionTriggered(int value)
{
    QScrollBar* bar = ui->tableWidget->verticalScrollBar();

    /*
    qDebug()<<"activation value: "<<value<<endl;
    qDebug()<<"activation bar maximum: "<<bar->maximum()<<endl;
    qDebug()<<"activation bar value: "<<bar->value()<<endl;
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
    qDebug() << str_query << endl;
    if (query.exec(str_query)) {
        qDebug()<<query.size()<<endl;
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
                    qDebug()<<descripcion<<endl;
                    qDebug()<<ui->lineEdit_buscarProducto->text()<<endl;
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
        qDebug()<<query.size()<<endl;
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

    qDebug()<<str_query<<endl;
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
    qDebug()<<"return pressed"<<endl;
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
    qDebug()<<item_date<<endl;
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

        qDebug()<<str_query<<endl;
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
    qDebug()<<item_date<<endl;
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
        qDebug()<<str_query<<endl;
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
                qDebug()<<"ret: "<<ret<<endl;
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

                qDebug()<<str_query<<endl;
                qDebug()<<ui->dateEdit_exportar->date()<<endl;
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
                        qDebug()<<str_query<<endl;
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
        qDebug()<<str_query<<endl;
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

                qDebug()<<str_query<<endl;
                if(query.exec(str_query)){
                    qDebug()<<"exec"<<endl;
                    if(query.next()){
                        qDebug()<<"next"<<endl;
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
                        qDebug()<<str_query<<endl;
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
        str_query += ", ingreso_otro_motivo, salida, ingreso_broaster, COUNT(*), '', '', '' FROM modificables";
        str_query += " WHERE DATE(fecha) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";

        str_query += ")UNION ALL(";

        str_query += "SELECT dinero_inicial, venta_otros_conceptos";
        str_query += ", ingreso_pollo, personal_pollo, baja_pollo";
        str_query += ", chicharron_pollo, cortesia_pollo";
        str_query += ", ingreso_otro_motivo, salida, ingreso_broaster, COUNT(*), '', '', '' FROM modificables";
        str_query += " WHERE estado_item_nombre = 'KardexAcumulativo'";
        str_query += " AND DATE(fecha) = '"+ui->dateEdit_exportar->date().addDays(-1).toString("yyyy-MM-dd")+"'";

        str_query += ")UNION ALL(";

        str_query += "SELECT COUNT(*), SUM(c.delivery), '', '', '', '', '', '', '', '', '', '', '', '' FROM comprobante ct";
        str_query += " JOIN (SELECT * FROM comprobante c WHERE DATE(c.fecha_emision) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'"+") AS c ON ct.id = c.id";
        str_query += " WHERE (c.delivery_estado_item_nombre='Activo' OR c.delivery_estado_item_nombre='Pagado')";
        //str_query += " AND DATE(fecha_emision) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";

        str_query += ")UNION ALL(";

        str_query += "SELECT prod.nombre, SUM(prod.medida*c_h_prod.cantidad)";
        str_query += ", SUM(c_h_prod.cantidad)";
        str_query += ", prod.precio";
        str_query += ", SUM(c_h_prod.precio), DATE(c.fecha_emision), c.operacion_item_nombre";
        str_query += ", c.tipo_item_nombre, fam.id, prod.id, fam.nombre, c.nombre, c.pago_item_nombre";
        str_query += ", SUM(c_h_prod.icbper)";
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
        str_query += ", SUM(c_h_prod.icbper)";
        str_query += " FROM";
        str_query += " (SELECT * FROM comprobante c WHERE DATE(c.fecha_emision) = '"+ui->dateEdit_exportar->date().toString("yyyy-MM-dd")+"'";
        str_query += " AND c.estado_item_nombre = '" + QString(ACTIVO) + "'" + ") AS c";
        str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
        str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
        str_query += " JOIN familia fam ON fam.id = prod.familia_id";
        str_query += " GROUP BY fam.id, prod.id, c.operacion_item_nombre, DATE(c.fecha_emision)"
                     ", c.nombre, c.tipo_item_nombre, c.pago_item_nombre";

        str_query += ")";

        qDebug()<<str_query<<endl;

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
                qDebug() << it.key() << ": " << it.value() << endl;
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
        qDebug()<<str_query<<endl;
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
                qDebug() << it.key() << ": " << it.value() << endl;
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
    double total_gaseosas = 0.0;
    // BEBIDAS
    {
        qDebug()<<str_query<<endl;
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
                //producto_id = query_hoy.value(9).toInt();

                if(operacion.compare(COMPRA) != 0 && operacion.compare(VENTA) != 0){

                    continue;
                }
                if(familia_nombre.compare("Pollo a la Brasa") == 0 || familia_nombre.compare("Pollo Broaster") == 0){
                    //qDebug()<<familia_nombre<<endl;
                    continue;
                }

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
                //qDebug()<<i<<endl;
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

                    //qDebug()<<categoria<<endl;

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
            for(int i=0; i<28; i++)
                rows.push_back(QVector<QString>());
            for(int i=3; i<31; i++){
                for(int j=1; j<11; j++){
                    rows[i-3].push_back(xlsx.read(i, j).toString());
                }
            }
            QList<QString> myOrderedList = QList<QString>() << "Personal"
                             << "Personal Escocesa"
                             << "Litro Inca/Coca"
                             << "Litro Escocesa"
                             << "escocesa 1/2L"
                             << "1 1/2 Litro Escocesa"
                             << "2 Litros Inca/Coca"
                             << "2 Litros Escocesa"
                             << "AGUA 1/2";
            for(int i=0; i<myOrderedList.length(); i++){
                for(int ii=0; ii<28; ii++){
                    if(rows[ii][0].compare(myOrderedList[i]) == 0){
                        rows.move(ii, i);
                    }
                }
            }
            qDebug()<<rows<<endl;
            for(int i=3; i<14; i++){
                format1.setPatternBackgroundColor(QColor(200, 255, 150));
                format1.setFontColor(QColor(Qt::black));
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
                xlsx.write('A' + QString().setNum(i), rows[i-3][0], format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                format3.setBorderStyle(QXlsx::Format::BorderThin);

                format1.setPatternBackgroundColor(QColor(255, 0, 0));
                format1.setFontColor(QColor(Qt::white));

                xlsx.write("B" + QString().setNum(i), QString().setNum(rows[i-3][1].toDouble(), ' ', 3), format1);
                xlsx.write("C" + QString().setNum(i), QString().setNum(rows[i-3][2].toDouble(), ' ', 3), format1);
                xlsx.write("D" + QString().setNum(i), QString().setNum(rows[i-3][3].toDouble(), ' ', 3), format1);
                xlsx.write("E" + QString().setNum(i), QString().setNum(rows[i-3][4].toDouble(), ' ', 3), format1);

                format1.setPatternBackgroundColor(QColor(200, 255, 150));
                format1.setFontColor(QColor(Qt::black));

                xlsx.write("F" + QString().setNum(i), QString().setNum(rows[i-3][5].toDouble(), ' ', 2), format1);
                xlsx.write("G" + QString().setNum(i), QString().setNum(rows[i-3][6].toDouble(), ' ', 2), format1);
                xlsx.write("H" + QString().setNum(i), QString().setNum(rows[i-3][7].toDouble(), ' ', 2), format1);
                xlsx.write("I" + QString().setNum(i), QString().setNum(rows[i-3][8].toDouble(), ' ', 2), format1);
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
                    qDebug() <<"hola"<<endl;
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

            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("B"+ QString().setNum(i), QString().setNum(total_gaseosas, ' ', 2), format1);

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

            qDebug()<<str_query<<endl;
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

            qDebug()<<"queda ayer: "<<queda_ayer<<endl;
            qDebug()<<"ingreso pollo_ayer: "<<ingreso_pollo_ayer<<endl;
            qDebug()<<"real brasa_ayer: "<<real_brasa_ayer<<endl;
            qDebug()<<"ingreso broaster_ayer: "<<ingreso_broaster_ayer<<endl;
            qDebug()<<"baja pollo_ayer: "<<baja_pollo_ayer<<endl;
            qDebug()<<"personal pollo_ayer: "<<personal_pollo_ayer<<endl;
            qDebug()<<"chicharron pollo_ayer: "<<chicharron_pollo_ayer<<endl;
            qDebug()<<"cortesia pollo_ayer: "<<cortesia_pollo_ayer<<endl;
            qDebug()<<"ingreso_otro_motivo_ayer: "<<ingreso_otro_motivo_ayer<<endl;
            qDebug()<<"salida_ayer: "<<salida_ayer<<endl;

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

            qDebug()<<"queda ayer: "<<queda_ayer<<endl;
            qDebug()<<"ingreso pollo: "<<ingreso_pollo<<endl;
            qDebug()<<"real brasa: "<<real_brasa<<endl;
            qDebug()<<"ingreso broaster: "<<ingreso_broaster<<endl;
            qDebug()<<"baja pollo: "<<baja_pollo<<endl;
            qDebug()<<"personal pollo: "<<personal_pollo<<endl;
            qDebug()<<"chicharron pollo: "<<chicharron_pollo<<endl;
            qDebug()<<"cortesia pollo: "<<cortesia_pollo<<endl;
            qDebug()<<"ingreso_otro_motivo: "<<ingreso_otro_motivo<<endl;
            qDebug()<<"salida: "<<salida<<endl;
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
            qDebug()<<str_query<<endl;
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
    QString name_reporte = "reporte_" + ui->dateEdit_exportar->date().toString("dd-MM-yyyy")+ ".xlsx";

    if(xlsx.saveAs(directory + "/" + name_reporte))
    {
        QProcess process;
        // machelo
        //process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office15\\EXCEL.exe\" \""
        //                     + directory + "/" + name_reporte + "\"");
        // bill mc quack caja 2
        //process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office16\\EXCEL.exe\" \""
        //                      + directory + "/" + name_reporte + "\"");

        process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                              + directory + "/" + name_reporte + "\"");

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
        QSqlQuery query;
        qDebug()<<str_query<<endl;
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


        qDebug()<<fileName_xml.c_str()<<endl;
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

        qDebug()<<command<<endl;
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

        qDebug()<<str_query<<endl;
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

            query.next();
            QString cod = query.value(0).toString();
            //QString nombre_query = query.value(1).toString();
            //QString direccion_query = query.value(2).toString();
            QString tipo_persona = query.value(3).toString();

            if(tipo_persona.compare(Persona::cliente_eventual) == 0 || tipo_persona.compare(Persona::cliente_delivery) == 0){
                cod = "";
            }
            qDebug()<<serie+"-"+numero<<endl;
            QFile file("print_caja.dat");
            if (!file.open(QFile::WriteOnly)) {
                qDebug() << "Could not open file for writing";
                return;
            }
            QDataStream out(&file);
            out.setVersion(QDataStream::Qt_4_8);

            // SELECT CHARACTER CODE TABLE PC850 MULTILINGUAL
            out << (qint64)0x001B7402;

            //SYSTEM->insertImage(out, "npedido_leal_gris.png");
            /*
            for(int j = 0; j < 4; j++){
                out<<(qint64)0x0A;
            }*/
            //qDebug()<<getchar()<<endl;
            SYSTEM->epson_lineFeed(out);


            QVector<QString> centerTexts;

            //centerTexts.push_back("RUC: 20498590587");
            //centerTexts.push_back("R. Social: POLLERIA EL POLLO LEAL E.I.R.L.");
            //centerTexts.push_back("Direccion: PZA.PLAZA UMACHIRI NRO. 402 (PARQUE ");
            //centerTexts.push_back(" UMACHIRI) AREQUIPA - AREQUIPA - MARIANO MELGAR");
            centerTexts.push_back("Mozo: _________________________________________");
            centerTexts.push_back("Mesa: _________________________________________");
            centerTexts.push_back("Piso: _________________________________________");
            //centerTexts.push_back("                                                ");
        /*
            if(str_tipo_item == str_npedido)
                centerTexts.push_back("Ticket Nota de Pedido");

            if(str_tipo_item == str_salida)
                centerTexts.push_back("Ticket Salida");
        */
            centerTexts.push_back("Numero: " + serie+"-"+numero);
            centerTexts.push_back("                                                ");
            QString nombre = "NOM CLI : " + nombre_query;
            if(nombre.length() > 48){
                int recorrido = 0;
                while(recorrido < nombre.length()) {
                    centerTexts.push_back(nombre.mid(recorrido, 48));
                    recorrido += 48;
                }

            }else{
                centerTexts.push_back(nombre);
            }


            centerTexts.push_back("Fecha: " + dt.date().toString("dd/MM/yyyy")+" "+"Hora: " + dt.time().toString("hh:mm:ss"));
            centerTexts.push_back("================================================");
            centerTexts.push_back("Cant      Unidad  Descripcion                   ");
            centerTexts.push_back("                                   P.Total      ");
            // Peso 13 P.Unit. 12 P.Total 13
            centerTexts.push_back("------------------------------------------------");

            SYSTEM->centerTexts(centerTexts, 48);

            //out << (qint64)0x1D4C0002;

            for(int i = 0; i < centerTexts.size(); i++){
                //SYSTEM->insert_left_spaces(centerTexts[i], 3);
                //SYSTEM->insert_right_spaces(centerTexts[i], 3);

                SYSTEM->epson_printText(out, centerTexts[i]);
                //SYSTEM->epson_lineFeed(out);
            }
            //SYSTEM->epson_lineFeed(out);
            double val_icbper = 0.0, total = 0.0, igv = 0.18;
            bool hay_bebidas = false;
            while(query.next()){
                QString cantidad = QString().setNum(query.value(0).toDouble(), ' ', 0);
                QString unidad = query.value(1).toString();
                QString descripcion = query.value(2).toString();
                //QString peso = ui->tableWidget->item(i, 3)->text();
                //QString p_unit = ui->tableWidget->item(i, 4)->text();
                //QString p_unit = ui->tableWidget->item(i, 4)->text();
                QString p_total = QString().setNum(query.value(3).toDouble(), ' ', 2);
                total += p_total.toDouble();

                QString icbper = QString().setNum(query.value(5).toDouble(), ' ', 2);
                val_icbper += icbper.toDouble();

                QString fam_nombre = query.value(4).toString();
                if(fam_nombre.compare("Bebidas", Qt::CaseInsensitive) == 0){
                    hay_bebidas = true;
                }
                //QString str_p_total = QString().setNum(p_total, ' ', 2);

                SYSTEM->align_left(cantidad, 10);
                SYSTEM->align_left(unidad, 8);
                SYSTEM->align_left(descripcion, 55);
                //SYSTEM->align_left(peso, 13);
                //SYSTEM->align_left(p_unit, 12);
                SYSTEM->justified(p_total, 13);

                QString text = cantidad + unidad
                        + descripcion + "          "
                        + p_total;
                SYSTEM->epson_printText(out, text);

                centerTexts.push_back("                                                ");
            }
            QString str_st = QString().setNum(total / (1.0 + igv), ' ', 2);
            SYSTEM->justified(str_st, 6);
            QString str_i = QString().setNum(total / (1.0 + igv) * igv, ' ', 2);
            SYSTEM->justified(str_i, 6);
            QString str_icbper_valtext = QString().setNum(val_icbper, ' ', 2);
            SYSTEM->justified(str_icbper_valtext, 6);
            QString str_t = QString().setNum(total-val_icbper, ' ', 2);
            SYSTEM->justified(str_t, 6);
            QString str_d = QString().setNum(delivery_query, ' ', 2);
            SYSTEM->justified(str_d, 6);
            QString str_v = QString().setNum(vuelto_query, ' ', 2);
            SYSTEM->justified(str_v, 6);
            SYSTEM->justified(str_t, 13);
            QString str_sub_total = "Sub-Total: " + str_st;
            QString str_igv = "IGV: " + str_i;
            QString str_bolsas = "Valor de bolsas: " + str_icbper_valtext;
            QString str_icbper = "Imp. de bolsas: " + str_icbper_valtext;
            QString str_total = "Total: " + str_t;
            QString str_delivery = "Delivery: " + str_d;
            QString str_vuelto = "Vuelto: " + str_v;
            QVector<QString> totales;
            totales.push_back("------------------------");
            //totales.push_back(str_sub_total);
            //totales.push_back(str_igv);
            totales.push_back(str_total);
            totales.push_back(str_bolsas);
            totales.push_back(str_icbper);

            totales.push_back("------------------------");
            totales.push_back(str_delivery);
            totales.push_back(str_vuelto);
            QString forma_de_pago = QString("Forma de Pago:" + pago_query.toUpper());
            totales.push_back(SYSTEM->centerText(forma_de_pago, 48));
            //totales.push_back(" ");
            QString clave_wifi = "*** Clave Wifi: SIN INTERNET ***";
            totales.push_back(SYSTEM->centerText(clave_wifi, 48));

            SYSTEM->rightTexts(totales, 48);

            //SYSTEM->epson_lineFeed(out);

            for(int i = 0; i < totales.size(); i++){
                SYSTEM->epson_printText(out, totales[i]);
                //SYSTEM->epson_lineFeed(out);
            }
            //SYSTEM->epson_lineFeed(out);

            //SYSTEM->insertImage(out, "footer.png");

            SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("PAGOS LLAMAR A: CRISS: 967252119")));
            //SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("")));
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("\"'Cambiar a Boleta o Factura'\""), 48));
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Programador de Sistemas: 953627684"), 48));


            /*
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            */

            //SYSTEM->epson_paperCut(out);


            {


                if(hay_bebidas){

                    SYSTEM->epson_printText(out, SYSTEM->centerText(QString("BEBIDAS"), 48));
                    SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Numero: " + serie+"-"+numero), 48));
                    SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Fecha: " + dt.date().toString("dd/MM/yyyy")+" "+"Hora: " + dt.time().toString("hh:mm:ss")), 48));
                    SYSTEM->epson_printText(out, SYSTEM->centerText(QString("================================================"), 48));
                    SYSTEM->epson_paperCut(out);
                    SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Cant      Unidad  Descripcion                   "), 48));
                    SYSTEM->epson_printText(out, SYSTEM->centerText(QString("                                   P.Total      "), 48));

                    SYSTEM->epson_printText(out, SYSTEM->centerText(QString("------------------------------------------------"), 48));

                    double total = 0.0, igv = 0.18;
                    query.seek(-1);
                    query.next();
                    query.next();

                    while(query.next()){

                        QString cantidad = QString().setNum(query.value(0).toDouble(), ' ', 0);
                        QString unidad = query.value(1).toString();
                        QString descripcion = query.value(2).toString();
                        qDebug()<<descripcion<<endl;
                        //QString peso = ui->tableWidget->item(i, 3)->text();
                        //QString p_unit = ui->tableWidget->item(i, 4)->text();
                        QString p_total = QString().setNum(query.value(3).toDouble(), ' ', 2);
                        //total += p_total.toDouble();

                        QString categoria = query.value(4).toString();

                        if(categoria.compare("bebidas", Qt::CaseInsensitive) != 0) continue;

                        total += p_total.toDouble();

                        SYSTEM->align_left(cantidad, 10);
                        SYSTEM->align_left(unidad, 8);
                        SYSTEM->align_left(descripcion, 55);
                        SYSTEM->justified(p_total, 13);

                        QString text = cantidad + unidad
                                + descripcion + "          "
                                + p_total;
                        SYSTEM->epson_printText(out, text);

                        //centerTexts.push_back("                                                ");
                    }
                    QVector<QString> totales;

                    QString str_t = QString().setNum(total, ' ', 2);
                    SYSTEM->justified(str_t, 6);

                    QString str_total = "Total: " + str_t;

                    totales.push_back("------------------------");
                    totales.push_back(str_total);
                    totales.push_back("------------------------");


                    SYSTEM->rightTexts(totales, 48);

                    //SYSTEM->epson_lineFeed(out);

                    for(int i = 0; i < totales.size(); i++){
                        SYSTEM->epson_printText(out, totales[i]);
                        //SYSTEM->epson_lineFeed(out);
                    }

                    SYSTEM->epson_lineFeed(out);
                    SYSTEM->epson_lineFeed(out);
                    SYSTEM->epson_lineFeed(out);

                    SYSTEM->epson_paperCut(out);

                    //SYSTEM->insertImage(out, "npedido_leal_gris.png");


                }else{

                    SYSTEM->epson_lineFeed(out);
                    SYSTEM->epson_lineFeed(out);
                    SYSTEM->epson_lineFeed(out);

                    SYSTEM->epson_paperCut(out);

                    //SYSTEM->insertImage(out, "npedido_leal_gris.png");
                }
            }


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

            //app_dir = QDir::fromNativeSeparators(app_dir);

            //QString lpt_print = QDir::fromNativeSeparators("\\\\localhost\\caja001");
            //QString lpt_print = "\"\\\\localhost\\Caja 01\"";
            QString lpt_print = "\\\\localhost\\caja001";

            //FILE * pFile;
            //char buffer[] = { (char)0x0a };
            //pFile = fopen ("c:\\test.txt", "wb");
            //fwrite (buffer , sizeof(char), sizeof(buffer), pFile);
            //fclose (pFile);
            //system(command.toStdString().c_str());

            //QProcess *myProcess = new QProcess();
            QString command = "copy /b " + app_dir
                                + " " + lpt_print + " < nul";

            /*
            QStringList arguments = QStringList();
            arguments << argument_1;
            connect(myProcess, SIGNAL(started())
                , this, SLOT(on_myProccess_started()));
            connect(myProcess, SIGNAL(finished(int, QProcess::ExitStatus))
                , this, SLOT(on_myProccess_finished(int, QProcess::ExitStatus)));
        */
            //WinExec(command.toStdString().c_str(), SW_HIDE);
            //ShellExecuteA(0, "open", "cmd.exe", command.toStdString().c_str(), 0, SW_HIDE);

            qDebug() << command << endl;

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

            QProcess::execute(command);
        }
    }

    if(operacion.compare(VENTA) == 0 && (documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0
                                         || documento.compare(NCREDITO) == 0)){
        QString id = ui->tableWidget->item(item->row(), 0)->text();

        QString str_query;
        str_query = "(SELECT serie, numero, fecha_emision, delivery, vuelto, pago_item_nombre, direccion, nombre FROM comprobante WHERE id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT per.cod, per.nombre, per.direccion, per.tipo_item_nombre, '', '', '', '' FROM comprobante_has_persona com_h_per";
        str_query += " JOIN persona per ON per.cod = com_h_per.persona_cod";
        str_query += " WHERE com_h_per.comprobante_id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT com_h_prod.cantidad, 'UND', prod.nombre, com_h_prod.precio, com_h_prod.icbper, '', '', '' FROM comprobante_has_producto com_h_prod";
        str_query += " JOIN producto prod ON prod.id = com_h_prod.producto_id";
        str_query += " WHERE com_h_prod.comprobante_id='"+id+"')";

        QSqlQuery query;

        qDebug()<<str_query<<endl;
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

            query.next();
            QString cod = query.value(0).toString();
            //QString nombre_query = query.value(1).toString();
            //QString direccion_query = query.value(2).toString();
            QString tipo_persona = query.value(3).toString();

            if(tipo_persona.compare(Persona::cliente_eventual) == 0 || tipo_persona.compare(Persona::cliente_delivery) == 0){
                cod = "";
            }
            qDebug()<<serie+"-"+numero<<endl;
            QFile file("print_epson.dat");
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

            // SELECT CHARACTER CODE TABLE PC850 MULTILINGUAL
            //out << (qint64)0x001B7440;

            SYSTEM->insertImage(out, "npedido_leal_gris_epson.png");
            /*
            for(int j = 0; j < 4; j++){
                out<<(qint64)0x0A;
            }*/
            //qDebug()<<getchar()<<endl;
            SYSTEM->epson_lineFeed(out);

            QVector<QString> centerTexts;
            centerTexts.push_back("RUC: 20498590587");
            centerTexts.push_back("R. Social: POLLERIA EL POLLO LEAL E.I.R.L.");
            centerTexts.push_back("Direccion: PZA.PLAZA UMACHIRI");
            centerTexts.push_back(" NRO. 402 (PARQUE UMACHIRI)");
            centerTexts.push_back(" AREQUIPA - AREQUIPA - MARIANO MELGAR");
            centerTexts.push_back("                                          ");
            centerTexts.push_back("                                          ");

            if(documento.compare("Boleta") == 0){
                centerTexts.push_back("BOLETA ELECTRONICA");
                centerTexts.push_back("                                          ");

                centerTexts.push_back("Serie-Nro: " + serie + "-" + numero);
                if(cod.length() == 8){
                    centerTexts.push_back("DNI: "+cod);
                }
                QString nombre = "Nombre: " + nombre_query;
                nombre.replace("\t", " ");
                nombre.replace("\n", " ");
                nombre.replace("\r", " ");

                if(nombre.length() > 42){
                    int recorrido = 0;
                    while(recorrido < nombre.length()) {
                        if(nombre[recorrido+42-1] == ' '){
                            centerTexts.push_back(nombre.mid(recorrido, 42));
                            recorrido += 42;
                        }else{
                            if(nombre[recorrido+42] == ' '){
                                centerTexts.push_back(nombre.mid(recorrido, 42));
                                recorrido += 42;
                            }else{
                                int i = recorrido+42-2, count=0;
                                while(nombre[i] != ' '){
                                    i--;
                                    count++;
                                }
                                if(count == 41){
                                    centerTexts.push_back(nombre.mid(recorrido, 42));
                                    recorrido += 42;
                                }else{
                                    centerTexts.push_back(nombre.mid(recorrido, 42-count-1));
                                    recorrido += 42-count-1;
                                }
                            }
                        }

                    }

                }else{
                    centerTexts.push_back(nombre);
                }
            }
            if(documento.compare("Factura") == 0){
                centerTexts.push_back("FACTURA ELECTRONICA");
                centerTexts.push_back("                                          ");
                centerTexts.push_back("Serie-Nro: " + serie + "-" + numero);

                centerTexts.push_back("RUC: " + cod);

                QString nombre = "Razon S.: " + nombre_query;
                nombre.replace("\t", " ");
                nombre.replace("\n", " ");
                nombre.replace("\r", " ");

                if(nombre.length() > 42){
                    int recorrido = 0;
                    while(recorrido < nombre.length()) {
                        if(nombre[recorrido+42-1] == ' '){
                            centerTexts.push_back(nombre.mid(recorrido, 42));
                            recorrido += 42;
                        }else{
                            if(nombre[recorrido+42] == ' '){
                                centerTexts.push_back(nombre.mid(recorrido, 42));
                                recorrido += 42;
                            }else{
                                int i = recorrido+42-2, count=0;
                                while(nombre[i] != ' '){
                                    i--;
                                    count++;
                                }
                                if(count == 41){
                                    centerTexts.push_back(nombre.mid(recorrido, 42));
                                    recorrido += 42;
                                }else{
                                    centerTexts.push_back(nombre.mid(recorrido, 42-count-1));
                                    recorrido += 42-count-1;
                                }
                            }
                        }

                    }

                }else{
                    centerTexts.push_back(nombre);
                }
            }
            if(documento.compare(NCREDITO) == 0){
                centerTexts.push_back("NOTA DE CREDITO");
                centerTexts.push_back("                                          ");

                centerTexts.push_back("Serie-Nro: " + serie + "-" + numero);

                QString nombre;
                if(cod.length() == 11){
                    centerTexts.push_back("RUC: " + cod);

                    nombre = "Razon S.: " + nombre_query;
                }
                if(cod.length() == 8){
                    centerTexts.push_back("DNI: " + cod);

                    nombre = "Nombre: " + nombre_query;
                }
                if(cod.length() == 0){
                    nombre = "Nombre: " + nombre_query;
                }
                nombre.replace("\t", " ");
                nombre.replace("\n", " ");
                nombre.replace("\r", " ");

                if(nombre.length() > 42){
                    int recorrido = 0;
                    while(recorrido < nombre.length()) {
                        if(nombre[recorrido+42-1] == ' '){
                            centerTexts.push_back(nombre.mid(recorrido, 42));
                            recorrido += 42;
                        }else{
                            if(nombre[recorrido+42] == ' '){
                                centerTexts.push_back(nombre.mid(recorrido, 42));
                                recorrido += 42;
                            }else{
                                int i = recorrido+42-2, count=0;
                                while(nombre[i] != ' '){
                                    i--;
                                    count++;
                                }
                                if(count == 41){
                                    centerTexts.push_back(nombre.mid(recorrido, 42));
                                    recorrido += 42;
                                }else{
                                    centerTexts.push_back(nombre.mid(recorrido, 42-count-1));
                                    recorrido += 42-count-1;
                                }
                            }
                        }

                    }

                }else{
                    centerTexts.push_back(nombre);
                }
            }

            QString direccion = "Direccion: " + direccion_query;
            direccion.replace("\t", " ");
            direccion.replace("\n", " ");
            direccion.replace("\r", " ");

            if(direccion.length() > 42){
                int recorrido = 0;
                while(recorrido < direccion.length()) {
                    if(direccion[recorrido+42-1] == ' '){
                        centerTexts.push_back(direccion.mid(recorrido, 42));
                        recorrido += 42;
                    }else{
                        if(direccion[recorrido+42] == ' '){
                            centerTexts.push_back(direccion.mid(recorrido, 42));
                            recorrido += 42;
                        }else{
                            int i = recorrido+42-2, count=0;
                            while(direccion[i] != ' '){
                                i--;
                                count++;
                            }
                            if(count == 41){
                                centerTexts.push_back(direccion.mid(recorrido, 42));
                                recorrido += 42;
                            }else{
                                centerTexts.push_back(direccion.mid(recorrido, 42-count-1));
                                recorrido += 42-count-1;
                            }
                        }
                    }

                }

            }else{
                centerTexts.push_back(direccion);
            }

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

                /*
                if(documento.compare("Boleta") == 0){
                    if(descripcion.compare("Bolsa") == 0){
                        val_p_total_bolsa = p_total.toDouble();
                        continue;
                    }
                }*/
                //double p_total = ui->tableWidget->item(i, 5)->text().toDouble();
                //QString str_p_total = QString().setNum(p_total, ' ', 2);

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
            //if(documento.compare("Boleta") == 0){
            //    str_t = QString().setNum(total - val_p_total_bolsa, ' ', 2);
            //    SYSTEM->justified(str_t, 6);
            //}else{
                str_t = QString().setNum(total+val_icbper, ' ', 2);
                SYSTEM->justified(str_t, 6);
            //}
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
            totales.push_back(str_total);
            totales.push_back("------------------------");
            totales.push_back(str_delivery);
            totales.push_back(str_vuelto);

            /*
            if(documento.compare("Boleta") == 0){
                totales.push_back("------------------------");
                query.seek(1);
                while(query.next()){
                    QString cantidad = QString().setNum(query.value(0).toDouble(), ' ', 0);
                    QString unidad = query.value(1).toString();
                    QString descripcion = query.value(2).toString();
                    QString p_total = QString().setNum(query.value(3).toDouble(), ' ', 2);
                    QString icbper = QString().setNum(query.value(4).toDouble(), ' ', 2);

                    if(descripcion.compare("Bolsa") != 0){
                        continue;
                    }

                    //double p_total = ui->tableWidget->item(i, 5)->text().toDouble();
                    //QString str_p_total = QString().setNum(p_total, ' ', 2);

                    SYSTEM->align_left(cantidad, 10);
                    SYSTEM->align_left(unidad, 8);
                    SYSTEM->align_left(descripcion, 49);
                    //SYSTEM->align_left(peso, 13);
                    //SYSTEM->align_left(p_unit, 12);
                    SYSTEM->justified(p_total, 13);

                    QString text = cantidad + unidad
                            + descripcion + "    "
                            + p_total;
                    totales.push_back(text.mid(0, 42));
                    totales.push_back(text.mid(42, 42));
                    totales.push_back("------------------------");
                    QString str_icbper = "ICBPER: " + icbper;
                    QString str_total = "Total: " + p_total;
                    totales.push_back(str_total);
                    totales.push_back(str_icbper);
                    totales.push_back("------------------------");

                    centerTexts.push_back("                                    ");
                }

            }*/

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
            qDebug()<<"ANTES DE DOM"<<endl;
            //SYSTEM->epson_lineFeed(out);

            //SYSTEM->insertImage(out, "footer.png");

            SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("PAGOS LLAMAR A: CRISS: 967252119")));
            //SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("")));
            str_query = "SELECT digestValue FROM comprobante_data WHERE comprobante_id='"+id+"'";

            QString str_digestValue;
            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){
                if(query.next()){
                    str_digestValue = query.value(0).toString();
                }
            }

            qDebug()<<"DigestValue: "<<str_digestValue<<endl;

            if(str_digestValue.compare("") != 0)
                SYSTEM->epson_printText(out, SYSTEM->centerText(str_digestValue, 42));
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("\"'Cambiar a Boleta o Factura'\""), 48));

            SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Para descargar su comprobante"), 42));
            SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Ingrese a \"www.elpolloleal.com\""), 42));
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Programador de Sistemas: 953627684"), 42));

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

            //app_dir = QDir::fromNativeSeparators(app_dir);

            //QString lpt_print = QDir::fromNativeSeparators("\\\\localhost\\caja001");
            QString lpt_print = "\"\\\\localhost\\EPSON TM-T88V Receipt\"";
            //QString lpt_print = "\\\\localhost\\caja001";

            //FILE * pFile;
            //char buffer[] = { (char)0x0a };
            //pFile = fopen ("c:\\test.txt", "wb");
            //fwrite (buffer , sizeof(char), sizeof(buffer), pFile);
            //fclose (pFile);
            //system(command.toStdString().c_str());

            //QProcess *myProcess = new QProcess();
            QString command = "copy /b " + app_dir
                                + " " + lpt_print + " < nul";

            /*
            QStringList arguments = QStringList();
            arguments << argument_1;
            connect(myProcess, SIGNAL(started())
                , this, SLOT(on_myProccess_started()));
            connect(myProcess, SIGNAL(finished(int, QProcess::ExitStatus))
                , this, SLOT(on_myProccess_finished(int, QProcess::ExitStatus)));
        */
            //WinExec(command.toStdString().c_str(), SW_HIDE);
            //ShellExecuteA(0, "open", "cmd.exe", command.toStdString().c_str(), 0, SW_HIDE);

            //QMessageBox::information(this, "informacion", command,"aceptar");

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
            qDebug()<<command<<endl;

            //file.setFileName(fileName_xml.c_str());
            //file.remove();
            QProcess::execute(command);

        }

    }
}

void ComprobanteBuscar::on_pushButton_exportar_conta_clicked()
{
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
    process->start("taskkill /F /IM EXCEL.exe");
    connect(process, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(on_myProccess_conta_finished(int,QProcess::ExitStatus)));
}

void ComprobanteBuscar::on_myProccess_conta_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QString name_reporte = "reporte_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";

    if(saveAsReporteConta())
    {
        QProcess process;
        // machelo
        process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office15\\EXCEL.exe\" \""
                              + directory + "/" + name_reporte + "\"");
        // bill mc quack caja 2
        //process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office16\\EXCEL.exe\" \""
        //                      + directory + "/" + name_reporte + "\"");

        //QDesktopServices::openUrl(QUrl(directory + "/reporte.xlsx"));
        //process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
        //                      + directory + "/" + name_reporte + "\"");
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
    qDebug() << str_query << endl;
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
            qDebug()<<familia_id<<endl;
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
            qDebug()<<producto_nombre<<endl;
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
                qDebug()<<cantidad<<endl;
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

    }break;
    }

    /*
    QDate item_date = QDateTime::fromString(ui->tableWidget->item(item->row(), 7)->text(), "dd-MM-yyyy hh:mm:ss").date();
    qDebug()<<item_date<<endl;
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


        SmtpClient smtp("smtp.gmail.com", 465, SmtpClient::SslConnection);

        // We need to set the username (your email address) and the password
        // for smtp authentification.

        smtp.setUser("elpolloleal1@gmail.com");
        smtp.setPassword("nArputo5");


        MimeMessage message;

        message.setSender(new EmailAddress("elpolloleal1@gmail.com", "EL POLLO LEAL"));
        QString name_reporte = "reporte_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";
        message.addRecipient(new EmailAddress("el_pollo_leal_1@hotmail.com", "Hola"));
        message.addRecipient(new EmailAddress("maveca@hotmail.com", "Hola"));

        //QString s_n = ui->tableWidget->item(item->row(), 2)->text();
        message.setSubject("Reporte Contable");

        // Now we need to create a MimeHtml object for HTML content
        message.addPart(new MimeAttachment(new QFile(directory+"/"+name_reporte)));

           // the file type can be setted. (by default is application/octet-stream)
        //attachment.setContentType("application/pdf");


        // Now the email can be sended

        smtp.connectToHost();
        smtp.login();

        if(smtp.sendMail(message)){
            QMessageBox::information(this, "Informacion", "Ya esta", "Aceptar");
        }else{
            QMessageBox::warning(this, "Advertencia", "Hubo algun error y no pude enviar el correo", "Aceptar");
        }
        smtp.quit();
    }else{
        QMessageBox::warning(this, "ADvertencia", "No se pudo guardar el EXCEL", "Aceptar");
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

    SmtpClient smtp("smtp.gmail.com", 465, SmtpClient::SslConnection);

    // We need to set the username (your email address) and the password
    // for smtp authentification.

    smtp.setUser("elpolloleal1@gmail.com");
    smtp.setPassword("nArputo5");


    MimeMessage message;

    message.setSender(new EmailAddress("elpolloleal1@gmail.com", "EL POLLO LEAL"));
    message.addRecipient(new EmailAddress(ui->lineEdit_correo->text(), nombre));

    QString s_n = ui->tableWidget->item(item->row(), 2)->text();
    message.setSubject("Comprobante Electrónico de Serie y Número: "+s_n);

    QString code_doc;
    if(documento.compare(BOLETA) == 0)
        code_doc = "03";
    if(documento.compare(FACTURA) == 0)
        code_doc = "01";
    if(documento.compare(NCREDITO) == 0)
        code_doc = "07";
    QString str_ruc = "20498590587";
    QString fileName_pdf = QString(str_ruc+"-"+code_doc+"-"+s_n+".PDF");
    QString fileName_xml = QString(str_ruc+"-"+code_doc+"-"+s_n+".XML");
    QString fileName_zip = QString(str_ruc+"-"+code_doc+"-"+s_n+".ZIP");

    // Now we need to create a MimeHtml object for HTML content
    message.addPart(new MimeAttachment(new QFile(fileName_pdf)));
    message.addPart(new MimeAttachment(new QFile(fileName_xml)));

       // the file type can be setted. (by default is application/octet-stream)
    //attachment.setContentType("application/pdf");


    // Now the email can be sended

    smtp.connectToHost();
    smtp.login();

    if(smtp.sendMail(message)){
        QFile file;
        file.setFileName(fileName_xml);
        if(!file.remove())return;
        file.setFileName(fileName_zip);
        if(!file.remove())return;
        file.setFileName(fileName_pdf);
        if(!file.remove())return;
        QString id = ui->tableWidget->item(item->row(), 0)->text();
        QString str_query = "UPDATE comprobante SET email='"+ui->lineEdit_correo->text()+"', enviado_email=1 WHERE id="+id;
        QSqlQuery query;
        if(query.exec(str_query)){
            ui->label_email->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/check.jpg")));
        }
        QMessageBox::information(this, "Informacion", "Ya esta", "Aceptar");
    }else{

        QFile file;
        file.setFileName(fileName_xml);
        if(!file.remove())return;
        file.setFileName(fileName_zip);
        if(!file.remove())return;
        file.setFileName(fileName_pdf);
        if(!file.remove())return;
        QString id = ui->tableWidget->item(item->row(), 0)->text();
        QString str_query = "UPDATE comprobante SET email='"+ui->lineEdit_correo->text()+"', enviado_email=1 WHERE id="+id;
        QSqlQuery query;
        if(query.exec(str_query)){
            ui->label_email->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/check.jpg")));
        }
        QMessageBox::warning(this, "Advertencia", "Hubo algun error y no pude enviar el correo", "Aceptar");
    }
    smtp.quit();
}
void ComprobanteBuscar::on_tableWidget_itemClicked(QTableWidgetItem *item)
{

    QString id = ui->tableWidget->item(item->row(), 0)->text();
    QString str_query = "SELECT email, enviado_email FROM comprobante WHERE id="+id;
    QSqlQuery query;
    qDebug()<<str_query<<endl;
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

    QString str_query = "(SELECT c.nombre, c.serie, c.numero, c.fecha_emision, c.direccion";
    str_query += ", c.pago_item_nombre, c.estado_item_nombre, c.operacion_item_nombre";
    str_query += ", c.tipo_item_nombre, c.estado_sunat, c.estado_nube, c.responseCode";
    str_query += ", c2.id, c2.serie, c2.numero, c.motivo, c.telefono, c.email";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_comprobante ch ON ch.comprobante_id = c.id";
    str_query += " LEFT JOIN comprobante c2 ON ch.comprobante_id1 = c2.id";
    str_query += " WHERE c.id="+id+")";
    str_query += "UNION ALL";
    str_query += "(SELECT ch.persona_cod, per.tipo_item_nombre, '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', '', '', '' FROM comprobante_has_persona ch";
    str_query += " JOIN persona per ON ch.persona_cod = per.cod";
    str_query += " WHERE ch.comprobante_id="+id+")";
    str_query += "UNION ALL";
    /*
    str_query += "(SELECT cd.digestValue, cd.signatureValue, '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', '' FROM comprobante_data cd";
    str_query += " WHERE cd.comprobante_id="+id+")";
    str_query += "UNION ALL";*/
    str_query += "(SELECT fam.nombre, ch.cantidad, ch.precio, ch.icbper";
    str_query += ", ch.nombre, prod.id, '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', '' FROM comprobante_has_producto ch";
    str_query += " JOIN producto prod ON ch.producto_id = prod.id";
    str_query += " JOIN familia fam ON prod.familia_id = fam.id";
    str_query += " WHERE ch.comprobante_id="+id+" GROUP BY ch.id)";

    QSqlQuery query;

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        SoapSunatCall obj;
        obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
        obj.set_str_keyfile((char *)"mykey.pem");
        obj.set_str_password((char *)"Leal20587domingo");
        obj.set_str_cafile((char *)"myca.pem");
        obj.set_str_certfile((char *)"mycert.pem");
        obj.set_str_sec_username((char *)"20498590587ELBIBAM6");
        obj.set_str_sec_password((char *)"nArputo-");
        QString str_ruc = "20498590587";

        //generarPDF(id, query);

        query.seek(-1);

        if(!query.next()) return;

        QString per_nombre = query.value(0).toString();
        QString str_serie = query.value(1).toString();
        QString str_numero = query.value(2).toString();
        QDateTime dt = query.value(3).toDateTime();
        QString per_direccion = query.value(4).toString();
        QString operacion_com = query.value(7).toString();
        QString tipo_com = query.value(8).toString();
        QString responseCode = query.value(11).toString();
        QString str_serie_ref = query.value(13).toString();
        QString str_numero_ref = query.value(14).toString();
        QString str_motivo = query.value(15).toString();
        QString str_telefono = query.value(16).toString();
        QString str_email = query.value(17).toString();

        string fileName_zip = "";
        string fileName_xml = "";

        if(operacion_com.compare(VENTA) != 0)return;

        if(!query.next()) return;

        QString per_cod = query.value(0).toString();
        if(per_cod.compare("00000002") == 0){
            per_cod = "";
        }

        //if(!query.next()) return;
        bool hasParrilla = false;
        double val_cantidad = 0.0, val_p_total = 0.0, val_icbper = 0.0;
        double total = 0.0;
        QVector<QString> v_categoria, v_cantidad, v_precio, v_icbper, v_nombre, v_id;
        while(query.next()){
            QString fam_nombre = query.value(0).toString();
            double cantidad = query.value(1).toDouble();
            double precio = query.value(2).toDouble();
            double icbper = query.value(3).toDouble();
            QString prod_nombre = query.value(4).toString();
            QString prod_id = query.value(5).toString();

            if(prod_nombre.compare("Res a la Parrilla") == 0 || prod_nombre.compare("Lechon a la Parrilla") == 0
                    || prod_nombre.compare("Pechuga a la Parrilla") == 0){
                val_cantidad += cantidad;
                val_p_total += precio;
                val_icbper += icbper;
                hasParrilla = true;
                continue;
            }

            v_categoria.push_back(fam_nombre);
            v_cantidad.push_back(QString().setNum(cantidad, ' ', 2));
            v_precio.push_back(QString().setNum(precio, ' ', 2));
            v_icbper.push_back(QString().setNum(icbper, ' ', 2));
            v_nombre.push_back(prod_nombre);
            v_id.push_back(prod_id);

            total += precio;
        }
        if(hasParrilla){
            QString categoria = "Parrillas";
            QString cantidad = QString().setNum(val_cantidad, ' ', 0);
            QString unidad = "UND";
            QString descripcion = "Parrilla";

            QString p_total = QString().setNum(val_p_total, ' ', 2);
            QString icbper = QString().setNum(val_icbper, ' ', 2);

            v_categoria.push_back(categoria);
            v_cantidad.push_back(cantidad);
            v_precio.push_back(p_total);
            v_icbper.push_back(icbper);
            v_nombre.push_back(descripcion);
            v_id.push_back("1");
            total += p_total.toDouble();
        }

        if(tipo_com.compare(NCREDITO) == 0){
            fileName_zip = QString(str_ruc+"-"+"07"+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
            fileName_xml = QString(str_ruc+"-"+"07"+"-"+str_serie+"-"+str_numero+".XML").toStdString();

            QFile file(QString(fileName_xml.c_str()));
            file.remove();
            if(!SYSTEM->create_ncredito(id, str_serie, str_numero
                                      , str_serie_ref, str_numero_ref
                                      , responseCode, str_motivo
                                      , total, dt, per_cod
                                      , per_nombre, per_direccion, str_telefono, str_email
                                      , v_categoria, v_cantidad, v_precio
                                      , v_icbper, v_nombre, v_id)){
                return;
            }else{
                obj.set_str_id_signature((char *)"SignatureST");
            }
        }
        if(tipo_com.compare(BOLETA) == 0){
            fileName_zip = QString(str_ruc+"-"+"03"+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
            fileName_xml = QString(str_ruc+"-"+"03"+"-"+str_serie+"-"+str_numero+".XML").toStdString();

            QFile file(QString(fileName_xml.c_str()));
            file.remove();

            if(!SYSTEM->create_boleta(id, str_serie, str_numero
                                      , total, dt, per_cod
                                      , per_nombre, per_direccion, str_telefono, str_email
                                      , v_categoria, v_cantidad, v_precio
                                      , v_icbper, v_nombre, v_id)){
                return;
            }else{
                obj.set_str_id_signature((char *)"SignatureKG");
            }
        }
        // ////////////////////////////////////////////////////////////////////////////////////
        if(tipo_com.compare(FACTURA) == 0){
            fileName_zip = QString(str_ruc+"-"+"01"+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
            fileName_xml = QString(str_ruc+"-"+"01"+"-"+str_serie+"-"+str_numero+".XML").toStdString();

            QFile file(QString(fileName_xml.c_str()));
            file.remove();
            if(!SYSTEM->create_factura(id, str_serie, str_numero
                                      , total, dt, per_cod
                                      , per_nombre, per_direccion, str_telefono, str_email
                                      , v_categoria, v_cantidad, v_precio
                                      , v_icbper, v_nombre, v_id)){
                return;
            }else{
                obj.set_str_id_signature((char *)"SignatureSP");
            }

        }
        obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
        obj.set_str_zip_xml_out_filename((char *)"res.zip");
        obj.set_str_xml_file((char *)fileName_xml.c_str());

        if(obj.xmlDSig() < 0){
            QMessageBox::information(this, "Informacion", "No se puede firmar el documento","Aceptar");
            return;
        }else{
            qDebug() << "Se firmo el doc" << endl;
        }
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
            app_dir.replace("/","\\");
            QString str_zip_dir = "\"" + app_dir + "\\"+QString(fileName_zip.c_str())+"\"";

            QString command = "\"c:\\Program Files\\7-Zip\\7z.exe\" a -tzip"
                              " "+str_zip_dir+" "+QString(fileName_xml.c_str());

            qDebug()<<command<<endl;
            QProcess process;
            process.start(command);
            //QProcess::execute(command);
            process.waitForFinished();

            QFile file(QString(fileName_zip.c_str()));
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
                return;
            }
            file.close();
        }

        QString str_content = "";
        {
            QFile file(QString(fileName_xml.c_str()));
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
                return;
            }

            QXmlStreamReader xml_reader(&file);

            str_content = xml_reader.device()->readAll().toStdString().c_str();
            qDebug()<<str_content<<endl;

            file.close();
        }
        QString digestValue, signatureValue;
        {
            QDomDocument dom;
            QFile file(QString(fileName_xml.c_str()));
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){

                return;
            }
            if (!dom.setContent(&file)) {
                file.close();
                return;
            }

            // print out the element names of all elements that are direct children
            // of the outermost element.
            QDomElement root = dom.firstChildElement("Invoice");
            QDomNodeList items = root.elementsByTagName("ext:UBLExtensions");
            QDomNode itemnode = items.at(1);

            items = root.elementsByTagName("DigestValue");
            itemnode = items.at(0);

            QString str_digestValue;
            if(itemnode.isElement()){
                QDomElement iteme = itemnode.toElement();
                str_digestValue = iteme.text();
                digestValue = str_digestValue;
            }

            qDebug()<<"DigestValue: "<<str_digestValue<<endl;

            // print out the element names of all elements that are direct children
            // of the outermost element.
            root = dom.firstChildElement("Invoice");
            items = root.elementsByTagName("ext:UBLExtensions");
            itemnode = items.at(1);

            items = root.elementsByTagName("SignatureValue");
            itemnode = items.at(0);

            QString str_signatureValue;
            if(itemnode.isElement()){
                QDomElement iteme = itemnode.toElement();
                str_signatureValue = iteme.text();
                signatureValue = str_signatureValue;
            }
            qDebug()<<str_signatureValue<<endl;
            //QString str_send_xml = dom.toString(-1);
            //qDebug()<<"str_send_xml: "<<str_send_xml.mid(0,200)<<endl;

            /*
            file.setFileName(fileName_xml.c_str());
            if(!file.remove())return;
            file.setFileName(fileName_zip.c_str());
            if(!file.remove())return;
            */

        }
        if(str_content.compare("") == 0){
            //qDebug()<<str_content<<endl;
            return;
        }
        str_content = SYSTEM->replace_quotes(str_content);
        str_query = "SELECT id FROM comprobante_data WHERE comprobante_id="+id;
        if(query.exec(str_query)){
            if(query.next()){
                str_query = "UPDATE comprobante_data SET";
                str_query += " xmlContent = '"+str_content+"'";
                str_query += ", xmlResponse = ''";
                str_query += ", digestValue = '"+digestValue+"'";
                str_query += ", signatureValue= '"+signatureValue+"'";
                str_query += " WHERE comprobante_id = "+id;

                str_query += "&&END_QUERY&&";
                SYSTEM->multiple_query(str_query);
                if(query.exec(str_query)){
                    //QMessageBox::information(this, "Informacion", "ok", "Aceptar");
                }else{
                    QMessageBox::critical(this, "Error", "no se pudo", "Aceptar");
                }
            }else{
                str_query = "INSERT INTO comprobante_data(comprobante_id, xmlContent, xmlResponse, digestValue, signatureValue)";
                str_query += "VALUES("+id+", '"+str_content+"', '', '"+digestValue+"', '"+signatureValue+"')";
                str_query += "&&END_QUERY&&";
                SYSTEM->multiple_query(str_query);
                if(query.exec(str_query)){
                    //QMessageBox::information(this, "Informacion", "ok", "Aceptar");
                }else{
                    QMessageBox::critical(this, "Error", "no se pudo", "Aceptar");
                }
            }
        }else{
            QMessageBox::critical(this, "Error", "no se pudo", "Aceptar");
        }
    }
}
void ComprobanteBuscar::print_pdf()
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
        str_query += ", c.direccion, c.nombre, cd.digestValue, '', 0";
        str_query += " FROM comprobante c LEFT JOIN comprobante_data cd ON c.id = cd.comprobante_id WHERE c.id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT per.cod, per.nombre, per.direccion, per.tipo_item_nombre, '', '', '', '', '', '', '' FROM comprobante_has_persona com_h_per";
        str_query += " JOIN persona per ON per.cod = com_h_per.persona_cod";
        str_query += " WHERE com_h_per.comprobante_id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT com_h_prod.cantidad, 'UND', com_h_prod.nombre, com_h_prod.precio, prod.codigo, com_h_prod.icbper, '', '', '', '', '' FROM comprobante_has_producto com_h_prod";
        str_query += " JOIN producto prod ON prod.id = com_h_prod.producto_id";
        str_query += " WHERE com_h_prod.comprobante_id='"+id+"')";
        QSqlQuery query;

        qDebug()<<str_query<<endl;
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

            QString str_ruc = "20498590587";

            QString fileName = QString("VENTAS.PDF");
            if(documento.compare(BOLETA) == 0){
                fileName = QString(str_ruc+"-"+"03"+"-"+serie+"-"+numero+".PDF");
            }
            if(documento.compare(FACTURA) == 0){
                fileName = QString(str_ruc+"-"+"01"+"-"+serie+"-"+numero+".PDF");
            }
            if(documento.compare(NCREDITO) == 0){
                fileName = QString(str_ruc+"-"+"07"+"-"+serie+"-"+numero+".PDF");
            }
            QFile file(fileName);
            file.remove();
            QPrinter printer(QPrinter::HighResolution);

            printer.setOutputFormat(QPrinter::PdfFormat);
            printer.setOutputFileName(fileName);
            //printer.setResolution(524);
            printer.setPageSize(QPageSize(QPageSize::A4));

            //printer.setFullPage(true);
            printer.setPageMargins(QMarginsF(0, 0, 0, 0));

            QPainter painter;
            painter.begin(&printer);

            QPen myPen(Qt::black, 2, Qt::SolidLine);
            painter.setPen(myPen);

            float posX = 450.0F;
            float posY = 450.0F;

            painter.drawImage(QRectF(posX, posY, 6500.0f, 2400.0f),
                             QImage(":/new/Iconos/logo.png"));

            QFont font;
            painter.drawRect(QRectF(posX + 6500.0F + 150.0F, posY, 2350.0f, 2400.0f));

            font.setFamily("Times New Roman");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(true);
            painter.setFont(font);



            QString temp_documento;

            if(documento.compare(TICKET) == 0){
                temp_documento = "Pre-Venta";
            }
            if(documento.compare(BOLETA) == 0){
                temp_documento = QString()+BOLETA;
                painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+750.0F, 2350.0f, 200.0f),
                                 Qt::AlignCenter, "ELECTRONICA");
            }
            if(documento.compare(FACTURA) == 0){
                temp_documento = QString()+FACTURA;
                painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+750.0F, 2350.0f, 200.0f),
                                 Qt::AlignCenter, "ELECTRONICA");
            }
            if(documento.compare(NCREDITO) == 0){
                temp_documento = "NOTA DE CREDITO";
                painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+750.0F, 2350.0f, 200.0f),
                                 Qt::AlignCenter, "ELECTRONICA");
            }
            painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+500.0F, 2350.0f, 200.0f),
                             Qt::AlignCenter, temp_documento.toUpper());

            painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+1000.0F, 2350.0f, 200.0f),
                             Qt::AlignCenter, "RUC: "+str_ruc);
            painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+1500.0F, 2350.0f, 200.0f),
                             Qt::AlignCenter, serie+" - "+numero);

            //  /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            posY = 450.0F + 2400.0F + 150.0F;

            painter.drawLine(QPointF(posX, posY), QPointF(9000.0f, posY));

            font.setFamily("Times New Roman");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(true);
            painter.setFont(font);
            painter.drawText(QRectF(posX, posY += 150.0F, 1500.0f, 200.0f),
                             Qt::AlignLeft, "Fecha Emision   ");
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+1500.F, posY, 7500.0f, 200.0f),
                             Qt::AlignLeft, dt.date().toString("dd/MM/yyyy"));

            font.setFamily("Times New Roman");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(true);
            painter.setFont(font);

            painter.drawText(QRectF(posX, posY += 200.0F, 1500.0f, 200.0f),
                             Qt::AlignLeft, "Señor(es)   ");
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+1500.0F, posY, 7500.0f, 200.0f),
                             Qt::AlignLeft, nombre_query);
            if(cod.length() == 8){
                font.setBold(true);
                painter.setFont(font);

                painter.drawText(QRectF(posX, posY += 200.0F, 1500.0f, 200.0f),
                                 Qt::AlignLeft, "DNI     ");
                font.setBold(false);
                painter.setFont(font);
                painter.drawText(QRectF(posX+1500.0F, posY, 7500.0f, 200.0f),
                                 Qt::AlignLeft, cod);
            }

            if(cod.length() == 11){
                font.setBold(true);
                painter.setFont(font);

                painter.drawText(QRectF(posX, posY += 200.0F, 1500.0f, 200.0f),
                             Qt::AlignLeft, "RUC   ");
                font.setBold(false);
                painter.setFont(font);
                painter.drawText(QRectF(posX+1500.0F, posY, 7500.0f, 200.0f),
                                 Qt::AlignLeft, cod);
            }
            if(cod.length() != 11 || cod.length() != 8){

            }

            font.setBold(true);
            painter.setFont(font);
            painter.drawText(QRectF(posX, posY += 200.0F, 1500.0f, 200.0f),
                             Qt::AlignLeft, "Direccion   ");
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+1500.0F, posY, 7500.0f, 200.0f),
                             Qt::AlignLeft, direccion_query);

            font.setBold(true);
            painter.setFont(font);
            painter.drawText(QRectF(posX, posY += 200.0F, 1500.0f, 200.0f),
                             Qt::AlignLeft, "Tel/Cel   ");
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+1500.0F, posY, 7500.0f, 200.0f),
                             Qt::AlignLeft, contacto);

            font.setFamily("Times New Roman");
            font.setPointSize(20);
            font.setUnderline(false);
            painter.setFont(font);

            painter.drawLine(QPointF(posX, posY += 350.0F), QPointF(9000.0f, posY));

            posY += 150.0F;

            font.setFamily("Times New Roman");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(true);
            painter.setFont(font);
            painter.drawText(QRectF(posX, posY, 500.0f, 200.0f),
                             Qt::AlignLeft, "NUM");
            painter.drawRect(QRectF(posX, posY, 500.0f, 200.0f));

            painter.drawText(QRectF(posX+500.0F, posY, 4500.0f, 200.0f),
                             Qt::AlignLeft, "DESCRIPCION");
            painter.drawRect(QRectF(posX+500.0F, posY, 4500.0f, 200.0f));

            painter.drawText(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f),
                            Qt::AlignLeft, "UNIDAD");
            painter.drawRect(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f));

            painter.drawText(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f),
                            Qt::AlignLeft, "CANTIDAD");
            painter.drawRect(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f));

            painter.drawText(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f),
                            Qt::AlignLeft, "P. UNIT");
            painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f));

            painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0f),
                            Qt::AlignLeft, "TOTAL");
            painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0f));

            int i = 0;
            double total = 0.0, icbper= 0.0;
            while(query.next()){
                QString nombre = query.value(2).toString();
                QString unidad = query.value(1).toString();
                QString cantidad = QString().setNum(query.value(0).toString().toDouble(), ' ', 2);
                QString precio = QString().setNum(query.value(3).toString().toDouble(), ' ', 2);
                double pu = precio.toDouble()/cantidad.toDouble();
                QString p_unit = QString().setNum(pu, ' ', 2);
                total += precio.toDouble();

                icbper += query.value(5).toDouble();

                p_unit = QString("%L1").arg(p_unit.toDouble(), 0, 'f', 2);
                precio = QString("%L1").arg(precio.toDouble(), 0, 'f', 2);


                nombre.replace("\t", " ");
                nombre.replace("\n", " ");
                nombre.replace("\r", " ");

                float altura = 0.0F;
                int size = 35;
                if(nombre.length() > size){
                    int recorrido = 0;
                    while(recorrido < nombre.length()) {
                        if(nombre[recorrido+size-1] == ' '){
                            painter.drawText(QRectF(posX+500.0F, posY += 200.0F, 4500.0f, 200.0f),
                                             Qt::AlignLeft, nombre.mid(recorrido, size));
                            recorrido += size;
                            altura += 200.0F;
                        }else{
                            if(nombre[recorrido+size] == ' '){
                                painter.drawText(QRectF(posX+500.0F, posY += 200.0F, 4500.0f, 200.0f),
                                                 Qt::AlignLeft, nombre.mid(recorrido, size));
                                recorrido += size;
                                altura += 200.0F;
                            }else{
                                if((recorrido+size) > nombre.length()){
                                    painter.drawText(QRectF(posX+500.0F, posY += 200.0F, 4500.0f, 200.0f),
                                                     Qt::AlignLeft, nombre.mid(recorrido));
                                    recorrido += size;
                                    altura += 200.0F;
                                    break;
                                }
                                int i = recorrido+size-2, count=0;
                                while(nombre[i] != ' ' && i >= recorrido){
                                    i--;
                                    count++;
                                }
                                if(count == size-1){
                                    painter.drawText(QRectF(posX+500.0F, posY += 200.0F, 4500.0f, 200.0f),
                                                     Qt::AlignLeft, nombre.mid(recorrido, size));
                                    recorrido += size;
                                    altura += 200.0F;
                                }else{
                                    painter.drawText(QRectF(posX+500.0F, posY += 200.0F, 4500.0f, 200.0f),
                                                     Qt::AlignLeft, nombre.mid(recorrido, size-count-1));
                                    recorrido += size-count-1;
                                    altura += 200.0F;
                                }
                            }
                        }

                    }

                }else{

                    posY += 200.0F;
                    painter.drawText(QRectF(posX+500.0F, posY, 4500.0f, 200.0f),
                                     Qt::AlignLeft, nombre);
                    altura += 200.0F;
                }

                font.setFamily("Times New Roman");
                font.setPointSize(10);
                font.setUnderline(false);
                font.setBold(true);
                painter.setFont(font);
                painter.drawText(QRectF(posX, posY-altura+200.0F, 500.0f, altura),
                                 Qt::AlignLeft, QString().setNum(i+1));
                painter.drawRect(QRectF(posX, posY-altura+200.0F, 500.0f, altura));

                painter.drawRect(QRectF(posX+500.0F, posY-altura+200.0F, 4500.0f, altura));

                painter.drawText(QRectF(posX+5000.0F, posY-altura+200.0F, 1000.0f, altura),
                                Qt::AlignLeft, unidad);
                painter.drawRect(QRectF(posX+5000.0F, posY-altura+200.0F, 1000.0f, altura));

                painter.drawText(QRectF(posX+6000.0F, posY-altura+200.0F, 1000.0f, altura),
                                Qt::AlignLeft, cantidad);
                painter.drawRect(QRectF(posX+6000.0F, posY-altura+200.0F, 1000.0f, altura));

                painter.drawText(QRectF(posX+7000.0F, posY-altura+200.0F, 1000.0f, altura),
                                Qt::AlignLeft, p_unit);
                painter.drawRect(QRectF(posX+7000.0F, posY-altura+200.0F, 1000.0f, altura));

                painter.drawText(QRectF(posX+8000.0F, posY-altura+200.0F, 1000.0f, altura),
                                Qt::AlignRight, precio);
                painter.drawRect(QRectF(posX+8000.0F, posY-altura+200.0F, 1000.0f, altura));

                i++;
            }
            painter.drawText(QRectF(posX, posY+400.0F, 7000.0f, 150.0F),
                            Qt::AlignLeft, SYSTEM->generate_cbc_value(total, 0));

            // //////////////////////////////////////////////////////////////////////////////////////////////////
            font.setFamily("Times New Roman");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(true);
            painter.setFont(font);

            double val_total = total;

            QString str_moneda;
            if(moneda == 0)
                str_moneda = "S/.";
            else
                str_moneda = "$";
            painter.drawText(QRectF(posX+7000.0F, posY+=200.0F, 1000.0f, 200.0F),
                            Qt::AlignRight, "Sub-Total "+str_moneda);
            painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0F));

            painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F),
                            Qt::AlignRight, QString("%L1").arg(val_total / (1.0 + 0.18), 0, 'f', 2));
            painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F));

            painter.drawText(QRectF(posX+7000.0F, posY+=200.0F, 1000.0f, 200.0F),
                            Qt::AlignRight, "IGV "+str_moneda);
            painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0F));

            painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F),
                            Qt::AlignRight, QString("%L1").arg(val_total / (1.0 + 0.18)*0.18, 0, 'f', 2));
            painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F));

            painter.drawText(QRectF(posX+7000.0F, posY+=200.0F, 1000.0f, 200.0F),
                            Qt::AlignRight, "ICBPER "+str_moneda);
            painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0F));

            painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F),
                            Qt::AlignRight, QString("%L1").arg(icbper, 0, 'f', 2));
            painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F));

            painter.drawText(QRectF(posX+7000.0F, posY+=200.0F, 1000.0f, 200.0F),
                            Qt::AlignRight, "TOTAL "+str_moneda);
            painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0F));

            painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F),
                            Qt::AlignRight, QString("%L1").arg(val_total+icbper, 0, 'f', 2));
            painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F));

            if(digestValue.length() != 0)
                painter.drawText(QRectF(posX, posY+=400.0F, 9000.0f, 200.0F),
                                Qt::AlignCenter, "Hash: "+digestValue);

            painter.end();

            // ////////////////////////////////////////////////////////////////////////////////////////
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
            app_dir = "\"" + app_dir + "\\" + fileName + "\"";

            //QString command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to-default -silent " + app_dir;

            QString command = "\"C:\\Program Files (x86)\\Adobe\\Acrobat Reader DC\\Reader\\AcroRd32.exe\""
                            + QString(" ") + app_dir;
            //this->command = command;


        }

    }
}
