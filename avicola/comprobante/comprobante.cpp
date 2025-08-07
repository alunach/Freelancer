#include "comprobante.h"
#include "ui_comprobante.h"
#include <cwchar>
#include <comdef.h>
#include <QtPng/png.h>
#include <QPrinter>
#include <QPixmap>
#include <stdlib.h>

const QString Comprobante::str_compra = "Compra";
const QString Comprobante::str_venta = "Venta";

const QString Comprobante::str_salida = "Salida";
const QString Comprobante::str_npedido = "NPedido";
const QString Comprobante::str_boleta = "Boleta";
const QString Comprobante::str_factura = "Factura";

Comprobante::Comprobante(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Comprobante)
{
    ui->setupUi(this);

    ui->lineEdit_codigo->hide();

    ui->pushButton_buscarComPer->hide();
    //ui->lineEdit_codigo->setReadOnly(true);
    addCom = 0;
    countPrintComanda = 0;

    personaModified = false;

    blockWritten = 0;

    ui->tableWidget->verticalHeader()->setVisible(false);

    ui->tableWidget->setColumnWidth(0, 110);
    ui->tableWidget->setColumnWidth(1, 90);
    ui->tableWidget->setColumnWidth(2, 210);
    ui->tableWidget->setColumnWidth(3, 110);
    ui->tableWidget->setColumnWidth(4, 110);
    ui->tableWidget->setColumnWidth(5, 110);
    //ui->tableWidget->hideColumn(3);

    ui->dateEdit_reporte->setDate(QDate::currentDate());
    ui->dateTimeEdit_fechaEmision->setDateTime(QDateTime::currentDateTime());
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));
    timer->start(1000);

    m_pSocket   = new QTcpSocket();


    connect(m_pSocket, SIGNAL(bytesWritten(qint64)), this, SLOT(on_socket_bytesWritten(qint64)));

    m_ConnectStatus = false;

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    DoubleSpinBoxDelegate* delegate = new DoubleSpinBoxDelegate();
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(0);
    ui->tableWidget->setItemDelegateForColumn(CANTIDAD, delegate);

    delegate = new DoubleSpinBoxDelegate();
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(2);
    ui->tableWidget->setItemDelegateForColumn(PESO, delegate);

    delegate = new DoubleSpinBoxDelegate();
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(2);
    ui->tableWidget->setItemDelegateForColumn(P_UNIT, delegate);

    delegate = new DoubleSpinBoxDelegate();
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(2);
    ui->tableWidget->setItemDelegateForColumn(P_TOTAL, delegate);

    afterShow = false;

    firstShow = false;

    hasSunatReniec = false;


    QRegularExpression regExp_ruc("[0-9]{11,11}");
    ui->lineEdit_codigo->setValidator(new QRegularExpressionValidator(regExp_ruc));

    QRegularExpression regExp_serie("[0-9]{4,4}");
    ui->lineEdit_serie->setValidator(new QRegularExpressionValidator(regExp_serie));

    QRegularExpression regExp_numero("[0-9]{8,8}");
    ui->lineEdit_numero->setValidator(new QRegularExpressionValidator(regExp_numero));

    ui->lineEdit_codigo->setFocus();

    this->installEventFilter(this);
    ui->lineEdit_serie->installEventFilter(this);
    ui->lineEdit_numero->installEventFilter(this);
    ui->tableWidget->installEventFilter(this);
}

Comprobante::~Comprobante()
{
    qDebug()<<"delete comprobante"<<"\n";
    delete ui;
    if(m_pSocket){
        m_pSocket->disconnectFromHost();
    }
    delete m_pSocket;
}
bool Comprobante::rutinaDiaria()
{
    QDate currDate = QDate::currentDate();

    if(str_operacion_item == Comprobante::str_compra){
        QDate currDateMenos1 = currDate;
        currDateMenos1 = currDateMenos1.addDays(-1);

        if(ui->dateTimeEdit_fechaEmision->date() < currDateMenos1)
            return false;
    }
    if(str_operacion_item == Comprobante::str_venta){
        if(ui->dateTimeEdit_fechaEmision->date() != currDate)
            return false;
    }

    return true;
}
void Comprobante::setTipoComprobante(QString transaccion, QString operacion, QString tipo)
{
    this->str_transaccion_item = transaccion;
    this->str_operacion_item = operacion;
    this->str_tipo_item = tipo;

    ui->label_documento->setText(operacion + " - " + tipo);
}

void Comprobante::clean_categorias()
{
    for(int i = 0; i < 99; i++){
        for(int j = 0; j < 99; j++){
            SYSTEM->remove(ui->gridLayout_categorias, i, j, true);
        }
    }
}
void Comprobante::clean_productos()
{
    for(int i = 0; i < 99; i++){
        for(int j = 0; j < 99; j++){
            SYSTEM->remove(ui->gridLayout_productos, i, j, true);
        }
    }
}
void Comprobante::clean_void_categorias()
{
    for(int i = 0; i < filasCategoria; i++){
        for(int j = 0; j < columnasCategoria; j++){

            QPushButton* pb = (QPushButton*)ui->gridLayout_categorias->itemAtPosition(i, j)->widget();
            if(pb && pb->text().compare("____") == 0) {
                delete pb;
            }
        }
    }
}
void Comprobante::clean_void_productos()
{
    for(int i = 0; i < filasProducto; i++){
        for(int j = 0; j < columnasProducto; j++){
            QPushButton* pb = (QPushButton*)ui->gridLayout_productos->itemAtPosition(i, j)->widget();
            if(pb && pb->text().compare("____") == 0) {
                delete pb;
            }
        }
    }
}

