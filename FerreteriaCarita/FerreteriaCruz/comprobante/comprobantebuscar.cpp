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

ComprobanteBuscar::ComprobanteBuscar(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ComprobanteBuscar)
{
    ui->setupUi(this);

    //Sistema::sistema = Sistema::NECAG;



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
    QString check_cotizacion, check_guiaRR, check_boleta, check_factura, check_pre_venta, check_ncredito, check_ndebito;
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
        check_pre_venta = NOTA_PEDIDO;
    }
    if(ui->checkBox_cotizacion->isChecked()){
        check_cotizacion = COTIZACION;
    }
    if(ui->checkBox_guiaRR->isChecked()){
        check_guiaRR = GUIARR;
    }
    if(ui->checkBox_ncredito->isChecked()){
        check_ncredito = NCREDITO;
    }
    if(ui->checkBox_ndebito->isChecked()){
        check_ndebito = NDEBITO;
    }
    QString str_query = "SELECT c.id, c.estado_item_nombre, CONCAT(c.serie,'-',c.numero)";
    str_query += ", GROUP_CONCAT(concat(FORMAT(c_h_prod.cantidad, 2), ' | ', c_h_prod.descripcion) SEPARATOR '\\n'), SUM(c_h_prod.precio)";
    str_query += ", c.nombre, c.pago_item_nombre, c.fecha_emision, c.operacion_item_nombre, c.tipo_item_nombre";
    str_query += " FROM comprobante c";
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
    if(check_cotizacion.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_cotizacion + "'";
        }else{

            tipo_item += "c.tipo_item_nombre = '" + check_cotizacion + "'";
        }
    }
    if(check_guiaRR.compare("") != 0){
        if(tipo_item.compare("") != 0){
            tipo_item += " OR c.tipo_item_nombre = '" + check_guiaRR + "'";
        }else{

            tipo_item += "c.tipo_item_nombre = '" + check_guiaRR + "'";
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
    //str_query += " DATE(c.fecha_emision) BET '" + dt_buscar.date().toString("yyyy-MM-dd") + "'";
    dt_buscar_ini.setDate(QDate(dt_buscar_fin.date().year(), dt_buscar_fin.date().month(), dt_buscar_fin.date().day()));

    if(dt_buscar_ini.date() > ui->dateTimeEdit_ini->date())
        dt_buscar_ini.setTime(QTime(0,0,0));
    else
        dt_buscar_ini.setTime(QTime(ui->dateTimeEdit_ini->dateTime().time().hour()
                                    , ui->dateTimeEdit_ini->dateTime().time().hour()
                                    , ui->dateTimeEdit_ini->dateTime().time().second()));
    str_query += " c.fecha_emision BETWEEN '" + dt_buscar_ini.toString("yyyy-MM-dd hh:mm:ss") + "' AND '" + dt_buscar_fin.toString("yyyy-MM-dd hh:mm:ss") + "'";
    str_query += " AND c.nombre LIKE '%"+nombre+"%'";
    str_query += ") AS c3 ON c3.c3_id = c.id";
    str_query += " LEFT JOIN comprobante_has_persona c_h_per ON c.id = c_h_per.comprobante_id";
    str_query += " LEFT JOIN persona per ON c_h_per.persona_cod = per.cod";
    str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
    //str_query += " JOIN (SELECT * FROM producto";
    //str_query += " WHERE nombre LIKE '%" + producto + "%')";
    //str_query += " AS prod ON prod.id = c_h_prod.producto_id";
    str_query += " WHERE c_h_prod.descripcion LIKE '%" + producto + "%'";
    str_query += " AND c.empresa = '"+QString().setNum(Sistema::sistema)+"'";
    str_query += " GROUP BY c.id";
    str_query += " ORDER BY c.numero DESC";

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
            QString nombreProducto = SYSTEM->getNombre_fromHtml(descripcion);
            QString marca = SYSTEM->getMarca_fromHtml(descripcion);
            nombreProducto = nombreProducto.simplified();
            marca = marca.simplified();

            QString str_cantidad = descripcion.split("|")[0];
            str_cantidad = str_cantidad.simplified();
            QTableWidgetItem* item_descripcion = new QTableWidgetItem(str_cantidad+" | "+nombreProducto+" "+marca);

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
            precio = QString().setNum(query.value(1).toDouble(), ' ', 1);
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

    if(SYSTEM->sistema == Sistema::NECAG){
        on_radioButton_necag_toggled(true);
        ui->radioButton_necag->setChecked(true);
    }else{
        on_radioButton_gomez_toggled(true);
        ui->radioButton_gomez->setChecked(true);
    }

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
            case Qt::Key_Down: {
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
    QDate item_date = QDateTime::fromString(ui->tableWidget->item(item->row(), 7)->text(), "dd-MM-yyyy hh:mm:ss").date();
    qDebug()<<item_date;
    if(item_date != QDate::currentDate()){
        if(SYSTEM->tipo_persona.compare(Persona::master) != 0){
            QMessageBox::warning(this, "Advertencia", "Solo puede con fecha de hoy.\nSe requiere al usuario \"Master\".", "Aceptar");
            return;
        }
    }

    QString estado = ui->tableWidget->item(item->row(), 1)->text();

    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();

    AdminPass* ap = new AdminPass(this);
    ap->setModalidad(AdminPass::CONFIRM_MY_PASS);
    //ap->setAttribute(Qt::WA_DeleteOnClose);
    ap->exec();
    bool confirmado = ap->get_confirmado();

    if(!confirmado){
        delete ap;
        return;
    }
    delete ap;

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
    /*
    int ret = QMessageBox::warning(this, "Advertencia"
                                   , "Este documento estará habilitado.", "Aceptar", "Cancelar");
    switch(ret){
    case 0:{

    }break;
    case 1:{
        return;
    }break;
    }*/
    QDate item_date = QDateTime::fromString(ui->tableWidget->item(item->row(), 7)->text(), "dd-MM-yyyy hh:mm:ss").date();
    qDebug()<<item_date<<endl;
    if(item_date != QDate::currentDate()){
        if(SYSTEM->tipo_persona.compare(Persona::master) != 0){
            QMessageBox::warning(this, "Advertencia", "Solo puede con fecha de hoy.\nSe requiere al usuario \"Master\".", "Aceptar");
            return;
        }
    }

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

    AdminPass* ap = new AdminPass(this);
    ap->setModalidad(AdminPass::CONFIRM_MY_PASS);
    //ap->setAttribute(Qt::WA_DeleteOnClose);
    ap->exec();
    bool confirmado = ap->get_confirmado();

    if(!confirmado){
        delete ap;
        return;
    }
    delete ap;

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
    qDebug() << directory << endl;
    QProcess* process = new QProcess(this);
    connect(process, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(on_myProccess_finished(int,QProcess::ExitStatus)));
    process->start("taskkill /F /IM EXCEL.exe");
    /*
    DatosModifcables* w = new DatosModifcables(this);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowFlag(Qt::Dialog);
    w->setWindowModality(Qt::WindowModal);

    connect(w, SIGNAL(closing()), this, SLOT(on_datosModificables_closing()));
    w->show();*/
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
        connect(process, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(on_myProccess_finished(int,QProcess::ExitStatus)));
        process->start("taskkill /F /IM EXCEL.exe");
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

}

void ComprobanteBuscar::on_pushButton_imprimir_clicked()
{
    print_pdf(1);
    //print_pdfCommand();
    //print_epson();
}
void ComprobanteBuscar::print_epson()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione item", "Aceptar");
        return;
    }
    QString operacion = ui->tableWidget->item(item->row(), 8)->text();
    QString documento = ui->tableWidget->item(item->row(), 9)->text();

    if(operacion.compare(VENTA) == 0 && (documento.compare(BOLETA) == 0 || documento.compare(FACTURA) == 0
                                         || documento.compare(NCREDITO) == 0 || documento.compare(COTIZACION) == 0
            || documento.compare(TICKET) == 0)){
        QString id = ui->tableWidget->item(item->row(), 0)->text();

        QString str_query;
        str_query = "(SELECT serie, numero, fecha_emision, delivery, vuelto, pago_item_nombre, direccion, nombre FROM comprobante WHERE id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT per.cod, per.nombre, per.direccion, per.tipo_item_nombre, '', '', '', '' FROM comprobante_has_persona com_h_per";
        str_query += " JOIN persona per ON per.cod = com_h_per.persona_cod";
        str_query += " WHERE com_h_per.comprobante_id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT com_h_prod.cantidad, 'UND', com_h_prod.descripcion, com_h_prod.precio, '', '', '', '' FROM comprobante_has_producto com_h_prod";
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

            // SELECT CHARACTER CODE TABLE PC850 MULTILINGUAL
            //out << (qint64)0x001B7440;

            //SYSTEM->insertImage(out, "corp_logo_epson.png");
            qDebug()<<"fin image"<<endl;
            /*
            for(int j = 0; j < 4; j++){
                out<<(qint64)0x0A;
            }*/
            //qDebug()<<getchar()<<endl;
            SYSTEM->epson_lineFeed(out);

            QVector<QString> centerTexts;

            centerTexts.push_back("RUC: 20600590121");
            centerTexts.push_back("AV. SEPULVEDA NRO. 218");
            centerTexts.push_back("AREQUIPA - AREQUIPA - MIRAFLORES");
            centerTexts.push_back("TEL/CEL: 941083173 - 957846064");
            centerTexts.push_back("Correo: coorporacionmerycruz@gmail.com");
            centerTexts.push_back("                                         ");
            centerTexts.push_back("                                         ");
        /*
            if(str_tipo_item == str_npedido)
                centerTexts.push_back("Ticket Nota de Pedido");

            if(str_tipo_item == str_salida)
                centerTexts.push_back("Ticket Salida");
        */
            SYSTEM->centerTexts(centerTexts, 48);
            for(int i = 0; i < centerTexts.size(); i++){
                SYSTEM->epson_printText(out, centerTexts[i]);
            }
            centerTexts.clear();

            QString nombre;

            if(documento.compare("Pre-Venta") == 0){
                //centerTexts.push_back("Pre-Venta");
                out << (qint64)0x001B2108;
                SYSTEM->epson_printText(out, SYSTEM->centerText("PRE-VENTA", 48));
                out << (qint64)0x001B2100;

                SYSTEM->epson_printText(out, SYSTEM->centerText(serie + "-" + numero, 48));

                SYSTEM->epson_printText(out, SYSTEM->centerText("", 48));

                if(cod.length() == 8){
                    QString codigo = "DNI:       "+cod;
                    SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
                }
                if(cod.length() == 11){
                    QString codigo = "RUC:       "+cod;
                    SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
                }
                if(cod.length() != 11 || cod.length() != 8){

                }
            }
            if(documento.compare("Cotizacion") == 0){
                out << (qint64)0x001B2108;
                SYSTEM->epson_printText(out, SYSTEM->centerText("COTIZACION", 48));
                out << (qint64)0x001B2100;

                SYSTEM->epson_printText(out, SYSTEM->centerText(serie + "-" + numero, 48));

                SYSTEM->epson_printText(out, SYSTEM->centerText("", 48));

                if(cod.length() == 8){
                    QString codigo = "DNI:       "+cod;
                    SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
                }
                if(cod.length() == 11){
                    QString codigo = "RUC:       "+cod;
                    SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
                }
                if(cod.length() != 11 || cod.length() != 8){

                }
            }
            if(documento.compare("Boleta") == 0){
                out << (qint64)0x001B2108;
                SYSTEM->epson_printText(out, SYSTEM->centerText("BOLETA ELECTRONICA", 48));
                out << (qint64)0x001B2100;

                SYSTEM->epson_printText(out, SYSTEM->centerText(serie + "-" + numero, 48));

                SYSTEM->epson_printText(out, SYSTEM->centerText("", 48));

                if(cod.length() == 8){
                    QString codigo = "DNI:       "+cod;
                    SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
                }
            }
            if(documento.compare("Factura") == 0){
                out << (qint64)0x001B2108;
                SYSTEM->epson_printText(out, SYSTEM->centerText("FACTURA ELECTRONICA", 48));
                out << (qint64)0x001B2100;

                SYSTEM->epson_printText(out, SYSTEM->centerText(serie + "-" + numero, 48));

                SYSTEM->epson_printText(out, SYSTEM->centerText("", 48));

                if(cod.length() == 11){
                    QString codigo = "RUC:       "+cod;
                    SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
                }
            }
            if(documento.compare(NCREDITO) == 0){
                //centerTexts.push_back("Pre-Venta");
                out << (qint64)0x001B2108;
                SYSTEM->epson_printText(out, SYSTEM->centerText("NOTA DE CREDITO ELECTRONICA", 48));
                out << (qint64)0x001B2100;

                SYSTEM->epson_printText(out, SYSTEM->centerText(serie + "-" + numero, 48));

                SYSTEM->epson_printText(out, SYSTEM->centerText("", 48));

                if(cod.length() == 8){
                    QString codigo = "DNI:       "+cod;
                    SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
                }
                if(cod.length() == 11){
                    QString codigo = "RUC:       "+cod;
                    SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
                }
            }
            nombre = "Señor(es): " + nombre_query;
            nombre.replace("\t", " ");
            nombre.replace("\n", " ");
            nombre.replace("\r", " ");
            nombre = SYSTEM->align_left(11, nombre, 48);
            //SYSTEM->insert_right_spaces(nombre, 48 - nombre.length()%48);
            SYSTEM->epson_printText(out, nombre);
            QString direccion = "Direccion: " + direccion_query;
            direccion.replace("\t", " ");
            direccion.replace("\n", " ");
            direccion.replace("\r", " ");
            direccion = SYSTEM->align_left(11, direccion, 48);
            //SYSTEM->insert_right_spaces(direccion, 48 - direccion.length()%48);
            SYSTEM->epson_printText(out, direccion);

            centerTexts.push_back("                                          ");

            centerTexts.push_back("Fecha: " + dt.date().toString("dd/MM/yyyy"));
            centerTexts.push_back("Hora: " + dt.time().toString("hh:mm:ss"));
            centerTexts.push_back("================================================");
            centerTexts.push_back("Cant    Descripcion                             ");
            centerTexts.push_back("                      P.Unit       P.Total      ");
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
            double total = 0.0, igv = 0.18;
            while(query.next()){
                QString cantidad = QString().setNum(query.value(0).toDouble(), ' ', 0);
                QString unidad = query.value(1).toString();
                QString descripcion = query.value(2).toString();
                //QString peso = ui->tableWidget->item(i, 3)->text();
                QString p_unit =  QString().setNum(query.value(3).toDouble()/cantidad.toDouble(), ' ', 2);
                QString p_total = QString().setNum(query.value(3).toDouble(), ' ', 2);
                total += query.value(3).toDouble();
                //double p_total = ui->tableWidget->item(i, 5)->text().toDouble();
                //QString str_p_total = QString().setNum(p_total, ' ', 1);

                SYSTEM->align_left(cantidad, 8);
                //SYSTEM->align_left(unidad, 8);
                SYSTEM->align_left(descripcion, 62);
                SYSTEM->align_left(p_unit, 13);
                //SYSTEM->align_left(peso, 13);
                //SYSTEM->align_left(p_unit, 12);
                SYSTEM->justified(p_total, 13);

                QString text = cantidad
                        + descripcion + p_unit
                        + p_total;
                SYSTEM->epson_printText(out, text);

                centerTexts.push_back("                                    ");
            }

            QString str_st = QString().setNum(total / (1.0 + igv), ' ', 2);
            SYSTEM->justified(str_st, 6);
            QString str_i = QString().setNum(total / (1.0 + igv) * igv, ' ', 2);
            SYSTEM->justified(str_i, 6);
            QString str_t = QString().setNum(total, ' ', 2);
            SYSTEM->justified(str_t, 6);
            QString str_d = QString().setNum(delivery_query, ' ', 1);
            SYSTEM->justified(str_d, 6);
            QString str_v = QString().setNum(vuelto_query, ' ', 1);
            SYSTEM->justified(str_v, 6);
            SYSTEM->justified(str_t, 13);
            QString str_sub_total = "Sub-Total: " + str_st;
            QString str_igv = "IGV: " + str_i;
            QString str_total = "Total: " + str_t;
            QString str_delivery = "Delivery: " + str_d;
            QString str_vuelto = "Vuelto: " + str_v;
            QVector<QString> totales;
            totales.push_back("------------------------");
            totales.push_back(str_sub_total);
            totales.push_back(str_igv);
            totales.push_back(str_total);
            totales.push_back("------------------------");
            //totales.push_back(str_delivery);
            //totales.push_back(str_vuelto);
            totales.push_back(" ");
            QString cbc_value = "SON: " + SYSTEM->generate_cbc_value(total, 0);
            if(cbc_value.length() > 48){
                totales.push_back(SYSTEM->centerText(cbc_value.mid(0, 48), 48));
                totales.push_back(SYSTEM->centerText(cbc_value.mid(48, 48), 48));
            }else{
                totales.push_back(SYSTEM->centerText(cbc_value, 48));
            }
            totales.push_back(" ");
            QString forma_de_pago = QString("Forma de Pago:" + pago_query.toUpper());
            totales.push_back(SYSTEM->centerText(forma_de_pago, 48));
            totales.push_back(" ");
            QString clave_wifi = "*** Clave Wifi: SIN INTERNET ***";
            totales.push_back(SYSTEM->centerText(clave_wifi, 48));

            SYSTEM->rightTexts(totales, 48);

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
            str_query = "SELECT digestValue FROM comprobante_data WHERE comprobante_id="+id;
            QString digestValue;
            if(query.exec(str_query)){
                query.next();
                digestValue = query.value(0).toString();

            }
            SYSTEM->epson_printText(out, SYSTEM->centerText(digestValue, 48));
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("")));

            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("\"'Cambiar a Boleta o Factura'\""), 48));

            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Para descargar su comprobante"), 48));
            //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Ingrese a \"elpolloleal.com\""), 48));

            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);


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

            QString lpt_print = "\"\\\\localhost\\EPSOM TM-T20II\"";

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
            qDebug()<<command<<endl;

            QProcess::execute(command);

        }

    }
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
        || documento.compare(NCREDITO) == 0 || documento.compare(NOTA_PEDIDO) == 0
        || documento.compare(COTIZACION) == 0)){
        QString id = ui->tableWidget->item(item->row(), 0)->text();

        QString str_query;
        str_query = "(SELECT c.serie, c.numero, c.fecha_emision, c.delivery, c.vuelto, c.pago_item_nombre";
        str_query += ", c.direccion, c.nombre, cd.digestValue, c.contacto, c.moneda, cd.signatureValue, c.responseCode, c.motivo";
        str_query += " FROM comprobante c LEFT JOIN comprobante_data cd ON c.id = cd.comprobante_id WHERE c.id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT per.cod, per.nombre, per.direccion, per.tipo_item_nombre, '', '', '', '', '', '', '', '', '', '' FROM comprobante_has_persona com_h_per";
        str_query += " JOIN persona per ON per.cod = com_h_per.persona_cod";
        str_query += " WHERE com_h_per.comprobante_id='"+id+"')";
        str_query += "UNION ALL";
        str_query += "(SELECT com_h_prod.cantidad, 'UND', com_h_prod.descripcion, com_h_prod.precio, prod.codigo, com_h_prod.serie, '', '', '', '', '', '', '', '' FROM comprobante_has_producto com_h_prod";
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
            QString signatureValue = query.value(11).toString();
            QString responseCode = query.value(12).toString();
            QString motivo = query.value(13).toString();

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
;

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
                              , cantidades, unidades, nombres, precios, total, digestValue, signatureValue, preview);

        }

    }
}
void ComprobanteBuscar::print_pdfCommand()
{
    QProcess::execute("taskkill /IM AcroRd32.exe /F");

    QProcess::startDetached(command);
}
void ComprobanteBuscar::print_xml()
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

    print_pdf(0);
    print_xml();

    SmtpClient smtp("smtp.gmail.com", 465, SmtpClient::SslConnection);

    // We need to set the username (your email address) and the password
    // for smtp authentification.

    smtp.setUser("efact.necagygomez@gmail.com");
    smtp.setPassword("nArputo-");


    MimeMessage message;

    QString str_ruc;
    QString str_razon;
    if(SYSTEM->sistema == Sistema::GOMEZ){
        str_ruc = "20455163006";
        str_razon = "INVERSIONES PEDRO GOMEZ P & O E.I.R.L.";
    }else{
        str_ruc = "20604048312";
        str_razon = "NEGOCIOS COMERCIALES ARREDONDO GUTIERREZ PL & S E.I.R.L.";
    }

    message.setSender(new EmailAddress("efact.necagygomez@gmail.com", str_razon));
    message.addRecipient(new EmailAddress(ui->lineEdit_correo->text(), nombre));

    QString s_n = ui->tableWidget->item(item->row(), 2)->text();
    message.setSubject("Comprobante Electrónico de Serie y Número: "+s_n);

    QString code_doc;
    if(documento.compare(BOLETA) == 0){
        code_doc = "03";
    }
    if(documento.compare(FACTURA) == 0){
        code_doc = "01";
    }
    if(documento.compare(NCREDITO) == 0){
        code_doc = "07";
    }
    QString fileName_pdf;
    if(documento.compare(COTIZACION) == 0)
        fileName_pdf = QString(QString("VENTAS.PDF"));
    else
        fileName_pdf = QString(str_ruc+"-"+code_doc+"-"+s_n+".PDF");
    QString fileName_xml = QString(str_ruc+"-"+code_doc+"-"+s_n+".XML");
    QString fileName_zip = QString(str_ruc+"-"+code_doc+"-"+s_n+".ZIP");
    QString copy_dir_pdf = QDir::currentPath() + "/../comprobantes/" + fileName_pdf;
    QString copy_dir_xml = QDir::currentPath() + "/../comprobantes/" + fileName_xml;
    QString copy_dir_zip = QDir::currentPath() + "/../comprobantes/" + fileName_zip;

    // Now we need to create a MimeHtml object for HTML content
    message.addPart(new MimeAttachment(new QFile(copy_dir_pdf)));
    message.addPart(new MimeAttachment(new QFile(copy_dir_xml)));

    smtp.connectToHost();
    smtp.login();

    if(smtp.sendMail(message)){
        QString id = ui->tableWidget->item(item->row(), 0)->text();
        QString str_query = "UPDATE comprobante SET email='"+ui->lineEdit_correo->text()+"', enviado_email=1 WHERE id="+id;
        QSqlQuery query;
        if(query.exec(str_query)){
            ui->label_email->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/check.jpg")));
        }
        QMessageBox::information(this, "Informacion", "Ya esta", "Aceptar");
    }else{
        QString id = ui->tableWidget->item(item->row(), 0)->text();
        QString str_query = "UPDATE comprobante SET email='"+ui->lineEdit_correo->text()+"', enviado_email=0 WHERE id="+id;
        QSqlQuery query;
        if(query.exec(str_query)){
            ui->label_email->setPixmap(QPixmap::fromImage(QImage(":/new/Iconos/uncheck.png")));
        }

        QMessageBox::warning(this, "Advertencia", "Hubo algun error y no pude enviar el correo", "Aceptar");
    }
    QFile file;
    file.setFileName(fileName_xml);
    file.remove();
    file.setFileName(fileName_zip);
    file.remove();
    file.setFileName(fileName_pdf);
    file.remove();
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

