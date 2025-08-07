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
        check_pre_venta = TICKET;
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
    str_query += ", GROUP_CONCAT(concat(c_h_prod.cantidad, ' | ', c_h_prod.descripcion) SEPARATOR '\\n'), SUM(c_h_prod.precio)";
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
    /*
    int ret = QMessageBox::warning(this, "Advertencia"
                                   , "Va a anular un documento. ¿Esta seguro(a)?", "Aceptar", "Cancelar");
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
    /*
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
    //qDebug() << "Exit Code: " << exitCode;
    //qDebug() << "Exit Status: " << exitStatus;

    //if (exitCode == 0) {
    QSqlQuery query;
    QString str_query;
    QXlsx::Document xlsx;
    int i=1;
    QXlsx::Format format3;

    //xlsx.renameSheet("Sheet1", "Pollo a la Brasa");


    i = 1;
    double total_pollo_brasa = 0.0, real_brasa = 0.0;
    // CONSULTA
    {
        str_query = "SELECT c_h_prod.descripcion, SUM(prod.medida*c_h_prod.cantidad)";
        str_query += ", SUM(c_h_prod.cantidad)";
        str_query += ", prod.precio";
        str_query += ", SUM(c_h_prod.precio), DATE(c.fecha_emision), c.operacion_item_nombre";
        str_query += ", c.tipo_item_nombre, fam.id, prod.id, fam.nombre, c.nombre";
        str_query += " FROM";
        str_query += " (SELECT * FROM comprobante c WHERE c.estado_item_nombre = '" + QString(ACTIVO) + "'" + ") AS c";
        str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
        str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
        str_query += " JOIN familia fam ON fam.id = prod.familia_id";
        str_query += " GROUP BY DATE(c.fecha_emision), c.nombre, c.operacion_item_nombre, c.tipo_item_nombre, fam.id, prod.id, c_h_prod.descripcion";
        //str_query += " ORDER BY fam.id, producto_id, c.fecha_emision, c.operacion_item_nombre, c.tipo_item_nombre";

        qDebug()<<str_query<<endl;

        if(query.exec(str_query)){

        }else{
            return;
        }
    }

    i = 1;
    double total_pollo_broaster = 0.0, real_broaster = 0.0, queda_manana_broaster = 0.0;
    double total_ingresos = 0.0, total_egresos = 0.0;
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


    i = 1;
    double total_gaseosas = 0.0;
    // BEBIDAS
    {
        qDebug()<<str_query<<endl;
        if(1){
            double total_costo = 0.0, total = 0.0;
            double total_costo_fam = 0.0, total_fam = 0.0;
            QXlsx::Format format1;
            QString temp_categoria = "-1";
            i=1;

            QString producto_nombre;
            QMap<QString, QMap<QString, QVector<double> > > valores;
            //query.seek(2);
            while(query.next()){
                QString real, cantidad, p_unit, p_total;
                producto_nombre = query.value(0).toString();
                real = QString().setNum(query.value(1).toDouble(), ' ', 3);
                cantidad = QString().setNum(query.value(2).toDouble(), ' ', 3);
                p_unit = QString().setNum(query.value(3).toDouble(), ' ', 1);
                p_total = QString().setNum(query.value(4).toDouble(), ' ', 1);
                QDate fecha_emision = query.value(5).toDate();
                QString operacion = query.value(6).toString();
                QString tipo = query.value(7).toString();
                int familia_id = query.value(8).toInt();
                QString familia_nombre = query.value(10).toString();
                //producto_id = query_hoy.value(9).toInt();

                /*
                if(familia_id != 1 && familia_id != 2 && familia_id != 3 && familia_id != 4
                        && familia_id != 10 && familia_id != 11 && familia_id != 12
                        && familia_id != 13 && familia_id != 14 && familia_id != 15) continue;*/
                //if(fecha_emision != ui->dateEdit_exportar->date()) continue;
                //if(operacion.compare(VENTA) != 0) continue;
                if(operacion.compare(VENTA) == 0){
                    if(tipo.compare(COTIZACION) == 0){
                        continue;
                    }
                }

                if(valores[familia_nombre][producto_nombre].size() != 12){
                    valores[familia_nombre][producto_nombre] = QVector<double>(12);
                    //temp_producto_nombre = producto_nombre;
                }

                if(operacion.compare(COMPRA) == 0){
                    if(fecha_emision < ui->dateEdit_exportar->date()){
                        valores[familia_nombre][producto_nombre][0] += real.toDouble();
                        valores[familia_nombre][producto_nombre][1] += cantidad.toDouble();
                        valores[familia_nombre][producto_nombre][2] = p_unit.toDouble();
                        valores[familia_nombre][producto_nombre][3] += p_total.toDouble();
                    }
                    if(fecha_emision == ui->dateEdit_exportar->date()){
                        valores[familia_nombre][producto_nombre][4] += real.toDouble();
                        valores[familia_nombre][producto_nombre][5] += cantidad.toDouble();
                        valores[familia_nombre][producto_nombre][6] = p_unit.toDouble();
                        valores[familia_nombre][producto_nombre][7] += p_total.toDouble();
                    }

                }
                if(operacion.compare(VENTA) == 0){
                    if(tipo.compare(NCREDITO) == 0){
                        //valores[nombre] = QVector<double>();
                        if(fecha_emision < ui->dateEdit_exportar->date()){
                            valores[familia_nombre][producto_nombre][0] += real.toDouble();
                            valores[familia_nombre][producto_nombre][1] += cantidad.toDouble();
                            valores[familia_nombre][producto_nombre][2] = p_unit.toDouble();
                            valores[familia_nombre][producto_nombre][3] += p_total.toDouble();
                        }
                        if(fecha_emision == ui->dateEdit_exportar->date()){
                            valores[familia_nombre][producto_nombre][4] += real.toDouble();
                            valores[familia_nombre][producto_nombre][5] += cantidad.toDouble();
                            valores[familia_nombre][producto_nombre][6] = p_unit.toDouble();
                            valores[familia_nombre][producto_nombre][7] += p_total.toDouble();
                        }

                    }else{
                        if(fecha_emision < ui->dateEdit_exportar->date()){
                            valores[familia_nombre][producto_nombre][0] -= real.toDouble();
                            valores[familia_nombre][producto_nombre][1] -= cantidad.toDouble();
                            valores[familia_nombre][producto_nombre][2] = p_unit.toDouble();
                            valores[familia_nombre][producto_nombre][3] -= p_total.toDouble();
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
            QMapIterator<QString, QMap<QString, QVector<double> > > it(valores);
            double cantidad = 0.0;
            while(it.hasNext()){
                it.next();
                QString categoria = it.key();
                //qDebug()<<i<<endl;
                if(temp_categoria.compare(categoria) != 0){
                    if(temp_categoria.compare("-1") != 0){
                        format1.setPatternBackgroundColor(QColor(200, 255, 150));
                        format1.setFontColor(QColor(Qt::black));

                        xlsx.write("E" + QString().setNum(i), cantidad, format1);

                        format1.setPatternBackgroundColor(QColor(200, 255, 150));
                        format1.setFontColor(QColor(Qt::black));

                        xlsx.write("G" + QString().setNum(i), total_costo_fam, format1);

                        format1.setPatternBackgroundColor(QColor(200, 255, 150));
                        format1.setFontColor(QColor(Qt::black));

                        xlsx.write("I" + QString().setNum(i), total_fam, format1);
                        total_costo_fam = 0.0;
                        total_fam = 0.0;
                        cantidad = 0.0;
                    }
                    i=1;
                    temp_categoria = categoria;
                    xlsx.addSheet(categoria);

                    xlsx.setColumnWidth(1, 65);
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
                QMapIterator<QString, QVector<double> > it_familia(it.value());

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
                    p_total = QString().setNum(it_familia.value()[11]-it_familia.value()[7], ' ', 1);
                    if(hoy_sal.toDouble() == 0.0){
                        p_unit = QString().setNum(0.0, ' ', 1);
                    }else{
                        p_unit = QString().setNum(p_total.toDouble()/hoy_sal.toDouble(), ' ', 1);
                    }


                    total_costo += costo.toDouble();
                    total += p_total.toDouble();

                    total_costo_fam += costo.toDouble();
                    total_fam += p_total.toDouble();

                    format1.setPatternBackgroundColor(QColor(200, 255, 150));
                    format1.setFontColor(QColor(Qt::black));
                    format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    format1.setBorderStyle(QXlsx::Format::BorderDashDotDot);
                    xlsx.write("A" + QString().setNum(i), nombre, format1);
                    format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                    format3.setBorderStyle(QXlsx::Format::BorderThin);

                    format1.setPatternBackgroundColor(QColor(255, 0, 0));
                    format1.setFontColor(QColor(Qt::white));


                    xlsx.write("B" + QString().setNum(i), QString().setNum(saldo_ayer.toDouble(), ' ', 3), format1);
                    xlsx.write("C" + QString().setNum(i), QString().setNum(hoy_ent.toDouble(), ' ', 3), format1);
                    xlsx.write("D" + QString().setNum(i), QString().setNum(hoy_sal.toDouble(), ' ', 3), format1);
                    xlsx.write("E" + QString().setNum(i)
                               , QString().setNum(saldo_ayer.toDouble()+(hoy_ent.toDouble()-hoy_sal.toDouble()), ' ', 3), format1);
                    cantidad += saldo_ayer.toDouble()+(hoy_ent.toDouble()-hoy_sal.toDouble());
                    format1.setPatternBackgroundColor(QColor(200, 255, 150));
                    format1.setFontColor(QColor(Qt::black));

                    xlsx.write("F" + QString().setNum(i), QString().setNum(costo_unit.toDouble(), ' ', 1), format1);
                    xlsx.write("G" + QString().setNum(i), QString().setNum(costo.toDouble(), ' ', 1), format1);
                    xlsx.write("H" + QString().setNum(i), QString().setNum(p_unit.toDouble(), ' ', 1), format1);
                    xlsx.write("I" + QString().setNum(i), QString().setNum(p_total.toDouble(), ' ', 1), format1);

                    i++;
                }

            }

            format1.setPatternBackgroundColor(QColor(200, 255, 150));
            format1.setFontColor(QColor(Qt::black));

            xlsx.write("E" + QString().setNum(i), cantidad, format1);

            format1.setPatternBackgroundColor(QColor(200, 255, 150));
            format1.setFontColor(QColor(Qt::black));

            xlsx.write("G" + QString().setNum(i), total_costo_fam, format1);

            format1.setPatternBackgroundColor(QColor(200, 255, 150));
            format1.setFontColor(QColor(Qt::black));

            xlsx.write("I" + QString().setNum(i), total_fam, format1);
            total_costo_fam = 0.0;
            total_fam = 0.0;
            /*
            format1.setPatternBackgroundColor(QColor(200, 255, 150));
            format1.setFontColor(QColor(Qt::black));

            xlsx.write("G" + QString().setNum(i), total_costo, format1);

            format1.setPatternBackgroundColor(QColor(200, 255, 150));
            format1.setFontColor(QColor(Qt::black));

            xlsx.write("I" + QString().setNum(i), total, format1);*/
        }else{
            return;
        }
    }

    QString name_reporte = "reporte_" + ui->dateEdit_exportar->date().toString("dd-MM-yyyy")+ ".xlsx";

    if(xlsx.saveAs(directory + "/" + name_reporte))
    {
        QProcess process;
        // machelo
        //process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office15\\EXCEL.exe\" \""
        //                     + directory + "/" + name_reporte + "\"");
        // bill mc quack caja 2
        process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office16\\EXCEL.exe\" \""
                              + directory + "/" + name_reporte + "\"");

        //process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office16\\EXCEL.exe\" \""
        //                      + directory + "/" + name_reporte + "\"");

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
    //print_pdf();
    //print_pdfCommand();
    print_epson();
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
        str_query += "(SELECT com_h_prod.cantidad, 'UND', com_h_prod.descripcion, com_h_prod.precio, com_h_prod.peso, '', '', '' FROM comprobante_has_producto com_h_prod";
        str_query += " JOIN producto prod ON prod.id = com_h_prod.producto_id";
        str_query += " WHERE com_h_prod.comprobante_id='"+id+"')";
        QSqlQuery query;

        qDebug()<<str_query<<endl;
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

            SYSTEM->insertImage(out, "npedido.png");
            qDebug()<<"fin image"<<endl;
            /*
            for(int j = 0; j < 4; j++){
                out<<(qint64)0x0A;
            }*/
            //qDebug()<<getchar()<<endl;
            SYSTEM->epson_lineFeed(out);

            QVector<QString> centerTexts;
            out << (qint64)0x001B2108;

            //SYSTEM->epson_printText(out, SYSTEM->centerText("INVERSIONES ALIMENTARIAS COAVELA E.I.R.L.", 48));

            out << (qint64)0x001B2100;
            //centerTexts.push_back("CORPORACION MERY CRUZ E.I.R.L.");


            centerTexts.push_back("RUC: 20603770774");
            centerTexts.push_back("CAL.LOS ZAFIROS NRO. 440 URB. LOS ANGELES");
            centerTexts.push_back("AREQUIPA - AREQUIPA - AREQUIPA");
            centerTexts.push_back("CEL: 962646526");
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


                SYSTEM->epson_printText(out, SYSTEM->centerText(QString(serie + "-" + numero), 48));
                out << (qint64)0x001B2100;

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


                SYSTEM->epson_printText(out, SYSTEM->centerText(QString(serie + "-" + numero), 48));
                out << (qint64)0x001B2100;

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

                SYSTEM->epson_printText(out, SYSTEM->centerText(QString(serie + "-" + numero), 48));
                out << (qint64)0x001B2100;

                SYSTEM->epson_printText(out, SYSTEM->centerText("", 48));

                if(cod.length() == 8){
                    QString codigo = "DNI:       "+cod;
                    SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
                }
            }
            if(documento.compare("Factura") == 0){
                out << (qint64)0x001B2108;
                SYSTEM->epson_printText(out, SYSTEM->centerText("FACTURA ELECTRONICA", 48));                

                SYSTEM->epson_printText(out, SYSTEM->centerText(QString(serie + "-" + numero), 48));
                out << (qint64)0x001B2100;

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


                SYSTEM->epson_printText(out, SYSTEM->centerText(QString(serie + "-" + numero), 48));
                out << (qint64)0x001B2100;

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
            centerTexts.push_back("Descripcion                                     ");
            centerTexts.push_back("UN     Cant    KIL       PU      Importe        ");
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
            int i=0;
            while(query.next()){
                QString cantidad = QString().setNum(query.value(0).toDouble(), ' ', 0);
                QString unidad = query.value(1).toString();
                QString descripcion = query.value(2).toString();
                QString peso = QString().setNum(query.value(4).toDouble(), ' ', 2);
                QString p_unit =  QString().setNum(query.value(3).toDouble()/peso.toDouble(), ' ', 2);
                QString p_total = QString().setNum(query.value(3).toDouble(), ' ', 2);
                total += query.value(3).toDouble();
                //double p_total = ui->tableWidget->item(i, 5)->text().toDouble();
                //QString str_p_total = QString().setNum(p_total, ' ', 1);

                SYSTEM->align_left(descripcion, 48);
                SYSTEM->align_left(unidad, 7);
                SYSTEM->align_left(cantidad, 8);
                SYSTEM->align_left(peso, 10);
                SYSTEM->align_left(p_unit, 8);
                SYSTEM->justified(p_total, 15);

                QString text = descripcion
                        + unidad + cantidad
                        + peso + p_unit + p_total;
                SYSTEM->epson_printText(out, text);

                centerTexts.push_back("                                    ");
                i++;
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
            //QString forma_de_pago = QString("Forma de Pago:" + pago_query.toUpper());
            QString forma_de_pago = QString("Forma de Pago: CONTADO");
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

            QString lpt_print = "\"\\\\localhost\\POS-80-Series\"";
            //QString lpt_print = "\"\\\\localhost\\EPSON TM-T20II\"";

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

void ComprobanteBuscar::print_pdfCommand()
{
    QProcess::execute("taskkill /IM AcroRd32.exe /F");

    QProcess::startDetached(command);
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
    QString check_cotizacion, check_guiaRR, check_boleta, check_factura, check_pre_venta, check_ncredito;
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
    if(ui->checkBox_cotizacion->isChecked()){
        check_cotizacion= COTIZACION;
    }
    if(ui->checkBox_guiaRR->isChecked()){
        check_guiaRR = GUIARR;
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
    str_query += ", prod.codigo, c_h_prod.descripcion, c_h_prod.cantidad";
    str_query += ", c_h_prod.precio";
    str_query += ", CONCAT(c_ref.serie,'-',c_ref.numero)";
    str_query += ", c.pago_item_nombre, c.operacion_item_nombre, c.tipo_item_nombre, c.id, prod.id, fam.id";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_comprobante c_h_c ON c.id = c_h_c.comprobante_id";
    str_query += " LEFT JOIN comprobante c_ref ON c_ref.id = c_h_c.comprobante_id1";
    str_query += " LEFT JOIN comprobante_has_persona c_h_per ON c.id = c_h_per.comprobante_id";
    str_query += " LEFT JOIN persona per ON c_h_per.persona_cod = per.cod";
    str_query += " JOIN comprobante_has_producto c_h_prod ON c.id = c_h_prod.comprobante_id";
    str_query += " JOIN producto prod ON prod.id = c_h_prod.producto_id";
    str_query += " JOIN familia fam ON prod.familia_id = fam.id";
    str_query += " WHERE c.nombre LIKE '%" + nombre + "%'";
    str_query += " AND c_h_prod.descripcion LIKE '%" + producto + "%'";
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
    str_query += " GROUP BY c.id, c.tipo_item_nombre, c.numero";
    str_query += " ORDER BY c.tipo_item_nombre DESC, c.numero";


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
        xlsx.setColumnWidth(16, 20);
        xlsx.setColumnWidth(17, 20);
        xlsx.setColumnWidth(18, 15);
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
        xlsx.write("L" + QString().setNum(i), "fecha_pago", format_0);
        xlsx.write("M" + QString().setNum(i), "cuenta", format_0);
        xlsx.write("N" + QString().setNum(i), "cantidad", format_0);
        xlsx.write("O" + QString().setNum(i), "precio_total", format_0);
        xlsx.write("P" + QString().setNum(i), "referencia", format_0);
        xlsx.write("Q" + QString().setNum(i), "pago", format_0);
        xlsx.write("R" + QString().setNum(i), "operacion", format_0);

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
            QString producto_nombre = producto_codigo + " " + query.value(10).toString();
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

            xlsx.write("J" + QString().setNum(i), producto_codigo, format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("K" + QString().setNum(i), producto_nombre, format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
            xlsx.write("L" + QString().setNum(i), fecha_pago, format1);
            format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            qDebug()<<familia_id<<endl;
            if(familia_id == 2 || familia_id == 4 || familia_id == 5 || familia_id == 6){
                xlsx.write("M" + QString().setNum(i), "7013100", format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
            }else{
                if(familia_id == 1 || familia_id == 3 || familia_id == 11){
                    if(producto_id == 15 || producto_id == 16 || producto_id == 17 || producto_id == 41){
                        xlsx.write("M" + QString().setNum(i), "7013100", format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    }else{
                        xlsx.write("M" + QString().setNum(i), "7011100", format1);
                        format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                    }
                }

            }

            //if(temp_id.compare(id) != 0){
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("N" + QString().setNum(i), QString().setNum(producto_cantidad.toDouble(), ' ', 2), format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignRight);
                xlsx.write("O" + QString().setNum(i), QString().setNum(producto_precio.toDouble(), ' ', 2), format1);
                format1.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
                xlsx.write("P" + QString().setNum(i), referencia, format1);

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

                xlsx.write("Q" + QString().setNum(i), pago, format3);

                if(operacion.compare(VENTA) == 0){
                    format1.setPatternBackgroundColor(QColor(200, 255, 150));
                }
                if(operacion.compare(COMPRA) == 0){
                    format1.setPatternBackgroundColor(QColor(100, 255, 255));
                }
                if(operacion.compare(EGRESOS) == 0){
                    format1.setPatternBackgroundColor(QColor(150, 150, 255));
                }
                xlsx.write("R" + QString().setNum(i), operacion, format3);

            //}
            i++;
            if(temp_id.compare(id) != 0){
                temp_id = id;
            }
        }

    }else{

    }
    // GENERAL
    {    

    xlsx.renameSheet("Sheet1", "Documentos");   

    QString name_reporte = "reporte_conta_" + ui->dateTimeEdit_ini->dateTime().toString("yyyy-MM-dd_hh-mm-ss")
            + "_al_"+ui->dateTimeEdit_fin->dateTime().toString("yyyy-MM-dd_hh-mm-ss")+".xlsx";

    if(xlsx.saveAs(directory + "/" + name_reporte))
    {
        QProcess process;
        // machelo
        process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office16\\EXCEL.exe\" \""
                              + directory + "/" + name_reporte + "\"");
        qDebug()<<"\"C:\\Program Files\\Microsoft Office\\Office16\\EXCEL.exe\" \""
                                      << directory << "/" << name_reporte << "\"";
        // bill mc quack caja 2
        //process.startDetached("\"C:\\Program Files\\Microsoft Office\\Office16\\EXCEL.exe\" \""
        //                      + directory + "/" + name_reporte + "\"");

        //QDesktopServices::openUrl(QUrl(directory + "/reporte.xlsx"));
        //process.startDetached("\"C:\\Program Files (x86)\\OpenOffice 4\\program\\scalc.exe\" \""
        //                      + directory + "/" + name_reporte + "\"");
    }else{
        on_myProccess_conta_finished(0, QProcess::NormalExit);
    }
    }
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

    smtp.setUser("inversionescoavela@gmail.com");
    smtp.setPassword("coavela4321");


    MimeMessage message;

    message.setSender(new EmailAddress("inversionescoavela@gmail.com", "INVERSIONES ALIMENTARIAS COAVELA E.I.R.L."));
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
    QString str_ruc = "20603770774";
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