void Comprobante::select_categorias()
{
    QSqlQuery query;
    QString str_query = "";
    str_query += "SELECT item_nombre, x, y";
    str_query += ", font , color, background_color";
    str_query += " FROM categoria";

    if(query.exec(str_query)){
        while(query.next()){
            QString nombre = query.value(0).toString();
            int x = query.value(1).toInt() - 1;
            int y = query.value(2).toInt() - 1;
            QString str_font = query.value(3).toString();
            QFont font;
            font.fromString(str_font);
            QString color = query.value(4).toString();
            QString background_color = query.value(5).toString();

            int val_x = filasCategoria;
            int val_y = columnasCategoria;

            if (x < val_x && x >= 0 && y < val_y && y >= 0){
                SYSTEM->set_pushButton_css(ui->gridLayout_categorias, nombre
                                           , x, y, font
                                           , color, background_color);

            }
        }
    }
}
void Comprobante::select_productos(QString categoria)
{
    QSqlQuery query;
    QString str_query = "";
    str_query += "SELECT producto.item_nombre, producto.x, producto.y";
    str_query += ", producto.font , producto.color, producto.background_color";
    str_query += ", com_h_prod.precio, com_h_prod.peso, producto.descripcion";
    str_query += " FROM producto";
    str_query += " JOIN categoria ON categoria.item_nombre = producto.categoria_item_nombre";
    str_query += " LEFT JOIN comprobante_has_producto com_h_prod ON producto.item_nombre = com_h_prod.producto_item_nombre";
    str_query += " LEFT JOIN comprobante c ON (com_h_prod.comprobante_id = c.id";
    str_query += " AND c.operacion_item_nombre = '" + str_operacion_item + "'";
    str_query += " AND c.tipo_item_nombre = '" + str_tipo_item + "')";
    str_query += " WHERE categoria.item_nombre = '"+categoria+"'";
    str_query += " AND producto.estado_item_nombre = 'Activo'";
    str_query += " GROUP BY producto.item_nombre";
    str_query += " ORDER BY c.fecha_emision DESC";

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        while(query.next()){
            QString nombre = query.value(0).toString();
            int x = query.value(1).toInt() - 1;
            int y = query.value(2).toInt() - 1;
            QString str_font = query.value(3).toString();
            QFont font;
            font.fromString(str_font);
            QString color = query.value(4).toString();
            QString background_color = query.value(5).toString();
            QString precio = query.value(6).toString();
            QString peso = query.value(7).toString();
            QString descripcion = query.value(8).toString();

            int val_x = filasProducto;
            int val_y = columnasProducto;

            if(x < val_x && x >= 0 && y < val_y && y >= 0) {
                SYSTEM->set_pushButton_css(ui->gridLayout_productos, nombre
                                           , x, y, font
                                           , color, background_color);
            }
        }
    }
}
void Comprobante::menuTableItem(QTableWidgetItem* item)
{
    if(item->column() == PESO){
        CustomTableWidget* tb = new CustomTableWidget(this);
        tb->setObjectName("lPeso");
        tb->setAttribute(Qt::WA_DeleteOnClose);
        tb->setWindowFlag(Qt::Dialog);
        tb->setWindowModality(Qt::WindowModal);

        QSqlQuery query;
        QString str_query;
        str_query = "SELECT com.fecha_emision, SUM(com_h_prod.peso) / SUM(com_h_prod.cantidad) FROM producto prod";
        str_query += " JOIN comprobante_has_producto com_h_prod ON prod.item_nombre = com_h_prod.producto_item_nombre";
        str_query += " JOIN comprobante com ON com.id = com_h_prod.comprobante_id";
        str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = com_h_prod.comprobante_id";
        str_query += " JOIN persona per ON per.id = com_h_per.persona_id";
        str_query += " WHERE per.id = '" + ui->lineEdit_codigo->text() + "'";

        QTableWidgetItem* item_nombre = ui->tableWidget->item(item->row(), NOMBRE);
        str_query += " AND prod.item_nombre = '" + item_nombre->text() + "'";
        str_query += " GROUP BY com.fecha_emision";
        str_query += " ORDER BY com.fecha_emision DESC";

        if(query.exec(str_query)){
            int rowCount = query.size();
            int columnCount = query.record().count();

            QFont font;
            font.setFamily("Bernard MT Condensed");
            font.setPointSize(16);
            tb->setFont(font);

            tb->setRowCount(rowCount+1);
            tb->setColumnCount(columnCount);
            tb->setHorizontalHeaderLabels(QStringList() << "FECHA_EMISION" << "PESO");
            QString fecha_emision = "Hoy: " + ui->dateTimeEdit_fechaEmision->date().toString("dd-MM-yyyy");
            QTableWidget* tb_det = ui->tableWidget;
            QString pesito = QString().setNum(item->text().toDouble() / tb_det->item(item->row(), CANTIDAD)->text().toDouble(), ' ', 2);

            tb->setItem(0, 0, new QTableWidgetItem(fecha_emision));
            tb->setItem(0, 1, new QTableWidgetItem(pesito));
            int i=1;

            while(query.next()){
                QString fecha_emision = query.value(0).toDate().toString("dd-MM-yyyy");
                QString pesito = QString().setNum(query.value(1).toDouble(), ' ', 2);
                tb->setItem(i, 0, new QTableWidgetItem(fecha_emision));
                tb->setItem(i, 1, new QTableWidgetItem(pesito));
                i++;
            }
            SYSTEM->table_resize_to_contents(0, tb);
        }
        tb->show();
    }
    if(item->column() == P_UNIT){
        CustomTableWidget* tb = new CustomTableWidget(this);
        tb->setObjectName("lPUnit");
        tb->setAttribute(Qt::WA_DeleteOnClose);
        tb->setWindowFlag(Qt::Dialog);
        tb->setWindowModality(Qt::WindowModal);

        QSqlQuery query;
        QString str_query;
        str_query = "SELECT t.fecha_emision, t.p_unit FROM (SELECT com.fecha_emision AS fecha_emision, ROUND(SUM(com_h_prod.precio) / SUM(com_h_prod.peso), 1) AS p_unit FROM producto prod";
        str_query += " JOIN comprobante_has_producto com_h_prod ON prod.item_nombre = com_h_prod.producto_item_nombre";
        str_query += " JOIN comprobante com ON com.id = com_h_prod.comprobante_id";
        str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = com_h_prod.comprobante_id";
        str_query += " JOIN persona per ON per.id = com_h_per.persona_id";
        str_query += " WHERE per.id = '" + ui->lineEdit_codigo->text() + "'";

        QTableWidgetItem* item_nombre = ui->tableWidget->item(item->row(), NOMBRE);
        str_query += " AND prod.item_nombre = '" + item_nombre->text() + "'";
        str_query += " GROUP BY com.fecha_emision";

        str_query += ") AS t";
        str_query += " GROUP BY t.fecha_emision, t.p_unit";
        str_query += " ORDER BY t.fecha_emision DESC";

        qDebug() << str_query << "\n";
        if(query.exec(str_query)){
            int rowCount = query.size();
            int columnCount = query.record().count();

            QFont font;
            font.setFamily("Bernard MT Condensed");
            font.setPointSize(16);
            tb->setFont(font);

            tb->setRowCount(rowCount+1);
            tb->setColumnCount(columnCount);
            tb->setHorizontalHeaderLabels(QStringList() << "FECHA_EMISION" << "P.UNIT");
            QString fecha_emision = "Hoy: " + ui->dateTimeEdit_fechaEmision->date().toString("dd-MM-yyyy");
            QString pesito = QString().setNum(item->text().toDouble(), ' ', 2);

            tb->setItem(0, 0, new QTableWidgetItem(fecha_emision));
            tb->setItem(0, 1, new QTableWidgetItem(pesito));
            int i=1;
            while(query.next()){
                QString fecha_emision = query.value(0).toDate().toString("dd-MM-yyyy");
                QString pesito = QString().setNum(query.value(1).toDouble(), ' ', 1);
                tb->setItem(i, 0, new QTableWidgetItem(fecha_emision));
                tb->setItem(i, 1, new QTableWidgetItem(pesito));
                i++;
            }
            SYSTEM->table_resize_to_contents(0, tb);
        }
        tb->show();
    }
}
void Comprobante::select(QString id)
{
    QString str_query;
    str_query += "(SELECT serie, numero, fecha_emision, '', '' FROM comprobante";
    str_query += " WHERE id = " + id + "";
    str_query += " AND operacion_item_nombre = '" + str_operacion_item + "'";
    str_query += ")";
    str_query += " UNION ALL ";
    str_query += "(SELECT per.id, per.nombre, per.direccion, '', '' FROM persona per";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.persona_id = per.id";
    str_query += " JOIN comprobante com ON (com_h_per.comprobante_id = com.id";
    str_query += " AND com.operacion_item_nombre = '" + str_operacion_item + "')";
    str_query += " WHERE com.id = " + id + "";
    //str_query += " AND com_h_per.persona_id = " + ui->lineEdit_codigo->text() + "";
    str_query += ")";    
    str_query += " UNION ALL ";
    str_query += "(SELECT com_h_prod.cantidad, com_h_prod.unidad_item_nombre, prod.item_nombre, com_h_prod.peso, com_h_prod.precio FROM producto prod";
    str_query += " JOIN comprobante_has_producto com_h_prod ON com_h_prod.producto_item_nombre = prod.item_nombre";
    str_query += " JOIN comprobante com ON (com_h_prod.comprobante_id = com.id";
    str_query += " AND com.operacion_item_nombre = '" + str_operacion_item + "')";
    str_query += " WHERE com.id = " + id + "";
    str_query += " GROUP BY com_h_prod.id";
    str_query += ")";

    QSqlQuery query;
    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        disconnect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));

        query.next();
        QDateTime date_fechaEmision = query.value(2).toDateTime();
        ui->dateTimeEdit_fechaEmision->setDateTime(date_fechaEmision);
        QString serie = query.value(0).toString();
        QString numero = query.value(1).toString();
        double cuenta = query.value(3).toDouble();

        int nro_digits = 8;

        int count = numero.length();

        for(int i = 0; i < nro_digits-count; i++){
            numero.push_front('0');
        }
        ui->lineEdit_serie->setText(serie);
        ui->lineEdit_numero->setText(numero);

        query.next();
        QString codigo = query.value(0).toString();
        QString nombre = query.value(1).toString();
        QString direccion = query.value(2).toString();
        ui->lineEdit_codigo->setText(codigo);
        ui->lineEdit_nombre->setText(nombre);
        ui->lineEdit_direccion->setText(direccion);

        disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

        ui->tableWidget->clearContents();
        ui->tableWidget->setRowCount(0);
        while(query.next()){
            QString str_cantidad = QString().setNum(query.value(0).toString().toDouble(), ' ', 0);
            QString str_unidad = query.value(1).toString();
            QString str_nombre = query.value(2).toString();
            QString str_peso = QString().setNum(query.value(3).toString().toDouble(), ' ', 2);
            QString str_precio = QString().setNum(query.value(4).toString().toDouble(), ' ', 2);

            int rowCount = ui->tableWidget->rowCount();
            ui->tableWidget->setRowCount(rowCount+1);

            QTableWidgetItem* item_cantidad = new QTableWidgetItem(str_cantidad);
            QTableWidgetItem* item_unidad = new QTableWidgetItem(str_unidad);
            QTableWidgetItem* item_descripcion = new QTableWidgetItem(str_nombre);
            QTableWidgetItem* item_peso = new QTableWidgetItem(str_peso);
            QTableWidgetItem* item_unit = new QTableWidgetItem("");
            QTableWidgetItem* item_precio = new QTableWidgetItem(str_precio);

            ui->tableWidget->setItem(rowCount, 0, item_cantidad);
            ui->tableWidget->item(rowCount, 0)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled
                                                         | Qt::ItemIsEditable);

            ui->tableWidget->setItem(rowCount, 1, item_unidad);
            ui->tableWidget->item(rowCount, 1)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled);

            ui->tableWidget->setItem(rowCount, 2, item_descripcion);
            ui->tableWidget->item(rowCount, 2)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled);

            ui->tableWidget->setItem(rowCount, 3, item_peso);
            ui->tableWidget->item(rowCount, 3)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled
                                                         | Qt::ItemIsEditable);

            ui->tableWidget->setItem(rowCount, 5, item_precio);
            ui->tableWidget->item(rowCount, 5)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled
                                                         | Qt::ItemIsEditable);

            double unit = 0.0;
            if(str_peso.toDouble() != 0.0)
                unit = str_precio.toDouble() / str_peso.toDouble();
            else
                unit = 0.0;
            item_unit->setText(QString().setNum(unit, ' ', 2));
            ui->tableWidget->setItem(rowCount, 4, item_unit);
            ui->tableWidget->item(rowCount, 4)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled
                                                         | Qt::ItemIsEditable);

        }
        connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            double precio = ui->tableWidget->item(i, 5)->text().toDouble();
            total += precio;
        }
        ui->doubleSpinBox_total->setValue(total);

        total = ui->doubleSpinBox_total->value();
        double subtotal = total / 1.18;
        double igv = subtotal * 18/100;
        ui->doubleSpinBox_igv->setValue(igv);
        ui->doubleSpinBox_subtotal->setValue(subtotal);
    }else{
        QMessageBox::critical(this, "Error", "Ocurrió algun error.", "Aceptar");
        return;
    }
}
void Comprobante::selectCom()
{
    QString binOp, orderBy;
    if(addCom == -1){
        binOp = "<";
        orderBy = "DESC";
    }
    if(addCom == 1){
        binOp = ">";
        orderBy = "ASC";
    }
    QSqlQuery query;
    QString str_query;

    str_query  = "SELECT c.id FROM comprobante c";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE c.operacion_item_nombre = '" + str_operacion_item + "'";
    str_query += " AND c.tipo_item_nombre = '" + str_tipo_item + "'";
    str_query += " AND c.serie = '" + ui->lineEdit_serie->text() + "'";
    str_query += " AND c.numero "+binOp+" '" + QString().setNum(ui->lineEdit_numero->text().toInt()) + "'";
    str_query += " GROUP BY c.id";
    str_query += " ORDER BY c.numero "+orderBy;

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        if(query.next()){
            this->id = query.value(0).toString();
            select(this->id);
        }

    }

}
void Comprobante::selectComPer(const QString &binOp)
{
    QString orderType, binOpNumero;

    if(binOp.compare("<=") == 0){
        orderType = "DESC";
        binOpNumero = "<";
    }
    if(binOp.compare(">=") == 0){
        orderType = "ASC";
        binOpNumero = ">";
    }
    QString str_query;
    str_query += "(SELECT c.serie, c.numero, c.fecha_emision, c.id, '', '' FROM comprobante c";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE (c.operacion_item_nombre = '"+str_operacion_item+"'";
    str_query += " OR c.tipo_item_nombre = '"+str_tipo_item+"')";
    str_query += " AND com_h_per.persona_id = '"+ui->lineEdit_codigo->text()+"'";
    str_query += " AND ((DATE(c.fecha_emision) "+binOp+" '"+ui->dateTimeEdit_fechaEmision->date().toString("yyyy-MM-dd")+"'";
    str_query += " AND c.numero "+binOpNumero+" "+QString().setNum(ui->lineEdit_numero->text().toInt())+")";
    str_query += " OR DATE(c.fecha_emision) "+binOpNumero+" '"+ui->dateTimeEdit_fechaEmision->date().toString("yyyy-MM-dd")+"')";
    str_query += " ORDER BY c.fecha_emision "+orderType+", c.numero "+orderType;
    str_query += " LIMIT 0, 1";
    str_query += ")";
    str_query += " UNION ALL ";
    str_query += "(SELECT per.id, per.nombre, per.direccion, '', '', '' FROM persona per";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.persona_id = per.id";
    str_query += " JOIN comprobante c ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE (c.operacion_item_nombre = '"+str_operacion_item+"'";
    str_query += " OR c.tipo_item_nombre = '"+str_tipo_item+"')";
    str_query += " AND com_h_per.persona_id = '"+ui->lineEdit_codigo->text()+"'";
    str_query += " AND ((DATE(c.fecha_emision) "+binOp+" '"+ui->dateTimeEdit_fechaEmision->date().toString("yyyy-MM-dd")+"'";
    str_query += " AND c.numero "+binOpNumero+" "+QString().setNum(ui->lineEdit_numero->text().toInt())+")";
    str_query += " OR DATE(c.fecha_emision) "+binOpNumero+" '"+ui->dateTimeEdit_fechaEmision->date().toString("yyyy-MM-dd")+"')";
    str_query += " ORDER BY c.fecha_emision "+orderType+", c.numero "+orderType;
    str_query += " LIMIT 0, 1";
    str_query += ")";
    str_query += " UNION ALL ";
    str_query += "(SELECT com_h_prod.cantidad, com_h_prod.unidad_item_nombre, prod.item_nombre, com_h_prod.peso, com_h_prod.precio, '' FROM producto prod";
    str_query += " JOIN comprobante_has_producto com_h_prod ON com_h_prod.producto_item_nombre = prod.item_nombre";
    str_query += " JOIN (SELECT c.serie, c.numero, c.fecha_emision, c.id, '' FROM comprobante c";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE (c.operacion_item_nombre = '"+str_operacion_item+"'";
    str_query += " OR c.tipo_item_nombre = '"+str_tipo_item+"')";
    str_query += " AND com_h_per.persona_id = '"+ui->lineEdit_codigo->text()+"'";
    str_query += " AND ((DATE(c.fecha_emision) "+binOp+" '"+ui->dateTimeEdit_fechaEmision->date().toString("yyyy-MM-dd")+"'";
    str_query += " AND c.numero "+binOpNumero+" "+QString().setNum(ui->lineEdit_numero->text().toInt())+")";
    str_query += " OR DATE(c.fecha_emision) "+binOpNumero+" '"+ui->dateTimeEdit_fechaEmision->date().toString("yyyy-MM-dd")+"')";
    str_query += " ORDER BY c.fecha_emision "+orderType+", c.numero "+orderType;
    str_query += " LIMIT 0, 1";
    str_query += ") AS c ON c.id = com_h_prod.comprobante_id";
    str_query += " GROUP BY com_h_prod.id";
    str_query += ")";

    QSqlQuery query;
    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        if(!query.next()){
            /*
            if(binOp.compare("<=") == 0){
                ui->lineEdit_numero->setText("99999999");
            }
            if(binOp.compare(">=") == 0){
                ui->lineEdit_numero->setText("00000000");
            }
            QMessageBox::warning(this, "Advertencia", "No hay mas elementos.", "Aceptar");*/
            return;
        }
        pos++;
        query.seek(-1);
        /*
        //query.next();
        QDateTime fecha_sig = query.value(0).toDateTime();
        if(binOpNumero.compare("<") == 0){
            if(fecha_sig.date() < ui->dateTimeEdit_fechaEmision->date()){

            }
        }*/

        disconnect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));

        query.next();
        QString serie = query.value(0).toString();
        QString numero = query.value(1).toString();
        QDateTime date_fechaEmision = query.value(2).toDateTime();
        this->id = query.value(3).toString();


        ui->lineEdit_serie->setText(serie);
        int nro_digits = 8;

        int count = numero.length();

        for(int i = 0; i < nro_digits-count; i++){
            numero.push_front('0');
        }

        ui->lineEdit_numero->setText(numero);
        ui->dateTimeEdit_fechaEmision->setDateTime(date_fechaEmision);

        query.next();
        QString codigo = query.value(0).toString();
        QString nombre = query.value(1).toString();
        QString direccion = query.value(2).toString();
        //ui->lineEdit_codigo->setText(codigo);
        //ui->lineEdit_nombre->setText(nombre);
        //ui->lineEdit_direccion->setText(direccion);

        disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

        ui->tableWidget->clearContents();
        ui->tableWidget->setRowCount(0);
        while(query.next()){
            QString str_cantidad = QString().setNum(query.value(0).toString().toDouble(), ' ', 0);
            QString str_unidad = query.value(1).toString();
            QString str_nombre = query.value(2).toString();
            QString str_peso = QString().setNum(query.value(3).toString().toDouble(), ' ', 2);
            QString str_precio = QString().setNum(query.value(4).toString().toDouble(), ' ', 2);

            int rowCount = ui->tableWidget->rowCount();
            ui->tableWidget->setRowCount(rowCount+1);

            QTableWidgetItem* item_cantidad = new QTableWidgetItem(str_cantidad);
            QTableWidgetItem* item_unidad = new QTableWidgetItem(str_unidad);
            QTableWidgetItem* item_descripcion = new QTableWidgetItem(str_nombre);
            QTableWidgetItem* item_peso = new QTableWidgetItem(str_peso);
            QTableWidgetItem* item_unit = new QTableWidgetItem("");
            QTableWidgetItem* item_precio = new QTableWidgetItem(str_precio);

            ui->tableWidget->setItem(rowCount, 0, item_cantidad);
            ui->tableWidget->item(rowCount, 0)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled
                                                         | Qt::ItemIsEditable);

            ui->tableWidget->setItem(rowCount, 1, item_unidad);
            ui->tableWidget->item(rowCount, 1)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled);

            ui->tableWidget->setItem(rowCount, 2, item_descripcion);
            ui->tableWidget->item(rowCount, 2)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled);

            ui->tableWidget->setItem(rowCount, 3, item_peso);
            ui->tableWidget->item(rowCount, 3)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled
                                                         | Qt::ItemIsEditable);

            ui->tableWidget->setItem(rowCount, 5, item_precio);
            ui->tableWidget->item(rowCount, 5)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled
                                                         | Qt::ItemIsEditable);

            double unit = 0.0;
            if(str_peso.toDouble() != 0.0)
                unit = str_precio.toDouble() / str_peso.toDouble();
            else
                unit = 0.0;
            item_unit->setText(QString().setNum(unit, ' ', 2));
            ui->tableWidget->setItem(rowCount, 4, item_unit);
            ui->tableWidget->item(rowCount, 4)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled
                                                         | Qt::ItemIsEditable);

        }
        connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            double precio = ui->tableWidget->item(i, 5)->text().toDouble();
            total += precio;
        }
        ui->doubleSpinBox_total->setValue(total);

        total = ui->doubleSpinBox_total->value();
        double subtotal = total / 1.18;
        double igv = subtotal * 18/100;
        ui->doubleSpinBox_igv->setValue(igv);
        ui->doubleSpinBox_subtotal->setValue(subtotal);
    }else{
        QMessageBox::warning(this, "Advertencia", "No hay mas elementos.", "Aceptar");
        return;
    }
}
void Comprobante::addProducto(QString arg1)
{
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        if(arg1.compare(ui->tableWidget->item(i, 2)->text()) == 0){

            double peso = ui->tableWidget->item(i, 3)->text().toDouble();

            ui->tableWidget->item(i, 3)->setText(QString().setNum(peso+1.0, ' ', 0));
            double precio = ui->tableWidget->item(i, 5)->text().toDouble();
            precio /= peso;
            precio *= (peso+1.0);
            ui->tableWidget->item(i, 5)->setText(QString().setNum(precio, ' ', 2));

            double total = 0.0;
            for(int i = 0; i < ui->tableWidget->rowCount(); i++){
                double precio = ui->tableWidget->item(i, 5)->text().toDouble();
                total += precio;
            }
            ui->doubleSpinBox_total->setValue(total);

            total = ui->doubleSpinBox_total->value();
            double subtotal = total / 1.18;
            double igv = subtotal * 18/100;
            ui->doubleSpinBox_igv->setValue(igv);
            ui->doubleSpinBox_subtotal->setValue(subtotal);

            return;
        }
    }
}

void Comprobante::addProducto(QString arg1, QString unidad, QString peso, QString precio)
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    int rowCount = ui->tableWidget->rowCount();
    ui->tableWidget->setRowCount(rowCount+1);

    QTableWidgetItem* item_cantidad = new QTableWidgetItem("1");
    QTableWidgetItem* item_unidad = new QTableWidgetItem("");
    QTableWidgetItem* item_descripcion = new QTableWidgetItem(arg1);
    QTableWidgetItem* item_peso = new QTableWidgetItem("");
    QTableWidgetItem* item_unit = new QTableWidgetItem("");
    QTableWidgetItem* item_precio = new QTableWidgetItem("");

    ui->tableWidget->setItem(rowCount, 0, item_cantidad);
    ui->tableWidget->item(rowCount, 0)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled
                                                 | Qt::ItemIsEditable);

    /*if(arg1.compare("POLLO C/M") == 0 || arg1.compare("POLLO S/M") == 0
            || arg1.compare("POLLO") == 0 || arg1.compare("POLLO CARNE") == 0
            || arg1.compare("POLLO LISIADO") == 0 || arg1.compare("GALLINA") == 0
            || arg1.compare("POLLO BENEFICIADO") == 0 || arg1.compare("POLLO VIVO") == 0
             || arg1.compare("POLLO REPOCISION") == 0 || arg1.compare("POLLO CORTESIA") == 0){
        item_unidad->setText("POLLOS");
    }
    if(arg1.compare("MENUDO") == 0 || arg1.compare("MOLLEJA") == 0
            || arg1.compare("HIGADO") == 0 || arg1.compare("CORAZON") == 0
            || arg1.compare("CABEZA") == 0){
        item_unidad->setText("KG");
    }
    if(arg1.compare("PECHUGA") == 0 || arg1.compare("ESPINAZO") == 0
            || arg1.compare("PIERNAS") == 0 || arg1.compare("TROZADO") == 0
            || arg1.compare("ALITAS") == 0){
        item_unidad->setText("UNID");
    }*/
    item_unidad->setText("KG");

    ui->tableWidget->setItem(rowCount, 1, item_unidad);
    ui->tableWidget->item(rowCount, 1)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled);

    ui->tableWidget->setItem(rowCount, 2, item_descripcion);
    ui->tableWidget->item(rowCount, 2)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled);


    item_peso->setText(peso);
    ui->tableWidget->setItem(rowCount, 3, item_peso);
    ui->tableWidget->item(rowCount, 3)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled
                                                 | Qt::ItemIsEditable);


    item_precio->setText(precio);
    ui->tableWidget->setItem(rowCount, 5, item_precio);
    ui->tableWidget->item(rowCount, 5)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled
                                                 | Qt::ItemIsEditable);

    double unit = 0.0;
    if(peso.toDouble() != 0.0)
        unit = precio.toDouble() / peso.toDouble();
    else
        unit = 0.0;
    item_unit->setText(QString().setNum(unit, ' ', 2));
    ui->tableWidget->setItem(rowCount, 4, item_unit);
    ui->tableWidget->item(rowCount, 4)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled
                                                 | Qt::ItemIsEditable);

    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    //SYSTEM->table_resize_to_contents(0, ui->tableWidget);

    double total = 0.0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        double precio = ui->tableWidget->item(i, 5)->text().toDouble();
        total += precio;
    }
    ui->doubleSpinBox_total->setValue(total);

    total = ui->doubleSpinBox_total->value();
    double subtotal = total / 1.18;
    double igv = subtotal * 18/100;
    ui->doubleSpinBox_igv->setValue(igv);
    ui->doubleSpinBox_subtotal->setValue(subtotal);
}
void Comprobante::on_timer_timeout()
{
    /*
    if(ui->label_dia->styleSheet().compare("QLabel{color: rgb(255, 255, 255);}") == 0){
        ui->label_dia->setStyleSheet("QLabel{color: rgb(0, 0, 0);}");
    }else{
        ui->label_dia->setStyleSheet("QLabel{color: rgb(255, 255, 255);}");
    }*/
    ui->dateTimeEdit_fechaEmision->setDateTime(QDateTime::currentDateTime());
}
void Comprobante::on_spinBox_categoria_filas_valueChanged(int arg1)
{
    clean_categorias();

    int x = arg1;
    int y = columnasCategoria;
    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            QPushButton* tb = new QPushButton;
            tb->setText("____");

            connect(tb, SIGNAL(clicked()), this, SLOT(on_toolButton_categoria_clicked()));

            ui->gridLayout_categorias->addWidget(tb, i, j);
        }
    }
}

