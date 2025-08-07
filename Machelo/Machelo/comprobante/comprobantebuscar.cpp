#include "comprobantebuscar.h"
#include "ui_comprobantebuscar.h"
#include "xlsxdocument.h"
#include "xlsxrichstring.h"
#include "xlsxworkbook.h"
#include "xlsxformat.h"

#include <QMap>

ComprobanteBuscar::ComprobanteBuscar(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ComprobanteBuscar)
{
    ui->setupUi(this);

    ui->dateEdit_exportar->setDate(QDate::currentDate());
    ui->dateEdit_kardex->setDate(QDate::currentDate());

    ui->tableWidget->setAlternatingRowColors(true);

    //ui->pushButton_exportar_conta->hide();
    //ui->pushButton_enviarReporte->hide();
    ui->pushButton->hide();
    ui->pushButton_RA->hide();
    ui->pushButton_doCreditNote->hide();
    //ui->pushButton_enviarResumen->hide();
    //ui->pushButton_enviarCorreo->hide();
    //ui->lineEdit_correo->hide();
    //ui->checkBox_boleta->hide();
    //ui->checkBox_factura->hide();
    //ui->checkBox_ncredito->hide();
    //ui->checkBox_egresos->hide();
    ui->checkBox_ndebito->hide();
    ui->checkBox_order->hide();
    //ui->checkBox_visa->hide();
    ui->checkBox_masterCard->hide();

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
    str_query += ", GROUP_CONCAT(concat(c_h_prod.cantidad, ' | ', c_h_prod.nombre) SEPARATOR '\\n'), SUM(c_h_prod.precio)-c.descuento";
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
    qDebug() << str_query ;
    if (query.exec(str_query)) {
        qDebug()<<query.size();

        int rowCount = ui->tableWidget->rowCount();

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
                    ui->tableWidget->item(i, j)->setForeground(QBrush(QColor(255, 0, 0)));
                    ui->tableWidget->item(i, j)->setBackground(QBrush(QColor(200, 255, 255)));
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
                    ui->tableWidget->item(i, j)->setForeground(QBrush(QColor(255, 0, 0)));
                    ui->tableWidget->item(i, j)->setBackground(QBrush(QColor(200, 255, 255)));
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

        QStringList s_n = ui->tableWidget->item(item->row(), 2)->text().split(QRegularExpression("-"), Qt::SkipEmptyParts);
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
            ui->tableWidget->item(item->row(), j)->setForeground(QBrush(QColor(0, 0, 0)));
            ui->tableWidget->item(item->row(), j)->setBackground(QBrush(QColor(255, 255, 255)));
        }
        ui->tableWidget->item(item->row(), 1)->setText("Activo");

        QString id = ui->tableWidget->item(item->row(), 0)->text();
        for(int i = item->row()-1; i >= 0; i--){
            if(id.compare(ui->tableWidget->item(i, 0)->text()) == 0){
                for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
                    ui->tableWidget->item(i, j)->setForeground(QBrush(QColor(0, 0, 0)));
                    ui->tableWidget->item(i, j)->setBackground(QBrush(QColor(255, 255, 255)));
                }
                ui->tableWidget->item(i, 1)->setText("Activo");
            }else{
                break;
            }
        }
        for(int i = item->row()+1; i < ui->tableWidget->rowCount(); i++){
            if(id.compare(ui->tableWidget->item(i, 0)->text()) == 0){
                for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
                    ui->tableWidget->item(i, j)->setForeground(QBrush(QColor(0, 0, 0)));
                    ui->tableWidget->item(i, j)->setBackground(QBrush(QColor(255, 255, 255)));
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
        qDebug() << directory ;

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

        QString command = "\"c:\\Program Files (x86)\\7-Zip\\7z.exe\" a -tzip"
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
        str_query = "(SELECT c.serie, c.numero, c.fecha_emision, c.delivery, c.vuelto, c.pago_item_nombre, c.direccion";
        str_query += ", c.nombre, c.cajero, c.motivo, c2.serie, c2.numero, c.telefono FROM comprobante c";
        str_query += " LEFT JOIN comprobante_has_comprobante ch ON ch.comprobante_id = c.id";
        str_query += " LEFT JOIN comprobante c2 ON ch.comprobante_id1 = c2.id";
        str_query += " WHERE c.id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT per.cod, per.nombre, per.direccion, per.tipo_item_nombre, '', '', '', '', '', '', '', '', '' FROM comprobante_has_persona com_h_per";
        str_query += " JOIN persona per ON per.cod = com_h_per.persona_cod";
        str_query += " WHERE com_h_per.comprobante_id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT com_h_prod.cantidad, 'UND', prod.nombre, com_h_prod.precio, com_h_prod.icbper, '', '', '', '', '', '', '', '' FROM comprobante_has_producto com_h_prod";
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
            QString cajero = query.value(8).toString();
            QString motivo = query.value(9).toString();
            QString serieRef = query.value(10).toString();
            QString numeroRef = query.value(11).toString();
            QString telefono = query.value(12).toString();

            query.next();
            QString cod = query.value(0).toString();
            //QString nombre_query = query.value(1).toString();
            //QString direccion_query = query.value(2).toString();
            QString tipo_persona = query.value(3).toString();

            if(tipo_persona.compare(Persona::cliente_eventual) == 0 || tipo_persona.compare(Persona::cliente_delivery) == 0){
                cod = "";
            }
            qDebug()<<serie+"-"+numero;
            QFile file;

            if(documento.compare(TICKET) == 0){
                file.setFileName("print_epson_preventa_copia.dat");
            }else{
                file.setFileName("print_epson_comprobante_copia.dat");
            }
            file.remove();
            if (!file.open(QFile::WriteOnly)) {
                qDebug() << "Could not open file for writing";
                return;
            }
            QDataStream out(&file);
            out.setVersion(QDataStream::Qt_4_8);

            SYSTEM->epson_lineFeed(out);


            int num_chars = 42;
            if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO) num_chars = 48;

            // INITIALIZE PRINTER
            out << (qint64)0x00001B40;

            // DLE ENQ
            out << (qint64)0x00100502;

            // SELECT CHARACTER CODE TABLE PC850 MULTILINGUAL
            //out << (qint64)0x001B7402;

            SYSTEM->insertImage(out, "npedido_logo_xiarito.png");
            /*
            for(int j = 0; j < 4; j++){
                out<<(qint64)0x0A;
            }*/

            //SYSTEM->epson_lineFeed(out);
            /*QString llevar;
            if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
                llevar = QString(QChar(0x001D))+QString(QChar(0x2110))+"         \"NOTA DE VENTA\"       "+QString(QChar(0x001D))+QString(QChar(0x2100));
            }
            SYSTEM->epson_printText(out, llevar);*/


            QVector<QString> centerTexts;
            //centerTexts.push_back("Zona: " + ui->label_com_zona->text());
            //centerTexts.push_back("Mesa: " + ui->label_com_mesa->text());
            //centerTexts.push_back("Cajero: " + ui->label_com_mozo->text());
            if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
                centerTexts.push_back("                                                ");
            }else{
                centerTexts.push_back("                                          ");
            }



            if(documento.compare(TICKET) == 0){
                //out << (qint64)0x001B4501;
                if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
                    // MORENA CAYMA
                    centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"INVERSIONES ALIMENTARIAS MACHELO E.I.R.L."+QString(QChar(0x001B))+QString(QChar(0x4500)));
                    centerTexts.push_back("Direccion: CALLE RIVERO NRO. 119 - ");
                    centerTexts.push_back("AREQUIPA - AREQUIPA - AREQUIPA");
                    centerTexts.push_back("(ESQUINA CON SAN JOSE)");
                    //out << (qint64)0x001B4500;

                }else{

                }
                centerTexts.push_back("                                          ");
            }else{
                if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
                    centerTexts.push_back("RUC: 20602406211");
                    //out << (qint64)0x001B4501;
                    centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"INVERSIONES ALIMENTARIAS MACHELO E.I.R.L."+QString(QChar(0x001B))+QString(QChar(0x4500)));
                    centerTexts.push_back("Direccion: CALLE RIVERO NRO. 119 - ");
                    centerTexts.push_back("AREQUIPA - AREQUIPA - AREQUIPA");
                    centerTexts.push_back("(ESQUINA CON SAN JOSE)");
                    centerTexts.push_back("                                          ");
                }else{

                }

            }

            QString turno;
            /*
            QString turno;
            if(fecha_inicio.time().hour() >= 7 && fecha_inicio.time().hour() < 15){
                turno = "MAÑANA";
            }
            if(fecha_inicio.time().hour() >= 15 || fecha_inicio.time().hour() < 1){
                turno = "TARDE";
            }
            if(fecha_inicio.time().hour() >= 1 && fecha_inicio.time().hour() < 7){
                turno = "NOCHE";
            }*/
            /*if(SYSTEM->name_usuario.compare("mañana", Qt::CaseInsensitive) == 0)
                turno = "MAÑANA";
            if(SYSTEM->name_usuario.compare("tarde", Qt::CaseInsensitive) == 0)
                turno = "TARDE";
            if(SYSTEM->name_usuario.compare("noche", Qt::CaseInsensitive) == 0)
                turno = "NOCHE";*/
            centerTexts.push_back(turno + " " + cajero);
            centerTexts.push_back("                                          ");

            if(documento.compare(TICKET) == 0){
                //centerTexts.push_back("");
                //centerTexts.push_back("                                          ");
                //if(countPrints == 1)
                centerTexts.push_back("Serie-Nro: " + serie + "-" + numero);

                if(cod.length() == 8){
                    centerTexts.push_back("DNI: "+cod);
                }
                if(cod.length() == 11){
                    centerTexts.push_back("RUC: " + cod);
                }
                //ui->radioButton_llevar->isChecked();
                QString nombre = "Nombre: " + nombre_query;
                SYSTEM->epson_vector_text(centerTexts, nombre, num_chars);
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
                SYSTEM->epson_vector_text(centerTexts, nombre, num_chars);
            }
            if(documento.compare("Factura") == 0){
                centerTexts.push_back("FACTURA ELECTRONICA");
                centerTexts.push_back("                                          ");

                centerTexts.push_back("Serie-Nro: " + serie + "-" + numero);

                centerTexts.push_back("RUC: " + cod);

                QString nombre = "Razon S.: " + nombre_query;
                SYSTEM->epson_vector_text(centerTexts, nombre, num_chars);
            }

            QString direccion;
            if(documento.compare(TICKET) != 0){
                direccion = "Direccion: " + direccion_query;
                telefono = "Telefono: " + telefono;
                SYSTEM->epson_vector_text(centerTexts, direccion, num_chars);
                SYSTEM->epson_vector_text(centerTexts, telefono, num_chars);
            }else{
                direccion = "Direccion: " + direccion_query;
                telefono = "Telefono: " + telefono;
                SYSTEM->epson_vector_text(centerTexts, direccion, num_chars);
                SYSTEM->epson_vector_text(centerTexts, telefono, num_chars);
            }
            //if(countPrints == 2)


            centerTexts.push_back("                                          ");

            centerTexts.push_back("Fecha: " + dt.toString("dd/MM/yyyy")
            +" "+"Hora: " + dt.toString("hh:mm:ss"));

            if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
                centerTexts.push_back("================================================");
                centerTexts.push_back("Cant      Unidad  Descripcion                   ");
                centerTexts.push_back("                                   P.Total      ");
                // Peso 13 P.Unit. 12 P.Total 13
                centerTexts.push_back("------------------------------------------------");
            }else{
                centerTexts.push_back("==========================================");
                centerTexts.push_back("Cant      Unidad  Descripcion             ");
                centerTexts.push_back("                             P.Total      ");
                // Peso 13 P.Unit. 12 P.Total 13
                centerTexts.push_back("------------------------------------------");
            }


            SYSTEM->centerTexts(centerTexts, num_chars);

            //out << (qint64)0x1D4C0002;

            for(int i = 0; i < centerTexts.size(); i++){
                //SYSTEM->insert_left_spaces(centerTexts[i], 3);
                //SYSTEM->insert_right_spaces(centerTexts[i], 3);

                SYSTEM->epson_printText(out, centerTexts[i]);
                //SYSTEM->epson_lineFeed(out);
            }
            bool hasParrilla = false;
            double val_cantidad = 0.0, val_p_total = 0.0;
            //SYSTEM->epson_lineFeed(out);
            double total = 0.0, igv = 0.18, descuento = 0.0;
            //com_h_prod.cantidad, 'UND', prod.nombre, com_h_prod.precio, com_h_prod.icbper
            qDebug()<<"for fin";
            while(query.next()){
                QString categoria = "";
                //if(categoria.compare("bebidas", Qt::CaseInsensitive) != 0) continue;
                QString cantidad = QString().setNum(query.value(0).toDouble(), ' ', 0)+" ";
                QString unidad = query.value(1).toString();
                QString descripcion = query.value(2).toString();

                QString p_total = QString().setNum(query.value(3).toDouble(), ' ', 2)+" ";
                total += query.value(3).toDouble();

                if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
                    SYSTEM->justified(cantidad, 10);
                    SYSTEM->align_left(unidad, 8);
                    SYSTEM->align_left(descripcion, 61);
                    SYSTEM->justified(p_total, 13);
                }else{
                    SYSTEM->align_left(cantidad, 10);
                    SYSTEM->align_left(unidad, 8);
                    SYSTEM->align_left(descripcion, 49);
                    SYSTEM->justified(p_total, 13);
                }

                QString text = cantidad + unidad
                        + descripcion + "    "
                        + p_total;
                SYSTEM->epson_printText(out, text);
            }
            qDebug()<<"for fin";
            double val_icbper = 0.0;
            //for(int i=0; i<ui->tableWidget->rowCount(); i++)
                //val_icbper += ui->tableWidget->item(i, ICBPER)->text().toDouble();

            qDebug()<<"for fin";
            QString str_st = QString().setNum(total / (1.0 + igv), ' ', 2);
            SYSTEM->justified(str_st, 6);
            QString str_i = QString().setNum(total / (1.0 + igv) * igv, ' ', 2);
            SYSTEM->justified(str_i, 6);
            QString str_icbper_valtext = QString().setNum(val_icbper, ' ', 2);
            SYSTEM->justified(str_icbper_valtext, 6);

            QString str_t, str_t_desc;

            str_t = QString().setNum(total+val_icbper, ' ', 2);
            SYSTEM->justified(str_t, 6);
            str_t_desc = QString().setNum(total-descuento, ' ', 2);
            SYSTEM->justified(str_t_desc, 6);

            //QString str_d = QString().setNum(delivery, ' ', 2);
            //SYSTEM->justified(str_d, 6);
            //QString str_v = QString().setNum(vuelto, ' ', 2);
            //SYSTEM->justified(str_v, 6);
            SYSTEM->justified(str_t, 13);
            QString str_sub_total = "Sub-Total: " + str_st;
            QString str_igv = "IGV: " + str_i;
            QString str_icbper = "ICBPER: " + str_icbper_valtext;
            QString str_total = "Total: " + str_t;
            QString str_total_desc = "Tot. C/Desc.: " + str_t_desc;
            //QString str_delivery = "Delivery: " + str_d;
            //QString str_vuelto = "Vuelto: " + str_v;
            QVector<QString> totales;
            totales.push_back("------------------------");
            if(documento.compare(TICKET) != 0 && documento.compare("Boleta") != 0){
                totales.push_back(str_sub_total);
                totales.push_back(str_igv);
                totales.push_back(str_icbper);
            }
            totales.push_back(QString(QChar(0x001B))+QString(QChar(0x4501)) + str_total + QString(QChar(0x001B))+QString(QChar(0x4500)));
            if(descuento>0)
                totales.push_back(QString(QChar(0x001B))+QString(QChar(0x4501)) + str_total_desc + QString(QChar(0x001B))+QString(QChar(0x4500)));
            totales.push_back("------------------------");
            QString str_desc = QString().setNum(descuento, ' ', 2);
            SYSTEM->justified(str_desc, 6);
            QString str_descuento = "Descuento: " + str_desc;
            if(descuento>0)
                totales.push_back(str_descuento);
            //totales.push_back(str_vuelto);
            qDebug()<<"vector totales";

            QString forma_de_pago = QString("Forma de Pago:" + pago_query.toUpper());
            totales.push_back(SYSTEM->centerText(forma_de_pago, num_chars));
            //totales.push_back(" ");
            //QString clave_wifi = "*** Clave Wifi: " + clave + " ***";
            //totales.push_back(SYSTEM->centerText(clave_wifi, num_chars));

            qDebug()<<"rightTexts";
            SYSTEM->rightTexts(totales, num_chars);

            SYSTEM->epson_lineFeed(out);

            for(int i = 0; i < totales.size(); i++){
                SYSTEM->epson_printText(out, totales[i]);
                //SYSTEM->epson_lineFeed(out);
            }
            //SYSTEM->epson_lineFeed(out);

            //SYSTEM->insertImage(out, "footer.png");

            SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("PAGOS LLAMAR A: CRISS: 967252119")));
            //SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("")));
            qDebug()<<"abc";
            if(pago_query.compare("A TITULO GRATUITO", Qt::CaseInsensitive) == 0){
                SYSTEM->epson_printText(out, "Obs: Esta venta es tranferencia gratuita.");
                SYSTEM->epson_lineFeed(out);
            }
            /*if(operacion.compare(VENTA) == 0 && (documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0)){
                SYSTEM->epson_printText(out, SYSTEM->centerText(digestValue, num_chars));
            }*/
            qDebug()<<"abcd";
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Para descargar su comprobante"), num_chars));
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Ingrese a \"www.elpolloleal.com\""), num_chars));
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Programador de Sistemas: 953627684"), num_chars));
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("\"'Cambiar a Boleta o Factura'\""), 48));


            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_lineFeed(out);
            //SYSTEM->epson_lineFeed(out);

            //SYSTEM->insertImage(out, "npedido_leal_gris_epson.png");

            SYSTEM->epson_paperCut(out);
            /*
            if(ui->checkBox_switch_caja->checkState() == Qt::Checked){
                SYSTEM->epson_drawer(out);
            }*/
            qDebug()<<"fin totales";
            file.close();
            qDebug()<<"file close";

            QString app_dir = QCoreApplication::applicationDirPath();

            QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
            QString str_rel = "";

            if(cmp_release.compare("/release") == 0){
                str_rel = "/release";
            }

            app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
            app_dir.replace("/","\\");
            app_dir = "\"" + app_dir + "\\" + file.fileName() + "\"";

            QString lpt_print;
            if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
                // MORENITA LAMBRAMANI
                lpt_print = "\"\\\\localhost\\caja001\"";
            }else{

            }

            QString command = "copy /b " + app_dir
                                + " " + lpt_print + " < nul";

            {
                QString app_dir = QCoreApplication::applicationDirPath();

                QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
                QString str_rel = "";
                if(cmp_release.compare("/release") == 0){
                    str_rel = "/release";
                }

                app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
                app_dir = "\""+ app_dir + "\"/chp.exe cmd /c ";
                command = app_dir + command;
            }
            qDebug()<<"haber command";
            QProcess::execute(command);
            qDebug()<<"haber command fin";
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
    qDebug() << directory ;
    QProcess* process = new QProcess(this);
    process->start("taskkill", QStringList()<<"/F"<<"/IM"<<"EXCEL.exe");
    connect(process, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(on_myProccess_conta_finished(int,QProcess::ExitStatus)));
}