void ComprobanteBuscar::on_radioButton_necag_toggled(bool checked)
{
    if(checked){
        Sistema::sistema = Sistema::NECAG;
        ui->radioButton_necag->setStyleSheet("background-color: rgb(255, 0, 0);\ncolor: rgb(255, 255, 255);");
        ui->radioButton_gomez->setStyleSheet("background-color: rgb(255, 255, 255);\ncolor: rgb(0, 0, 0);");
    }else{
        Sistema::sistema = Sistema::GOMEZ;
        ui->radioButton_necag->setStyleSheet("background-color: rgb(255, 255, 255);\ncolor: rgb(0, 0, 0);");
        ui->radioButton_gomez->setStyleSheet("background-color: rgb(0, 0, 255);\ncolor: rgb(255, 255, 255);");
    }

    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    set_buscar();
}

void ComprobanteBuscar::on_radioButton_gomez_toggled(bool checked)
{
    if(checked){
        Sistema::sistema = Sistema::GOMEZ;
        ui->radioButton_necag->setStyleSheet("background-color: rgb(255, 255, 255);\ncolor: rgb(0, 0, 0);");
        ui->radioButton_gomez->setStyleSheet("background-color: rgb(0, 0, 255);\ncolor: rgb(255, 255, 255);");
    }else{
        Sistema::sistema = Sistema::NECAG;
        ui->radioButton_necag->setStyleSheet("background-color: rgb(255, 0, 0);\ncolor: rgb(255, 255, 255);");
        ui->radioButton_gomez->setStyleSheet("background-color: rgb(255, 255, 255);\ncolor: rgb(0, 0, 0);");
    }
    dt_buscar_ini = ui->dateTimeEdit_ini->dateTime();
    dt_buscar_fin = ui->dateTimeEdit_fin->dateTime();
    pos = 0;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    set_buscar();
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

        SoapSunatCall obj = SYSTEM->setCompany(Sistema::sistema);

        QString str_ruc = "";
        if(SYSTEM->sistema == Sistema::GOMEZ) str_ruc = "20455163006";
        if(SYSTEM->sistema == Sistema::NECAG) str_ruc = "20604048312";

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

void ComprobanteBuscar::on_pushButton_doCreditNote_clicked()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        QMessageBox::warning(this, "Advertencia", "Seleccione item", "Aceptar");
        return;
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

        qDebug()<<str_query<<endl;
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

void ComprobanteBuscar::on_pushButton_enviarAlContador_clicked()
{
    directory = QDir::currentPath();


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


    /*ui->checkBox_venta->setChecked(true);
    ui->checkBox_compra->setChecked(false);
    ui->checkBox_egresos->setChecked(false);

    ui->checkBox_boleta->setChecked(true);
    ui->checkBox_factura->setChecked(true);
    ui->checkBox_ncredito->setChecked(true);
    ui->checkBox_ticket->setChecked(false);
    ui->checkBox_ndebito->setChecked(false);

    ui->checkBox_efectivo->setChecked(false);
    ui->checkBox_visa->setChecked(false);
    ui->checkBox_masterCard->setChecked(false);*/
    if(saveAsReporteAdmin(SYSTEM->NECAG) && saveAsReporteAdmin(SYSTEM->GOMEZ)){
        SmtpClient smtp("smtp.gmail.com", 465, SmtpClient::SslConnection);
        smtp.setUser("efact.necagygomez@gmail.com");
        smtp.setPassword("nArputo-");

        MimeMessage message;

        QString str_ruc;
        QString str_razon;
        str_razon = "REPORTES DE NECAG Y GOMEZ";

        message.setSender(new EmailAddress("efact.necagygomez@gmail.com", str_razon));
        message.addRecipient(new EmailAddress("FELIPECHAMBI1@HOTMAIL.COM", "REPORTES"));

        QString necag_reporte, gomez_reporte;
        necag_reporte = "ventas_necag" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
        gomez_reporte = "ventas_gomez" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";

        // Now we need to create a MimeHtml object for HTML content
        message.addPart(new MimeAttachment(new QFile(necag_reporte)));
        message.addPart(new MimeAttachment(new QFile(gomez_reporte)));

        message.setSubject("REPORTES CONTABLES DE VENTAS DE NECAG Y GOMEZ");

        smtp.connectToHost();
        smtp.login();

        if(smtp.sendMail(message)){

            QMessageBox::information(this, "Informacion", "Ya esta", "Aceptar");
        }else{

            QMessageBox::warning(this, "Advertencia", "Hubo algun error y no pude enviar el correo", "Aceptar");
        }
        QFile file;
        file.setFileName(necag_reporte);
        file.remove();
        file.setFileName(gomez_reporte);
        file.remove();
        smtp.quit();
    }else{
        QMessageBox::warning(this, "Advertencia", "No se pudo guardar el EXCEL", "Aceptar");
    }
}
bool ComprobanteBuscar::saveAsReporteAdmin(int empresa)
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

    check_venta = VENTA;
    check_boleta = BOLETA;
    check_factura = FACTURA;
    check_ncredito = NCREDITO;

    QString str_query = "SELECT c.tipo_item_nombre, c.serie, c.numero, c.fecha_emision";
    str_query += ", per.cod, c.nombre";
    str_query += ", SUM(c_h_prod.precio)/1.18, SUM(c_h_prod.precio)/1.18*0.18, SUM(c_h_prod.precio)";
    str_query += ", c.estado_item_nombre, c.estado_sunat, '', ''";
    str_query += ", CONCAT(c_ref.serie,'-',c_ref.numero)";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_comprobante c_h_c ON c.id = c_h_c.comprobante_id";
    str_query += " LEFT JOIN comprobante c_ref ON c_ref.id = c_h_c.comprobante_id1";
    str_query += " LEFT JOIN comprobante_has_persona c_h_per ON c.id = c_h_per.comprobante_id";
    str_query += " LEFT JOIN persona per ON c_h_per.persona_cod = per.cod";
    //str_query += " LEFT JOIN usuario u ON c.cajero_usuario_id = u.id";
    str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
    str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
    str_query += " JOIN familia fam ON prod.familia_id = fam.id";
    //str_query += " WHERE c.nombre LIKE '%" + nombre + "%'";
    //str_query += " AND prod.nombre LIKE '%" + producto + "%'";
    str_query += " WHERE c.fecha_emision BETWEEN '" + fecha_ini + "' AND '" + fecha_fin + "'";
    str_query += " AND c.empresa = '"+QString().setNum(empresa)+"'";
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

            if(estado.compare("Anulado") == 0 || estado_sunat.compare("Anulado") == 0){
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
    if(empresa == SYSTEM->NECAG){
        name_reporte = "ventas_necag" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
    }else{
        if(empresa == SYSTEM->GOMEZ){
            name_reporte = "ventas_gomez" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd")
                    + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd")+".xlsx";
        }else{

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