void Comprobante::on_spinBox_categoria_columnas_valueChanged(int arg1)
{
    arg1 = 0;
    on_spinBox_categoria_filas_valueChanged(filasCategoria);
}

void Comprobante::on_spinBox_producto_filas_valueChanged(int arg1)
{
    clean_productos();

    int x = arg1;
    int y = columnasProducto;
    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            QPushButton* tb = new QPushButton;
            tb->setText("____");

            connect(tb, SIGNAL(clicked()), this, SLOT(on_toolButton_producto_clicked()));

            ui->gridLayout_productos->addWidget(tb, i, j);
        }
    }
}

void Comprobante::on_spinBox_producto_columnas_valueChanged(int arg1)
{
    arg1 = 0;
    on_spinBox_producto_filas_valueChanged(filasProducto);
}
void Comprobante::on_pushButton_guardar_clicked()
{
    if(!rutinaDiaria()){
        QMessageBox msgBox(this);
        msgBox.setIcon(QMessageBox::Warning);
        //msgBox.setParent();
        //msgBox.setStandardButtons(QMessageBox::Ok);
        QFont font;
        font.setFamily("MS Shell Dlg 2");
        font.setBold(true);
        font.setPointSize(12);
        msgBox.setFont(font);
        msgBox.setButtonText(0, "Aceptar");
        msgBox.setWindowTitle("Advertencia");
        msgBox.setText("Usted debe ingresar contraseña\n, para modificar de dias anteriores.");

        int ret = msgBox.exec();
        qDebug()<<"ret: "<<ret<<"\n";
        switch(ret){
        case 1024:{
            AdminPass* w = new AdminPass(this);
            w->setAttribute(Qt::WA_DeleteOnClose);
            w->setWindowFlag(Qt::Dialog);
            w->setWindowModality(Qt::WindowModal);

            w->exec();

            if(!w->get_confirmado()){
                QMessageBox::critical(this, "Error", "Contraseña no válida", "Ok");
                return;
            }

        }break;
        case 1:{
            return;
        }break;
        }
    }

    this->pago = "Efectivo";

    double total = 0.0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        double p_total = ui->tableWidget->item(i, 5)->text().toDouble();
        //double unit = ui->tableWidget->item(i, 4)->text().toDouble();
        total += p_total;
    }
    ui->doubleSpinBox_total->setValue(total);
    total = ui->doubleSpinBox_total->value();
    double subtotal = total / 1.18;
    double igv = subtotal * 18/100;
    ui->doubleSpinBox_igv->setValue(igv);
    ui->doubleSpinBox_subtotal->setValue(subtotal);
    /*
    int ret = QMessageBox::warning(this, "Advertencia", "¿Esta seguro de esta venta?", "Si", "Cancelar");
    switch(ret){
    case 0:{

    }break;
    case 1:{
        return;
    }break;
    }*/

    if(ui->lineEdit_serie->text().length() != 4) {
        QMessageBox::warning(this, "Advertencia", "Ingrese serie de 4 dígitos.", "Aceptar");
        return;
    }
    if(ui->lineEdit_numero->text().length() != 8) {
        QMessageBox::warning(this, "Advertencia", "Ingrese número de 8 dígitos.", "Aceptar");
        return;
    }
    if(ui->lineEdit_nombre->text().compare("") == 0) {
        QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
        return;
    }

    if(ui->tableWidget->rowCount() == 0){
        QMessageBox::warning(this, "Advertencia", "No hay detalle en la venta.", "Aceptar");
        return;
    }

    QString str_query = "";
    QSqlQuery query;

    QString nombre = SYSTEM->replace_quotes(ui->lineEdit_nombre->text()).trimmed();
    QString str_serie = ui->lineEdit_serie->text().trimmed();
    QString str_numero = ui->lineEdit_numero->text().trimmed();

    str_query  = "SELECT c.id FROM comprobante c";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE c.operacion_item_nombre = '" + str_operacion_item + "'";
    str_query += " AND c.tipo_item_nombre = '" + str_tipo_item + "'";
    str_query += " AND c.serie = '" + ui->lineEdit_serie->text() + "'";
    str_query += " AND c.numero = '" + QString().setNum(ui->lineEdit_numero->text().toInt()) + "'";
    //str_query += " AND com_h_per.persona_id = '" + ui->lineEdit_codigo->text() + "'";

    bool isModificar = false;
    if(query.exec(str_query)){
        if(query.next()){
            int ret = QMessageBox::warning(this, "Advertencia", "Esta modificando un documento existente."
                                                      "\n¿Desea modificar?", "Modificar", "No");

            switch(ret){
            case 0:{
                AdminPass* w = new AdminPass(this);
                w->setAttribute(Qt::WA_DeleteOnClose);
                w->setWindowFlag(Qt::Dialog);
                w->setWindowModality(Qt::WindowModal);

                w->exec();

                if(!w->get_confirmado()){
                    QMessageBox::critical(this, "Error", "Contraseña no válida", "Ok");
                    return;
                }
                this->id = query.value(0).toString();
                isModificar = true;

            }break;
            case 1:{
                /*
                QString serie = ui->lineEdit_serie->text();
                QString numero = QString().setNum(ui->lineEdit_numero->text().toInt()+1);
                int nro_digits = 8;

                int count = numero.length();

                for(int i = 0; i < nro_digits-count; i++){
                    numero.push_front('0');
                }*/
                //ui->pushButton_borrarDatos->click();
                //ui->lineEdit_serie->setText(serie);
                //ui->lineEdit_numero->setText(numero);
                return;
            }break;
            }
        }else{
            this->id = "(SELECT IFNULL(MAX(t.id), 0) + 1 FROM comprobante t)";
        }
    }

    str_query = "INSERT INTO comprobante(id, serie, numero, fecha_emision";
    str_query += ", anulado, pago_item_nombre, estado_item_nombre";
    str_query += ", operacion_item_nombre, tipo_item_nombre, nombre)";
    str_query += "VALUES(";
    str_query += QString() + "" + this->id + "";
    str_query += QString() + ", '" + str_serie + "'";
    str_query += QString() + ", '" + str_numero + "'";
    str_query += ", '" +ui->dateTimeEdit_fechaEmision->dateTime().toString("yyyy-MM-dd hh-mm-ss") + "'";
    str_query += QString() + ", '" + "1" + "'";
    str_query += QString() + ", '" + pago + "'";
    str_query += QString() + ", '" + "Activo" + "'";
    str_query += QString() + ", '" + str_operacion_item + "'";
    str_query += QString() + ", '" + str_tipo_item + "'";
    str_query += ", '" + nombre + "'";
    str_query += ")";
    str_query += " ON DUPLICATE KEY UPDATE id = VALUES(id)";
    str_query += ", serie = VALUES(serie)";
    str_query += ", numero = VALUES(numero)";
    str_query += ", fecha_emision = VALUES(fecha_emision)";
    str_query += ", anulado = VALUES(anulado)";
    str_query += ", estado_item_nombre = VALUES(estado_item_nombre)";
    str_query += "&&END_QUERY&&";

    if(isModificar == false){
        this->id = "(SELECT IFNULL(MAX(t.id), 0) FROM comprobante t)";
    }    

    if(isModificar == true){
        str_query += "DELETE FROM comprobante_has_persona WHERE comprobante_id = " + this->id + "";
        str_query += "&&END_QUERY&&";
    }

    str_query += "INSERT INTO comprobante_has_persona(";
    str_query += "comprobante_id, persona_id)";
    str_query += "VALUES(";
    str_query += "" + this->id + "";
    str_query += ", '" + ui->lineEdit_codigo->text() + "'";
    str_query += ")";
    str_query += "&&END_QUERY&&";

    if(isModificar == true){
        str_query += "DELETE FROM comprobante_has_producto WHERE comprobante_id = " + this->id + "";
        str_query += "&&END_QUERY&&";
    }

    if(ui->tableWidget->rowCount() > 0){
        str_query += "INSERT INTO comprobante_has_producto(producto_item_nombre, comprobante_id";
        str_query += ", unidad_item_nombre, cantidad, peso, precio)";
        str_query += "VALUES";
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            str_query += "('" + ui->tableWidget->item(i, 2)->text() + "'";

            str_query += ", " + this->id + "";
            str_query += ", '" + ui->tableWidget->item(i, 1)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, 0)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, 3)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, 5)->text() + "'";
            str_query += "),";

        }
        str_query.remove(str_query.length()-1, 1);
        str_query += "&&END_QUERY&&";
    }

    SYSTEM->multiple_query(str_query);

    if(!SYSTEM->start_transaction()){
        return;
    }

    /*QLineEdit* le = new QLineEdit;
    le->setAttribute(Qt::WA_DeleteOnClose);
    le->show();
    le->setText(str_query);*/
    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        qDebug()<<"query ok"<<"\n";

        if(SYSTEM->commit()){
            qDebug()<<"commit"<<"\n";
        }
        str_query = "SELECT IFNULL(MAX(t.id), 0) FROM comprobante t";
        if(query.exec(str_query)){
            if(query.next()){
                id = query.value(0).toString();
            }
        }

        Cobranza w;
        //w.setAttribute(Qt::WA_DeleteOnClose);
        w.setEsVenta(true);
        w.on_pushButton_guardar_clicked();
        //w.close();

        QMessageBox::information(this, "Informacion", "Exito!", "Ok");

        disconnect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));
    }else{
        if(SYSTEM->rollback()){
            qDebug()<<"rollback"<<"\n";
        }
        QMessageBox::critical(this, "Error", "Ocurrio algú error.", "Aceptar");
        return;
    }
}
void Comprobante::on_pushButton_eliminar_clicked()
{
    if(!rutinaDiaria()){
        QMessageBox msgBox(this);
        msgBox.setIcon(QMessageBox::Warning);
        //msgBox.setParent();
        //msgBox.setStandardButtons(QMessageBox::Ok);
        QFont font;
        font.setFamily("MS Shell Dlg 2");
        font.setBold(true);
        font.setPointSize(12);
        msgBox.setFont(font);
        msgBox.setButtonText(0, "Aceptar");
        msgBox.setWindowTitle("Advertencia");
        msgBox.setText("Usted debe ingresar contraseña\n, para modificar de dias anteriores.");

        int ret = msgBox.exec();
        qDebug()<<"ret: "<<ret<<"\n";
        switch(ret){
        case 1024:{
            AdminPass* w = new AdminPass(this);
            w->setAttribute(Qt::WA_DeleteOnClose);
            w->setWindowFlag(Qt::Dialog);
            w->setWindowModality(Qt::WindowModal);

            w->exec();

            if(!w->get_confirmado()){
                QMessageBox::critical(this, "Error", "Contraseña no válida", "Ok");
                return;
            }

        }break;
        case 1:{
            return;
        }break;
        }
    }

    int ret = QMessageBox::warning(this, "Advertencia", "¿Esta seguro de eliminar el documento?", "Si", "Cancelar");
    switch(ret){
    case 0:{
        QString str_query = "";
        QSqlQuery query;

        str_query = "SELECT '' FROM comprobante";
        str_query += " WHERE id = '" + this->id + "'";
        if(query.exec(str_query)){
            if(query.next()){
                AdminPass* w = new AdminPass(this);
                w->setAttribute(Qt::WA_DeleteOnClose);
                w->setWindowFlag(Qt::Dialog);
                w->setWindowModality(Qt::WindowModal);

                w->exec();

                if(!w->get_confirmado()){
                    QMessageBox::critical(this, "Error", "Contraseña no válida", "Ok");
                    return;
                }
            }
        }

        str_query = "DELETE FROM comprobante WHERE id = " + this->id + "";

        //SYSTEM->multiple_query(str_query);

        qDebug()<<str_query<<"\n";
        if(query.exec(str_query)){
            qDebug()<<"query ok"<<"\n";

            ui->lineEdit_serie->clear();
            ui->lineEdit_numero->clear();
            ui->tableWidget->clearContents();
            ui->tableWidget->setRowCount(0);

            ui->doubleSpinBox_pago->setValue(0.0);
            ui->doubleSpinBox_total->setValue(0.0);
            ui->doubleSpinBox_vuelto->setValue(0.0);
            ui->doubleSpinBox_igv->setValue(0.0);
            ui->doubleSpinBox_subtotal->setValue(0.0);

            ui->dateTimeEdit_fechaEmision->setDateTime(QDateTime::currentDateTime());
            connect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));
        }else{
            QMessageBox::critical(this, "Error", "Ocurrio algú error.", "Aceptar");
            return;
        }
    }break;
    case 1:{
        return;
    }break;
    }
}

void Comprobante::showEvent(QShowEvent *event)
{
    event->accept();

    afterShow = true;

    //if(isMaximized()){
        qDebug()<<"isMaximized"<<"\n";

        QString str_query = "";
        QSqlQuery query;

        str_query += "SELECT splitter_1, splitter_2, splitter_3";
        str_query += ", categoria_filas, categoria_columnas";
        str_query += ", producto_filas, producto_columnas, clave_wifi, fondo_tapiz FROM datos";

        qDebug()<<str_query<<"\n";
        if(query.exec(str_query)){
            qDebug()<<"query ok"<<"\n";
            if(!query.next()){
                return;
            }

            int splitter_1_val = query.value(0).toInt();
            int splitter_2_val = query.value(1).toInt();
            //int splitter_3_val = query.value(2).toInt();
            int categoria_filas = query.value(3).toInt();
            int categoria_columnas = query.value(4).toInt();
            int producto_filas = query.value(5).toInt();
            int producto_columnas = query.value(6).toInt();
            QString clave_wifi = query.value(7).toString();
            QString fondoTapiz = query.value(8).toString();

            //const QRect mainScreenSize = this->rect();
            //ui->splitter_mid->setSizes(QList<int>() << splitter_1_val << splitter_2_val);

            filasCategoria = categoria_filas;
            columnasCategoria = categoria_columnas;
            filasProducto = producto_filas;
            columnasProducto = producto_columnas;

            on_spinBox_categoria_filas_valueChanged(filasCategoria);
            select_categorias();
            clean_void_categorias();

            on_spinBox_producto_filas_valueChanged(filasProducto);
            select_productos("POLLO");
            clean_void_productos();

            this->clave = clave_wifi;

            this->fondoTapiz = fondoTapiz;
            qDebug() << "comprobante show: " << fondoTapiz << "\n";

            QString ss;
            ss = "QSplitter::handle{ background-color: black }\n"
                 "QWidget{ background-color: " + fondoTapiz +" }\n"
                 "QLineEdit{ background-color: rgb(255, 255, 255) }\n"
                 "QLineEdit{ color: rgb(0, 0, 0) }\n"
                 "QTableWidget{ background-color: rgb(255, 255, 255) }\n"
                 "QComboBox{ background-color: rgb(255, 255, 255) }\n"
                 "QSpinBox{ background-color: rgb(255, 255, 255) }\n"
                 "QDoubleSpinBox{ background-color: rgb(255, 255, 255) }\n"
                 "QHeaderView{ background-color: rgb(255, 255, 255) }\n"
                 "QScrollBar{ background-color: rgb(255, 255, 255) }\n"
                 "QPushButton{ background-color: rgb(255, 255, 255) }\n"
                 "QToolButton{ background-color: rgb(255, 255, 255) }\n"
                 "QMenu{ background-color: rgb(255, 255, 255) }\n"
                 "QDateEdit{ background-color: rgb(255, 255, 255) }\n"
                 "QDateTimeEdit{ background-color: rgb(255, 255, 255) }";
            this->setStyleSheet(ss);
        }else{
            qDebug()<<"query bad"<<"\n";

        }
    //}
}
void Comprobante::closeEvent(QCloseEvent *event)
{
    event->accept();

    QString str_query = "";
    QSqlQuery query;

    str_query += "UPDATE datos SET";
    //str_query += " splitter_1 = " + QString().setNum(ui->splitter_mid->sizes()[0]);
    //str_query += ", splitter_2 = " + QString().setNum(ui->splitter_mid->sizes()[1]);
    str_query += " categoria_filas = " + QString().setNum(filasCategoria);
    str_query += ", categoria_columnas = " + QString().setNum(columnasCategoria);
    str_query += ", producto_filas = " + QString().setNum(filasProducto);
    str_query += ", producto_columnas = " + QString().setNum(columnasProducto);
    str_query += ", fondo_tapiz = '" + fondoTapiz + "'";

    //qDebug() << ui->splitter_mid->sizes()[0] << "\n";
    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        qDebug()<<"query ok"<<"\n";
    }else{
        qDebug()<<"query bad"<<"\n";
    }
}