void ComprobanteBuscar::on_myProccess_conta_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
        name_reporte = "reporte_conta_benita_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
    }else{

    }

    if(saveAsReporteConta())
    {
        QProcess process;
        if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
            process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                  + directory + "/" + name_reporte + "\"");            
        }else{

        }
    }else{

        on_myProccess_conta_finished(0, QProcess::NormalExit);
    }
}
void ComprobanteBuscar::on_myProccess_admin_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
        name_reporte = "ventas_benita_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
    }else{

    }


    if(saveAsReporteAdmin())
    {
        QProcess process;
        if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
            process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                  + directory + "/" + name_reporte + "\"");
        }else{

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
            QStringList list = producto_codigo.split("-", Qt::SkipEmptyParts);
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
    qDebug() << str_query ;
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
    if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
        name_reporte = "ventas_benita_cayma" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
    }else{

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
            ui->tableWidget->item(item->row(), j)->setForeground(QBrush(QColor(255, 0, 0)));
            ui->tableWidget->item(item->row(), j)->setBackground(QBrush(QColor(200, 255, 255)));
        }
        ui->tableWidget->item(item->row(), 1)->setText("Anulado");

        QString id = ui->tableWidget->item(item->row(), 0)->text();
        for(int i = item->row()-1; i >= 0; i--){
            if(id.compare(ui->tableWidget->item(i, 0)->text()) == 0){
                for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
                    ui->tableWidget->item(i, j)->setForeground(QBrush(QColor(255, 0, 0)));
                    ui->tableWidget->item(i, j)->setBackground(QBrush(QColor(200, 255, 255)));
                }
                ui->tableWidget->item(i, 1)->setText("Anulado");
            }else{
                break;
            }
        }
        for(int i = item->row()+1; i < ui->tableWidget->rowCount(); i++){
            if(id.compare(ui->tableWidget->item(i, 0)->text()) == 0){
                for(int j = 0; j < ui->tableWidget->columnCount(); j++) {
                    ui->tableWidget->item(i, j)->setForeground(QBrush(QColor(255, 0, 0)));
                    ui->tableWidget->item(i, j)->setBackground(QBrush(QColor(200, 255, 255)));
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



    }else{
        QMessageBox::warning(this, "ADvertencia", "No se pudo guardar el EXCEL", "Aceptar");
    }
}

void ComprobanteBuscar::on_pushButton_clicked()
{
    generateXML();
    print_pdf();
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
    if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
        // BENITA
        str_ruc = "20603780923";
    }else{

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
    print_pdf();


    QString str_ruc = "";
    if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
        // BENITA
        str_ruc = "20602406211";

    }else{

    }
    QString s_n = ui->tableWidget->item(item->row(), 2)->text();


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


    if(false){
        qDebug()<<"ok";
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
        qDebug()<<"no";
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

void ComprobanteBuscar::on_pushButton_sumar_clicked()
{
    double total = 0.0;
    QString str_query = "SELECT SUM(ch.precio) FROM";
    str_query += " (SELECT * FROM comprobante c WHERE DATE(c.fecha_emision) = '"+QDate::currentDate().toString("yyyy-MM-dd")+"'";
    str_query += " AND c.operacion_item_nombre = 'Venta' AND c.pago_item_nombre = 'Efectivo' AND c.estado_item_nombre = 'Activo') c";
    str_query += " JOIN comprobante_has_producto ch ON ch.comprobante_id = c.id";
    str_query += " JOIN producto prod ON ch.producto_id = prod.id";
    QSqlQuery query;
    qDebug()<<str_query;
    if(query.exec(str_query)){
        query.next();
        total += query.value(0).toDouble();
    }
    str_query = "SELECT SUM(ch.precio) FROM";
    str_query += " (SELECT * FROM comprobante c WHERE DATE(c.fecha_emision) = '"+QDate::currentDate().toString("yyyy-MM-dd")+"'";
    str_query += " AND c.operacion_item_nombre = 'Egresos' AND c.pago_item_nombre = 'Efectivo' AND c.estado_item_nombre = 'Activo') c";
    str_query += " JOIN comprobante_has_producto ch ON ch.comprobante_id = c.id";
    str_query += " JOIN producto prod ON ch.producto_id = prod.id";

    qDebug()<<str_query;
    if(query.exec(str_query)){
        query.next();
        total -= query.value(0).toDouble();
    }

    /*for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        QString estado = ui->tableWidget->item(i, 1)->text();
        if(estado.compare(ACTIVO) == 0)
            total += ui->tableWidget->item(i, 4)->text().toDouble();
    }*/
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



    }else{
        QMessageBox::warning(this, "Advertencia", "No se pudo guardar el EXCEL", "Aceptar");
    }
}

void ComprobanteBuscar::on_pushButton_kardexProductos_clicked()
{
    AdminPass* ap = new AdminPass(this);
    ap->setModalidad(AdminPass::ADMIN_PASS);
    //ap->setAttribute(Qt::WA_DeleteOnClose);
    ap->exec();
    bool confirmado = ap->get_confirmado();

    if(!confirmado){
        delete ap;
        return;
    }
    delete ap;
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
    if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
        name_reporte = "kardex_machelo_" + ui->dateEdit_kardex->date().toString("yyyy-MM-dd")+".xlsx";
    }else{

    }


    if(saveAsReporteKardexProductos())
    {
        QProcess process;
        if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
            process.startDetached("\"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.exe\" \""
                                  + directory + "/" + name_reporte + "\"");
        }else{

        }

    }else{

        on_myProccess_kardexProductos_finished(0, QProcess::NormalExit);
    }
}
bool ComprobanteBuscar::saveAsReporteKardexProductos()
{
    QXlsx::Document xlsx;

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
    // QUERIES
    str_query = "SELECT c.operacion_item_nombre, prod.nombre, ch.cantidad";
    str_query += ", ch.precio, c.pago_item_nombre, prod.familia_id, c.nombre, prod.conteo, prod.medida, prod.precio FROM";
    str_query += " (SELECT * FROM comprobante c WHERE DATE(c.fecha_emision) < '"+ui->dateEdit_kardex->date().toString("yyyy-MM-dd")+"'";
    str_query += " AND c.operacion_item_nombre = 'Compra' AND c.tipo_item_nombre = 'Ticket'";
    str_query += " AND c.estado_item_nombre = 'Activo') c";
    str_query += " JOIN comprobante_has_producto ch ON ch.comprobante_id = c.id";
    str_query += " JOIN producto prod ON ch.producto_id = prod.id";
    //str_query += " WHERE ch.precio <> 0.0";
    //str_query += " GROUP BY prod.id";
    //str_query += " GROUP BY prod.familia_id, prod.nombre";
    //str_query += " ORDER BY prod.nombre";

    QSqlQuery query_compras_ayer_pasado, query_ventas_ayer_pasado, query_egresos_ayer_pasado
            , query_compras_hoy_sum, query_ventas_hoy_sum, query_egresos_hoy_sum
            , query_compras_hoy, query_ventas_hoy, query_egresos_hoy
            , query_compras_descuento, query_ventas_descuento, query_egresos_descuento
            , query_compras_hoy_precio, query_ventas_hoy_precio, query_egresos_hoy_precio;
    qDebug() << str_query;
    if (query_compras_ayer_pasado.exec(str_query)) { }
    str_query.replace("Compra","Venta");
    qDebug() << str_query;
    if (query_ventas_ayer_pasado.exec(str_query)) { }
    str_query.replace("Venta","Egresos");
    qDebug() << str_query;
    if (query_egresos_ayer_pasado.exec(str_query)) { }
    str_query.replace("Egresos","Compra");
    str_query.replace("<","=");
    qDebug() << str_query;
    if (query_compras_hoy.exec(str_query)) { }
    str_query.replace("Compra","Venta");
    qDebug() << str_query;
    if (query_ventas_hoy.exec(str_query)) { }
    str_query.replace("Venta","Egresos");
    qDebug() << str_query;
    if (query_egresos_hoy.exec(str_query)) { }
    str_query.replace("ch.cantidad","SUM(ch.cantidad)");
    str_query.replace("ch.precio","SUM(ch.precio)");
    str_query.replace("Egresos","Compra");
    str_query += " GROUP BY prod.nombre, c.pago_item_nombre";
    qDebug() << str_query;
    if (query_compras_hoy_sum.exec(str_query)) { }
    str_query.replace("Compra","Venta");
    qDebug() << str_query;
    if (query_ventas_hoy_sum.exec(str_query)) { }
    str_query.replace("Venta","Egresos");
    qDebug() << str_query;
    if (query_egresos_hoy_sum.exec(str_query)) { }


    str_query.replace(" GROUP BY prod.nombre, c.pago_item_nombre"," GROUP BY prod.nombre, ch.precio/ch.cantidad, c.pago_item_nombre");
    str_query.replace("Egresos","Compra");
    qDebug() << str_query;
    if (query_compras_hoy_precio.exec(str_query)) { }
    str_query.replace("Compra","Venta");
    qDebug() << str_query;
    if (query_ventas_hoy_precio.exec(str_query)) { }
    str_query.replace("Venta","Egresos");


    xlsx.setColumnWidth(1, 15);
    xlsx.setColumnWidth(2, 35);
    xlsx.setColumnWidth(3, 15);
    xlsx.setColumnWidth(4, 15);
    xlsx.setColumnWidth(5, 15);
    xlsx.setColumnWidth(6, 15);
    xlsx.setColumnWidth(7, 5);
    xlsx.setColumnWidth(8, 15);
    xlsx.setColumnWidth(9, 15);

    QXlsx::Format format_0;
    format_0.setPatternBackgroundColor(QColor(255, 255, 0));
    format_0.setFontColor(QColor(Qt::black));
    format_0.setFontSize(12);
    format_0.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
    format_0.setBorderStyle(QXlsx::Format::BorderDashDotDot);

    format_0.setHorizontalAlignment(QXlsx::Format::AlignHCenter);

    int i=2;
    xlsx.write("A" + QString().setNum(i), "OPERACION", format_0);
    xlsx.write("B" + QString().setNum(i), "Producto", format_0);
    xlsx.write("C" + QString().setNum(i), "Cantidad", format_0);
    xlsx.write("D" + QString().setNum(i), "P. Unitario", format_0);
    xlsx.write("E" + QString().setNum(i), "P. Total", format_0);
    xlsx.write("F" + QString().setNum(i), "Tipo de Pago", format_0);
    //xlsx.write("G" + QString().setNum(i), "Valor venta", format_0);

    format_0.setPatternBackgroundColor(QColor(255, 255, 255));

    i++;

    QXlsx::Format format1;
    format1.setPatternBackgroundColor(QColor(255, 255, 255));
    format1.setFontSize(12);
    format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
    format1.setPatternBackgroundColor(QColor(150, 255, 100));
    QMap<QString, QMap<QString, double> > map_comprobantes;
    // VENTAS HOY
    while (query_ventas_hoy_precio.next()) {
        QString operacion = query_ventas_hoy_precio.value(0).toString();
        QString producto_nombre = query_ventas_hoy_precio.value(1).toString();
        double cantidad = QString().setNum(query_ventas_hoy_precio.value(2).toDouble(), ' ', 0).toDouble();
        double precio = QString().setNum(query_ventas_hoy_precio.value(3).toDouble(), ' ', 2).toDouble();
        double precio_unitario = QString().setNum(query_ventas_hoy_precio.value(9).toDouble(), ' ', 2).toDouble();
        QString pago = query_ventas_hoy_precio.value(4).toString();

        //if(precio==0.0) continue;
        xlsx.write("A" + QString().setNum(i), operacion, format1);
        xlsx.write("B" + QString().setNum(i), producto_nombre, format1);
        xlsx.write("C" + QString().setNum(i), cantidad, format1);
        xlsx.write("D" + QString().setNum(i), QString().setNum(precio_unitario, ' ', 2).toDouble(), format1);
        xlsx.write("E" + QString().setNum(i), precio, format1);
        if(pago.compare("Efectivo") == 0){
            format1.setPatternBackgroundColor(QColor(150, 255, 100));
        }else{
            format1.setPatternBackgroundColor(QColor(200, 200, 200));
        }
        xlsx.write("F" + QString().setNum(i), pago, format1);
        format1.setPatternBackgroundColor(QColor(150, 255, 100));

        i++;
    }
    format1.setPatternBackgroundColor(QColor(150, 200, 255));
    // COMPRAS HOY
    while (query_compras_hoy_precio.next()) {
        QString operacion = query_compras_hoy_precio.value(0).toString();
        QString producto_nombre = query_compras_hoy_precio.value(1).toString();
        double cantidad = QString().setNum(query_compras_hoy_precio.value(2).toDouble(), ' ', 0).toDouble();
        double precio = QString().setNum(query_compras_hoy_precio.value(3).toDouble(), ' ', 2).toDouble();
        double precio_unitario = QString().setNum(query_compras_hoy_precio.value(9).toDouble(), ' ', 2).toDouble();
        QString pago = query_compras_hoy_precio.value(4).toString();

        xlsx.write("A" + QString().setNum(i), operacion, format1);
        xlsx.write("B" + QString().setNum(i), producto_nombre, format1);
        xlsx.write("C" + QString().setNum(i), cantidad, format1);
        xlsx.write("D" + QString().setNum(i), QString().setNum(precio_unitario, ' ', 2).toDouble(), format1);
        xlsx.write("E" + QString().setNum(i), precio, format1);
        if(pago.compare("Efectivo") == 0){
            format1.setPatternBackgroundColor(QColor(150, 200, 255));
        }else{
            format1.setPatternBackgroundColor(QColor(200, 200, 200));
        }
        xlsx.write("F" + QString().setNum(i), pago, format1);
        format1.setPatternBackgroundColor(QColor(150, 200, 255));

        i++;
    }
    format1.setPatternBackgroundColor(QColor(200, 150, 255));
    // EGRESOS HOY
    while (query_egresos_hoy.next()) {
        QString operacion = query_egresos_hoy.value(0).toString();
        QString producto_nombre = query_egresos_hoy.value(1).toString()+" - "+query_egresos_hoy.value(6).toString();
        double cantidad = QString().setNum(query_egresos_hoy.value(2).toDouble(), ' ', 0).toDouble();
        double precio = QString().setNum(query_egresos_hoy.value(3).toDouble(), ' ', 2).toDouble();
        double precio_unitario = QString().setNum(query_egresos_hoy.value(9).toDouble(), ' ', 2).toDouble();
        QString pago = query_egresos_hoy.value(4).toString();

        xlsx.write("A" + QString().setNum(i), operacion, format1);
        xlsx.write("B" + QString().setNum(i), producto_nombre, format1);
        xlsx.write("C" + QString().setNum(i), cantidad, format1);
        xlsx.write("D" + QString().setNum(i), QString().setNum(precio_unitario, ' ', 2).toDouble(), format1);
        xlsx.write("E" + QString().setNum(i), precio, format1);
        if(pago.compare("Efectivo") == 0){
            format1.setPatternBackgroundColor(QColor(200, 150, 255));
        }else{
            format1.setPatternBackgroundColor(QColor(200, 200, 200));
        }
        xlsx.write("F" + QString().setNum(i), pago, format1);
        format1.setPatternBackgroundColor(QColor(200, 150, 255));
        i++;
    }
    i++;

    // KARDEX BEBIDAS
    query_compras_ayer_pasado.seek(-1);
    query_ventas_ayer_pasado.seek(-1);
    query_compras_hoy_sum.seek(-1);
    query_ventas_hoy_sum.seek(-1);

    format_0.setPatternBackgroundColor(QColor(255, 255, 0));
    xlsx.write("B" + QString().setNum(i), "Producto", format_0);
    xlsx.write("C" + QString().setNum(i), "Saldo", format_0);
    xlsx.write("D" + QString().setNum(i), "HOY Entrada", format_0);
    xlsx.write("E" + QString().setNum(i), "HOY Salida", format_0);
    xlsx.write("F" + QString().setNum(i), "Cant. Total", format_0);
    format_0.setPatternBackgroundColor(QColor(255, 255, 255));

    double saldo_ayer_pasado = 0.0, cantidad_compras_hoy = 0.0, cantidad_ventas_hoy = 0.0, saldo_hoy = 0.0;
    QMap<QString, QMap<QString, double> > map_cantidades;
    qDebug()<<"query_compras_ayer_pasado";
    while (query_compras_ayer_pasado.next()) {
        int familia_id = query_compras_ayer_pasado.value(5).toInt();
        QString nombre = query_compras_ayer_pasado.value(1).toString();
        // SON BEBIDAS
        if(familia_id!=7)continue;
        map_cantidades[nombre]["SALDO"] += query_compras_ayer_pasado.value(2).toDouble();
        map_cantidades[nombre]["QUEDA"] += query_compras_ayer_pasado.value(2).toDouble();
        qDebug()<<familia_id<<" "<<nombre<<" "<<map_cantidades[nombre]["SALDO"]<<map_cantidades[nombre]["QUEDA"];
    }
    qDebug()<<"query_ventas_ayer_pasado";
    while (query_ventas_ayer_pasado.next()) {
        int familia_id = query_ventas_ayer_pasado.value(5).toInt();
        QString nombre = query_ventas_ayer_pasado.value(1).toString();
        // SON BEBIDAS
        if(familia_id!=8)continue;
        map_cantidades[nombre]["SALDO"] -= query_ventas_ayer_pasado.value(2).toDouble();
        map_cantidades[nombre]["QUEDA"] -= query_ventas_ayer_pasado.value(2).toDouble();
        qDebug()<<familia_id<<" "<<nombre<<" "<<map_cantidades[nombre]["SALDO"]<<map_cantidades[nombre]["QUEDA"];
    }
    qDebug()<<"query_compras_hoy";
    while (query_compras_hoy.next()) {
        int familia_id = query_compras_hoy.value(5).toInt();
        QString nombre = query_compras_hoy.value(1).toString();
        // SON BEBIDAS
        if(familia_id!=7)continue;
        map_cantidades[nombre]["ENTRADA_HOY"] += query_compras_hoy.value(2).toDouble();
        map_cantidades[nombre]["QUEDA"] += query_compras_hoy.value(2).toDouble();
        qDebug()<<familia_id<<" "<<nombre<<" "<<map_cantidades[nombre]["ENTRADA_HOY"]<<map_cantidades[nombre]["QUEDA"];
    }
    qDebug()<<"query_ventas_hoy";
    query_ventas_hoy.seek(-1);
    while (query_ventas_hoy.next()) {
        qDebug()<<"ventas hoy";
        int familia_id = query_ventas_hoy.value(5).toInt();
        QString nombre = query_ventas_hoy.value(1).toString();
        qDebug()<<familia_id<<" "<<nombre<<" ";
        // SON BEBIDAS
        if(familia_id!=8)continue;
        map_cantidades[nombre]["SALIDA_HOY"] += query_ventas_hoy.value(2).toDouble();
        map_cantidades[nombre]["QUEDA"] -= query_ventas_hoy.value(2).toDouble();
        qDebug()<<familia_id<<" "<<nombre<<" "<<map_cantidades[nombre]["SALIDA_HOY"]<<map_cantidades[nombre]["QUEDA"];
    }
    i++;
    QMapIterator<QString, QMap<QString, double> > iter(map_cantidades);
    format1.setPatternBackgroundColor(QColor(255, 255, 255));
    qDebug()<<"ventas hoy map";
    while (iter.hasNext()) {
        qDebug()<<"ventas hoy map";
        iter.next();
        xlsx.write("B" + QString().setNum(i), iter.key(), format1);
        xlsx.write("C" + QString().setNum(i), QString().setNum(iter.value()["SALDO"], ' ', 0).toDouble(), format1);
        xlsx.write("D" + QString().setNum(i), QString().setNum(iter.value()["ENTRADA_HOY"], ' ', 0).toDouble(), format1);
        xlsx.write("E" + QString().setNum(i), QString().setNum(iter.value()["SALIDA_HOY"], ' ', 0).toDouble(), format1);
        xlsx.write("F" + QString().setNum(i), QString().setNum(iter.value()["QUEDA"], ' ', 0).toDouble(), format1);
        i++;
    }
    i++;

    // VENTAS HOY COSTO 0

    query_ventas_hoy.seek(-1);
    format_0.setPatternBackgroundColor(QColor(255, 255, 0));
    xlsx.write("B" + QString().setNum(i), "Cliente", format_0);
    xlsx.mergeCells("C"+QString().setNum(i)+":E"+QString().setNum(i));
    xlsx.write("C" + QString().setNum(i), "Producto", format_0);
    xlsx.write("D" + QString().setNum(i), "", format_0);
    xlsx.write("E" + QString().setNum(i), "", format_0);
    xlsx.write("F" + QString().setNum(i), "Cantidad", format_0);
    format_0.setPatternBackgroundColor(QColor(255, 255, 255));

    i++;
    format1.setPatternBackgroundColor(QColor(255, 255, 255));
    while (query_ventas_hoy.next()) {
        qDebug()<<"ventas hoy costo 0";
        QString producto_nombre = query_ventas_hoy.value(1).toString();
        double cantidad = QString().setNum(query_ventas_hoy.value(2).toDouble(), ' ', 0).toDouble();
        double precio = QString().setNum(query_ventas_hoy.value(3).toDouble(), ' ', 2).toDouble();
        QString cliente_nombre = query_ventas_hoy.value(6).toString();
        qDebug()<<producto_nombre<<" "<<cantidad<<" "<<precio<<cliente_nombre;
        if(precio!=0.0) continue;
        qDebug()<<"no continue";

        xlsx.write("B" + QString().setNum(i), cliente_nombre, format1);
        xlsx.mergeCells("C"+QString().setNum(i)+":E"+QString().setNum(i));
        xlsx.write("C" + QString().setNum(i), producto_nombre, format1);
        xlsx.write("D" + QString().setNum(i), "", format1);
        xlsx.write("E" + QString().setNum(i), "", format1);
        xlsx.write("F" + QString().setNum(i), cantidad, format1);

        i++;
    }

    i=2;
    // CAJA
    query_ventas_hoy_sum.seek(-1);
    query_egresos_hoy_sum.seek(-1);
    query_compras_hoy_sum.seek(-1);
    double ventas_efectivo = 0.0, ventas_tarjetas = 0.0, egresos_efectivo = 0.0, egresos_tarjetas = 0.0;
    double compras_efectivo = 0.0, compras_tarjetas = 0.0;
    while (query_ventas_hoy_sum.next()) {
        double ventas_precio = QString().setNum(query_ventas_hoy_sum.value(3).toDouble(), ' ', 2).toDouble();
        QString ventas_pago = query_ventas_hoy_sum.value(4).toString();
        QString operacion = query_ventas_hoy_sum.value(0).toString();

        if(ventas_pago.compare("Efectivo") == 0)
            ventas_efectivo += ventas_precio;
        else
            ventas_tarjetas += ventas_precio;

    }
    while (query_egresos_hoy_sum.next()) {
        double egresos_precio = QString().setNum(query_egresos_hoy_sum.value(3).toDouble(), ' ', 2).toDouble();
        QString egresos_pago = query_egresos_hoy_sum.value(4).toString();
        QString operacion = query_egresos_hoy_sum.value(0).toString();

        if(egresos_pago.compare("Efectivo") == 0)
            egresos_efectivo += egresos_precio;
        else
            egresos_tarjetas += egresos_precio;
    }

    while (query_compras_hoy_sum.next()) {
        double compras_precio = QString().setNum(query_compras_hoy_sum.value(3).toDouble(), ' ', 2).toDouble();
        QString compras_pago = query_compras_hoy_sum.value(4).toString();
        QString operacion = query_compras_hoy_sum.value(0).toString();
        if(compras_pago.compare("Efectivo") == 0)
            compras_efectivo += compras_precio;
        else
            compras_tarjetas += compras_precio;

    }
    format1.setPatternBackgroundColor(QColor(150, 255, 100));
    xlsx.write("H" + QString().setNum(i), "Ventas", format1);
    xlsx.write("I" + QString().setNum(i), ventas_efectivo, format1);
    xlsx.write("J" + QString().setNum(i), "Efectivo", format1);
    i++;

    xlsx.write("H" + QString().setNum(i), "Ventas", format1);
    xlsx.write("I" + QString().setNum(i), ventas_tarjetas, format1);
    xlsx.write("J" + QString().setNum(i), "Tarjetas", format1);
    i++;
    format1.setPatternBackgroundColor(QColor(200, 150, 255));
    xlsx.write("H" + QString().setNum(i), "Egresos", format1);
    xlsx.write("I" + QString().setNum(i), egresos_efectivo, format1);
    xlsx.write("J" + QString().setNum(i), "Efectivo", format1);
    i++;
    xlsx.write("H" + QString().setNum(i), "Egresos", format1);
    xlsx.write("I" + QString().setNum(i), egresos_tarjetas, format1);
    xlsx.write("J" + QString().setNum(i), "Tarjetas", format1);
    i++;

    format1.setPatternBackgroundColor(QColor(150, 200, 255));
    xlsx.write("H" + QString().setNum(i), "Compras", format1);
    xlsx.write("I" + QString().setNum(i), compras_efectivo, format1);
    xlsx.write("J" + QString().setNum(i), "Efectivo", format1);
    i++;
    xlsx.write("H" + QString().setNum(i), "Compras", format1);
    xlsx.write("I" + QString().setNum(i), compras_tarjetas, format1);
    xlsx.write("J" + QString().setNum(i), "Tarjetas", format1);
    i++;
    format1.setPatternBackgroundColor(QColor(150, 200, 255));
    xlsx.write("H" + QString().setNum(i), "Total Efectivo", format1);
    xlsx.write("I" + QString().setNum(i), ventas_efectivo-egresos_efectivo, format1);
    i++;
    xlsx.write("H" + QString().setNum(i), "Total Tarjetas", format1);
    xlsx.write("I" + QString().setNum(i), ventas_tarjetas-egresos_tarjetas, format1);
    i++;
    xlsx.write("H" + QString().setNum(i), "Total", format1);
    xlsx.write("I" + QString().setNum(i), ventas_efectivo+ventas_tarjetas-egresos_efectivo-egresos_tarjetas, format1);


    i+=2;


    // KARDEX POLLOS


    saldo_ayer_pasado = 0.0;
    cantidad_compras_hoy = 0.0;
    cantidad_ventas_hoy = 0.0;
    saldo_hoy = 0.0;
    query_compras_ayer_pasado.seek(-1);
    while (query_compras_ayer_pasado.next()) {
        int conteo = query_compras_ayer_pasado.value(7).toInt();
        double medida = query_compras_ayer_pasado.value(8).toDouble();
        if(conteo == 0) continue;
        saldo_ayer_pasado += query_compras_ayer_pasado.value(2).toDouble()*medida;
    }
    query_ventas_ayer_pasado.seek(-1);
    while (query_ventas_ayer_pasado.next()) {
        int conteo = query_ventas_ayer_pasado.value(7).toInt();
        double medida = query_ventas_ayer_pasado.value(8).toDouble();
        if(conteo == 0) continue;
        saldo_ayer_pasado -= query_ventas_ayer_pasado.value(2).toDouble()*medida;
    }
    query_compras_hoy_sum.seek(-1);
    while (query_compras_hoy_sum.next()) {
        int conteo = query_compras_hoy_sum.value(7).toInt();
        double medida = query_compras_hoy_sum.value(8).toDouble();
        if(conteo == 0) continue;
        cantidad_compras_hoy += query_compras_hoy_sum.value(2).toDouble()*medida;
    }
    query_ventas_hoy_sum.seek(-1);
    while (query_ventas_hoy_sum.next()) {
        int conteo = query_ventas_hoy_sum.value(7).toInt();
        double medida = query_ventas_hoy_sum.value(8).toDouble();
        if(conteo == 0) continue;
        cantidad_ventas_hoy += query_ventas_hoy_sum.value(2).toDouble()*medida;
    }
    saldo_hoy = saldo_ayer_pasado+cantidad_compras_hoy-cantidad_ventas_hoy;
    format1.setPatternBackgroundColor(QColor(255, 255, 100));
    xlsx.write("H" + QString().setNum(i), "SALDO pollos:", format1);
    xlsx.write("I" + QString().setNum(i), QString().setNum(saldo_ayer_pasado, ' ', 3).toDouble(), format1);
    i++;
    xlsx.write("H" + QString().setNum(i), "HOY entrada:", format1);
    xlsx.write("I" + QString().setNum(i), QString().setNum(cantidad_compras_hoy, ' ', 3).toDouble(), format1);
    i++;
    xlsx.write("H" + QString().setNum(i), "HOY salida:", format1);
    xlsx.write("I" + QString().setNum(i), QString().setNum(cantidad_ventas_hoy, ' ', 3).toDouble(), format1);
    i++;
    xlsx.write("H" + QString().setNum(i), "QUEDA:", format1);
    xlsx.write("I" + QString().setNum(i), QString().setNum(saldo_hoy, ' ', 3).toDouble(), format1);


    xlsx.renameSheet("Sheet1", "Kardex");
    xlsx.selectSheet("Kardex");

    QString name_reporte;
    if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
        name_reporte = "kardex_machelo_" + ui->dateEdit_kardex->date().toString("yyyy-MM-dd")+".xlsx";
    }else{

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

    if(saveAsReporteKardexProductos()){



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

        QStringList s_n = ui->tableWidget->item(item->row(), 2)->text().split(QRegularExpression("-"), Qt::SkipEmptyParts);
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

        /*SoapSunatCall obj;

        QString str_ruc;
        if(SYSTEM->sistema == SYSTEM->XIARITO_8_DE_SEPTIEMBRE_APLAO){
            // MACHELO
            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
            obj.set_str_keyfile((char *)"mykey.pem");
            obj.set_str_password((char *)"Nfermann4");
            obj.set_str_cafile((char *)"myca.pem");
            obj.set_str_certfile((char *)"mycert.pem");
            obj.set_str_sec_username((char *)"20602406211EADMIMOD");
            obj.set_str_sec_password((char *)"Nfermann3");
            str_ruc = "20602406211";
        }else{

        }*/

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
        //obj.set_str_id_signature((char *)"signatureKG");
        //fileName_zip = QString(str_ruc+"-"+"RA"+"-"+str_fecha_emision+"-"+numero+".ZIP").toStdString();
        //fileName_xml = QString(str_ruc+"-"+"RA"+"-"+str_fecha_emision+"-"+numero+".XML").toStdString();

        /*if(!SYSTEM->comunicacion_baja(id, numero, fecha_emision, fecha_resumen, v_tipo_codigo, v_serie, v_numero, v_reason)) return;

        obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
        obj.set_str_zip_xml_out_filename((char *)"res.zip");
        obj.set_str_xml_file((char *)fileName_xml.c_str());

        if(obj.xmlDSig() < 0){
            QMessageBox::information(this, "Informacion", "No se puede firmar el/los documento","Aceptar");
            return;
        }else{
            qDebug() << "Se firmo el doc";
        }*/

    }
}