bool Comprobante::eventFilter(QObject *watched, QEvent *event)
{
    QWidget* w_temp;

    w_temp = this;
    if(watched == w_temp){
        if (event->type() == QEvent::Resize)
        {
            QResizeEvent* resizeEv = static_cast<QResizeEvent*>(event);
            resizeEv->size();
            //qDebug() << resizeEv->size()<<"\n";
            //qDebug()<<this->size().height()<<"\n";
            return true;
        }
        if (event->type() == QEvent::MouseButtonPress)
        {
            QMouseEvent* mousePress = static_cast<QMouseEvent*>(event);
            mousePress->pos();
            return true;
        }
        if (event->type() == QEvent::MouseButtonRelease)
        {
            QMouseEvent* mouseRelease = static_cast<QMouseEvent*>(event);
            mouseRelease->pos();
            return true;
        }

        if(event->type() == QEvent::Paint){
            if(focusWidget()){
                focusWidget()->setFocus();
            }
            if(afterShow) {
                afterShow = false;
            }
            if(!firstShow) {
                firstShow = true;
                QString str_query;
                str_query += "SELECT c.serie, MAX(c.numero)+1";
                str_query += " FROM comprobante c";
                str_query += " LEFT JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
                str_query += " LEFT JOIN persona per ON per.id = com_h_per.persona_id";
                str_query += " WHERE c.operacion_item_nombre = '" + str_operacion_item + "'";
                str_query += " AND c.tipo_item_nombre = '" + str_tipo_item + "'";

                if(str_operacion_item.compare(str_compra) == 0){
                    //if(str_tipo_item.compare(str_factura) == 0){
                        //str_query += " AND per.id = '" + ui->lineEdit_codigo->text() + "'";
                        //str_query += " AND per.tipo_item_nombre = '" + Persona::str_proveedor + "'";
                    //}
                    //str_query += " AND per.id = '" + ui->lineEdit_codigo->text() + "'";
                }
                if(str_operacion_item.compare(str_venta) == 0){/*
                    if(str_tipo_item.compare(str_factura) == 0){
                        str_query += " AND (per.tipo_item_nombre = '" + Persona::str_clienteDNI + "'";
                        str_query += " OR per.tipo_item_nombre = '" + Persona::str_clienteRUC + "')";
                    }
                    if(str_tipo_item.compare(str_boleta) == 0){
                        str_query += " AND per.tipo_item_nombre = '" + Persona::str_clienteDNI + "'";
                    }
                    if(str_tipo_item.compare(str_npedido) == 0){
                        str_query += " AND (per.tipo_item_nombre = '" + Persona::str_clienteDNI + "'";
                        str_query += " OR per.tipo_item_nombre = '" + Persona::str_clienteRUC + "')";
                    }
                    */
                }
                str_query += " GROUP BY c.serie";
                //str_query += " LIMIT " + QString().setNum(pos) + ", " + QString().setNum(size_query);

                QSqlQuery query;
                qDebug() << str_query << "\n";

                if(query.exec(str_query)) {
                    if(query.next()) {
                        QString serie = query.value(0).toString();
                        QString numero = query.value(1).toString();

                        int nro_digits = 8;

                        int count = numero.length();

                        for(int i = 0; i < nro_digits-count; i++){
                            numero.push_front('0');
                        }
                        ui->lineEdit_serie->setText(serie);
                        ui->lineEdit_numero->setText(numero);
                    }

                }
                ui->pushButton_buscarNomPer->click();
            }

            return true;
        }
        if(event->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)event;
            switch(KeyEvent->key())
            {
            case Qt::Key_Escape:{

                return true;
            }break;
            }
        }
        return false;
    }
/*
    if(watched && typeid(*watched) == typeid(QTableWidget)
            && watched->objectName().compare("lPeso") == 0){
        if(event->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)event;
            switch(KeyEvent->key())
            {
            case Qt::Key_Escape:{
                ((QTableWidget*)watched)->removeEventFilter(this);
                ((QTableWidget*)watched)->close();
                delete ((QTableWidget*)watched);
                //qDebug() << "key down" << "\n";
                return false;
            }break;
            }
        }
        if(event->type() == QEvent::Close){
            ((QTableWidget*)watched)->removeEventFilter(this);
            ((QTableWidget*)watched)->close();
            delete ((QTableWidget*)watched);

            return false;
        }
        return false;
    }

    if(watched && typeid(*watched) == typeid(QTableWidget)
            && watched->objectName().compare("lPUnit") == 0){
        if(event->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)event;
            switch(KeyEvent->key())
            {
            case Qt::Key_Escape:{
                ((QTableWidget*)watched)->removeEventFilter(this);
                ((QTableWidget*)watched)->close();
                delete ((QTableWidget*)watched);
                //qDebug() << "key down" << "\n";
                return false;
            }break;
            }
        }
        if(event->type() == QEvent::Close){
            ((QTableWidget*)watched)->removeEventFilter(this);
            ((QTableWidget*)watched)->close();
            delete ((QTableWidget*)watched);

            return false;
        }
        return false;
    }
*/
    w_temp = ui->lineEdit_serie;
    if(watched == w_temp){
        if(event->type() == QEvent::FocusOut){
            int nro_digits = 4;
            QString str = ui->lineEdit_serie->text();
            int count = str.length();

            for(int i = 0; i < nro_digits-count; i++){
                str.push_front('0');
            }
            ui->lineEdit_serie->setText(str);
        }
        return false;
    }

    w_temp = ui->lineEdit_numero;
    if(watched == ui->lineEdit_numero){
        if(event->type() == QEvent::FocusOut){
            int nro_digits = 8;
            QString str = ui->lineEdit_numero->text();
            int count = str.length();

            for(int i = 0; i < nro_digits-count; i++){
                str.push_front('0');
            }
            ui->lineEdit_numero->setText(str);
        }
        return false;
    }

    w_temp = ui->lineEdit_codigo;
    if(watched == ui->lineEdit_numero){
        if(event->type() == QEvent::FocusOut){

        }
        return false;
    }

    w_temp = ui->tableWidget;
    if(watched == w_temp){
        if(event->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)event;
            switch(KeyEvent->key())
            {
            case Qt::Key_F1:{
                if(ui->tableWidget->currentItem())
                    menuTableItem(ui->tableWidget->currentItem());
                return false;
            }break;
            }
        }
        return false;
    }

    if(watched && watched == ui->lineEdit_serie->completer()->popup()) {

        if(event->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)event;
            switch(KeyEvent->key())
            {
            case Qt::Key_Down:{
                qDebug() << "key down" << "\n";
                return false;
            }break;
            }
        }
        return false;
    }

    if(watched && watched == ui->lineEdit_nombre->completer()->popup()) {

        if(event->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)event;
            switch(KeyEvent->key())
            {
            case Qt::Key_Down:{
                qDebug() << "key down" << "\n";
                return false;
            }break;
            }
        }
        return false;
    }

    return eventFilter(watched, event);
}

void Comprobante::on_pushButton_subir_clicked()
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    SYSTEM->table_button_up(ui->tableWidget);

    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
}

void Comprobante::on_pushButton_bajar_clicked()
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    SYSTEM->table_button_down(ui->tableWidget);

    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
}

void Comprobante::on_pushButton_quitar_clicked()
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    SYSTEM->table_button_borrar(ui->tableWidget);

    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    double total = 0.0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        double p_total = ui->tableWidget->item(i, 5)->text().toDouble();
        //double unit = ui->tableWidget->item(i, 4)->text().toDouble();
        total += p_total;
    }
    ui->doubleSpinBox_total->setValue(total);
    total = ui->doubleSpinBox_total->value();
    double subtotal = total / 1.18;
    double igv = subtotal * 18/100;
    ui->doubleSpinBox_igv->setValue(igv);
    ui->doubleSpinBox_subtotal->setValue(subtotal);
}

void Comprobante::on_toolButton_categoria_clicked()
{
    QPushButton* toolB = (QPushButton*)sender();

    currentCategoria = toolB->text();

    qDebug()<<filasCategoria<<"\n";
    qDebug()<<filasProducto<<"\n";
    qDebug()<<columnasCategoria<<"\n";
    qDebug()<<columnasProducto<<"\n";
    on_spinBox_producto_filas_valueChanged(filasProducto);

    select_productos(currentCategoria);
    clean_void_productos();


    //ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()+1);
    //ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()-1);

    //select_platos(toolB->text());
}

void Comprobante::on_toolButton_producto_clicked()
{
    QString arg1 = ((QPushButton*)sender())->text();
    QString str_query = "";
    QSqlQuery query;
    str_query += "SELECT prod.unidad_item_nombre, com_h_prod.peso, com_h_prod.precio FROM producto prod";
    str_query += " LEFT JOIN comprobante_has_producto com_h_prod ON prod.item_nombre = com_h_prod.producto_item_nombre";
    str_query += " LEFT JOIN comprobante c ON (com_h_prod.comprobante_id = c.id";
    str_query += " AND c.operacion_item_nombre = '" + str_operacion_item + "'";
    str_query += " AND c.tipo_item_nombre = '" + str_tipo_item + "')";
    str_query += " LEFT JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " LEFT JOIN persona per ON per.id = com_h_per.persona_id";
    str_query += " WHERE prod.item_nombre = '"+arg1+"'";
    str_query += " AND per.id = '"+ui->lineEdit_codigo->text()+"'";
    str_query += " GROUP BY c.id";
    str_query += " ORDER BY c.fecha_emision DESC";

    //addProducto(arg1, query.value(0).toString(), query.value(1).toString(), query.value(2).toString());

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){

        if(query.next()){
            //addProducto(arg1);
            addProducto(arg1, query.value(0).toString(), query.value(1).toString(), query.value(2).toString());
        }else{
            str_query = "SELECT prod.unidad_item_nombre, com_h_prod.peso, com_h_prod.precio FROM producto prod";
            str_query += " LEFT JOIN comprobante_has_producto com_h_prod ON prod.item_nombre = com_h_prod.producto_item_nombre";
            str_query += " LEFT JOIN comprobante c ON (com_h_prod.comprobante_id = c.id";
            str_query += " AND c.operacion_item_nombre = '" + str_operacion_item + "'";
            str_query += " AND c.tipo_item_nombre = '" + str_tipo_item + "')";
            str_query += " WHERE prod.item_nombre = '"+arg1+"'";
            str_query += " GROUP BY c.id";
            str_query += " ORDER BY c.fecha_emision DESC";

            qDebug()<<str_query<<"\n";
            if(query.exec(str_query)){
                if(query.next()){
                    //addProducto(arg1);
                    addProducto(arg1, query.value(0).toString(), query.value(1).toString(), query.value(2).toString());
                }
            }
        }
    }
}

void Comprobante::on_tableWidget_itemChanged(QTableWidgetItem *item)
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    // Peso
    if(item->column() == 3){
        int row = item->row();
        double peso = ui->tableWidget->item(row, 3)->text().toDouble();
        double unit = ui->tableWidget->item(row, 4)->text().toDouble();
        double precio = peso * unit;
        ui->tableWidget->item(row, 5)->setText(QString().setNum(precio, ' ', 2));
    }
    // Unit
    if(item->column() == 4){
        int row = item->row();
        double peso = ui->tableWidget->item(row, 3)->text().toDouble();
        double unit = ui->tableWidget->item(row, 4)->text().toDouble();
        double precio = peso * unit;
        ui->tableWidget->item(row, 5)->setText(QString().setNum(precio, ' ', 2));
    }
    // P. Total
    if(item->column() == 5){
        int row = item->row();
        double peso = ui->tableWidget->item(row, 3)->text().toDouble();
        double precio = ui->tableWidget->item(row, 5)->text().toDouble();
        double unit;
        if(peso != 0.0)
            unit = precio / peso;
        else
            unit = 0.0;

        ui->tableWidget->item(row, 4)->setText(QString().setNum(unit, ' ', 2));
    }

    double total = 0.0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        double p_total = ui->tableWidget->item(i, 5)->text().toDouble();
        //double unit = ui->tableWidget->item(i, 4)->text().toDouble();
        total += p_total;
    }
    ui->doubleSpinBox_total->setValue(total);
    total = ui->doubleSpinBox_total->value();
    double subtotal = total / 1.18;
    double igv = subtotal * 18/100;
    ui->doubleSpinBox_igv->setValue(igv);
    ui->doubleSpinBox_subtotal->setValue(subtotal);

    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
}

void Comprobante::on_doubleSpinBox_pago_valueChanged(double arg1)
{
    double pago = arg1;
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total;

    ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_doubleSpinBox_total_valueChanged(double arg1)
{
    double pago = ui->doubleSpinBox_pago->value();
    double total = arg1;
    double vuelto = pago - total;

    ui->doubleSpinBox_vuelto->setValue(vuelto);
}
void Comprobante::on_thread_finished()
{
    delete sender();

}
void Comprobante::on_myProccess_started()
{
    //qDebug() << "started" << "\n";
}
void Comprobante::on_myProccess_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    //qDebug() << "Exit Code: " << exitCode;
    //qDebug() << "Exit Status: " << exitStatus;

    if (exitCode == 0) {
        QMessageBox::information(this, "Información", "Felicidades. Finalizo la operacion sin errores.", "Ok");
    } else {
        QMessageBox::critical(this, "Error", "No finalizo corretamente.");
    }

    delete sender();
}
void Comprobante::print_caja()
{
    if(ui->lineEdit_serie->text().length() != 4) {
        QMessageBox::warning(this, "Advertencia", "Ingrese serie de 4 dígitos.", "Aceptar");
        return;
    }
    if(ui->lineEdit_numero->text().length() != 8) {
        QMessageBox::warning(this, "Advertencia", "Ingrese número de 8 dígitos.", "Aceptar");
        return;
    }
    if(ui->lineEdit_nombre->text().compare("") == 0) {
        QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
        return;
    }

    if(ui->tableWidget->rowCount() == 0){
        QMessageBox::warning(this, "Advertencia", "No hay detalle en la venta.", "Aceptar");
        return;
    }

    QFile file("print_caja.dat");
    if (!file.open(QFile::WriteOnly)) {
        qDebug() << "Could not open file for writing";
        return;
    }
    QDataStream out(&file);
    out.setVersion(QDataStream::Qt_4_8);

    SYSTEM->insertImage(out, "npedido.png");
    /*
    for(int j = 0; j < 4; j++){
        out<<(qint64)0x0A;
    }*/
    //qDebug()<<getchar()<<"\n";
    SYSTEM->epson_lineFeed(out);


    QVector<QString> centerTexts;

    if(str_tipo_item == str_npedido)
        centerTexts.push_back("Ticket Nota de Pedido");

    if(str_tipo_item == str_salida)
        centerTexts.push_back("Ticket Salida");

    centerTexts.push_back("Serie: " + ui->lineEdit_serie->text() + " Numero: " + ui->lineEdit_numero->text());
    centerTexts.push_back("                                                ");
    QString nombre = "NOM CLI : " + ui->lineEdit_nombre->text();
    if(nombre.length() > 48){
        int recorrido = 0;
        while(recorrido < nombre.length()) {
            centerTexts.push_back(nombre.mid(recorrido, 48));
            recorrido += 48;
        }

    }else{
        centerTexts.push_back(nombre);
    }


    centerTexts.push_back("                                                ");
    centerTexts.push_back("Fecha: " + ui->dateTimeEdit_fechaEmision->date().toString("dd/MM/yyyy"));
    centerTexts.push_back("Hora: " + ui->dateTimeEdit_fechaEmision->time().toString("hh:mm:ss"));
    centerTexts.push_back("================================================");
    centerTexts.push_back("Cant      Unidad  Descripcion                   ");
    centerTexts.push_back("          Peso(KG)     P.Unit.(KG) P.Total      ");
    // Peso 13 P.Unit. 12 P.Total 13
    centerTexts.push_back("------------------------------------------------");

    SYSTEM->centerTexts(centerTexts);

    //out << (qint64)0x1D4C0002;

    for(int i = 0; i < centerTexts.size(); i++){
        //SYSTEM->insert_left_spaces(centerTexts[i], 3);
        //SYSTEM->insert_right_spaces(centerTexts[i], 3);

        SYSTEM->epson_printText(out, centerTexts[i]);
        //SYSTEM->epson_lineFeed(out);
    }
    //SYSTEM->epson_lineFeed(out);
    double total = ui->doubleSpinBox_total->value(), igv = 0.18;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        QString cantidad = ui->tableWidget->item(i, 0)->text();
        QString unidad = ui->tableWidget->item(i, 1)->text();
        QString descripcion = ui->tableWidget->item(i, 2)->text();
        QString peso = ui->tableWidget->item(i, 3)->text();
        QString p_unit = ui->tableWidget->item(i, 4)->text();
        QString p_total = ui->tableWidget->item(i, 5)->text();
        //double p_total = ui->tableWidget->item(i, 5)->text().toDouble();
        //QString str_p_total = QString().setNum(p_total, ' ', 1);

        SYSTEM->align_left(cantidad, 10);
        SYSTEM->align_left(unidad, 8);
        SYSTEM->align_left(descripcion, 30);
        SYSTEM->align_left(peso, 13);
        SYSTEM->align_left(p_unit, 12);
        SYSTEM->justified(p_total, 13);

        QString text = cantidad + unidad
                + descripcion + "          "
                + peso + p_unit + p_total;
        SYSTEM->epson_printText(out, text);

        centerTexts.push_back("                                                ");
    }
    QString str_st = QString().setNum(total - (total * igv), ' ', 1);
    SYSTEM->justified(str_st, 6);
    QString str_i = QString().setNum(total * igv, ' ', 1);
    SYSTEM->justified(str_i, 6);
    QString str_t = QString().setNum(total, ' ', 2);
    SYSTEM->justified(str_t, 6);
    QString str_v = QString().setNum(ui->doubleSpinBox_vuelto->value(), ' ', 1);
    SYSTEM->justified(str_v, 6);
    SYSTEM->justified(str_t, 13);
    //QString str_sub_total = "Sub-Total: " + str_st;
    //QString str_igv = "IGV: " + str_i;    
    QString str_total = "Total: " + str_t;
    QString str_debe = "Saldo: " + QString().setNum(0.00, ' ', 2);
    QString str_totalDebe = "Deuda Total: " + QString().setNum(0.00, ' ', 2);

    QSqlQuery query;
    QString str_query;
    str_query = "SELECT id FROM cobranza where DATE(fecha) = '"+QDate::currentDate().toString("yyyy-MM-dd")+"'";
    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        if(query.next()){
            QString cobranza_id = query.value(0).toString();
            str_query = "SELECT id, cobranza_id, persona_id, nombre, saldo, monto, acuenta FROM cobranza_has_persona WHERE cobranza_id = "+cobranza_id;
            str_query += " AND persona_id = '"+ui->lineEdit_codigo->text()+"'";
            str_query += " ORDER BY orden ASC";
            qDebug()<<str_query<<"\n";
            if(query.exec(str_query)){
                if(query.next()){
                    QString id = query.value(0).toString();
                    QString cobranza_id = query.value(1).toString();
                    QString persona_id = query.value(2).toString();
                    QString nombre = query.value(3).toString();
                    QString saldo = query.value(4).toString();
                    QString monto = query.value(5).toString();
                    QString acuenta = query.value(6).toString();
                    str_debe = "Saldo: " + QString().setNum(saldo.toDouble()-acuenta.toDouble(), ' ', 2);
                    str_totalDebe = "Deuda Total: " + QString().setNum(saldo.toDouble()+monto.toDouble()-acuenta.toDouble(), ' ', 2);
                    qDebug()<<str_debe<<"\n";
                    qDebug()<<str_totalDebe<<"\n";
                }

            }else{

            }
        }else{
            str_query = "SELECT '', '', cob_per.persona_id, cob_per.nombre, cob_per.saldo, cob_per.monto, cob_per.acuenta FROM";
            str_query += " (SELECT MAX(cob.id) AS id, cob.fecha FROM cobranza cob";
            str_query += " WHERE DATE(cob.fecha) < '"+ui->dateTimeEdit_fechaEmision->date().toString("yyyy-MM-dd")+"') AS cob";            
            str_query += " JOIN cobranza_has_persona cob_per ON cob.id = cob_per.cobranza_id";
            str_query += " WHERE cob_per.persona_id = '"+ui->lineEdit_codigo->text()+"'";
            str_query += " ORDER BY cob_per.orden ASC";
            qDebug()<<str_query<<"\n";
            if(query.exec(str_query)){
                if(query.next()){
                    QString id = query.value(0).toString();
                    QString cobranza_id = query.value(1).toString();
                    QString persona_id = query.value(2).toString();
                    QString nombre = query.value(3).toString();
                    QString saldo = query.value(4).toString();
                    QString monto = query.value(5).toString();
                    QString acuenta = query.value(6).toString();
                    str_debe = "Saldo: " + QString().setNum(saldo.toDouble()-acuenta.toDouble(), ' ', 2);
                    str_totalDebe = "Deuda Total: " + QString().setNum(saldo.toDouble()+monto.toDouble()-acuenta.toDouble(), ' ', 2);
                    qDebug()<<str_debe<<"\n";
                    qDebug()<<str_totalDebe<<"\n";
                }


            }
        }
    }
    qDebug()<<"q pasa en imprimir"<<"\n";

    //QString str_vuelto = "Vuelto: " + str_v;
    QVector<QString> totales;
    totales.push_back("------------------------");
    //totales.push_back(str_sub_total);
    //totales.push_back(str_igv);
    totales.push_back(str_total);    
    totales.push_back("------------------------");
    totales.push_back(str_debe);
    totales.push_back(str_totalDebe);
    //totales.push_back(str_vuelto);
    //QString forma_de_pago = QString("Forma de Pago:" + pago.toUpper());
    //totales.push_back(SYSTEM->centerText(forma_de_pago));
    totales.push_back(" ");
    //QString clave_wifi = "*** Clave Wifi: " + clave + " ***";
    //totales.push_back(SYSTEM->centerText(clave_wifi));

    SYSTEM->rightTexts(totales);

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
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("ALEXANDER LUNA(PROGRAMADOR): 953627684")));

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
    //qDebug() << cmp_release << "\n";
    if(cmp_release.compare("/release") == 0){
        str_rel = "/release";
        //qDebug() << str_rel << "\n";
    }

    app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
    app_dir.replace("/","\\");
    app_dir = "\"" + app_dir + "\\" + file.fileName() + "\"";

    //app_dir = QDir::fromNativeSeparators(app_dir);

    //QString lpt_print = QDir::fromNativeSeparators("\\\\localhost\\caja001");
    QString lpt_print = "\"\\\\localhost\\EPSON TM-T20III Receipt6\"";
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


    qDebug() << command << "\n";
    QString command_system = command;
    system(command_system.toStdString().c_str());

    {
        QString app_dir = QCoreApplication::applicationDirPath();

        QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
        QString str_rel = "";
        //qDebug() << cmp_release << "\n";
        if(cmp_release.compare("/release") == 0){
            str_rel = "/release";
            //qDebug() << str_rel << "\n";
        }

        app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
        app_dir = "\""+ app_dir + "/chp.exe\" cmd.exe /c ";
        command = app_dir + command;
    }
    QFile file2("comando impresora.txt");
    if (!file2.open(QFile::WriteOnly | QIODevice::Text)) {
        qDebug() << "Could not open file for writing";
        return;
    }
    QTextStream out2(&file2);
    out2<<command;
    file2.close();


    //system(command.toStdString().c_str());
    //system("cmd");

    /*if (!check.waitForStarted()) {
        QMessageBox::warning(this,"Warning","Could not run detection routine, you have to specify SSH runtime manually");
        qDebug() << check.errorString();
    } else {
        //check.waitForReadyRead();
        //qDebug() << check.readAllStandardOutput();
        //check.write("exit");
        //check.waitForFinished();
    }*/
    //QProcess::execute(command);

}

void Comprobante::on_pushButton_imageLogo_clicked()
{

    ConfigGeneral* w = new ConfigGeneral;
    w->setAttribute(Qt::WA_DeleteOnClose);

    w->setFondoTapiz(fondoTapiz);
    //qDebug() << "comprobante image logo clicked: " << fondoTapiz << "\n";

    connect(w, SIGNAL(closing()), this, SLOT(on_configGeneral_closing()));
    w->showMaximized();

}

void Comprobante::on_configGeneral_closing()
{
    ConfigGeneral* w = (ConfigGeneral*) sender();

    this->clave = w->getClave();

    filasCategoria = w->getCategoriaFilas();
    columnasCategoria = w->getCategoriaColumnas();
    filasProducto = w->getProductoFilas();
    columnasProducto = w->getProductoColumnas();

    on_spinBox_categoria_filas_valueChanged(filasCategoria);
    select_categorias();
    clean_void_categorias();

    on_spinBox_producto_filas_valueChanged(filasProducto);
    select_productos(currentCategoria);
    clean_void_productos();

    this->fondoTapiz = w->getFondoTapiz();

    QString ss;
    ss = "QSplitter::handle{ background-color: black }\n"
         "QWidget{ background-color: " + fondoTapiz +" }\n"
         "QLineEdit{ background-color: rgb(255, 255, 255) }\n"
         "QLineEdit{ color: rgb(0, 0, 0) }\n"
         "QTableWidget{ background-color: rgb(255, 255, 255) }\n"
         "QComboBox{ background-color: rgb(255, 255, 255) }\n"
         "QSpinBox{ background-color: rgb(255, 255, 255) }\n"
         "QDoubleSpinBox{ background-color: rgb(255, 255, 255) }\n"
         "QHeaderView{ background-color: rgb(255, 255, 255) }\n"
         "QScrollBar{ background-color: rgb(255, 255, 255) }\n"
         "QPushButton{ background-color: rgb(255, 255, 255) }\n"
         "QToolButton{ background-color: rgb(255, 255, 255) }\n"
         "QMenu{ background-color: rgb(255, 255, 255) }";
    this->setStyleSheet(ss);
}

void Comprobante::on_lineEdit_pago_textEdited(const QString &arg1)
{
    qDebug() << arg1 << "\n";

    double pago = arg1.toDouble();
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total;

    ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_lineEdit_pago_textChanged(const QString &arg1)
{
    qDebug() << arg1 << "\n";

    double pago = arg1.toDouble();
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total;

    ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_lineEdit_codigo_textChanged(const QString &arg1)
{
    QSqlQuery query;
    QString str_query;
    str_query  = "SELECT cod FROM persona WHERE id = "+arg1;

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        query.next();
        ui->lineEdit_cod->setText(query.value(0).toString());
    }
}

void Comprobante::on_pushButton_buscarComprobante_clicked()
{
    QString str_query;
    str_query += "SELECT c.serie, MAX(c.numero)+1";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " LEFT JOIN persona per ON per.id = com_h_per.persona_id";
    str_query += " WHERE c.operacion_item_nombre = '" + str_operacion_item + "'";
    str_query += " AND c.tipo_item_nombre = '" + str_tipo_item + "'";
    str_query += " AND c.serie = '"+ui->lineEdit_serie->text()+"'";
    str_query += " GROUP BY c.serie";

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        if(query.next()) {
            QString serie = query.value(0).toString();
            QString numero = query.value(1).toString();

            int nro_digits = 8;

            int count = numero.length();

            for(int i = 0; i < nro_digits-count; i++){
                numero.push_front('0');
            }
            ui->lineEdit_serie->setText(serie);
            ui->lineEdit_numero->setText(numero);
        }

    }
}

void Comprobante::on_lineEdit_nombre_textChanged(const QString &arg1)
{
    QString split_arg1 = arg1;
    QStringList list = split_arg1.split(";;;;;", Qt::SkipEmptyParts);
    QString nombre;
    if(list.size() == 2) {
        nombre = list[0].trimmed();
        disconnect(ui->lineEdit_nombre, SIGNAL(textChanged(QString))
                   , this, SLOT(on_lineEdit_nombre_textChanged(QString)));
        ui->lineEdit_nombre->setText(nombre);
        connect(ui->lineEdit_nombre, SIGNAL(textChanged(QString))
                       , this, SLOT(on_lineEdit_nombre_textChanged(QString)));
    }
}
void Comprobante::on_completer_buscarNombre_activated(const QString& arg1)
{
    QString split_arg1 = arg1;
    QStringList list = split_arg1.split(";;;;;", Qt::SkipEmptyParts);
    QString cod;
    if(list.size() > 1) {
        cod = list[1].trimmed();
    }
    QString str_query;
    str_query += "(SELECT p.id, p.nombre";
    str_query += ", p.direccion";
    str_query += " FROM persona p";
    str_query += " WHERE p.cod = '" + cod + "'";
    str_query += " AND p.estado_item_nombre = 'Activo'";
    str_query += ")";
    str_query += " UNION ALL";
    str_query += " (SELECT c.serie, MAX(c.numero)+1, ''";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " LEFT JOIN persona per ON per.id = com_h_per.persona_id";
    str_query += " WHERE c.operacion_item_nombre = '" + str_operacion_item + "'";
    str_query += " AND per.estado_item_nombre = 'Activo'";
    str_query += " AND c.tipo_item_nombre = '" + str_tipo_item + "')";

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        if(query.next()) {
            ui->pushButton_disparar->click();

            QString id = query.value(0).toString();
            QString nombre = query.value(1).toString();
            QString direccion = query.value(2).toString();

            ui->lineEdit_numero->setText("");

            //disconnect(ui->lineEdit_codigo, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_codigo_textChanged(QString)));
            ui->lineEdit_codigo->setText(id);
            ui->lineEdit_cod->setText(cod);
            //connect(ui->lineEdit_codigo, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_codigo_textChanged(QString)));
            disconnect(ui->lineEdit_nombre, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_nombre_textChanged(QString)));
            ui->lineEdit_nombre->setText(nombre);
            connect(ui->lineEdit_nombre, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_nombre_textChanged(QString)));
            ui->lineEdit_direccion->setText(direccion);

            query.next();
            QString serie = query.value(0).toString();
            QString numero = query.value(1).toString();
            ui->lineEdit_serie->setText(serie);

            int nro_digits = 8;

            int count = numero.length();

            for(int i = 0; i < nro_digits-count; i++){
                numero.push_front('0');
            }
            ui->lineEdit_numero->setText(numero);

            str_query = "SELECT com_h_prod.cantidad, com_h_prod.unidad_item_nombre, prod.item_nombre, com_h_prod.peso, com_h_prod.precio FROM producto prod";
            str_query += " JOIN comprobante_has_producto com_h_prod ON com_h_prod.producto_item_nombre = prod.item_nombre";
            str_query += " JOIN (SELECT com.id FROM comprobante com";
            str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = com.id";
            str_query += " JOIN persona per ON com_h_per.persona_id = per.id";
            str_query += " WHERE per.nombre = '" + nombre + "'";
            str_query += " ORDER BY com.fecha_emision DESC, com.numero DESC";
            str_query += " LIMIT 1) AS com ON com.id = com_h_prod.comprobante_id";
            str_query += " GROUP BY com_h_prod.id";
            str_query += "";

            qDebug() << str_query << "\n";
            if(query.exec(str_query)) {
                disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                           , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

                ui->tableWidget->clearContents();
                ui->tableWidget->setRowCount(0);
                while(query.next()){
                    QString str_cantidad = QString().setNum(query.value(0).toString().toDouble(), ' ', 0);
                    QString str_unidad = query.value(1).toString();
                    QString str_nombre = query.value(2).toString();
                    QString str_peso = QString().setNum(query.value(3).toString().toDouble(), ' ', 2);
                    QString str_precio = QString().setNum(query.value(4).toString().toDouble(), ' ', 2);

                    int rowCount = ui->tableWidget->rowCount();
                    ui->tableWidget->setRowCount(rowCount+1);

                    QTableWidgetItem* item_cantidad = new QTableWidgetItem(str_cantidad);
                    QTableWidgetItem* item_unidad = new QTableWidgetItem(str_unidad);
                    QTableWidgetItem* item_descripcion = new QTableWidgetItem(str_nombre);
                    QTableWidgetItem* item_peso = new QTableWidgetItem(str_peso);
                    QTableWidgetItem* item_unit = new QTableWidgetItem("");
                    QTableWidgetItem* item_precio = new QTableWidgetItem(str_precio);

                    ui->tableWidget->setItem(rowCount, 0, item_cantidad);
                    ui->tableWidget->item(rowCount, 0)->setFlags(Qt::ItemIsSelectable
                                                                 | Qt::ItemIsEnabled
                                                                 | Qt::ItemIsEditable);

                    ui->tableWidget->setItem(rowCount, 1, item_unidad);
                    ui->tableWidget->item(rowCount, 1)->setFlags(Qt::ItemIsSelectable
                                                                 | Qt::ItemIsEnabled);

                    ui->tableWidget->setItem(rowCount, 2, item_descripcion);
                    ui->tableWidget->item(rowCount, 2)->setFlags(Qt::ItemIsSelectable
                                                                 | Qt::ItemIsEnabled);

                    ui->tableWidget->setItem(rowCount, 3, item_peso);
                    ui->tableWidget->item(rowCount, 3)->setFlags(Qt::ItemIsSelectable
                                                                 | Qt::ItemIsEnabled
                                                                 | Qt::ItemIsEditable);

                    ui->tableWidget->setItem(rowCount, 5, item_precio);
                    ui->tableWidget->item(rowCount, 5)->setFlags(Qt::ItemIsSelectable
                                                                 | Qt::ItemIsEnabled
                                                                 | Qt::ItemIsEditable);

                    double unit = 0.0;
                    if(str_peso.toDouble() != 0.0)
                        unit = str_precio.toDouble() / str_peso.toDouble();
                    else
                        unit = 0.0;
                    item_unit->setText(QString().setNum(unit, ' ', 1));
                    ui->tableWidget->setItem(rowCount, 4, item_unit);
                    ui->tableWidget->item(rowCount, 4)->setFlags(Qt::ItemIsSelectable
                                                                 | Qt::ItemIsEnabled
                                                                 | Qt::ItemIsEditable);

                }
                connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                           , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

                double total = 0.0;
                for(int i = 0; i < ui->tableWidget->rowCount(); i++){
                    double precio = ui->tableWidget->item(i, 5)->text().toDouble();
                    total += precio;
                }
                ui->doubleSpinBox_total->setValue(total);

                total = ui->doubleSpinBox_total->value();
                double subtotal = total / 1.18;
                double igv = subtotal * 18/100;
                ui->doubleSpinBox_igv->setValue(igv);
                ui->doubleSpinBox_subtotal->setValue(subtotal);
            }
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Comprobante::on_pushButton_buscarSerie_clicked()
{
    //if(str_operacion_item.compare(str_compra) == 0){
        //return;
    //}
    QString str_query;
    str_query += "SELECT c.serie, MAX(c.numero)+1";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " LEFT JOIN persona per ON per.id = com_h_per.persona_id";
    str_query += " WHERE c.operacion_item_nombre = '" + str_operacion_item + "'";
    str_query += " AND c.tipo_item_nombre = '" + str_tipo_item + "'";

    if(str_operacion_item.compare(str_compra) == 0){
        //if(str_tipo_item.compare(str_factura) == 0){
            //str_query += " AND per.id = '" + ui->lineEdit_codigo->text() + "'";
            //str_query += " AND per.tipo_item_nombre = '" + Persona::str_proveedor + "'";
        //}
        //str_query += " AND per.id = '" + ui->lineEdit_codigo->text() + "'";
    }
    if(str_operacion_item.compare(str_venta) == 0){/*
        if(str_tipo_item.compare(str_factura) == 0){
            str_query += " AND (per.tipo_item_nombre = '" + Persona::str_clienteDNI + "'";
            str_query += " OR per.tipo_item_nombre = '" + Persona::str_clienteRUC + "')";
        }
        if(str_tipo_item.compare(str_boleta) == 0){
            str_query += " AND per.tipo_item_nombre = '" + Persona::str_clienteDNI + "'";
        }
        if(str_tipo_item.compare(str_npedido) == 0){
            str_query += " AND (per.tipo_item_nombre = '" + Persona::str_clienteDNI + "'";
            str_query += " OR per.tipo_item_nombre = '" + Persona::str_clienteRUC + "')";
        }
        */
    }
    str_query += " GROUP BY c.serie";
    //str_query += " LIMIT " + QString().setNum(pos) + ", " + QString().setNum(size_query);

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        QStringList list;
        while(query.next()) {
            QString serie = query.value(0).toString();
            QString numero = query.value(1).toString();

            int nro_digits = NUMERO;

            int count = numero.length();

            for(int i = 0; i < nro_digits-count; i++){
                numero.push_front('0');
            }

            list << serie + " - " + numero;

            //pos++;
        }
        //model->setStringList(list);
        QCompleter* c = new QCompleter(list);
        c->setCaseSensitivity(Qt::CaseInsensitive);
        c->setCompletionMode(QCompleter::UnfilteredPopupCompletion);
        c->setModelSorting(QCompleter::UnsortedModel);
        c->setFilterMode(Qt::MatchContains);

        connect(c, SIGNAL(activated(QString)), this, SLOT(on_completer_buscarSerieNumero_activated(QString)));
        c->popup()->installEventFilter(this);

        ui->lineEdit_serie->setCompleter(c);
        c->complete();
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}
void Comprobante::on_completer_buscarSerieNumero_activated(const QString& arg1)
{
    QString split_arg1 = arg1;
    QStringList list = split_arg1.split("-", Qt::SkipEmptyParts);
    QString serie, numero;
    if(list.size() > 1) {
        serie = list[0].trimmed();
        numero = list[1].trimmed();
    }

    disconnect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));
    ui->dateTimeEdit_fechaEmision->setDateTime(QDateTime::currentDateTime());
    connect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));

    disconnect(ui->lineEdit_serie, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_serie_textChanged(QString)));
    ui->lineEdit_serie->setText(serie);
    connect(ui->lineEdit_serie, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_serie_textChanged(QString)));
    //disconnect(ui->lineEdit_numero, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_numero_textChanged(QString)));

    ui->lineEdit_numero->setText(numero);
    //connect(ui->lineEdit_numero, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_numero_textChanged(QString)));

    //ui->lineEdit_direccion->setText(direccion);
}
void Comprobante::on_pushButton_buscarCodPer_clicked()
{
    qDebug() << "COD PER" << "\n";
    QString arg1 = ui->lineEdit_cod->text();
    if(arg1.length() == 8 || arg1.length() == 11) {
        /*
        if(!hasSunatReniec) {
            QLabel* label_captcha = new QLabel(this);

            QLineEdit* lineEdit_captcha = new QLineEdit(this);


            QTableWidget* tableWidget_establecimientos = new QTableWidget(this);


            sunat_consultaRUC.set_data(label_captcha, ui->lineEdit_codigo
                                       , lineEdit_captcha, ui->lineEdit_nombre, 0, 0
                                       , ui->lineEdit_direccion, 0, 0
                                       , tableWidget_establecimientos);

            label_captcha->hide();
            lineEdit_captcha->hide();
            tableWidget_establecimientos->hide();

            reniec_consultDNI.set_data(label_captcha, ui->lineEdit_codigo
                                       , lineEdit_captcha, ui->lineEdit_nombre
                                       , ui->lineEdit_direccion);

            hasSunatReniec = true;

            disconnect(ui->lineEdit_codigo, SIGNAL(textChanged(QString))
                       , this, SLOT(on_lineEdit_codigo_textChanged(QString)));
            ui->lineEdit_codigo->setText("");
            ui->lineEdit_codigo->setText(arg1);
            connect(ui->lineEdit_codigo, SIGNAL(textChanged(QString))
                       , this, SLOT(on_lineEdit_codigo_textChanged(QString)));
        }*/
    }

    QVector<QString> persona_tipo_items;
    if(str_operacion_item.compare(str_compra) == 0){
        if(str_tipo_item.compare(str_npedido) == 0){
            persona_tipo_items.push_back(Persona::str_proveedor);
        }
        if(str_tipo_item.compare(str_factura) == 0){
            persona_tipo_items.push_back(Persona::str_proveedor);
        }
    }
    if(str_operacion_item.compare(str_venta) == 0){
        if(str_tipo_item.compare(str_salida) == 0){
            persona_tipo_items.push_back(Persona::str_almacenero);
        }
        if(str_tipo_item.compare(str_factura) == 0){
            persona_tipo_items.push_back(Persona::str_clienteRUC);
        }
        if(str_tipo_item.compare(str_boleta) == 0){
            persona_tipo_items.push_back(Persona::str_clienteDNI);
            persona_tipo_items.push_back(Persona::str_clienteRUC);
        }
        if(str_tipo_item.compare(str_npedido) == 0){
            persona_tipo_items.push_back(Persona::str_clienteDNI);
            persona_tipo_items.push_back(Persona::str_clienteRUC);
        }
    }
    QString str_query;
    str_query += "SELECT p.id, p.nombre";
    str_query += ", p.direccion";
    str_query += " FROM persona p";
    str_query += " WHERE (p.tipo_item_nombre = '" + persona_tipo_items[0] + "'";
    for(int i=1; i<persona_tipo_items.size(); i++){
        str_query += " OR p.tipo_item_nombre = '" + persona_tipo_items[i] + "'";
    }
    str_query += ")";
    str_query += " AND p.cod = '" + arg1 + "'";

    QSqlQuery query;
    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)) {
        if(query.next()) {
            QString cod = query.value(0).toString();
            QString nombre = query.value(1).toString();
            QString direccion = query.value(2).toString();

            ui->lineEdit_codigo->setText(cod);
            ui->lineEdit_nombre->setText(nombre);
            ui->lineEdit_direccion->setText(direccion);
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Comprobante::on_pushButton_buscarNomPer_clicked()
{
    ui->lineEdit_nombre->clear();

    QString arg1 = ui->lineEdit_nombre->text().simplified();
    QVector<QString> persona_tipo_items;
    if(str_operacion_item.compare(str_compra) == 0){
        if(str_tipo_item.compare(str_npedido) == 0){
            persona_tipo_items.push_back(Persona::str_proveedor);
        }
        if(str_tipo_item.compare(str_factura) == 0){
            persona_tipo_items.push_back(Persona::str_proveedor);
        }
    }
    if(str_operacion_item.compare(str_venta) == 0){
        if(str_tipo_item.compare(str_salida) == 0){
            persona_tipo_items.push_back(Persona::str_almacenero);
        }
        if(str_tipo_item.compare(str_factura) == 0){
            persona_tipo_items.push_back(Persona::str_clienteRUC);
        }
        if(str_tipo_item.compare(str_boleta) == 0){
            persona_tipo_items.push_back(Persona::str_clienteDNI);
            persona_tipo_items.push_back(Persona::str_clienteRUC);
        }
        if(str_tipo_item.compare(str_npedido) == 0){
            persona_tipo_items.push_back(Persona::str_clienteDNI);
            persona_tipo_items.push_back(Persona::str_clienteRUC);
        }
    }
    QString str_query;
    str_query += "SELECT p.cod, p.nombre";
    str_query += " FROM persona p";
    str_query += " WHERE (p.tipo_item_nombre = '" + persona_tipo_items[0] + "'";
    for(int i=1; i<persona_tipo_items.size(); i++){
        str_query += " OR p.tipo_item_nombre = '" + persona_tipo_items[i] + "'";
    }
    str_query += ")";
    str_query += " AND p.nombre LIKE '%" + arg1 + "%'";
    str_query += " AND p.estado_item_nombre = 'Activo'";
    str_query += " ORDER BY p.nombre";
    //str_query += " LIMIT " + QString().setNum(pos) + ", " + QString().setNum(size_query);

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        QStringList list;
        while(query.next()) {
            QString cod = query.value(0).toString();
            QString nombre = query.value(1).toString();

            list << nombre + " ;;;;; " + cod;

            //pos++;
        }
        //model->setStringList(list);
        QCompleter* c = new QCompleter(list);
        c->setCaseSensitivity(Qt::CaseInsensitive);
        c->setCompletionMode(QCompleter::PopupCompletion);
        c->setModelSorting(QCompleter::CaseInsensitivelySortedModel);
        c->setFilterMode(Qt::MatchContains);

        connect(c, SIGNAL(activated(QString)), this, SLOT(on_completer_buscarNombre_activated(QString)));
        //c->popup()->installEventFilter(this);

        ui->lineEdit_nombre->setCompleter(c);
        c->complete();

        ui->lineEdit_nombre->setFocus(Qt::TabFocusReason);
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Comprobante::on_lineEdit_serie_textChanged(const QString &arg1)
{
    QString split_arg1 = arg1;
    QStringList list = split_arg1.split("-", Qt::SkipEmptyParts);
    QString serie;
    if(list.size() > 1) {
        serie = list[0].trimmed();
        disconnect(ui->lineEdit_serie, SIGNAL(textChanged(QString))
                   , this, SLOT(on_lineEdit_serie_textChanged(QString)));
        ui->lineEdit_serie->setText(serie);
        connect(ui->lineEdit_serie, SIGNAL(textChanged(QString))
                       , this, SLOT(on_lineEdit_serie_textChanged(QString)));
    }
}

void Comprobante::on_tableWidget_itemDoubleClicked(QTableWidgetItem *item)
{

}

void Comprobante::on_pushButton_imprimir_clicked()
{
    QString str_query;
    QSqlQuery query;
    str_query = "SELECT '' FROM comprobante";
    str_query += " WHERE id = " + this->id + "";
    if(query.exec(str_query)){
        if(query.next()){
            print_caja();
        }
    }

    //print_caja();
}

void Comprobante::on_unidad_closing_clicked()
{
    QTableWidget* tb = ui->tableWidget;
    QTableWidgetItem* item = tb->currentItem();

    if(!item) return;

    UnidadMenu* w = (UnidadMenu*) sender();

    QString nombre = w->getNombre();

    ui->tableWidget->item(item->row(), 1)->setText(nombre);

}
void Comprobante::on_pushButton_limpiarDatos_clicked()
{
    int ret = QMessageBox::warning(this, "Advertencia", "¿Esta seguro de borrar los datos?", "Si", "No");

    switch(ret){
    case 0:{

    }break;
    case 1:{
        return;
    }break;
    }

    QString str_query;
    str_query += "SELECT c.serie, MAX(c.numero)+1";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " LEFT JOIN persona per ON per.id = com_h_per.persona_id";
    str_query += " WHERE c.operacion_item_nombre = '" + str_operacion_item + "'";
    str_query += " AND c.tipo_item_nombre = '" + str_tipo_item + "'";
    str_query += " AND c.serie = '" + ui->lineEdit_serie->text() + "'";

    if(str_operacion_item.compare(str_compra) == 0){
        if(str_tipo_item.compare(str_factura) == 0){
            str_query += " AND per.id = '" + ui->lineEdit_codigo->text() + "'";
            str_query += " AND per.tipo_item_nombre = '" + Persona::str_proveedor + "'";
        }
        str_query += " AND per.id = '" + ui->lineEdit_codigo->text() + "'";
    }
    if(str_operacion_item.compare(str_venta) == 0){/*
        if(str_tipo_item.compare(str_factura) == 0){
            str_query += " AND (per.tipo_item_nombre = '" + Persona::str_clienteDNI + "'";
            str_query += " OR per.tipo_item_nombre = '" + Persona::str_clienteRUC + "')";
        }
        if(str_tipo_item.compare(str_boleta) == 0){
            str_query += " AND per.tipo_item_nombre = '" + Persona::str_clienteDNI + "'";
        }
        if(str_tipo_item.compare(str_npedido) == 0){
            str_query += " AND (per.tipo_item_nombre = '" + Persona::str_clienteDNI + "'";
            str_query += " OR per.tipo_item_nombre = '" + Persona::str_clienteRUC + "')";
        }
        */
    }
    str_query += " GROUP BY c.serie";
    //str_query += " LIMIT " + QString().setNum(pos) + ", " + QString().setNum(size_query);

    QSqlQuery query;
    qDebug() << str_query << "\n";

    if(query.exec(str_query)) {
        if(query.next()) {
            QString serie = query.value(0).toString();
            QString numero = query.value(1).toString();

            int nro_digits = 8;

            int count = numero.length();

            for(int i = 0; i < nro_digits-count; i++){
                numero.push_front('0');
            }
            //pos++;
            ui->lineEdit_serie->setText(serie);
            ui->lineEdit_numero->setText(numero);
        }

    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }

    //ui->lineEdit_serie->clear();
    //ui->lineEdit_numero->clear();
    ui->lineEdit_codigo->clear();
    ui->lineEdit_direccion->clear();
    ui->lineEdit_nombre->clear();
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    ui->doubleSpinBox_pago->setValue(0.0);
    ui->doubleSpinBox_total->setValue(0.0);
    ui->doubleSpinBox_vuelto->setValue(0.0);
    ui->doubleSpinBox_igv->setValue(0.0);
    ui->doubleSpinBox_subtotal->setValue(0.0);


    disconnect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));
    ui->dateTimeEdit_fechaEmision->setDateTime(QDateTime::currentDateTime());
    connect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));

    ui->pushButton_buscarNomPer->click();
    ui->lineEdit_nombre->setFocus(Qt::TabFocusReason);
}


void Comprobante::on_threadCommand_finished()
{
    qDebug()<<"FINISHED"<<"\n";
    delete sender();
    QProcess::execute("taskkill /IM Acrobat.exe /F");
}
void Comprobante::on_pushButton_reporteVentas_clicked()
{
    AdminPass* w = new AdminPass(this);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowFlag(Qt::Dialog);
    w->setWindowModality(Qt::WindowModal);

    w->exec();

    if(!w->get_confirmado()){
        QMessageBox::critical(this, "Error", "Contraseña no válida", "Ok");
        return;
    }

    QString str_query = "";
    QSqlQuery query;

    //QHash<QString, QString> nombres;

    str_query = "SELECT t.nombre, t.cantidad, t.peso, t.precio, t.menudo, (t.peso*t.precio)+t.menudo"
                " AS monto, t.precio_1 AS precio_1, t.total_debe AS total_debe  FROM (SELECT persona.nombre AS nombre";
    str_query += ", IFNULL((SELECT SUM(com_h_prod.cantidad) AS cantidad FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                 " ON com_h_prod.comprobante_id = c.id"
                 " JOIN producto prod ON (prod.item_nombre = com_h_prod.producto_item_nombre and prod.categoria_item_nombre = 'POLLO')";
            //" ON (com_h_prod.comprobante_id = c.id AND com_h_prod.categoria_item_nombre = 'POLLO C/M'";
        /*" OR com_h_prod.producto_item_nombre = 'POLLO S/M'"
        " OR com_h_prod.producto_item_nombre = 'POLLO'"
        " OR com_h_prod.producto_item_nombre = 'POLLO LISIADO'"
        " OR com_h_prod.producto_item_nombre = 'POLLO CARNE'"
        " OR com_h_prod.producto_item_nombre = 'GALLINA'"
        " OR com_h_prod.producto_item_nombre = 'POLLO BENEFICIADO'"
        " OR com_h_prod.producto_item_nombre = 'POLLO VIVO'"
        " OR com_h_prod.producto_item_nombre = 'POLLO REPOCISION'"
        " OR com_h_prod.producto_item_nombre = 'POLLO POLLADA'"
        " OR com_h_prod.producto_item_nombre = 'POLLO CORTESIA'))";*/
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    str_query += " AND c.operacion_item_nombre = '"+str_venta+"'";
    str_query += " AND (c.tipo_item_nombre = '"+str_npedido+"'";
    str_query += " OR c.tipo_item_nombre = '"+str_salida+"')";
    str_query += " AND persona.id = com_h_per.persona_id";
    str_query += "), 0) AS cantidad";

    str_query += ", IFNULL((SELECT SUM(com_h_prod.peso) AS peso FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                 " ON com_h_prod.comprobante_id = c.id"
                 " JOIN producto prod ON (prod.item_nombre = com_h_prod.producto_item_nombre AND (prod.categoria_item_nombre = 'POLLO'"
                 " OR prod.categoria_item_nombre = 'TROZADO'))";
                 /*" ON (com_h_prod.comprobante_id = c.id AND (com_h_prod.producto_item_nombre = 'POLLO C/M'"
             " OR com_h_prod.producto_item_nombre = 'POLLO S/M'"
             " OR com_h_prod.producto_item_nombre = 'POLLO'"
             " OR com_h_prod.producto_item_nombre = 'POLLO LISIADO'"
             " OR com_h_prod.producto_item_nombre = 'POLLO CARNE'"
             " OR com_h_prod.producto_item_nombre = 'GALLINA'"
             " OR com_h_prod.producto_item_nombre = 'POLLO BENEFICIADO'"
             " OR com_h_prod.producto_item_nombre = 'POLLO REPOCISION'"
             " OR com_h_prod.producto_item_nombre = 'POLLO CORTESIA'"
             " OR com_h_prod.producto_item_nombre = 'POLLO POLLADA'"
             " OR com_h_prod.producto_item_nombre = 'PECHUGA'"
             " OR com_h_prod.producto_item_nombre = 'ESPINAZO'"
             " OR com_h_prod.producto_item_nombre = 'PIERNAS'"
             " OR com_h_prod.producto_item_nombre = 'TROZADO'"
             " OR com_h_prod.producto_item_nombre = 'POLLO VIVO'))";*/
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    str_query += " AND c.operacion_item_nombre = '"+str_venta+"'";
    str_query += " AND (c.tipo_item_nombre = '"+str_npedido+"'";
    str_query += " OR c.tipo_item_nombre = '"+str_salida+"')";
    str_query += " AND persona.id = com_h_per.persona_id";
    str_query += "), 0) AS peso";

    str_query += ", IFNULL((SELECT SUM(com_h_prod.precio) / SUM(com_h_prod.peso) AS precio FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                 " ON com_h_prod.comprobante_id = c.id"
                 " JOIN producto prod ON (prod.item_nombre = com_h_prod.producto_item_nombre AND (prod.categoria_item_nombre = 'POLLO'"
                 " OR prod.categoria_item_nombre = 'TROZADO'))";
                 /*" ON (com_h_prod.comprobante_id = c.id AND (com_h_prod.producto_item_nombre = 'POLLO C/M'"
             " OR com_h_prod.producto_item_nombre = 'POLLO S/M'"
             " OR com_h_prod.producto_item_nombre = 'POLLO'"
             " OR com_h_prod.producto_item_nombre = 'POLLO LISIADO'"
             " OR com_h_prod.producto_item_nombre = 'POLLO CARNE'"
             " OR com_h_prod.producto_item_nombre = 'GALLINA'"
             " OR com_h_prod.producto_item_nombre = 'POLLO BENEFICIADO'"
             " OR com_h_prod.producto_item_nombre = 'POLLO REPOCISION'"
             " OR com_h_prod.producto_item_nombre = 'POLLO CORTESIA'"
             " OR com_h_prod.producto_item_nombre = 'POLLO POLLADA'"
             " OR com_h_prod.producto_item_nombre = 'PECHUGA'"
             " OR com_h_prod.producto_item_nombre = 'ESPINAZO'"
             " OR com_h_prod.producto_item_nombre = 'PIERNAS'"
             " OR com_h_prod.producto_item_nombre = 'TROZADO'"
             " OR com_h_prod.producto_item_nombre = 'ALITAS'"
             " OR com_h_prod.producto_item_nombre = 'PATAS'"
             " OR com_h_prod.producto_item_nombre = 'POLLO VIVO'))";*/
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    str_query += " AND c.operacion_item_nombre = '"+str_venta+"'";
    str_query += " AND (c.tipo_item_nombre = '"+str_npedido+"'";
    str_query += " OR c.tipo_item_nombre = '"+str_salida+"')";
    str_query += " AND persona.id = com_h_per.persona_id";
    str_query += "), 0) AS precio";

    str_query += ", IFNULL((SELECT SUM(com_h_prod.precio) AS menudo FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                 " ON com_h_prod.comprobante_id = c.id"
                 " JOIN producto prod ON (prod.item_nombre = com_h_prod.producto_item_nombre AND prod.categoria_item_nombre = 'MENUDO')";
                 /*" ON (com_h_prod.comprobante_id = c.id AND (com_h_prod.producto_item_nombre = 'MENUDO'"
             " OR com_h_prod.producto_item_nombre = 'MOLLEJA'"
             " OR com_h_prod.producto_item_nombre = 'HIGADO'"
             " OR com_h_prod.producto_item_nombre = 'CORAZON'"
             " OR com_h_prod.producto_item_nombre = 'CABEZA'))";*/
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    str_query += " AND c.operacion_item_nombre = '"+str_venta+"'";
    str_query += " AND (c.tipo_item_nombre = '"+str_npedido+"'";
    str_query += " OR c.tipo_item_nombre = '"+str_salida+"')";
    str_query += " AND persona.id = com_h_per.persona_id";
    str_query += "), 0) AS menudo";

    str_query += ", IFNULL((SELECT com_h_prod.precio / com_h_prod.peso FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                 " ON com_h_prod.comprobante_id = c.id"
                 " JOIN producto prod ON (prod.item_nombre = com_h_prod.producto_item_nombre AND prod.categoria_item_nombre = 'POLLO')";
                 /*" ON (com_h_prod.comprobante_id = c.id AND (com_h_prod.producto_item_nombre = 'POLLO C/M'"
             " OR com_h_prod.producto_item_nombre = 'POLLO S/M'"
             " OR com_h_prod.producto_item_nombre = 'POLLO'"
             " OR com_h_prod.producto_item_nombre = 'POLLO LISIADO'"
             " OR com_h_prod.producto_item_nombre = 'POLLO CARNE'"
             " OR com_h_prod.producto_item_nombre = 'GALLINA'"
             " OR com_h_prod.producto_item_nombre = 'POLLO BENEFICIADO'"
             " OR com_h_prod.producto_item_nombre = 'POLLO REPOCISION'"
             " OR com_h_prod.producto_item_nombre = 'POLLO POLLADA'"
             " OR com_h_prod.producto_item_nombre = 'POLLO CORTESIA'"
             " OR com_h_prod.producto_item_nombre = 'POLLO VIVO'))";*/
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    str_query += " AND c.operacion_item_nombre = '"+str_venta+"'";
    str_query += " AND (c.tipo_item_nombre = '"+str_npedido+"'";
    str_query += " OR c.tipo_item_nombre = '"+str_salida+"')";
    str_query += " AND persona.id = com_h_per.persona_id";
    str_query += " LIMIT 1), 0) AS precio_1";


    str_query += ", IFNULL((SELECT com_h_per.saldo+com_h_per.monto-com_h_per.acuenta FROM cobranza c";
    str_query += " JOIN cobranza_has_persona com_h_per ON com_h_per.cobranza_id = c.id";
    str_query += " WHERE YEAR(c.fecha) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(c.fecha) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(c.fecha) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    //str_query += " )";
    str_query += " AND persona.id = com_h_per.persona_id";
    str_query += " ), 0) AS total_debe";

    // ----------------------------------------------------------------------------------------------------
    str_query += " FROM persona";
    str_query += " JOIN (SELECT com_h_per.comprobante_id, com_h_per.persona_id FROM comprobante_has_persona com_h_per";
    str_query += " JOIN comprobante ON comprobante.id = com_h_per.comprobante_id";
    str_query += " WHERE YEAR(comprobante.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(comprobante.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(comprobante.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    str_query += " AND comprobante.operacion_item_nombre = '"+str_venta+"'";
    str_query += " AND (comprobante.tipo_item_nombre = '"+str_npedido+"'";
    str_query += " OR comprobante.tipo_item_nombre = '"+str_salida+"')";
    str_query += " GROUP BY com_h_per.persona_id) AS com_h_per ON com_h_per.persona_id = persona.id";
    str_query += " WHERE (persona.tipo_item_nombre = '" + Persona::str_almacenero + "'";
    str_query += " OR persona.tipo_item_nombre = '" + Persona::str_clienteDNI + "')";
    //str_query += " GROUP BY persona.nombre";
    str_query += " ORDER BY persona.nombre) AS t";

    qDebug()<<str_query<<"\n";

    /*QLineEdit* le = new QLineEdit;
    le->setAttribute(Qt::WA_DeleteOnClose);
    le->setText(str_query);
    le->show();*/

    system("taskkill /F /IM Acrobat.exe /T");

    QString fileName = "ventas.pdf";
    QPrinter printer(QPrinter::HighResolution);

    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    //printer.setResolution(524);
    printer.setPageSize(QPageSize(QPageSize::A4));

    //printer.setFullPage(true);
    printer.setPageMargins(QMarginsF(0, 0, 0, 0));

    QPainter painter;
    painter.begin(&printer);
    //painter.setPen(Qt::blue);
    QFont font("Arial", 24);
    font.setUnderline(true);
    painter.setFont(font);
    //painter.
    float posX = 450.0F;
    float posY = 450.0F;
    painter.drawText(QRectF(posX, posY, 9000.0f, 500.0f),
                     Qt::AlignCenter, "REPORTE DE VENTAS");

    font.setFamily("Arial");
    font.setPointSize(20);
    font.setUnderline(false);
    painter.setFont(font);
    //painter.
    painter.drawText(QRectF(posX, posY += 500.0F, 9000.0f, 500.0f),
                     Qt::AlignCenter, ui->dateEdit_reporte->date().toString("dd/MM/yyyy"));

    font.setFamily("Arial");
    font.setPointSize(20);
    font.setUnderline(false);
    painter.setFont(font);

    font.setFamily("Arial");
    font.setPointSize(20);
    font.setUnderline(false);
    painter.setFont(font);

    painter.drawText(QRectF(posX, posY += 500.0F, 9000.0f, 500.0f),
                     Qt::AlignHCenter, "---------------------------------------"
                                      "---------------------------------------"
                                      "-----------");
    posY += 150.0F;

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    painter.drawText(QRectF(posX, posY += 200.0F, 3000.0f, 200.0f),
                     Qt::AlignLeft, "CLIENTE");
    painter.drawRect(QRectF(posX, posY, 3000.0f, 200.0f));


    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+3000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "CANT");
    painter.drawRect(QRectF(posX+3000.0F, posY, 1000.0f, 200.0f));


    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+4000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "PESO");
    painter.drawRect(QRectF(posX+4000.0F, posY, 1000.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "PRECIO");
    painter.drawRect(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "MENUDO");
    painter.drawRect(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "MONTO");
    painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0f),
                     Qt::AlignLeft, "T. Debe");
    painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0f));

    QVector<QString> montos;
    int i=1;
    if(query.exec(str_query)){
        while(query.next()){
            QString nombre = query.value(0).toString();
            QString cantidad = QString().setNum(query.value(1).toDouble(), ' ', 2);
            QString peso = QString().setNum(query.value(2).toDouble(), ' ', 2);
            //QString precio = QString().setNum(query.value(3).toDouble(), ' ', 2);
            QString menudo = QString().setNum(query.value(4).toDouble(), ' ', 2);
            QString monto = QString().setNum(query.value(5).toDouble(), ' ', 2);
            QString precio_1 = QString().setNum(query.value(6).toDouble(), ' ', 2);
            QString total_debe= QString().setNum(query.value(7).toDouble(), ' ', 2);

            montos.push_back(monto);

            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX, posY += 200.0F, 3000.0f, 200.0f),
                             Qt::AlignLeft, nombre);
            painter.drawRect(QRectF(posX, posY, 3000.0f, 200.0f));

            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(false);
            painter.setFont(font);

            painter.drawText(QRectF(posX+3000.0F, posY, 1000.0f, 200.0f),
                             Qt::AlignLeft, cantidad);
            painter.drawRect(QRectF(posX+3000.0F, posY, 1000.0f, 200.0f));


            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+4000.0F, posY, 1000.0f, 200.0f),
                            Qt::AlignRight, peso);
            painter.drawRect(QRectF(posX+4000.0F, posY, 1000.0f, 200.0f));


            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f),
                            Qt::AlignRight, precio_1);
            painter.drawRect(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f));

            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f),
                            Qt::AlignRight, menudo);
            painter.drawRect(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f));

            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f),
                            Qt::AlignRight, monto);
            painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f));

            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0f),
                            Qt::AlignRight, total_debe);
            painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0f));
        }
        //posY += posY + 150.0f;
        double val_monto = 0.0;
        for(int i=0; i<montos.size(); i++){
            val_monto += montos[i].toDouble();
        }
        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY += 200.0f, 8000.0f, 200.0f),
                         //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                         Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: " + QString().setNum(val_monto, ' ', 2));
        painter.drawRect(QRectF(posX + 8000.0f - 2300.0f, posY, 2300.0f, 200.0f));
    }

    //painter.drawText(QRectF(posX, posY, 9000.0f, 200.0f),
    //                 Qt::AlignHCenter, "---------------------------------------"
    //                                  "---------------------------------------"
    //                                  "-----------");
    //painter.end();

    str_query = "(SELECT SUM(com_h_prod.cantidad) AS pollo_distribuido, ' ', ' ' FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                " ON (com_h_prod.comprobante_id = c.id AND (com_h_prod.producto_item_nombre = 'POLLO C/M'"
            " OR com_h_prod.producto_item_nombre = 'POLLO S/M'"
            " OR com_h_prod.producto_item_nombre = 'POLLO'"
            " OR com_h_prod.producto_item_nombre = 'POLLO LISIADO'"
            " OR com_h_prod.producto_item_nombre = 'POLLO CARNE'"
            " OR com_h_prod.producto_item_nombre = 'GALLINA'"
            " OR com_h_prod.producto_item_nombre = 'POLLO BENEFICIADO'"
            " OR com_h_prod.producto_item_nombre = 'POLLO REPOCISION'"
            " OR com_h_prod.producto_item_nombre = 'POLLO POLLADA'"
            " OR com_h_prod.producto_item_nombre = 'POLLO CORTESIA'"
            " OR com_h_prod.producto_item_nombre = 'POLLO VIVO'))";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    str_query += " AND c.operacion_item_nombre = '"+str_venta+"'";
    str_query += " AND (c.tipo_item_nombre = '"+str_npedido+"'";
    str_query += " OR c.tipo_item_nombre = '"+str_salida+"'))";
    str_query += " UNION ALL";
    str_query += " (SELECT SUM(com_h_prod.cantidad) AS pollo_recibido, ' ', ' ' FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                " ON (com_h_prod.comprobante_id = c.id AND (com_h_prod.producto_item_nombre = 'POLLO C/M'"
            " OR com_h_prod.producto_item_nombre = 'POLLO S/M'"
            " OR com_h_prod.producto_item_nombre = 'POLLO'"
            " OR com_h_prod.producto_item_nombre = 'POLLO LISIADO'"
            " OR com_h_prod.producto_item_nombre = 'POLLO CARNE'"
            " OR com_h_prod.producto_item_nombre = 'GALLINA'"
            " OR com_h_prod.producto_item_nombre = 'POLLO BENEFICIADO'"
            " OR com_h_prod.producto_item_nombre = 'POLLO REPOCISION'"
            " OR com_h_prod.producto_item_nombre = 'POLLO POLLADA'"
            " OR com_h_prod.producto_item_nombre = 'POLLO CORTESIA'"
            " OR com_h_prod.producto_item_nombre = 'POLLO VIVO'))";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    str_query += " AND c.operacion_item_nombre = '"+str_compra+"'";
    str_query += " AND c.tipo_item_nombre = '"+str_npedido+"')";
    str_query += " UNION ALL";
    QDate date = ui->dateEdit_reporte->date().addDays(-1);
    str_query += "(SELECT SUM(com_h_prod.cantidad) AS venta_ayer, ' ', ' ' FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                " ON (com_h_prod.comprobante_id = c.id AND (com_h_prod.producto_item_nombre = 'POLLO C/M'"
            " OR com_h_prod.producto_item_nombre = 'POLLO S/M'"
            " OR com_h_prod.producto_item_nombre = 'POLLO'"
            " OR com_h_prod.producto_item_nombre = 'POLLO LISIADO'"
            " OR com_h_prod.producto_item_nombre = 'POLLO CARNE'"
            " OR com_h_prod.producto_item_nombre = 'GALLINA'"
            " OR com_h_prod.producto_item_nombre = 'POLLO BENEFICIADO'"
            " OR com_h_prod.producto_item_nombre = 'POLLO REPOCISION'"
            " OR com_h_prod.producto_item_nombre = 'POLLO CORTESIA'"
            " OR com_h_prod.producto_item_nombre = 'POLLO POLLADA'"
            " OR com_h_prod.producto_item_nombre = 'POLLO VIVO'))";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(date.year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(date.month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(date.day());
    str_query += " AND c.operacion_item_nombre = '"+str_venta+"'";
    str_query += " AND c.tipo_item_nombre = '"+str_salida+"')";

    str_query += " UNION ALL";
    str_query += "(SELECT SUM(com_h_prod.precio) AS entrada_ayer, ' ', ' ' FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                " ON com_h_prod.comprobante_id = c.id";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(date.year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(date.month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(date.day());
    str_query += " AND c.operacion_item_nombre = '"+str_venta+"'";
    str_query += " AND c.tipo_item_nombre = '"+str_salida+"')";

    str_query += " UNION ALL";
    str_query += "(SELECT SUM(com_h_prod.precio) AS entrada, ' ', ' ' FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                " ON com_h_prod.comprobante_id = c.id";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    str_query += " AND c.operacion_item_nombre = '"+str_compra+"'";
    str_query += " AND c.tipo_item_nombre = '"+str_npedido+"')";

    str_query += " UNION ALL";
    str_query += "(SELECT SUM(com_h_prod.precio) AS salida, ' ', ' ' FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                " ON com_h_prod.comprobante_id = c.id";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    str_query += " AND c.operacion_item_nombre = '"+str_venta+"'";
    str_query += " AND (c.tipo_item_nombre = '"+str_npedido+"'";
    str_query += " OR c.tipo_item_nombre = '"+str_salida+"'))";

    str_query += " UNION ALL";
    str_query += " (SELECT per.nombre, SUM(com_h_prod.cantidad), SUM(com_h_prod.precio) AS compras FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                " ON com_h_prod.comprobante_id = c.id";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " JOIN persona per ON com_h_per.persona_id = per.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(ui->dateEdit_reporte->date().day());
    str_query += " AND c.operacion_item_nombre = '"+str_compra+"'";
    str_query += " AND c.tipo_item_nombre = '"+str_npedido+"')";

    str_query += " UNION ALL";
    str_query += " (SELECT com_h_prod.producto_item_nombre, SUM(com_h_prod.cantidad), SUM(com_h_prod.precio) AS compras FROM comprobante c JOIN comprobante_has_producto com_h_prod"
                " ON com_h_prod.comprobante_id = c.id";
    str_query += " JOIN comprobante_has_persona com_h_per ON com_h_per.comprobante_id = c.id";
    str_query += " JOIN persona per ON com_h_per.persona_id = per.id";
    str_query += " WHERE YEAR(c.fecha_emision) = "+QString().setNum(date.year())
            +" AND MONTH(c.fecha_emision) = "+QString().setNum(date.month())
            +" AND DAY(c.fecha_emision) = "+QString().setNum(date.day());
    str_query += " AND c.operacion_item_nombre = '"+str_venta+"'";
    str_query += " AND c.tipo_item_nombre = '"+str_salida+"'";
    str_query += " GROUP BY com_h_prod.producto_item_nombre";
    str_query += ")";

    qDebug()<<str_query<<"\n";
    if(query.exec(str_query)){
        //if(query.next()){
        query.next();
        int pollo_distribuido = query.value(0).toInt();
        query.next();
        int pollo_recibido = query.value(0).toInt();
        query.next();
        int venta_ayer = query.value(0).toInt();
        query.next();
        double entrada_ayer = query.value(0).toDouble();
        query.next();
        double entrada = query.value(0).toDouble();
        query.next();
        double salida = query.value(0).toDouble();

        int faltantes = pollo_recibido + venta_ayer - pollo_distribuido;
        double utilidad = salida - (entrada_ayer + entrada);

        posY += 150.0f;

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY += 200.0f, 4500.0f, 200.0f),
                         //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                         Qt::AlignRight, "POLLOS DISTRIBUIDOS: " + QString().setNum(pollo_distribuido));

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 4500.0f, posY, 4500.0f, 200.0f),
                         //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                         Qt::AlignRight, "VENTA DE AYER: " + QString().setNum(venta_ayer));

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY += 200.0F, 4500.0f, 200.0f),
                         //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                         Qt::AlignRight, "POLLOS RECIBIDOS: " + QString().setNum(pollo_recibido));

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 4500.0f, posY, 4500.0f, 200.0f),
                         //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                         Qt::AlignRight, "VALORIZADO: " + QString().setNum(entrada_ayer));

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY += 200.0F, 4500.0f, 200.0f),
                         //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                         Qt::AlignRight, "FALTANTES: " + QString().setNum(faltantes));

        posY += 150.0f;

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 4500.0F, posY += 200.0F, 1000.0f, 200.0f),
                         //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                         Qt::AlignCenter, "CANT");

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX + 5500.F, posY, 1000.0f, 200.0f),
                         //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                         Qt::AlignCenter, "CANT");

        while(query.next()){
            QString nombre = query.value(0).toString();
            QString cantidad = query.value(1).toString();
            QString monto = QString().setNum(query.value(2).toDouble(), ' ', 2);

            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(true);
            painter.setFont(font);
            painter.drawText(QRectF(posX, posY += 200.0F, 4500.0f, 200.0f),
                             //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                             Qt::AlignCenter, nombre);

            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+4500.f, posY, 1000.0f, 200.0f),
                             //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                             Qt::AlignRight, cantidad);

            font.setFamily("MS Shell Dlg 2");
            font.setPointSize(10);
            font.setUnderline(false);
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF(posX+5500.f, posY, 1000.0f, 200.0f),
                             //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                             Qt::AlignRight, monto);
        }

        posY += 150.0f;

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY += 200.0F, 4500.0f, 200.0f),
                         //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                         Qt::AlignRight, "UTILIDAD");

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF(posX+4500.f, posY, 1000.0f, 200.0f),
                         //Qt::AlignHCenter | Qt::AlignRight, "TOTAL VENTA: ");
                         Qt::AlignRight, QString().setNum(utilidad, ' ', 2));
    }

    painter.end();

    QString app_dir = QCoreApplication::applicationDirPath();

    QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
    QString str_rel = "";
    //qDebug() << cmp_release << "\n";
    if(cmp_release.compare("/release") == 0){
        str_rel = "/release";
        //qDebug() << str_rel << "\n";
    }

    app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
    app_dir.replace("/","\\");
    app_dir = "\"" + app_dir + "\\" + fileName + "\"";

    //QString command = "\"C:\\Program Files\\SumatraPDF\\SumatraPDF.exe\" -print-to-default -silent " + app_dir;

    QString command = "\"C:\\Program Files\\Adobe\\Acrobat DC\\Acrobat\\Acrobat.exe\""
                      //" /h /s /o /p " + app_dir;
                    + QString(" ") + app_dir;

    QFile file2("comando impresora.txt");
    if (!file2.open(QFile::WriteOnly | QIODevice::Text)) {
        qDebug() << "Could not open file for writing";
        return;
    }
    QTextStream out2(&file2);
    out2<<command;
    file2.close();
    qDebug() << command << "\n";
    QProcess::startDetached(command.toStdString().c_str());
/*
    {
        QString app_dir = QCoreApplication::applicationDirPath();

        QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
        QString str_rel = "";
        //qDebug() << cmp_release << "\n";
        if(cmp_release.compare("/release") == 0){
            str_rel = "/release";
            //qDebug() << str_rel << "\n";
        }

        app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
        //app_dir = "\""+ app_dir + "\"/chp.exe cmd /c ";
        command = app_dir + command;
    }*/

    //QProcess::execute(command);
}

void Comprobante::on_pushButton_pararReloj_clicked()
{
    //timer->stop();
    disconnect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));
}

void Comprobante::on_pushButton_buscarComPer_clicked()
{
    //pos = 0;
    //corrector=0;
    //selectComPer();
}

void Comprobante::on_pushButton_izqComPer_clicked()
{
    pos=0;
    //corrector=-1;
    selectComPer("<=");
}

void Comprobante::on_pushButton_derComPer_clicked()
{
    pos=0;
    //corrector=+1;
    selectComPer(">=");
}

void Comprobante::on_dateTimeEdit_fechaEmision_dateChanged(const QDate &date)
{
    ui->label_dia->setText(date.toString("dd-ddd"));
}

void Comprobante::on_pushButton_disparar_clicked()
{
    //ui->label_dia->setStyleSheet("QLabel{color: rgb(255, 255, 255);}");

    ui->dateTimeEdit_fechaEmision->setDateTime(QDateTime::currentDateTime());
    connect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));
    timer->start(1000);
}

void Comprobante::on_pushButton_pagos_clicked()
{
    ComprobantePagos* w = new ComprobantePagos;
    w->setAttribute(Qt::WA_DeleteOnClose);

    w->setOperacionItem(str_operacion_item);
    w->setTipoItem(str_tipo_item);

    w->show();
}

void Comprobante::on_pushButton_izqCom_clicked()
{
    addCom = -1;
    selectCom();
}

void Comprobante::on_pushButton_derCom_clicked()
{
    addCom = +1;
    selectCom();
}

void Comprobante::on_pushButton_liberarCola_clicked()
{
    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);
    //msgBox.setParent();
    //msgBox.setStandardButtons(QMessageBox::Ok);
    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);
    msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setButtonText(QMessageBox::Ok, "Aceptar");
    msgBox.setButtonText(QMessageBox::Cancel, "Cancelar");
    msgBox.setWindowTitle("Advertencia");
    msgBox.setText("¿Esta seguro de reiniciar el servicio de impresión.?");

    int ret = msgBox.exec();
    qDebug()<<"ret: "<<ret<<"\n";
    switch(ret){
    case QMessageBox::Ok:{

    }break;
    case QMessageBox::Cancel:{
        return;
    }break;
    }

    QProcess *myProcess = new QProcess(this);

    QString fileName = "LiberarColaImpresion.lnk";
    QString app_dir = QCoreApplication::applicationDirPath();

    QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
    QString str_rel = "";
    //qDebug() << cmp_release << "\n";
    if(cmp_release.compare("/release") == 0){
        str_rel = "/release";
        //qDebug() << str_rel << "\n";
    }

    app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
    app_dir.replace("/","\\");

    app_dir = "\"" + app_dir + "\"\\" + fileName + "";

    //QString command = ""+ save_app_dir + "/chp.exe cmd.exe /C " + app_dir;
    //QString command = "cmd.exe /C " + app_dir;
    QString command = "cmd.exe /b cmd.exe /c " + app_dir;


    qDebug()<<command<<"\n";

    connect(myProcess, SIGNAL(finished(int, QProcess::ExitStatus))
        , this, SLOT(on_myProccessLiberarColaImpresion_finished(int, QProcess::ExitStatus)));

    myProcess->start(command);
}
void Comprobante::on_myProccessLiberarColaImpresion_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    qDebug() << "Exit Code: " << exitCode;
    qDebug() << "Exit Status: " << exitStatus;

    if (exitCode == 0) {
        QMessageBox::information(this, "Información", "Felicidades. Finalizo la operacion sin errores.", "Ok");
    } else {
        QMessageBox::critical(this, "Error", "No finalizo corretamente.");
    }

    delete sender();
    //QProcess* p = (QProcess*)QObject::sender();

    //qDebug() << p->errorString() << "\n";
}

void Comprobante::on_pushButton_generarCobranza_clicked()
{
    Cobranza* w = new Cobranza(this);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowFlag(Qt::Dialog);
    w->setWindowModality(Qt::WindowModal);

    w->show();
}

void Comprobante::on_lineEdit_nombre_textEdited(const QString &arg1)
{

}
