#include "comprobante.h"
#include "ui_comprobante.h"

#include <QtXml>
#include "SoapSunatCall.h"
#include <openssl/applink.c>

QString Comprobante::venta = "Venta";
QString Comprobante::compra = "Compra";
QString Comprobante::egresos = "Egresos";

Comprobante::Comprobante(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Comprobante)
{
    ui->setupUi(this);

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));

    ui->dateTimeEdit_fecha_emision->setDateTime(QDateTime::currentDateTime());

    if(SYSTEM->tipo_persona.compare(Persona::administrador) == 0){
        qDebug()<<"read only 1";

        ui->dateTimeEdit_fecha_emision->setReadOnly(false);
        ui->lineEdit_numero->setReadOnly(false);
    }else{
        qDebug()<<"read only 2";
        ui->dateTimeEdit_fecha_emision->setReadOnly(true);
        ui->lineEdit_numero->setReadOnly(true);
    }

    qDebug()<<"read only";
    QSqlQuery query;
    QString str_query = "";
    QString tipo_operacion, tipo_documento;
    if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
        tipo_operacion = VENTA;
    }
    if(ui->comboBox_operacion->currentText().compare("Compra") == 0){
        tipo_operacion = COMPRA;
    }
    if(ui->comboBox_operacion->currentText().compare("Egresos") == 0){
        tipo_operacion = EGRESOS;
    }
    if(ui->comboBox_documento->currentText().compare("Cotizacion") == 0){
        tipo_documento = COTIZACION;
    }
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
        tipo_documento = TICKET;
    }
    if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
        tipo_documento = BOLETA;
    }
    if(ui->comboBox_documento->currentText().compare("Factura") == 0){
        tipo_documento = FACTURA;
    }
    str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
    str_query += QString()+" WHERE operacion_item_nombre = '"+tipo_operacion+"' AND tipo_item_nombre = '"+COTIZACION+"'";
    str_query += QString()+" ORDER BY numero DESC LIMIT 1";
    qDebug()<<str_query;
    if(query.exec(str_query)){
        if(query.next()){
            ui->lineEdit_serie->setText(query.value(0).toString());
            ui->lineEdit_numero->setText(query.value(1).toString());
        }else{
            if(tipo_documento.compare(BOLETA) == 0){
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    ui->lineEdit_serie->setText("B001");
                }else{
                    ui->lineEdit_serie->setText("B003");
                }

                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(TICKET) == 0){
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    ui->lineEdit_serie->setText("P001");
                }else{
                    ui->lineEdit_serie->setText("P003");
                }
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(FACTURA) == 0){
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    ui->lineEdit_serie->setText("F001");
                }else{
                    ui->lineEdit_serie->setText("F003");
                }
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(COTIZACION) == 0){
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    ui->lineEdit_serie->setText("C001");
                }else{
                    ui->lineEdit_serie->setText("C003");
                }
                ui->lineEdit_numero->setText("1");
            }
        }
    }
    ui->pushButton_send_msg->hide();
    countPrintComanda = 0;

    blockWritten = 0;

    ui->tableWidget->verticalHeader()->setVisible(false);

    /*
    ui->comboBox_familia->hide();
    ui->comboBox_plato->hide();

    ui->label_familia_filas->hide();
    ui->spinBox_familia_filas->hide();
    ui->label_familia_columnas->hide();
    ui->spinBox_familia_columnas->hide();
    ui->horizontalSpacer_familia->changeSize(0, 0);

    ui->label_plato_filas->hide();
    ui->spinBox_plato_filas->hide();
    ui->label_plato_columnas->hide();
    ui->spinBox_plato_columnas->hide();
    ui->horizontalSpacer_plato->changeSize(0, 0);*/

    ui->tableWidget->hideColumn(DESCRIPCION_PLATO);
    ui->tableWidget->hideColumn(ID);
    ui->tableWidget->hideColumn(CATEGORIA);
    ui->tableWidget->hideColumn(SERIE);
    ui->tableWidget->setColumnWidth(CODIGO, 0);
    ui->tableWidget->setColumnWidth(NOMBRE, 620);
    ui->tableWidget->setColumnWidth(SERIE, 80);
    //ui->tableWidget->setColumnWidth(NUMERO, 120);
    ui->tableWidget->setColumnWidth(UNIDAD, 80);
    ui->tableWidget->setColumnWidth(CANTIDAD, 100);
    ui->tableWidget->setColumnWidth(P_UNIT, 150);
    ui->tableWidget->setColumnWidth(PRECIO, 160);

    //ui->doubleSpinBox_pago->hide();
    //ui->lineEdit_pago->hide();

    //ui->lineEdit_pago->setDecimals(2);
    //view_mapa = new QWebEngineView;
    //QWebEnginePage* page = view_mapa->page();
    //connect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished(bool)));
    //view_mapa->load(tr("https://www.google.com/maps/d/viewer?mid=1j-mQQ_g0HqMh7Xjvul9MWKUUzDI&hl=es&ll=-16.409078690356864%2C-71.51622014410395&z=14"));
    //connect(ui->splitter_vertical, SIGNAL(splitterMoved(int,int)), this, SLOT(on_splitter_moved(int, int)));
    //connect(ui->splitter_horizontal, SIGNAL(splitterMoved(int,int)), this, SLOT(on_splitter_moved(int, int)));    

    m_pSocket   = new QTcpSocket();
    //m_pSocket->setSocketOption(64, 1);

    connect(m_pSocket, SIGNAL(bytesWritten(qint64)), this, SLOT(on_socket_bytesWritten(qint64)));

    m_ConnectStatus = false;

    //ui->tableWidget->clear();
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    DoubleSpinBoxDelegate* delegate = new DoubleSpinBoxDelegate;
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(0);
    ui->tableWidget->setItemDelegateForColumn(CANTIDAD, delegate);

    delegate = new DoubleSpinBoxDelegate;
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(3);
    ui->tableWidget->setItemDelegateForColumn(PRECIO, delegate);
    /*
    LineEditNumberDelegate* numberDelegate = new LineEditNumberDelegate;

    numberDelegate->setDecimals(1);
    ui->tableWidget->setItemDelegateForColumn(PRECIO, numberDelegate);*/

    afterShow = false;

    firstShow = false;

    QRegExp regExp_ruc("[0-9]{11,11}");
    ui->lineEdit_codigo->setValidator(new QRegExpValidator(regExp_ruc));
    QRegExp regExp_serie("[BF0-9]{4,4}");
    ui->lineEdit_serie->setValidator(new QRegExpValidator(regExp_serie));
    QRegExp regExp_numero("[BF0-9]{8,8}");
    ui->lineEdit_numero->setValidator(new QRegExpValidator(regExp_numero));
    QRegExp regExp_placa("[a-z|A-Z|\\-|0-9]{3,3}[\\-]{1,1}[0-9]{3,3}");
    ui->lineEdit_placa->setValidator(new QRegExpValidator(regExp_placa));    

    ui->lineEdit_codigo->setFocus();    

    this->installEventFilter(this);
    ui->comboBox_plato->installEventFilter(this);
}

Comprobante::~Comprobante()
{
    qDebug()<<"delete comprobante";
    delete ui;
    if(m_pSocket){
        m_pSocket->disconnectFromHost();
    }
    //delete view_mapa;
    delete m_pSocket;
}

void Comprobante::when_detalleModified()
{
    double total = 0.0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++) {
        double precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
        total += precio;
    }
    ui->doubleSpinBox_total->setValue(total);

}

void Comprobante::delayedPopup()
{
    int val_x = ui->spinBox_familia_filas->value();
    int val_y = ui->spinBox_familia_columnas->value();
    for(int i = 0; i < val_x; i++) {
        for(int j = 0; j < val_y; j++) {
            QToolButton* tb = (QToolButton*)ui->gridLayout_familias->itemAtPosition(i, j)->widget();

        }
    }
    val_x = ui->spinBox_plato_filas->value();
    val_y = ui->spinBox_plato_columnas->value();
    for(int i = 0; i < val_x; i++) {
        for(int j = 0; j < val_y; j++) {
            QToolButton* tb = (QToolButton*)ui->gridLayout_platos->itemAtPosition(i, j)->widget();
            //tb->setPopupMode(QPushButton::DelayedPopup);
        }
    }
    repaint();
}
void Comprobante::menuButtonPopup()
{
    int val_x = ui->spinBox_familia_filas->value();
    int val_y = ui->spinBox_familia_columnas->value();
    for(int i = 0; i < val_x; i++) {
        for(int j = 0; j < val_y; j++) {
            QToolButton* tb = (QToolButton*)ui->gridLayout_familias->itemAtPosition(i, j)->widget();
            //tb->setPopupMode(QPushButton::MenuButtonPopup);
        }
    }
    val_x = ui->spinBox_plato_filas->value();
    val_y = ui->spinBox_plato_columnas->value();
    for(int i = 0; i < val_x; i++) {
        for(int j = 0; j < val_y; j++) {
            QToolButton* tb = (QToolButton*)ui->gridLayout_platos->itemAtPosition(i, j)->widget();
            //tb->setPopupMode(QPushButton::MenuButtonPopup);
        }
    }
    repaint();
}

void Comprobante::clean_familias()
{
    for(int i = 0; i < 99; i++){
        for(int j = 0; j < 99; j++){
            SYSTEM->remove(ui->gridLayout_familias, i, j, true);
        }
    }
}
void Comprobante::clean_platos()
{
    for(int i = 0; i < 99; i++){
        for(int j = 0; j < 99; j++){
            SYSTEM->remove(ui->gridLayout_platos, i, j, true);
        }
    }
}
void Comprobante::clean_void_familias()
{
    for(int i = 0; i < ui->spinBox_familia_filas->value(); i++){
        for(int j = 0; j < ui->spinBox_familia_columnas->value(); j++){

            QToolButton* pb = (QToolButton*)ui->gridLayout_familias->itemAtPosition(i, j)->widget();
            if(pb && pb->text().compare("____") == 0) {
                delete pb;
            }
        }
    }
}
void Comprobante::clean_void_platos()
{
    for(int i = 0; i < ui->spinBox_plato_filas->value(); i++){
        for(int j = 0; j < ui->spinBox_plato_columnas->value(); j++){
            QToolButton* pb = (QToolButton*)ui->gridLayout_platos->itemAtPosition(i, j)->widget();
            if(pb && pb->text().compare("____") == 0) {
                delete pb;
            }
        }
    }
}

void Comprobante::select_familias()
{
    QSqlQuery query;
    QString str_query = "";
    str_query += "SELECT nombre, x, y";
    str_query += ", font , color, background_color";
    str_query += ", imagen_dir";
    str_query += " FROM familia";
    str_query += " WHERE operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"'";
    str_query += QString() + " AND estado_item_nombre = '"+ACTIVO+"'";

    qDebug()<<str_query;
    if(query.exec(str_query)){
        QString familita = ui->comboBox_familia->currentText();
        ui->comboBox_familia->clear();

        while(query.next()){
            QString nombre = query.value(0).toString();
            int x = query.value(1).toInt() - 1;
            int y = query.value(2).toInt() - 1;
            QString str_font = query.value(3).toString();
            QFont font;
            font.fromString(str_font);
            QString color = query.value(4).toString();
            QString background_color = query.value(5).toString();
            QString imagen_dir = query.value(6).toString();

            int val_x = ui->spinBox_familia_filas->value();
            int val_y = ui->spinBox_familia_columnas->value();

            if (x < val_x && x >= 0 && y < val_y && y >= 0){
                ui->comboBox_familia->addItem(nombre);

                SYSTEM->set_toolButton_css(ui->gridLayout_familias, nombre
                                           , x, y, font
                                           , color, background_color);

                QToolButton* tb = (QToolButton*)ui->gridLayout_familias->itemAtPosition(x, y)->widget();
                tb->setIcon(QIcon(imagen_dir));
                tb->setIconSize(QSize(48, 48));
                tb->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
                tb->setMinimumHeight(100);
                tb->setMaximumHeight(100);
            }


            //delete tb->menu()->actions()[3];
        }

        ui->comboBox_familia->setCurrentText(familita);
    }
}
void Comprobante::select_platos(QString familia)
{
    QSqlQuery query;
    QString str_query = "";
    str_query += "SELECT producto.nombre, producto.x, producto.y";
    str_query += ", producto.font, producto.color, producto.background_color";
    str_query += ", producto.descripcion";
    str_query += " FROM producto";
    str_query += " JOIN (SELECT id, nombre FROM familia WHERE operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"') AS fam ON fam.id = producto.familia_id";
    str_query += " WHERE fam.nombre = '"+familia+"'";
    str_query += QString() + " AND producto.estado_item_nombre = '" + ACTIVO + "'";

    qDebug()<<str_query;
    if(query.exec(str_query)){
        disconnect(ui->comboBox_plato, SIGNAL(editTextChanged(QString))
                   , this, SLOT(on_comboBox_plato_editTextChanged(QString)));
        ui->comboBox_plato->clear();
        connect(ui->comboBox_plato, SIGNAL(editTextChanged(QString))
                   , this, SLOT(on_comboBox_plato_editTextChanged(QString)));

        while(query.next()){
            QString nombre = query.value(0).toString();
            int x = query.value(1).toInt() - 1;
            int y = query.value(2).toInt() - 1;
            QString str_font = query.value(3).toString();
            QFont font;
            font.fromString(str_font);
            QString color = query.value(4).toString();
            QString background_color = query.value(5).toString();
            QString precio = "0.0";
            QString descripcion = query.value(6).toString();

            /*
            for(int i = 0; i < ui->tableWidget->rowCount(); i++){
                if(nombre.compare(ui->tableWidget->item(i, NOMBRE)->text()) == 0){
                    platos_existentes.push_back(nombre);
                    double cant = ui->tableWidget->item(i, CANTIDAD)->text().toDouble();
                    double value_precio = precio.toDouble() * cant;
                    ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(value_precio, ' ', 1));
                    ui->tableWidget->item(i, DESCRIPCION_PLATO)->setText(descripcion);
                    break;
                }
            }*/

            int val_x = ui->spinBox_plato_filas->value();
            int val_y = ui->spinBox_plato_columnas->value();

            if(x < val_x && x >= 0 && y < val_y && y >= 0) {
                disconnect(ui->comboBox_plato, SIGNAL(editTextChanged(QString))
                           , this, SLOT(on_comboBox_plato_editTextChanged(QString)));
                ui->comboBox_plato->addItem(nombre);
                connect(ui->comboBox_plato, SIGNAL(editTextChanged(QString))
                           , this, SLOT(on_comboBox_plato_editTextChanged(QString)));

                SYSTEM->set_toolButton_css(ui->gridLayout_platos, nombre
                                           , x, y, font
                                           , color, background_color);

                QToolButton* tb = (QToolButton*)ui->gridLayout_platos->itemAtPosition(x, y)->widget();
            }
        }

        /*
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            bool borrar = true;
            for(int j = 0; j < platos_existentes.size(); j++){
                if(platos_existentes[j].compare(ui->tableWidget->item(i, 0)->text()) == 0){
                    borrar = false;
                }
            }
            if(borrar){
                ui->tableWidget->removeRow(i);
                i--;
            }
        }*/

        if(ui->comboBox_plato->count() > 0){
            //ui->comboBox_plato->setCurrentText(platito);
            //if(ui->comboBox_plato->currentText().compare("") == 0){
                //ui->comboBox_plato->setCurrentIndex(0);
            //}
        }else{
            ui->comboBox_plato->clear();
            ui->comboBox_plato->clearEditText();
        }
    }
}
void Comprobante::insert_venta()
{

    {
        if(ui->comboBox_operacion->currentText().compare("Venta") == 0) {
            bool flag = false;
            for(int i=0; i<ui->tableWidget->rowCount(); i++){
                QString descripcion = ui->tableWidget->item(i, NOMBRE)->text();
                descripcion = descripcion.simplified();
                descripcion = descripcion.replace("\"","");
                descripcion = descripcion.replace("'","");
                int count = 0;
                for(int ii=0; ii<descripcion.length(); ii++){
                    if(descripcion[ii].isDigit() || descripcion[ii].isLetter()){
                        count++;
                    }
                }
                if(count < 3){
                    flag = true;
                    QMessageBox::warning(0, "Advertencia", "Se recomienda quitar el producto nro '"+descripcion+"'", "Aceptar");
                    break;
                }
            }
            if(flag)
                return;
        }
    }
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
    if(ui->comboBox_operacion->currentText().compare("Compra") == 0) {
        double total = 0.0;
        for(int i=0; i<ui->tableWidget->rowCount(); i++){
            double punit = 0.0;
            double precio = 0.0;

            ui->tableWidget->item(i, P_UNIT)->setText(QString().setNum(punit, ' ', 2));
            ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(precio, ' ', 2));
        }
        double subtotal = total / (1.0 + 0.18);
        double igv = total / (1.0 + 0.18)*0.18;
        ui->doubleSpinBox_subtotal->setValue(subtotal);
        ui->doubleSpinBox_igv->setValue(igv);
        ui->doubleSpinBox_total->setValue(total);
    }
    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
    {
        QSqlQuery query;
        QString str_query;
        QString tipo_operacion, tipo_documento;
        if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
            tipo_operacion = VENTA;
        }
        if(ui->comboBox_operacion->currentText().compare("Compra") == 0){
            tipo_operacion = COMPRA;
        }
        if(ui->comboBox_operacion->currentText().compare("Egresos") == 0){
            tipo_operacion = EGRESOS;
        }
        if(ui->comboBox_documento->currentText().compare("Cotizacion") == 0){
            tipo_documento = COTIZACION;
        }
        if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
            tipo_documento = TICKET;
        }
        if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
            tipo_documento = BOLETA;
        }
        if(ui->comboBox_documento->currentText().compare("Factura") == 0){
            tipo_documento = FACTURA;
        }
        str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
        str_query += QString()+" WHERE operacion_item_nombre = '"+tipo_operacion+"' AND tipo_item_nombre = '"+tipo_documento+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){
                int numero = query.value(1).toInt();
                int num = ui->lineEdit_numero->text().toInt();
                if(num < numero){
                    QMessageBox::warning(this, "Advertencia", "Este número ya fue usado. Cambiaremos al primero disponible.", "Aceptar");
                }
                if(num > numero){
                    QMessageBox::warning(this, "Advertencia", "Ese número no puede usarse. Cambiaremos al primero disponible.", "Aceptar");
                }
                ui->lineEdit_numero->setText(QString().setNum(numero));
            }else{
                int num = ui->lineEdit_numero->text().toInt();
                if(num > 1)
                    return;
            }
        }
    }
    if(SYSTEM->tipo_persona.compare(Persona::master) == 0){
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->setModalidad(AdminPass::CONFIRM_MY_PASS);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            return;
        }
        delete ap;
    }

    if(ui->tableWidget->rowCount() == 0){
        QMessageBox::warning(this, "Advertencia", "No hay detalle en la venta.", "Aceptar");
        return;
    }
    QString opc_operacion
            , opc_documento;
    if(ui->comboBox_operacion->currentText().compare("Compra") == 0)
        opc_operacion = COMPRA;
    if(ui->comboBox_operacion->currentText().compare("Venta") == 0)
        opc_operacion = VENTA;
    if(ui->comboBox_operacion->currentText().compare("Egresos") == 0)
        opc_operacion = EGRESOS;

    if(ui->comboBox_documento->currentText().compare("Boleta") == 0)
        opc_documento = BOLETA;
    if(ui->comboBox_documento->currentText().compare("Factura") == 0)
        opc_documento = FACTURA;
    if(ui->comboBox_documento->currentText().compare("Cotizacion") == 0)
        opc_documento = COTIZACION;
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0)
        opc_documento = TICKET;

    QString documento;

    QString nombre_persona = ui->lineEdit_nombre->text();
    nombre_persona = nombre_persona.simplified();
    nombre_persona = nombre_persona.replace("\"","");
    nombre_persona = nombre_persona.replace("'","");    

    ui->lineEdit_nombre->setText(nombre_persona);

    if(opc_operacion.compare(COMPRA) == 0){
        if(opc_documento.compare(BOLETA) == 0){
            documento = BOLETA;
        }
        if(opc_documento.compare(FACTURA) == 0){
            documento = FACTURA;
        }
    }
    if(opc_operacion.compare(VENTA) == 0){
        if(opc_documento.compare(BOLETA) == 0){
            documento = BOLETA;

            if(ui->doubleSpinBox_total->value() == 0.0){
                QMessageBox::warning(this, "Advertencia", "El monto total no puede ser cero.", "Aceptar");
                return;
            }
            if(ui->doubleSpinBox_total->value() >= 700.0){
                if(ui->lineEdit_codigo->text().length() != 8){
                    QMessageBox::warning(this, "Advertencia", "Ingrese DNI con 8 dígitos", "Aceptar");
                    return;
                }
            }
            if(ui->lineEdit_codigo->text().length() != 8 && ui->lineEdit_codigo->text().length() != 0){
                QMessageBox::warning(this, "Advertencia", "No es un DNI válido con 8 dígitos.\nAl menos deje el campo en blanco.", "Aceptar");
                return;
            }

            if(ui->lineEdit_codigo->text().length() == 8){
                if(ui->lineEdit_nombre->text().compare("") == 0) {
                    QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
                    return;
                }
                int count = 0;
                for(int i=0; i<nombre_persona.length(); i++){
                    if(nombre_persona[i].isDigit() || nombre_persona[i].isLetter()){
                        count++;
                    }
                }
                if(count < 3){
                    QMessageBox::warning(0, "Advertencia", "El nombre debe contener 3 letras o números como mínimo", "Aceptar");
                    return;
                }

                QString str_query;
                str_query += "SELECT * FROM persona WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
                QSqlQuery query;
                if(query.exec(str_query)){
                    if(!query.next()){
                        str_query  = "INSERT INTO persona(cod, nombre, direccion, estado_item_nombre, tipo_item_nombre)";
                        str_query += "VALUES('"+ui->lineEdit_codigo->text()+"'";
                        str_query += ", '"+ui->lineEdit_nombre->text()+"'";
                        str_query += ", '"+ui->lineEdit_direccion->text()+"'";
                        str_query += ", 'Activo'";
                        str_query += ", '"+Persona::cliente_dni+"')";
                        if(!query.exec(str_query)){
                            QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                            return;
                        }
                    }else{
                        str_query  = "UPDATE persona";
                        str_query += " SET nombre = '"+ui->lineEdit_nombre->text()+"'";
                        str_query += ", direccion = '"+ui->lineEdit_direccion->text()+"'";
                        str_query += ", estado_item_nombre = 'Activo'";
                        str_query += ", tipo_item_nombre = '"+Persona::cliente_dni+"'";
                        str_query += " WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
                    }
                }
            }else{
                ui->lineEdit_nombre->setText("CLIENTES VARIOS");
            }
            QMessageBox msgBox(this);
            msgBox.setIcon(QMessageBox::Warning);
            QFont font;
            font.setFamily("MS Shell Dlg 2");
            font.setBold(false);
            font.setPointSize(11);
            msgBox.setFont(font);
            QPushButton* bt_guardar = new QPushButton("Boleta(Enter)");
            QPushButton* bt_cancelar = new QPushButton("Cancelar(Esc)");
            bt_guardar->setFont(font);
            bt_cancelar->setFont(font);
            msgBox.addButton(bt_guardar, QMessageBox::NoRole);
            msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
            msgBox.setDefaultButton(bt_guardar);
            msgBox.setEscapeButton(bt_cancelar);
            msgBox.setWindowTitle("Advertencia");
            msgBox.setText("¿Cual opción eligirá usted?");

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
        }
        if(opc_documento.compare(FACTURA) == 0){
            documento = FACTURA;

            if(ui->doubleSpinBox_total->value() == 0.0){
                QMessageBox::warning(this, "Advertencia", "El monto total no puede ser cero.", "Aceptar");
                return;
            }

            if(ui->lineEdit_codigo->text().length() != 11){
                QMessageBox::warning(this, "Advertencia", "No es un RUC válido con 11 dígitos.\nEste campo no puede ir vacío.", "Aceptar");
                return;
            }
            if(ui->lineEdit_nombre->text().compare("") == 0) {
                QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
                return;
            }
            int count = 0;
            for(int i=0; i<nombre_persona.length(); i++){
                if(nombre_persona[i].isDigit() || nombre_persona[i].isLetter()){
                    count++;
                }
            }
            if(count < 3){
                QMessageBox::warning(0, "Advertencia", "El nombre debe contener 3 letras o números como mínimo", "Aceptar");
                return;
            }
            QString str_query;
            str_query += "SELECT * FROM persona WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
            QSqlQuery query;
            if(query.exec(str_query)){
                if(!query.next()){
                    str_query  = "INSERT INTO persona(cod, nombre, direccion, estado_item_nombre, tipo_item_nombre)";
                    str_query += "VALUES('"+ui->lineEdit_codigo->text()+"'";
                    str_query += ", '"+ui->lineEdit_nombre->text()+"'";
                    str_query += ", '"+ui->lineEdit_direccion->text()+"'";
                    str_query += ", 'Activo'";
                    str_query += ", '"+Persona::cliente_ruc+"')";
                    if(!query.exec(str_query)){
                        QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                        return;
                    }
                }else{
                    str_query  = "UPDATE persona";
                    str_query += " SET nombre = '"+ui->lineEdit_nombre->text()+"'";
                    str_query += ", direccion = '"+ui->lineEdit_direccion->text()+"'";
                    str_query += ", estado_item_nombre = 'Activo'";
                    str_query += ", tipo_item_nombre = '"+Persona::cliente_ruc+"'";
                    str_query += " WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
                }
            }
            QMessageBox msgBox(this);
            msgBox.setIcon(QMessageBox::Warning);
            //msgBox.setParent();
            //msgBox.setStandardButtons(QMessageBox::Ok);
            QFont font;
            font.setFamily("MS Shell Dlg 2");
            font.setBold(false);
            font.setPointSize(11);
            msgBox.setFont(font);
            QPushButton* bt_guardar = new QPushButton("Factura(Enter)");
            QPushButton* bt_cancelar = new QPushButton("Cancelar(Esc)");

            bt_guardar->setFont(font);
            bt_cancelar->setFont(font);

            msgBox.addButton(bt_guardar, QMessageBox::NoRole);
            msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
            msgBox.setDefaultButton(bt_guardar);
            msgBox.setEscapeButton(bt_cancelar);

            msgBox.setWindowTitle("Advertencia");
            msgBox.setText("¿Cual opción eligirá usted?");

            int ret = msgBox.exec();
            qDebug()<<"ret: "<<ret;
            switch(ret){
            case 0:{
                //qDebug()<<"guardar";
                //documento = TICKET;
            }break;
            case 1:{
                qDebug()<<"cancel";
                return;
            }break;
            }
        }
        if(opc_documento.compare(TICKET) == 0){
            documento = TICKET;
            if(ui->lineEdit_nombre->text().compare("") == 0) {
                QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
                return;
            }

            if(ui->lineEdit_codigo->text().length() == 8 || ui->lineEdit_codigo->text().length() == 11){

                QString str_query;
                str_query += "SELECT * FROM persona WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
                QSqlQuery query;
                if(query.exec(str_query)){
                    if(!query.next()){
                        str_query  = "INSERT INTO persona(cod, nombre, direccion, estado_item_nombre, telefono, tipo_item_nombre)";
                        str_query += "VALUES('"+ui->lineEdit_codigo->text()+"'";
                        str_query += ", '"+ui->lineEdit_nombre->text()+"'";
                        str_query += ", '"+ui->lineEdit_direccion->text()+"'";
                        str_query += ", 'Activo'";
                        //str_query += ", '"+ui->lineEdit_correo->text()+"'";
                        str_query += ", '"+ui->lineEdit_contacto->text()+"'";
                        str_query += ", '"+Persona::cliente_dni+"')";
                        if(!query.exec(str_query)){
                            QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                            return;
                        }
                    }else{
                        str_query  = "UPDATE persona";
                        str_query += " SET nombre = '"+ui->lineEdit_nombre->text()+"'";
                        str_query += ", direccion = '"+ui->lineEdit_direccion->text()+"'";
                        str_query += ", estado_item_nombre = 'Activo'";
                        //str_query += ", email = '"+ui->lineEdit_correo->text()+"'";
                        str_query += ", telefono = '"+ui->lineEdit_contacto->text()+"'";
                        str_query += ", tipo_item_nombre = '"+Persona::cliente_dni+"'";
                        str_query += " WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
                        qDebug()<<str_query;
                        if(!query.exec(str_query)){
                            QMessageBox::warning(this, "Advertencia", "No se puede actualizar el cliente.", "Aceptar");
                            return;
                        }
                    }
                }
            }else{

            }
            QMessageBox msgBox(this);
            msgBox.setIcon(QMessageBox::Warning);
            //msgBox.setParent();
            //msgBox.setStandardButtons(QMessageBox::Ok);
            QFont font;
            font.setFamily("MS Shell Dlg 2");
            font.setBold(false);
            font.setPointSize(11);
            msgBox.setFont(font);
            QPushButton* bt_guardar = new QPushButton("Cotizacion(Enter)");
            QPushButton* bt_cancelar = new QPushButton("Vista Previa(Esc)");

            bt_guardar->setFont(font);
            bt_cancelar->setFont(font);

            msgBox.addButton(bt_guardar, QMessageBox::NoRole);
            msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
            msgBox.setDefaultButton(bt_guardar);
            msgBox.setEscapeButton(bt_cancelar);

            msgBox.setWindowTitle("Advertencia");
            msgBox.setText("¿Cual opción eligirá usted?");

            int ret = msgBox.exec();
            qDebug()<<"ret: "<<ret;
            switch(ret){
            case 0:{
                //qDebug()<<"guardar";
                //documento = TICKET;
            }break;
            case 1:{
                print_pdf();
                qDebug()<<"cancel";
                return;
            }break;
            }
        }
        if(opc_documento.compare(COTIZACION) == 0){
            documento = COTIZACION;
            if(ui->lineEdit_nombre->text().compare("") == 0) {
                QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
                return;
            }

            if(ui->lineEdit_codigo->text().length() == 8 || ui->lineEdit_codigo->text().length() == 11){

                QString str_query;
                str_query += "SELECT * FROM persona WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
                QSqlQuery query;
                if(query.exec(str_query)){
                    if(!query.next()){
                        str_query  = "INSERT INTO persona(cod, nombre, direccion, estado_item_nombre, telefono, tipo_item_nombre)";
                        str_query += "VALUES('"+ui->lineEdit_codigo->text()+"'";
                        str_query += ", '"+ui->lineEdit_nombre->text()+"'";
                        str_query += ", '"+ui->lineEdit_direccion->text()+"'";
                        str_query += ", 'Activo'";
                        //str_query += ", '"+ui->lineEdit_correo->text()+"'";
                        str_query += ", '"+ui->lineEdit_contacto->text()+"'";
                        str_query += ", '"+Persona::cliente_dni+"')";
                        if(!query.exec(str_query)){
                            QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                            return;
                        }
                    }else{
                        str_query  = "UPDATE persona";
                        str_query += " SET nombre = '"+ui->lineEdit_nombre->text()+"'";
                        str_query += ", direccion = '"+ui->lineEdit_direccion->text()+"'";
                        str_query += ", estado_item_nombre = 'Activo'";
                        //str_query += ", email = '"+ui->lineEdit_correo->text()+"'";
                        str_query += ", telefono = '"+ui->lineEdit_contacto->text()+"'";
                        str_query += ", tipo_item_nombre = '"+Persona::cliente_dni+"'";
                        str_query += " WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
                        qDebug()<<str_query;
                        if(!query.exec(str_query)){
                            QMessageBox::warning(this, "Advertencia", "No se puede actualizar el cliente.", "Aceptar");
                            return;
                        }
                    }
                }
            }else{

            }
            QMessageBox msgBox(this);
            msgBox.setIcon(QMessageBox::Warning);
            //msgBox.setParent();
            //msgBox.setStandardButtons(QMessageBox::Ok);
            QFont font;
            font.setFamily("MS Shell Dlg 2");
            font.setBold(false);
            font.setPointSize(11);
            msgBox.setFont(font);
            QPushButton* bt_guardar = new QPushButton("Cotizacion(Enter)");
            QPushButton* bt_cancelar = new QPushButton("Vista Previa(Esc)");

            bt_guardar->setFont(font);
            bt_cancelar->setFont(font);

            msgBox.addButton(bt_guardar, QMessageBox::NoRole);
            msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
            msgBox.setDefaultButton(bt_guardar);
            msgBox.setEscapeButton(bt_cancelar);

            msgBox.setWindowTitle("Advertencia");
            msgBox.setText("¿Cual opción eligirá usted?");

            int ret = msgBox.exec();
            qDebug()<<"ret: "<<ret;
            switch(ret){
            case 0:{
                //qDebug()<<"guardar";
                //documento = TICKET;
            }break;
            case 1:{
                print_pdf();
                qDebug()<<"cancel";
                return;
            }break;
            }
        }
    }



    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);
    //msgBox.setParent();
    //msgBox.setStandardButtons(QMessageBox::Ok);
    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);
    //msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Yes
    //                          | QMessageBox::Cancel);
    //msgBox.setButtonText(QMessageBox::Ok, "Servirse");
    //msgBox.setButtonText(QMessageBox::Yes, "LLevar");
    //msgBox.setButtonText(QMessageBox::Cancel, "Cancelar");
    //QPushButton* bt_boleta = new QPushButton("Boleta");
    //QPushButton* bt_factura = new QPushButton("Factura");
    QPushButton* bt_guardar = new QPushButton("Guardar(Enter)");
    QPushButton* bt_cancelar = new QPushButton("Cancelar(Esc)");
    //bt_cancelar->hide();

    //bt_boleta->setFont(font);
    //bt_factura->setFont(font);
    bt_guardar->setFont(font);
    bt_cancelar->setFont(font);
    //msgBox.addButton(bt_boleta, QMessageBox::AcceptRole);
    //msgBox.addButton(bt_factura, QMessageBox::YesRole);
    msgBox.addButton(bt_guardar, QMessageBox::NoRole);
    msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
    msgBox.setDefaultButton(bt_guardar);
    msgBox.setEscapeButton(bt_cancelar);

    msgBox.setWindowTitle("Advertencia");
    msgBox.setText("¿Cual opción eligirá usted?");

    int ret = msgBox.exec();
    qDebug()<<"ret: "<<ret;
    switch(ret){
    case 0:{
    }break;
    case 1:{
        return;
    }break;
    }
    QString str_query = "";
    QSqlQuery query;

    qDebug()<<"?";
    QString nombre = ui->lineEdit_nombre->text();

    nombre = nombre.replace("\"", "");
    nombre = nombre.replace("'", "");

    QString lock = "LOCK TABLES comprobante write, comprobante_has_producto write"
                ", comprobante_has_persona write, comprobante_data write"
                   "";
    if(!query.exec(lock)){
        QMessageBox::critical(this, "Critico", "Error", "Aceptar");
        return;
    }
    str_query = "INSERT INTO comprobante(serie, numero, fecha_emision";
    str_query += ", anulado, pago_item_nombre, estado_item_nombre, estado_sunat, estado_nube";
    str_query += ", operacion_item_nombre, tipo_item_nombre, nombre, direccion, delivery";
    str_query += ", delivery_estado_item_nombre, pago, vuelto, moneda, contacto, placa)";
    str_query += "VALUES(";
    str_query += QString() + "'" + ui->lineEdit_serie->text() + "'";
    str_query += QString() + ", '" + ui->lineEdit_numero->text() + "'";

    if(SYSTEM->tipo_persona.compare(Persona::administrador) == 0){

    }else{
        ui->dateTimeEdit_fecha_emision->setDateTime(QDateTime::currentDateTime());
    }
    str_query += ", '" + ui->dateTimeEdit_fecha_emision->dateTime().toString("yyyy-MM-dd hh:mm:ss") + "'";
    //str_query += ", '2018-07-23'";
    str_query += QString() + ", '" + "1" + "'";
    str_query += QString() + ", '" + pago + "'";
    str_query += QString() + ", '" + "Activo" + "'";
    if(opc_operacion.compare(VENTA) == 0 && (opc_documento.compare(BOLETA) == 0 || opc_documento.compare(FACTURA) == 0)){
        str_query += QString() + ", '" + "Activo" + "'";
    }else{
        str_query += QString() + ", '" + "Activo" + "'";
    }
    str_query += QString() + ", '" + "Pendiente" + "'";
    str_query += QString() + ", '" + ui->comboBox_operacion->currentText() + "'";
    str_query += QString() + ", '" + documento + "'";
    str_query += ", '" + nombre + "'";
    str_query += ", '" + ui->lineEdit_direccion->text() + "'";
    str_query += ", '" + QString().setNum(0.0, ' ', 2) + "'";
    //if(ui->doubleSpinBox_delivery->value() != 0.0){
        //str_query += ", 'Activo'";
    //}else{
        str_query += ", 'Inactivo'";
    //}
    str_query += ", '0.0'";
    str_query += ", '0.0'";
    str_query += ", '" + QString().setNum(ui->comboBox_modalidad->currentIndex()) + "'";
    str_query += ", '" + ui->lineEdit_contacto->text()+ "'";
    str_query += ", '" + ui->lineEdit_placa->text()+ "'";
    str_query += ")";

    str_query += "&&END_QUERY&&";


    if(ui->lineEdit_codigo->text().compare("") != 0){        
        str_query += "INSERT INTO comprobante_has_persona(persona_cod, comprobante_id)";
        str_query += "VALUES(";
        str_query += "'" + ui->lineEdit_codigo->text() + "'";
        str_query += ", (SELECT MAX(t.id) FROM comprobante AS t)";
        str_query += ")";
        str_query += "&&END_QUERY&&";
    }else{
        str_query += "INSERT INTO comprobante_has_persona(persona_cod, comprobante_id)";
        str_query += "VALUES(";
        str_query += "'00000002'";
        str_query += ", (SELECT MAX(t.id) FROM comprobante AS t)";
        str_query += ")";
        str_query += "&&END_QUERY&&";
    }

    if(ui->lineEdit_codigo->text().length() == 11){

    }
    if(ui->lineEdit_codigo->text().length() == 8){

    }
    if(ui->lineEdit_codigo->text().length() != 11 && ui->lineEdit_codigo->text().length() != 8){

    }
    bool isZero = false;
    if(ui->tableWidget->rowCount() > 0){
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            str_query += "INSERT INTO comprobante_has_producto(comprobante_id, producto_id, descripcion";
            str_query += ", cantidad, precio, serie)";
            str_query += "VALUES(";
            str_query += "(SELECT MAX(t.id) FROM comprobante AS t)";
            str_query += ", '" + ui->tableWidget->item(i, ID)->text() + "'";
            QString nombre = SYSTEM->replace_quotes(ui->tableWidget->item(i, NOMBRE)->text());
            str_query += ", '" + nombre + "'";
            str_query += ", '" + ui->tableWidget->item(i, CANTIDAD)->text() + "'";
            QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
            str_precio.replace(",", "");

            str_precio.replace(",", "");
            if(str_precio.toDouble() == 0.0)
                isZero = true;

            str_query += ", '" + str_precio+ "'";
            str_query += ", '" + ui->tableWidget->item(i, SERIE)->text() + "'";
            //str_query += ", '" + ui->tableWidget->item(i, NUMERO)->text() + "'";
            str_query += ")";
            str_query += "&&END_QUERY&&";
        }
    }else{
        QMessageBox::warning(this, "Advertencia", "Ingrese productos", "Aceptar");
        return;
    }
    if(isZero){
        QMessageBox::warning(this, "Advertencia", "No puede ser cero el valor de un item.", "Aceptar");
        str_query = "?";
    }

    if(ui->comboBox_operacion->currentText().compare(VENTA) == 0){
        if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0 || ui->comboBox_documento->currentText().compare(COTIZACION) == 0){

        }else{
            double total = 0.0;
            QVector<QString> v_cantidad, v_precio, v_nombre, v_id;
            qDebug()<<"que pasa";
            for(int i=0; i<ui->tableWidget->rowCount(); i++){
                QString cantidad = QString().setNum(ui->tableWidget->item(i, CANTIDAD)->text().toDouble(), ' ', 0);
                cantidad.replace(",","");
                QString precio = ui->tableWidget->item(i, PRECIO)->text();
                precio.replace(",","");
                QString nombre = ui->tableWidget->item(i, NOMBRE)->text();
                QString id = ui->tableWidget->item(i, ID)->text();
                QString serie = ui->tableWidget->item(i, SERIE)->text();
                v_cantidad.push_back(cantidad);
                v_precio.push_back(precio);
                //v_nombre.push_back(nombre);
                v_id.push_back(id);
                if(serie.length() > 0)
                    v_nombre.push_back(nombre+ " "+serie);
                else
                    v_nombre.push_back(nombre);
                total += precio.toDouble();
            }
            qDebug()<<"uhmm";
            SoapSunatCall obj;
            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
            obj.set_str_keyfile((char *)"mykey.pem");

            obj.set_str_password((char *)"borgidemierda");
            
            obj.set_str_cafile((char *)"myca.pem");
            obj.set_str_certfile((char *)"mycert.pem");
            obj.set_str_sec_username((char *)"20600590121SITICKEI");
            obj.set_str_sec_password((char *)"ogaterosO5");
            
            QString str_ruc = "20600590121";

            QString str_serie = ui->lineEdit_serie->text();
            QString str_numero = ui->lineEdit_numero->text();

            QString codigo_comprobante = "";
            if(ui->comboBox_documento->currentText().compare(BOLETA) == 0)
                codigo_comprobante = "03";
            if(ui->comboBox_documento->currentText().compare(FACTURA) == 0)
                codigo_comprobante = "01";
            std::string fileName_zip = QString(str_ruc+"-"+codigo_comprobante+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
            std::string fileName_xml = QString(str_ruc+"-"+codigo_comprobante+"-"+str_serie+"-"+str_numero+".XML").toStdString();

            QFile file;
            file.setFileName(fileName_xml.c_str());
            file.remove();
            file.setFileName(fileName_zip.c_str());
            file.remove();

            if(ui->comboBox_documento->currentText().compare(BOLETA) == 0){
                if(!SYSTEM->create_boleta("", ui->lineEdit_serie->text(), ui->lineEdit_numero->text()
                                          , total, ui->dateTimeEdit_fecha_emision->dateTime(), ui->lineEdit_codigo->text()
                                          , ui->lineEdit_nombre->text(), ui->lineEdit_direccion->text()
                                          , v_cantidad, v_precio
                                          , v_nombre, v_id, ui->comboBox_modalidad->currentIndex(), ui->lineEdit_placa->text())){
                    return;
                }else{
                    obj.set_str_id_signature((char *)"SignatureKG");
                }
            }
            // ////////////////////////////////////////////////////////////////////////////////////
            if(ui->comboBox_documento->currentText().compare(FACTURA) == 0){
                if(!SYSTEM->create_factura("", ui->lineEdit_serie->text(), ui->lineEdit_numero->text()
                                          , total, ui->dateTimeEdit_fecha_emision->dateTime(), ui->lineEdit_codigo->text()
                                          , ui->lineEdit_nombre->text(), ui->lineEdit_direccion->text()
                                          , v_cantidad, v_precio
                                          , v_nombre, v_id, ui->comboBox_modalidad->currentIndex(), ui->lineEdit_placa->text())){
                    return;
                }else{
                    obj.set_str_id_signature((char *)"SignatureSP");
                }

            }
            obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
            obj.set_str_zip_xml_out_filename((char *)"res.zip");
            obj.set_str_xml_file((char *)fileName_xml.c_str());
            qDebug()<<"1";
            if(obj.xmlDSig() < 0){
                QMessageBox::information(this, "Informacion", "No se puede firmar el documento","Aceptar");
                return;
            }else{
                qDebug() << "Se firmo el doc" << endl;
            }
            qDebug()<<"2";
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

                qDebug()<<command;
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

                file.close();
            }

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
                    this->digestValue = str_digestValue;
                }

                qDebug()<<"DigestValue: "<<str_digestValue;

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
                qDebug()<<str_signatureValue;
                //QString str_send_xml = dom.toString(-1);
                //qDebug()<<"str_send_xml: "<<str_send_xml.mid(0,200);

                file.setFileName(fileName_xml.c_str());
                if(!file.remove())return;
                file.setFileName(fileName_zip.c_str());
                if(!file.remove())return;

            }
            if(str_content.compare("") == 0)
                return;
            str_content = SYSTEM->replace_quotes(str_content);
            str_query += "INSERT INTO comprobante_data(comprobante_id, xmlContent, xmlResponse, digestValue, signatureValue)";
            str_query += "VALUES((SELECT MAX(t.id) FROM comprobante AS t), '"+str_content+"', '', '"+digestValue+"', '"+signatureValue+"')";
            str_query += "&&END_QUERY&&";
            str_query += "UPDATE comprobante SET estado_sunat='Pendiente' ORDER BY id DESC LIMIT 1";
            str_query += "&&END_QUERY&&";
        }
    }

    //str_query += "SELECT MAX(id) FROM comprobante";
    //str_query += "&&END_QUERY&&";

    SYSTEM->multiple_query(str_query);

    SYSTEM->start_transaction();
    qDebug()<<str_query;
    if(query.exec(str_query)){
        qDebug()<<"query ok";
        int int_commit = -1;

        if(ui->comboBox_operacion->currentText().compare(COMPRA) == 0){
            SYSTEM->commit();
            int_commit = 0;
            clear_form();
            int numero = ui->lineEdit_numero->text().toInt();
            ui->lineEdit_numero->setText(QString().setNum(numero+1));
        }
        if(ui->comboBox_operacion->currentText().compare(VENTA) == 0){
            if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
                SYSTEM->commit();
                int_commit = 0;
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    print_pdf();
                }else{
                    print_epson();
                }

                clear_form();
                int numero = ui->lineEdit_numero->text().toInt();
                ui->lineEdit_numero->setText(QString().setNum(numero+1));
            }
            if(ui->comboBox_documento->currentText().compare(BOLETA) == 0){
                SYSTEM->commit();
                int_commit = 0;
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    print_pdf();
                }else{
                    print_epson();
                }
                clear_form();
                int numero = ui->lineEdit_numero->text().toInt();
                ui->lineEdit_numero->setText(QString().setNum(numero+1));
            }
            // ////////////////////////////////////////////////////////////////////////////////////
            if(ui->comboBox_documento->currentText().compare(FACTURA) == 0){
                SYSTEM->commit();
                int_commit = 0;
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    print_pdf();
                }else{
                    print_epson();
                }
                clear_form();
                int numero = ui->lineEdit_numero->text().toInt();
                ui->lineEdit_numero->setText(QString().setNum(numero+1));
            }
            // ////////////////////////////////////////////////////////////////////////////////////
            if(ui->comboBox_documento->currentText().compare(COTIZACION) == 0){
                SYSTEM->commit();
                int_commit = 0;
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    print_pdf();
                }else{
                    print_epson();
                }
                clear_form();
                int numero = ui->lineEdit_numero->text().toInt();
                ui->lineEdit_numero->setText(QString().setNum(numero+1));
            }
        }
        if(int_commit == -1)
            SYSTEM->rollback();
    }else{
        SYSTEM->rollback();

    }
    lock = "UNLOCK TABLES";
    if(!query.exec(lock)){
        QMessageBox::critical(this, "Critico", "Error", "Aceptar");
        return;
    }
}

void Comprobante::on_familia_closing()
{
    Familia* w = (Familia*) sender();
    if(w->isEliminar()) {
        for(int i=0; i < ui->tableWidget->rowCount(); i++){
            qDebug() << "i: " << i << endl;
            for(int ii = 0; ii < ui->spinBox_plato_filas->value(); ii++){
                bool break_ii = false;
                qDebug() << "ii: " << ii << endl;
                for(int jj = 0; jj < ui->spinBox_plato_columnas->value(); jj++){
                    qDebug() << "jj: " << jj << endl;
                    if(ui->gridLayout_platos->itemAtPosition(ii, jj)->widget() != 0){
                        QToolButton* tb = (QToolButton*)ui->gridLayout_platos->itemAtPosition(ii, jj)->widget();
                        if(tb){
                            QString plato = ui->tableWidget->item(i, 0)->text();
                            if(plato.compare(tb->text()) == 0){
                                ui->tableWidget->selectRow(i);
                                ui->pushButton_quitar->click();
                                break_ii = true;
                                break;
                            }
                        }
                    }
                }
                if(break_ii) break;
            }
        }
    }

    qDebug()<<"familia_closing";
    ui->spinBox_familia_filas->setValue(ui->spinBox_familia_filas->value()+1);
    ui->spinBox_familia_filas->setValue(ui->spinBox_familia_filas->value()-1);
    select_familias();
}
void Comprobante::on_plato_closing()
{    
    Plato* w = (Plato*) sender();
    if(w->isEliminar()){
        for(int i=0; i < ui->tableWidget->rowCount(); i++){
            QString plato = ui->tableWidget->item(i, 0)->text();
            if(plato.compare(w->getPlato()) == 0){
                ui->tableWidget->selectRow(i);
                ui->pushButton_quitar->click();
                break;
            }
        }
    }

    qDebug()<<"plato_closing";
    ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()+1);
    ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()-1);
    select_platos(ui->comboBox_familia->currentText());
}

void Comprobante::on_cliente_closing()
{    
    PersonaBuscar* w = (PersonaBuscar*)sender();
    QString cod = w->get_cod();

    if(cod.compare("") == 0)
        return;

    QString tipo_persona = w->get_tipoPersona();
    QString nombre = w->get_nombre();
    QString direccion = w->get_direccion();

    this->tipo_persona = tipo_persona;
    ui->lineEdit_codigo->setText(cod);
    ui->lineEdit_nombre->setText(nombre);
    ui->lineEdit_direccion->setText(direccion);

    ui->lineEdit_direccion->setFocus();
}

void Comprobante::on_pushButton_edit_cliente_clicked()
{    
    if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
        PersonaBuscar* w = new PersonaBuscar(this);
        w->setWindowFlag(Qt::Dialog);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowModality(Qt::WindowModal);

        w->setOpcPersona(Persona::opc_clientes);

        connect(w, SIGNAL(closing()), this, SLOT(on_cliente_closing()));

        w->show();
    }
    if(ui->comboBox_operacion->currentText().compare("Compra") == 0){
        PersonaBuscar* w = new PersonaBuscar(this);
        w->setWindowFlag(Qt::Dialog);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowModality(Qt::WindowModal);

        w->setOpcPersona(Persona::opc_proveedores);

        connect(w, SIGNAL(closing()), this, SLOT(on_cliente_closing()));

        w->show();
    }
}

void Comprobante::on_comboBox_familia_activated(const QString &arg1)
{
    disconnect(ui->spinBox_plato_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_plato_filas_valueChanged()));
    ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()+1);
    connect(ui->spinBox_plato_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_plato_filas_valueChanged()));
    ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()-1);

    select_platos(arg1);
}

void Comprobante::on_comboBox_plato_activated(const QString &arg1)
{
    QString str_query = "";
    QSqlQuery query;/*
    str_query = "SELECT com_h_pla.precio/com_h_pla.cantidad, plato.descripcion FROM plato plato";
    str_query += " JOIN comprobante_has_plato com_h_pla ON plato.nombre = com_h_pla.plato_nombre";
    str_query += " JOIN comprobante com ON com.id = com_h_pla.comprobante_id";
    str_query += " WHERE plato.nombre = '"+arg1+"'";
    str_query += " AND com_h_pla.unidad_item_nombre = 'UND'";
    str_query += " ORDER BY com.fecha_emision DESC";
    str_query += " LIMIT 1";*/
    QString temp_arg1;

    QStringList list = arg1.split(" && ", QString::SkipEmptyParts);
    if(list.size()>1)
        temp_arg1 = list[1];
    str_query  = "SELECT producto.codigo, producto.precio, 0.0, producto.descripcion, producto.id, u.nombre, producto.nombre";
    str_query += " FROM producto";
    str_query += " LEFT JOIN unidad u ON u.id = producto.unidad_id";
    str_query += " WHERE producto.id='"+temp_arg1+"'";

    //str_query += " LEFT JOIN unidad u ON u.id = producto.unidad_id";
    //str_query += " LEFT JOIN comprobante_has_producto com_h_prod ON producto.id = com_h_prod.producto_id";
    //str_query += " LEFT JOIN comprobante com ON com.id = com_h_prod.comprobante_id";
    /*str_query += " WHERE producto.nombre = '"+arg1+"'";
    str_query += " AND producto.familia_id = (SELECT t.id FROM familia t WHERE t.nombre = '"+ui->comboBox_familia->currentText()+"'";
    str_query += " AND t.operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"')";
    str_query += " AND producto.operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"'";
    str_query += QString() + " AND producto.estado_item_nombre = '"+ACTIVO+"'";
    str_query += " GROUP BY com.id";
    str_query += " ORDER BY com.fecha_emision DESC, com.id DESC";
    str_query += " LIMIT 1";*/

    qDebug()<<str_query;
    if(query.exec(str_query)){
        QString codigo, precio_lista = "0.000", precio = "0.000", descripcion, id, unidad_nombre, producto_nombre;
        if(query.next()){
            codigo = query.value(0).toString();
            //precio_lista = QString().setNum(query.value(1).toDouble(), ' ', 3);
            //precio = QString().setNum(query.value(2).toDouble(), ' ', 3);
            descripcion = query.value(3).toString();
            id = query.value(4).toString();
            unidad_nombre = query.value(5).toString();
            producto_nombre = query.value(6).toString();

            if(precio.toDouble() == 0.0)
                precio = precio_lista;
        }else{
            /*
            str_query  = "SELECT plato.precio, plato.descripcion";
            str_query += " FROM plato";
            str_query += " WHERE plato.nombre = '"+arg1+"'";

            qDebug()<<str_query;
            if(query.exec(str_query)){
                if(query.next()){
                    precio = QString().setNum(query.value(0).toDouble(), ' ', 1);
                    descripcion = query.value(1).toString();
                }
            }*/
        }

        disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(producto_nombre.compare(ui->tableWidget->item(i, NOMBRE)->text()) == 0){
                double cant = ui->tableWidget->item(i, CANTIDAD)->text().toDouble();
                ui->tableWidget->item(i,  CANTIDAD)->setText(QString().setNum(cant+1));

                double d_precio = precio.toDouble();
                cant++;
                d_precio *= cant;
                qDebug()<<cant;
                qDebug()<<d_precio;
                ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(d_precio, ' ', 2));
                ui->tableWidget->item(i, P_UNIT)->setText(QString().setNum(d_precio/cant, ' ', 2));

                double total = 0.0;
                for(int i = 0; i < ui->tableWidget->rowCount(); i++){
                    QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
                    str_precio.replace(",", "");
                    double d_precio = str_precio.toDouble();
                    total += d_precio;
                }
                double subtotal = total / (1.0 + 0.18);
                double igv = total / (1.0 + 0.18)*0.18;
                ui->doubleSpinBox_subtotal->setValue(subtotal);
                ui->doubleSpinBox_igv->setValue(igv);
                ui->doubleSpinBox_total->setValue(total);

                connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                           , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
                return;
            }
        }

        int rowCount = ui->tableWidget->rowCount();
        ui->tableWidget->setRowCount(rowCount+1);

        QTableWidgetItem* item_codigo = new QTableWidgetItem(codigo);
        QTableWidgetItem* item_desc= new QTableWidgetItem(producto_nombre);
        QTableWidgetItem* item_serie = new QTableWidgetItem("");
        QTableWidgetItem* item_unidad = new QTableWidgetItem(unidad_nombre);
        QTableWidgetItem* item_cant = new QTableWidgetItem("1");
        QTableWidgetItem* item_p_unit = new QTableWidgetItem("0.0");
        QTableWidgetItem* item_precio = new QTableWidgetItem("0.0");
        QTableWidgetItem* item_descripcion = new QTableWidgetItem("");
        QTableWidgetItem* item_id = new QTableWidgetItem("");
        QTableWidgetItem* item_categoria = new QTableWidgetItem(ui->comboBox_familia->currentText());

        ui->tableWidget->setItem(rowCount, CODIGO, item_codigo);
        ui->tableWidget->item(rowCount, CODIGO)->setFlags(Qt::ItemIsSelectable
                                                          | Qt::ItemIsEnabled);

        ui->tableWidget->setItem(rowCount, NOMBRE, item_desc);
        ui->tableWidget->item(rowCount, NOMBRE)->setFlags(Qt::ItemIsSelectable
                                                          | Qt::ItemIsEnabled);

        ui->tableWidget->setItem(rowCount, SERIE, item_serie);
        ui->tableWidget->item(rowCount, SERIE)->setFlags(Qt::ItemIsSelectable
                                                          | Qt::ItemIsEnabled
                                                          | Qt::ItemIsEditable);

        ui->tableWidget->setItem(rowCount, UNIDAD, item_unidad);
        ui->tableWidget->item(rowCount, UNIDAD)->setFlags(Qt::ItemIsSelectable
                                                     | Qt::ItemIsEnabled);

        ui->tableWidget->setItem(rowCount, CANTIDAD, item_cant);
        ui->tableWidget->item(rowCount, CANTIDAD)->setFlags(Qt::ItemIsSelectable
                                                     | Qt::ItemIsEnabled
                                                     | Qt::ItemIsEditable);

        item_p_unit->setText(QString().setNum(precio.toDouble()/1.0, ' ', 2));
        ui->tableWidget->setItem(rowCount, P_UNIT, item_p_unit);
        ui->tableWidget->item(rowCount, P_UNIT)->setFlags(Qt::ItemIsSelectable
                                                     | Qt::ItemIsEnabled
                                                     | Qt::ItemIsEditable);

        QString precio_final = precio;
        item_precio->setText(precio_final);
        ui->tableWidget->setItem(rowCount, PRECIO, item_precio);
        if(ui->checkBox_habilitarEdicion->checkState() == Qt::Unchecked){
            ui->tableWidget->item(rowCount, PRECIO)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled);
        }else{
            ui->tableWidget->item(rowCount, PRECIO)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled
                                                         | Qt::ItemIsEditable);
        }

        QString descripcion_final = descripcion;
        item_descripcion->setText(descripcion_final);
        ui->tableWidget->setItem(rowCount, DESCRIPCION_PLATO, item_descripcion);

        item_id->setText(id);
        ui->tableWidget->setItem(rowCount, ID, item_id);

        ui->tableWidget->setItem(rowCount, CATEGORIA, item_categoria);

        connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

        //SYSTEM->table_resize_to_contents(0, ui->tableWidget);

        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
            str_precio.replace(",", "");
            double d_precio = str_precio.toDouble();
            total += d_precio;
        }
        double subtotal = total / (1.0 + 0.18);
        double igv = total / (1.0 + 0.18)*0.18;
        ui->doubleSpinBox_subtotal->setValue(subtotal);
        ui->doubleSpinBox_igv->setValue(igv);
        ui->doubleSpinBox_total->setValue(total);
    }

}
void Comprobante::on_spinBox_familia_filas_valueChanged(int arg1)
{    
    clean_familias();

    int x = arg1;
    int y = ui->spinBox_familia_columnas->value();
    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            QToolButton* tb = new QToolButton;
            tb->setText("____");
            tb->setPopupMode(QToolButton::DelayedPopup);

            connect(tb, SIGNAL(clicked()), this, SLOT(on_toolButton_familia_clicked()));

            ui->gridLayout_familias->addWidget(tb, i, j);
        }
    }    
    select_familias();

    clean_void_familias();
}

void Comprobante::on_spinBox_familia_columnas_valueChanged(int arg1)
{
    arg1 = 0;
    on_spinBox_familia_filas_valueChanged(ui->spinBox_familia_filas->value());
}

void Comprobante::on_spinBox_plato_filas_valueChanged(int arg1)
{    
    clean_platos();

    int x = arg1;
    int y = ui->spinBox_plato_columnas->value();
    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            QToolButton* tb = new QToolButton;
            tb->setText("____");
            tb->setPopupMode(QToolButton::DelayedPopup);

            connect(tb, SIGNAL(clicked()), this, SLOT(on_toolButton_plato_clicked()));

            ui->gridLayout_platos->addWidget(tb, i, j);
        }
    }
    qDebug() << "select plato" << endl;
    select_platos(ui->comboBox_familia->currentText());
    qDebug() << "fin" << endl;

    clean_void_platos();
}

void Comprobante::on_spinBox_plato_columnas_valueChanged(int arg1)
{
    arg1 = 0;
    on_spinBox_plato_filas_valueChanged(ui->spinBox_plato_filas->value());
}
void Comprobante::on_pushButton_efectivo_clicked()
{
    this->pago = "Efectivo";
    insert_venta();
}

void Comprobante::on_pushButton_masterCard_clicked()
{
    this->pago = "Master Card";
    insert_venta();
}

void Comprobante::on_pushButton_visa_clicked()
{
    this->pago = "Visa";
    insert_venta();
}
void Comprobante::on_pushButton_aTituloGratuito_clicked()
{
    this->pago = "A Titulo Gratuito";
    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);

    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);
    QPushButton* bt_guardar = new QPushButton("Poner a cero(Enter)");
    QPushButton* bt_cancelar = new QPushButton("Cancelar(Esc)");

    bt_guardar->setFont(font);
    bt_cancelar->setFont(font);

    msgBox.addButton(bt_guardar, QMessageBox::NoRole);
    msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
    msgBox.setDefaultButton(bt_guardar);
    msgBox.setEscapeButton(bt_cancelar);

    msgBox.setWindowTitle("Advertencia");
    msgBox.setText("¿Desea poner los precios a cero?");

    int ret = msgBox.exec();
    qDebug()<<"ret: "<<ret;
    switch(ret){
    /*
    case 0:{
        qDebug()<<"boleta";
        documento = BOLETA;
    }break;
    case 1:{
        qDebug()<<"factura";
        documento = FACTURA;
    }break;*/
    case 0:{
        disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
        for(int i=0; i<ui->tableWidget->rowCount(); i++){
            ui->tableWidget->item(i, PRECIO)->setText("0.0");
        }
        ui->doubleSpinBox_total->setValue(0.0);
        connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
        //qDebug()<<"guardar";
        //documento = TICKET;
    }break;
    case 1:{
        qDebug()<<"cancel";
        return;
    }break;
    }
    insert_venta();
}
void Comprobante::showEvent(QShowEvent *event)
{
    event->accept();

    afterShow = true;    

    //if(isMaximized()){
        qDebug()<<"isMaximized";

        QString str_query = "";
        QSqlQuery query;

        str_query += "SELECT splitter_1, splitter_2, splitter_3";
        str_query += ", familia_filas, familia_columnas";
        str_query += ", plato_filas, plato_columnas, clave_wifi, fondo_tapiz FROM datos";

        qDebug()<<str_query;
        if(query.exec(str_query)){
            qDebug()<<"query ok";
            if(!query.next()){
                return;
            }

            int splitter_1_val = query.value(0).toInt();
            int splitter_2_val = query.value(1).toInt();
            //int splitter_3_val = query.value(2).toInt();
            int familia_filas = query.value(3).toInt();
            int familia_columnas = query.value(4).toInt();
            int plato_filas = query.value(5).toInt();
            int plato_columnas = query.value(6).toInt();
            QString clave_wifi = query.value(7).toString();
            QString fondoTapiz = query.value(8).toString();

            //const QRect mainScreenSize = this->rect();
            //ui->splitter_mid->setSizes(QList<int>() << splitter_1_val << splitter_2_val);

            disconnect(ui->spinBox_familia_filas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_familia_filas_valueChanged()));
            disconnect(ui->spinBox_familia_columnas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_familia_columnas_valueChanged()));

            disconnect(ui->spinBox_plato_filas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_plato_filas_valueChanged()));
            disconnect(ui->spinBox_plato_columnas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_plato_columnas_valueChanged()));

            ui->spinBox_familia_filas->setValue(familia_filas);
            ui->spinBox_familia_columnas->setValue(familia_columnas);
            ui->spinBox_plato_filas->setValue(plato_filas);
            ui->spinBox_plato_columnas->setValue(plato_columnas);

            ui->spinBox_familia_filas->setValue(ui->spinBox_familia_filas->value()+1);
            connect(ui->spinBox_familia_filas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_familia_filas_valueChanged()));
            ui->spinBox_familia_filas->setValue(ui->spinBox_familia_filas->value()-1);

            ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()+1);
            connect(ui->spinBox_plato_filas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_plato_filas_valueChanged()));
            ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()-1);

            connect(ui->spinBox_familia_columnas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_familia_columnas_valueChanged()));

            connect(ui->spinBox_plato_columnas, SIGNAL(valueChanged(int))
                       , this, SLOT(on_spinBox_plato_columnas_valueChanged()));

            this->clave = clave_wifi;            

            this->fondoTapiz = fondoTapiz;
            qDebug() << "comprobante show: " << fondoTapiz << endl;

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
        }else{
            qDebug()<<"query bad";

        }
    //}
}
void Comprobante::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();    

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
            //qDebug() << resizeEv->size();
            //qDebug()<<this->size().height();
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

                QLabel* label_captcha = new QLabel(this);

                QLineEdit* lineEdit_captcha = new QLineEdit(this);


                //QTableWidget* tableWidget_establecimientos = new QTableWidget(this);


                sunat_consultaRUC.set_data(label_captcha, ui->lineEdit_codigo
                                           , lineEdit_captcha, ui->lineEdit_nombre, 0, 0
                                           , ui->lineEdit_direccion, 0, 0
                                           , ui->tableWidget_establecimientos);

                label_captcha->hide();
                lineEdit_captcha->hide();
                //tableWidget_establecimientos->hide();

                reniec_consultDNI.set_data(label_captcha, ui->lineEdit_codigo
                                           , lineEdit_captcha, ui->lineEdit_nombre
                                           , ui->lineEdit_direccion);
            }

            return true;
        }
        if(event->type() == QEvent::ApplicationStateChange){
            qDebug()<<"wheel";
            activateWindow();
            return true;
        }
        if(event->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)event;
            switch(KeyEvent->key())
            {
            case Qt::Key_Escape:{

                return true;
            }break;
            case Qt::Key_Return:{
                //ui->doubleSpinBox_pago->setFocus(Qt::TabFocusReason);
                //ui->doubleSpinBox_pago->selectAll();
                return true;
            }break;
            case Qt::Key_Enter:{
                //ui->doubleSpinBox_pago->setFocus(Qt::TabFocusReason);
                //ui->doubleSpinBox_pago->selectAll();
                return true;
            }break;
            case Qt::Key_F1:{
                ui->pushButton_efectivo->click();
                return true;
            }break;
            case Qt::Key_F2:{
                ui->pushButton_masterCard->click();
                return true;
            }break;
            case Qt::Key_F3:{
                ui->pushButton_visa->click();
                return true;
            }break;
            case Qt::Key_F4:{
                ui->pushButton_liberarColaImpresion->click();
                return true;
            }break;
            }
        }
        return false;
    }
    if(watched == ui->comboBox_familia){
        QKeyEvent* ke = (QKeyEvent*)event;
        switch(ke->key()){
        case Qt::Key_Return:{

            return false;
        }break;
        }
        return false;
    }

    if(watched == ui->comboBox_plato){
        QKeyEvent* ke = (QKeyEvent*)event;
        switch(ke->key()){
        case Qt::Key_Return:{
            ui->comboBox_plato->showPopup();
            //ui->comboBox_plato->lineEdit()->selectedText();
            //ui->comboBox_plato->lineEdit()->activateWindow();
            return false;
        }break;
        case Qt::Key_Enter:{
            ui->comboBox_plato->showPopup();
            return false;
        }break;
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
        QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
        str_precio.replace(",", "");
        double d_precio = str_precio.toDouble();
        total += d_precio;
    }
    double subtotal = total / (1.0 + 0.18);
    double igv = total / (1.0 + 0.18)*0.18;
    ui->doubleSpinBox_subtotal->setValue(subtotal);
    ui->doubleSpinBox_igv->setValue(igv);
    ui->doubleSpinBox_total->setValue(total);
}

void Comprobante::on_toolButton_familia_clicked()
{
    QPushButton* toolB = (QPushButton*)sender();

    ui->comboBox_familia->setCurrentText(toolB->text());


    //ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()+1);
    //ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()-1);

    //select_platos(toolB->text());
}

void Comprobante::on_toolButton_plato_clicked()
{
    QToolButton* toolB = (QToolButton*)sender();
    on_comboBox_plato_activated(toolB->text());
}

void Comprobante::on_tableWidget_itemChanged(QTableWidgetItem *item)
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    if(item->column() == CANTIDAD){
        QString str_p_unit = ui->tableWidget->item(item->row(), P_UNIT)->text();
        str_p_unit.replace(",", "");
        double p_unit = str_p_unit.toDouble();
        double cantidad = item->text().toDouble();
        double new_p_total = p_unit*cantidad;
        ui->tableWidget->item(item->row(), PRECIO)->setText(QString().setNum(new_p_total, ' ', 2));

        ui->tableWidget->item(item->row(), CANTIDAD)->setText(QString("%L1").arg(item->text().toDouble(), 0, 'f', 2));
        ui->tableWidget->item(item->row(), PRECIO)->setText(QString("%L1").arg(new_p_total, 0, 'f', 2));

        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
            str_precio.replace(",", "");
            double d_precio = str_precio.toDouble();
            total += d_precio;
        }
        double subtotal = total / (1.0 + 0.18);
        double igv = total / (1.0 + 0.18)*0.18;
        ui->doubleSpinBox_subtotal->setValue(subtotal);
        ui->doubleSpinBox_igv->setValue(igv);
        ui->doubleSpinBox_total->setValue(total);
    }
    if(item->column() == PRECIO){
        double precio = item->text().toDouble();
        QString str_cantidad = ui->tableWidget->item(item->row(), CANTIDAD)->text();
        str_cantidad.replace(",", "");
        double cantidad = str_cantidad.toDouble();
        double new_p_unit = precio/cantidad;
        ui->tableWidget->item(item->row(), P_UNIT)->setText(QString("%L1").arg(new_p_unit, 0,'f',2));

        ui->tableWidget->item(item->row(), PRECIO)->setText(QString("%L1").arg(item->text().toDouble(), 0, 'f', 2));

        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
            str_precio.replace(",", "");
            double d_precio = str_precio.toDouble();
            total += d_precio;
        }
        double subtotal = total / (1.0 + 0.18);
        double igv = total / (1.0 + 0.18)*0.18;
        ui->doubleSpinBox_subtotal->setValue(subtotal);
        ui->doubleSpinBox_igv->setValue(igv);
        ui->doubleSpinBox_total->setValue(total);
    }
    if(item->column() == P_UNIT){
        double p_unit = item->text().toDouble();
        QString str_cantidad = ui->tableWidget->item(item->row(), CANTIDAD)->text();
        str_cantidad.replace(",", "");
        double cantidad = str_cantidad.toDouble();
        double new_p_total = p_unit*cantidad;
        ui->tableWidget->item(item->row(), PRECIO)->setText(QString("%L1").arg(new_p_total, 0, 'f', 2));

        ui->tableWidget->item(item->row(), P_UNIT)->setText(QString("%L1").arg(item->text().toDouble(), 0, 'f', 2));

        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
            str_precio.replace(",", "");
            double d_precio = str_precio.toDouble();
            total += d_precio;
        }
        double subtotal = total / (1.0 + 0.18);
        double igv = total / (1.0 + 0.18)*0.18;
        ui->doubleSpinBox_subtotal->setValue(subtotal);
        ui->doubleSpinBox_igv->setValue(igv);
        ui->doubleSpinBox_total->setValue(total);
    }

    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
}

void Comprobante::on_doubleSpinBox_pago_valueChanged(double arg1)
{
    double pago = arg1;
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total;

    //ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_doubleSpinBox_total_valueChanged(double arg1)
{
    /*
    double pago = ui->doubleSpinBox_pago->value();
    double total = arg1;
    double vuelto = pago - total - ui->doubleSpinBox_delivery->value();

    qDebug()<<pago<<" "<<total<<" "<<vuelto;
    ui->doubleSpinBox_vuelto->setValue(vuelto);*/
}
void Comprobante::on_thread_finished()
{
    delete sender();

}
void Comprobante::on_myProccess_started()
{
    qDebug() << "started" << endl;
}
void Comprobante::on_myProccess_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    qDebug() << "Exit Code: " << exitCode;
    qDebug() << "Exit Status: " << exitStatus;

    if (exitCode == 0) {
        QMessageBox::information(this, "Información", "Felicidades. Finalizo la operacion sin errores.", "Ok");
    } else {
        QMessageBox::critical(this, "Error", "No finalizo corretamente.");
    }

    delete sender();
}
void Comprobante::print_pdf()
{
    QVector<QString> nombres, unidades, cantidades, precios;
        double total = 0.0;
        for(int i=0; i<ui->tableWidget->rowCount(); i++){
            QString str_cantidad = ui->tableWidget->item(i, CANTIDAD)->text();
            str_cantidad.replace(",", "");
            QString cantidad = QString().setNum(str_cantidad.toDouble(), ' ', 0);
            QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
            str_precio.replace(",", "");
            QString precio = str_precio;
            QString marca = ui->tableWidget->item(i, CATEGORIA)->text();
            if(marca.compare("NO ESP.") == 0)
                marca = "";
            qDebug()<<"1"<<Qt::endl;
            QString nombre = ui->tableWidget->item(i, NOMBRE)->text();
            qDebug()<<"2"<<Qt::endl;
            //nombre = SYSTEM->replace_quotes(nombre);
            //nombre = nombre.simplified();
            //nombre = nombre.simplified();
            QString id = ui->tableWidget->item(i, ID)->text();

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

        SYSTEM->print_pdf(ui->comboBox_operacion->currentText(), ui->comboBox_documento->currentText()
                          , ui->lineEdit_serie->text(), ui->lineEdit_numero->text(), ui->dateTimeEdit_fecha_emision->dateTime()
                          , ui->comboBox_modalidad->currentIndex(), ui->lineEdit_codigo->text()
                          , ui->lineEdit_nombre->text(), ui->lineEdit_direccion->text(), ui->lineEdit_contacto->text()
                          , "", ""
                          , cantidades, unidades, nombres, precios, total, digestValue, signatureValue
                          , ui->lineEdit_placa->text(), 1);
    /*QProcess::execute("taskkill /IM AcroRd32.exe /F");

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

    QPen myPen(Qt::black, 2, Qt::SolidLine);
    painter.setPen(myPen);

    float posX = 450.0F;
    float posY = 450.0F;

    painter.drawImage(QRectF(posX, posY, 6500.0f, 2400.0f),
                     QImage(":/new/Iconos/logo_218.jpg"));

    QFont font;

    painter.drawRect(QRectF(posX + 6500.0F + 150.0F, posY, 2350.0f, 2400.0f));

    font.setFamily("Times New Roman");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);



    QString documento;
    if(ui->comboBox_documento->currentText().compare(COTIZACION) == 0){
        documento = COTIZACION;
    }
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
        documento = "Pre-Venta";
    }
    if(ui->comboBox_documento->currentText().compare(BOLETA) == 0){
        documento = QString()+BOLETA+" ELECTRONICA";
    }
    if(ui->comboBox_documento->currentText().compare(FACTURA) == 0){
        documento = QString()+FACTURA+" ELECTRONICA";
    }
    painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+500.0F, 2350.0f, 200.0f),
                     Qt::AlignCenter, documento.toUpper());
    painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+1000.0F, 2350.0f, 200.0f),
                     Qt::AlignCenter, "RUC: 20455295093");
    painter.drawText(QRectF(posX + 6500.0F + 150.0F, posY+1500.0F, 2350.0f, 200.0f),
                     Qt::AlignCenter, ui->lineEdit_serie->text()+" - "+ui->lineEdit_numero->text());

    //  /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    posY = 450.0F + 2400.0F + 150.0F;

    font.setFamily("Arial");
    font.setPointSize(20);
    font.setUnderline(false);
    painter.setFont(font);
    font.setBold(true);

    painter.drawLine(QPointF(posX, posY), QPointF(9000.0f, posY));

    font.setFamily("Arial");
    font.setPointSize(10);
    font.setUnderline(false);
    painter.setFont(font);
    painter.drawText(QRectF(posX, posY += 150.0F, 9000.0f, 200.0f),
                     Qt::AlignLeft, "Fecha Emision: "+ui->dateTimeEdit_fecha_emision->date().toString("dd/MM/yyyy"));

    font.setFamily("Arial");
    font.setPointSize(10);
    font.setUnderline(false);
    painter.setFont(font);
    //painter.
    painter.drawText(QRectF(posX, posY += 200.0F, 9000.0f, 200.0f),
                     Qt::AlignLeft, "Señor(es)    : "+ui->lineEdit_nombre->text());
    if(ui->lineEdit_codigo->text().length() == 11){
        painter.drawText(QRectF(posX, posY += 200.0F, 9000.0f, 200.0f),
                     Qt::AlignLeft, "RUC          : "+ui->lineEdit_codigo->text());
    }
    if(ui->lineEdit_codigo->text().length() == 8){
        painter.drawText(QRectF(posX, posY += 200.0F, 9000.0f, 200.0f),
                     Qt::AlignLeft, "DNI          : "+ui->lineEdit_codigo->text());
    }
    if(ui->lineEdit_codigo->text().length() != 11 && ui->lineEdit_codigo->text().length() != 8){
        //painter.drawText(QRectF(posX, posY += 200.0F, 9000.0f, 200.0f),
        //                Qt::AlignLeft, "CÓDIGO: "+ui->lineEdit_codigo->text());
    }

    QString direccion =             "Direccion    : " + ui->lineEdit_direccion->text();
    direccion.replace("\t", " ");
    direccion.replace("\n", " ");
    direccion.replace("\r", " ");

    if(direccion.length() > 82){
        int recorrido = 0;
        while(recorrido < direccion.length()) {
            qDebug()<<recorrido;
            if(direccion[recorrido+82-1] == ' '){
                painter.drawText(QRectF(posX, posY += 200.0F, 9000.0f, 200.0f),
                                 Qt::AlignLeft, direccion.mid(recorrido, 82));
                recorrido += 82;
            }else{
                if(direccion[recorrido+82] == ' '){
                    painter.drawText(QRectF(posX, posY += 200.0F, 9000.0f, 200.0f),
                                     Qt::AlignLeft, direccion.mid(recorrido, 82));
                    recorrido += 82;
                }else{
                    int i = recorrido+82-2, count=0;
                    while(direccion[i] != ' ' && i >= recorrido){
                        i--;
                        count++;
                    }
                    if(count == 81){
                        painter.drawText(QRectF(posX, posY += 200.0F, 9000.0f, 200.0f),
                                         Qt::AlignLeft, direccion.mid(recorrido, 82));
                        recorrido += 82;
                    }else{
                        painter.drawText(QRectF(posX, posY += 200.0F, 9000.0f, 200.0f),
                                         Qt::AlignLeft, direccion.mid(recorrido, 82-count-1));
                        recorrido += 82-count-1;
                    }
                }
            }

        }

    }else{
        painter.drawText(QRectF(posX, posY += 200.0F, 9000.0f, 200.0f),
                         Qt::AlignLeft, direccion);
    }

    painter.drawText(QRectF(posX, posY += 200.0F, 9000.0f, 200.0f),
                     Qt::AlignLeft, "Tel/Cel: "+ui->lineEdit_contacto->text());

    font.setFamily("Arial");
    font.setPointSize(20);
    font.setUnderline(false);
    painter.setFont(font);

    font.setFamily("Arial");
    font.setPointSize(20);
    font.setUnderline(false);
    painter.setFont(font);

    painter.drawLine(QPointF(posX, posY += 350.0F), QPointF(9000.0f, posY));

    posY += 150.0F;

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX, posY, 500.0f, 200.0f),
                     Qt::AlignLeft, "NUM");
    painter.drawRect(QRectF(posX, posY, 500.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    painter.drawText(QRectF(posX+500.0F, posY, 4500.0f, 200.0f),
                     Qt::AlignLeft, "DESCRIPCION");
    painter.drawRect(QRectF(posX+500.0F, posY, 4500.0f, 200.0f));


    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "UNIDAD");
    painter.drawRect(QRectF(posX+5000.0F, posY, 1000.0f, 200.0f));


    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "CANTIDAD");
    painter.drawRect(QRectF(posX+6000.0F, posY, 1000.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "P. UNIT");
    painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0f));

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0f),
                    Qt::AlignLeft, "TOTAL");
    painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0f));

    for(int i=0; i<ui->tableWidget->rowCount(); i++){
        QString nombre = ui->tableWidget->item(i, NOMBRE)->text();
        QString unidad = ui->tableWidget->item(i, UNIDAD)->text();
        QString cantidad = QString().setNum(ui->tableWidget->item(i, CANTIDAD)->text().toDouble(), ' ', 2);
        QString precio = QString().setNum(ui->tableWidget->item(i, PRECIO)->text().toDouble(), ' ', 2);
        double pu = precio.toDouble()/cantidad.toDouble();
        QString p_unit = QString().setNum(pu, ' ', 2);

        nombre.replace("\t", " ");
        nombre.replace("\n", " ");
        nombre.replace("\r", " ");

        float altura = 0.0F;
        if(nombre.length() > 35){
            int recorrido = 0;
            while(recorrido < nombre.length()) {
                if(nombre[recorrido+35-1] == ' '){
                    painter.drawText(QRectF(posX+1000.0F, posY += 200.0F, 4000.0f, 200.0f),
                                     Qt::AlignLeft, nombre.mid(recorrido, 35));
                    recorrido += 35;
                    altura += 200.0F;
                }else{
                    if(nombre[recorrido+35] == ' '){
                        painter.drawText(QRectF(posX+1000.0F, posY += 200.0F, 4000.0f, 200.0f),
                                         Qt::AlignLeft, nombre.mid(recorrido, 35));
                        recorrido += 35;
                        altura += 200.0F;
                    }else{
                        int i = recorrido+35-2, count=0;
                        while(nombre[i] != ' ' && i >= recorrido){
                            i--;
                            count++;
                        }
                        if(count == 34){
                            painter.drawText(QRectF(posX+1000.0F, posY += 200.0F, 4000.0f, 200.0f),
                                             Qt::AlignLeft, nombre.mid(recorrido, 35));
                            recorrido += 35;
                            altura += 200.0F;
                        }else{
                            painter.drawText(QRectF(posX+1000.0F, posY += 200.0F, 4000.0f, 200.0f),
                                             Qt::AlignLeft, nombre.mid(recorrido, 35-count-1));
                            recorrido += 35-count-1;
                            altura += 200.0F;
                        }
                    }
                }

            }

        }else{

            posY += 200.0F;
            painter.drawText(QRectF(posX+1000.0F, posY, 4000.0f, 200.0f),
                             Qt::AlignLeft, nombre);
            altura += 200.0F;
        }

        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(10);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX, posY-altura+200.0F, 1000.0f, altura),
                         Qt::AlignLeft, QString().setNum(i+1));
        painter.drawRect(QRectF(posX, posY-altura+200.0F, 1000.0f, altura));

        painter.drawRect(QRectF(posX+1000.0F, posY-altura+200.0F, 4000.0f, altura));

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
    }
    if(documento.compare(COTIZACION) == 0){
        font.setFamily("MS Shell Dlg 2");
        font.setPointSize(7);
        font.setUnderline(false);
        font.setBold(false);
        painter.setFont(font);

        painter.drawText(QRectF(posX, posY+250.0F, 2500.0f, 150.0F),
                        Qt::AlignRight, "MAQUINDUSTRIA S.A.C.");
        painter.drawRect(QRectF(posX, posY+250.0F, 2500.0f, 150.0F));

        painter.drawText(QRectF(posX, posY+400.0F, 2500.0f, 150.0F),
                        Qt::AlignRight, "CUENTA BCO. CREDITO");
        painter.drawText(QRectF(posX, posY+550.0F, 2500.0f, 150.0F),
                        Qt::AlignRight, "CUENTA BCO. CREDITO CCI");
        painter.drawText(QRectF(posX, posY+700.0F, 2500.0f, 150.0F),
                        Qt::AlignRight, "CUENTA BCO. CAJA AREQUIPA");
        painter.drawText(QRectF(posX, posY+850.0F, 2500.0f, 150.0F),
                        Qt::AlignRight, "CUENTA BCO. CAJA AREQUIPA CCI");
        painter.drawRect(QRectF(posX, posY+400.0F, 2500.0f, 600.0F));

        painter.drawText(QRectF(posX+2500.0F, posY+250.0F, 2500.0f, 150.0F),
                        Qt::AlignRight, "NRO. DE CUENTA");
        painter.drawRect(QRectF(posX+2500.0F, posY+250.0F, 2500.0f, 150.0F));

        painter.drawText(QRectF(posX+2500.0F, posY+400.0F, 2500.0f, 150.0F),
                        Qt::AlignRight, "215-1830120-0-77");
        painter.drawText(QRectF(posX+2500.0F, posY+550.0F, 2500.0f, 150.0F),
                        Qt::AlignRight, "00221500183012007722");
        painter.drawText(QRectF(posX+2500.0F, posY+700.0F, 2500.0f, 150.0F),
                        Qt::AlignRight, "00049184202100002001");
        painter.drawText(QRectF(posX+2500.0F, posY+850.0F, 2500.0f, 150.0F),
                        Qt::AlignRight, "803-060-110513859149-36");
        painter.drawRect(QRectF(posX, posY+400.0F, 2500.0f, 300.0F));
        painter.drawRect(QRectF(posX, posY+700.0F, 2500.0f, 300.0F));
        painter.drawRect(QRectF(posX+2500.0F, posY+400.0F, 2500.0f, 300.0F));
        painter.drawRect(QRectF(posX+2500.0F, posY+700.0F, 2500.0f, 300.0F));
    }
    // //////////////////////////////////////////////////////////////////////////////////////////////////
    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    double val_total = ui->doubleSpinBox_total->value();

    font.setFamily("MS Shell Dlg 2");
    font.setPointSize(10);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    painter.drawText(QRectF(posX+7000.0F, posY+=200.0F, 1000.0f, 200.0F),
                    Qt::AlignRight, "Sub-Total");
    painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0F));

    painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F),
                    Qt::AlignRight, QString().setNum(val_total / (1.0 + 0.18), ' ', 2));
    painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F));

    painter.drawText(QRectF(posX+7000.0F, posY+=200.0F, 1000.0f, 200.0F),
                    Qt::AlignRight, "IGV");
    painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0F));

    painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F),
                    Qt::AlignRight, QString().setNum(val_total / (1.0 + 0.18)*0.18));
    painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F));

    painter.drawText(QRectF(posX+7000.0F, posY+=200.0F, 1000.0f, 200.0F),
                    Qt::AlignRight, "TOTAL");
    painter.drawRect(QRectF(posX+7000.0F, posY, 1000.0f, 200.0F));

    painter.drawText(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F),
                    Qt::AlignRight, QString().setNum(val_total));
    painter.drawRect(QRectF(posX+8000.0F, posY, 1000.0f, 200.0F));

    if(digestValue.length() != 0)
        painter.drawText(QRectF(posX, posY+=400.0F, 9000.0f, 200.0F),
                        Qt::AlignCenter, "Hash: "+this->digestValue);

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
                      //" /h /s /o /p " + app_dir;
                    + QString(" ") + app_dir;

    qDebug() << command << endl;
    QProcess::startDetached(command);*/
}

void Comprobante::print_msg()
{

}
void Comprobante::print_machelo()
{
    /*
    if(ui->lineEdit_serie->text().length() != 4) {
        QMessageBox::warning(this, "Advertencia", "Ingrese serie de 4 dígitos.", "Aceptar");
        return;
    }
    if(ui->lineEdit_numero->text().length() != 8) {
        QMessageBox::warning(this, "Advertencia", "Ingrese número de 8 dígitos.", "Aceptar");
        return;
    }*/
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

    SYSTEM->insertImage(out, "npedido_leal_gris.png");
    /*
    for(int j = 0; j < 4; j++){
        out<<(qint64)0x0A;
    }*/
    //qDebug()<<getchar();
    SYSTEM->epson_lineFeed(out);


    QVector<QString> centerTexts;

    centerTexts.push_back("RUC: 20498590587");
    centerTexts.push_back("R. Social: POLLERIA EL POLLO LEAL E.I.R.L.");
    centerTexts.push_back("Direccion: PZA.PLAZA UMACHIRI NRO. 402 (PARQUE ");
    centerTexts.push_back(" UMACHIRI) AREQUIPA - AREQUIPA - MARIANO MELGAR");
    centerTexts.push_back("                                                ");
    centerTexts.push_back("                                                ");
/*
    if(str_tipo_item == str_npedido)
        centerTexts.push_back("Ticket Nota de Pedido");

    if(str_tipo_item == str_salida)
        centerTexts.push_back("Ticket Salida");
*/
    centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text()+"-"+ui->lineEdit_numero->text());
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

    centerTexts.push_back("Fecha: " + ui->dateTimeEdit_fecha_emision->date().toString("dd/MM/yyyy"));
    centerTexts.push_back("Hora: " + ui->dateTimeEdit_fecha_emision->time().toString("hh:mm:ss"));

    centerTexts.push_back("================================================");
    centerTexts.push_back("Cant   Unidad  Descripcion                      ");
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
    double total = ui->doubleSpinBox_total->value(), igv = 0.18;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        QString categoria = ui->tableWidget->item(i, CATEGORIA)->text();
        //if(categoria.compare("bebidas", Qt::CaseInsensitive) != 0) continue;
        QString cantidad = ui->tableWidget->item(i, CANTIDAD)->text();
        QString unidad = ui->tableWidget->item(i, UNIDAD)->text();
        QString descripcion = ui->tableWidget->item(i, NOMBRE)->text();
        //QString peso = ui->tableWidget->item(i, 3)->text();
        //QString p_unit = ui->tableWidget->item(i, 4)->text();
        QString p_total = ui->tableWidget->item(i, PRECIO)->text();
        //double p_total = ui->tableWidget->item(i, 5)->text().toDouble();
        //QString str_p_total = QString().setNum(p_total, ' ', 1);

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
    QString str_t = QString().setNum(total, ' ', 2);
    SYSTEM->justified(str_t, 6);
    QString str_d = QString().setNum(0.0, ' ', 1);
    SYSTEM->justified(str_d, 6);
    //QString str_v = QString().setNum(ui->doubleSpinBox_vuelto->value(), ' ', 1);
    //SYSTEM->justified(str_v, 6);
    SYSTEM->justified(str_t, 13);
    QString str_sub_total = "Sub-Total: " + str_st;
    QString str_igv = "IGV: " + str_i;
    QString str_total = "Total: " + str_t;
    //QString str_delivery = "Delivery: " + str_d;
    //QString str_vuelto = "Vuelto: " + str_v;
    QVector<QString> totales;
    totales.push_back("------------------------");
    totales.push_back(str_sub_total);
    totales.push_back(str_igv);
    totales.push_back(str_total);
    totales.push_back("------------------------");
    //totales.push_back(str_delivery);
    //totales.push_back(str_vuelto);
    QString forma_de_pago = QString("Forma de Pago:" + pago.toUpper());
    totales.push_back(SYSTEM->centerText(forma_de_pago, 48));
    totales.push_back(" ");
    QString clave_wifi = "*** Clave Wifi: " + clave + " ***";
    totales.push_back(SYSTEM->centerText(clave_wifi, 48));    

    SYSTEM->rightTexts(totales, 48);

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
    SYSTEM->epson_printText(out, SYSTEM->centerText(QString("\"'Cambiar a Boleta o Factura'\""), 48));

    SYSTEM->epson_lineFeed(out);
    SYSTEM->epson_lineFeed(out);
    SYSTEM->epson_lineFeed(out);
    SYSTEM->epson_lineFeed(out);
    SYSTEM->epson_lineFeed(out);


    SYSTEM->epson_paperCut(out);


    {
        bool hay_bebidas = false;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            QString categoria = ui->tableWidget->item(i, CATEGORIA)->text();

            if(categoria.compare("bebidas", Qt::CaseInsensitive) == 0){
                hay_bebidas = true;
                break;
            }
        }
        if(hay_bebidas){
            QVector<QString> centerTexts;

            centerTexts.push_back("BEBIDAS");
            centerTexts.push_back("================================================");
            centerTexts.push_back("Cant      Unidad  Descripcion                   ");
            centerTexts.push_back("                                   P.Total      ");
            // Peso 13 P.Unit. 12 P.Total 13
            centerTexts.push_back("------------------------------------------------");

            SYSTEM->centerTexts(centerTexts, 48);

            for(int i = 0; i < centerTexts.size(); i++){
                SYSTEM->epson_printText(out, centerTexts[i]);
            }

            double total = 0.0, igv = 0.18;
            for(int i = 0; i < ui->tableWidget->rowCount(); i++){
                QString categoria = ui->tableWidget->item(i, CATEGORIA)->text();

                if(categoria.compare("bebidas", Qt::CaseInsensitive) != 0) continue;

                QString cantidad = ui->tableWidget->item(i, CANTIDAD)->text();
                QString unidad = ui->tableWidget->item(i, UNIDAD)->text();
                QString descripcion = ui->tableWidget->item(i, NOMBRE)->text();
                QString p_total = ui->tableWidget->item(i, PRECIO)->text();

                total += p_total.toDouble();

                SYSTEM->align_left(cantidad, 10);
                SYSTEM->align_left(unidad, 8);
                SYSTEM->align_left(descripcion, 55);
                SYSTEM->justified(p_total, 13);

                QString text = cantidad + unidad
                        + descripcion + "          "
                        + p_total;
                SYSTEM->epson_printText(out, text);

                centerTexts.push_back("                                                ");
            }
            QVector<QString> totales;

            QString str_t = QString().setNum(total, ' ', 2);
            SYSTEM->justified(str_t, 6);

            QString str_total = "Total: " + str_t;

            totales.push_back("------------------------");
            totales.push_back(str_total);
            totales.push_back("------------------------");


            SYSTEM->rightTexts(totales, 48);

            SYSTEM->epson_lineFeed(out);

            for(int i = 0; i < totales.size(); i++){
                SYSTEM->epson_printText(out, totales[i]);
                //SYSTEM->epson_lineFeed(out);
            }

            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);
            SYSTEM->epson_lineFeed(out);

            SYSTEM->epson_paperCut(out);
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
void Comprobante::print_epson()
{
    /*
    if(ui->lineEdit_serie->text().length() != 4) {
        QMessageBox::warning(this, "Advertencia", "Ingrese serie de 4 dígitos.", "Aceptar");
        return;
    }
    if(ui->lineEdit_numero->text().length() != 8) {
        QMessageBox::warning(this, "Advertencia", "Ingrese número de 8 dígitos.", "Aceptar");
        return;
    }*/
    if(ui->lineEdit_nombre->text().compare("") == 0) {
        QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
        return;
    }

    if(ui->tableWidget->rowCount() == 0){
        QMessageBox::warning(this, "Advertencia", "No hay detalle en la venta.", "Aceptar");
        return;
    }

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
    //out << (qint64)0x001B7402;

    //SYSTEM->insertImage(out, "corp_logo_epson.png");
    /*
    for(int j = 0; j < 4; j++){
        out<<(qint64)0x0A;
    }*/
    //qDebug()<<getchar();
    SYSTEM->epson_lineFeed(out);

    QVector<QString> centerTexts;
    //out << (qint64)0x001B4501;
    out << (qint64)0x001B2108;

    SYSTEM->epson_printText(out, SYSTEM->centerText("COORPORACION MERY CRUZ E.I.R.L.", 48));

    out << (qint64)0x001B2100;
    //centerTexts.push_back("CORPORACION MERY CRUZ E.I.R.L.");


    centerTexts.push_back("RUC: 20600590121");
    centerTexts.push_back("AV. SEPULVEDA NRO. 218");
    centerTexts.push_back("AREQUIPA - AREQUIPA - MIRAFLORES");
    centerTexts.push_back("TEL: 054545923");
    centerTexts.push_back("CEL: 957846064 - 952706337 - 941083173");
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
    QString operacion = ui->comboBox_operacion->currentText();
    QString documento = ui->comboBox_documento->currentText();

    QString nombre;

    if(documento.compare("Pre-Venta") == 0){
        //centerTexts.push_back("Pre-Venta");
        out << (qint64)0x001B2108;
        SYSTEM->epson_printText(out, SYSTEM->centerText("PRE-VENTA", 48));
        out << (qint64)0x001B2100;

        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        SYSTEM->epson_printText(out, SYSTEM->centerText(QString(ui->lineEdit_serie->text() + "-" + numero), 48));

        SYSTEM->epson_printText(out, SYSTEM->centerText("", 48));

        if(ui->lineEdit_codigo->text().length() == 8){
            QString codigo = "DNI:       "+ui->lineEdit_codigo->text();
            SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
        }
        if(ui->lineEdit_codigo->text().length() == 11){
            QString codigo = "RUC:       "+ui->lineEdit_codigo->text();
            SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
        }
        if(ui->lineEdit_codigo->text().length() != 11 || ui->lineEdit_codigo->text().length() != 8){

        }
    }
    if(documento.compare("Cotizacion") == 0){
        out << (qint64)0x001B2108;
        SYSTEM->epson_printText(out, SYSTEM->centerText("COTIZACION", 48));
        out << (qint64)0x001B2100;

        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        SYSTEM->epson_printText(out, SYSTEM->centerText(QString(ui->lineEdit_serie->text() + "-" + numero), 48));

        SYSTEM->epson_printText(out, SYSTEM->centerText("", 48));

        if(ui->lineEdit_codigo->text().length() == 8){
            QString codigo = "DNI:       "+ui->lineEdit_codigo->text();
            SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
        }
        if(ui->lineEdit_codigo->text().length() == 11){
            QString codigo = "RUC:       "+ui->lineEdit_codigo->text();
            SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
        }
        if(ui->lineEdit_codigo->text().length() != 11 || ui->lineEdit_codigo->text().length() != 8){

        }
    }
    if(documento.compare("Boleta") == 0){
        out << (qint64)0x001B2108;
        SYSTEM->epson_printText(out, SYSTEM->centerText("BOLETA ELECTRONICA", 48));
        out << (qint64)0x001B2100;

        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        SYSTEM->epson_printText(out, SYSTEM->centerText(QString(ui->lineEdit_serie->text() + "-" + numero), 48));

        SYSTEM->epson_printText(out, SYSTEM->centerText("", 48));

        if(ui->lineEdit_codigo->text().length() == 8){
            QString codigo = "DNI:       "+ui->lineEdit_codigo->text();
            SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
        }
    }
    if(documento.compare("Factura") == 0){
        out << (qint64)0x001B2108;
        SYSTEM->epson_printText(out, SYSTEM->centerText("FACTURA ELECTRONICA", 48));
        out << (qint64)0x001B2100;

        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        SYSTEM->epson_printText(out, SYSTEM->centerText(QString(ui->lineEdit_serie->text() + "-" + numero), 48));

        SYSTEM->epson_printText(out, SYSTEM->centerText("", 48));

        if(ui->lineEdit_codigo->text().length() == 11){
            QString codigo = "RUC:       "+ui->lineEdit_codigo->text();
            SYSTEM->epson_printText(out, SYSTEM->insert_right_spaces(codigo, 48 - codigo.length()%48));
        }
    }
    QVector<QString> leftTexts;
    nombre = "Señor(es): " + ui->lineEdit_nombre->text();
    SYSTEM->epson_vector_text(leftTexts, nombre, 48);

    QString direccion = "Direccion: " + ui->lineEdit_direccion->text();
    SYSTEM->epson_vector_text(leftTexts, direccion, 48);

    SYSTEM->leftTexts(leftTexts, 48);

    for(int i = 0; i < leftTexts.size(); i++){
        SYSTEM->epson_printText(out, leftTexts[i]);
    }

    centerTexts.push_back("                                          ");

    centerTexts.push_back("Fecha: " + ui->dateTimeEdit_fecha_emision->date().toString("dd/MM/yyyy"));
    centerTexts.push_back("Hora: " + ui->dateTimeEdit_fecha_emision->time().toString("hh:mm:ss"));

    centerTexts.push_back("================================================");
    centerTexts.push_back("Cant Descripcion                                ");
    centerTexts.push_back("                      P.Unit       P.Total      ");
    // Peso 13 P.Unit. 12 P.Total 13
    centerTexts.push_back("------------------------------------------------");

    SYSTEM->centerTexts(centerTexts, 48);

    //out << (qint64)0x1D4C0002;

    for(int i = 0; i < centerTexts.size(); i++){
        SYSTEM->epson_printText(out, centerTexts[i]);
    }
    //SYSTEM->epson_lineFeed(out);
    double total = ui->doubleSpinBox_total->value(), igv = 0.18;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        QString categoria = ui->tableWidget->item(i, CATEGORIA)->text();
        //if(categoria.compare("bebidas", Qt::CaseInsensitive) != 0) continue;
        QString cantidad = ui->tableWidget->item(i, CANTIDAD)->text();
        QString unidad = ui->tableWidget->item(i, UNIDAD)->text();
        QString descripcion = ui->tableWidget->item(i, NOMBRE)->text();
        if(ui->tableWidget->item(i, SERIE)->text().length() > 0)
            descripcion += " " + ui->tableWidget->item(i, SERIE)->text();
        //QString peso = ui->tableWidget->item(i, 3)->text();
        QString temp_p_total = ui->tableWidget->item(i, PRECIO)->text();
        temp_p_total.replace(QString(","), QString(""));
        QString p_total = QString().setNum(temp_p_total.toDouble(), ' ', 2);
        QString p_unit = QString().setNum(p_total.toDouble()/cantidad.toDouble(), ' ', 2);
        p_total = QString("%L1").arg(p_total.toDouble(), 0, 'f', 2);
        p_unit = QString("%L1").arg(p_unit.toDouble(), 0, 'f', 2);
        //double p_total = ui->tableWidget->item(i, 5)->text().toDouble();
        //QString str_p_total = QString().setNum(p_total, ' ', 1);

        SYSTEM->align_left(cantidad, 5);
        //SYSTEM->align_left(unidad, 8);
        SYSTEM->align_left(descripcion, 65);
        //SYSTEM->align_left(peso, 13);
        SYSTEM->align_left(p_unit, 13);
        SYSTEM->justified(p_total, 13);

        QString text = cantidad
                + descripcion + p_unit
                + p_total;
        SYSTEM->epson_printText(out, text);

        centerTexts.push_back("                                    ");
    }
    QString str_st = QString().setNum(total / (1.0 + igv), ' ', 2);
    SYSTEM->justified(str_st, 8);
    QString str_i = QString().setNum(total / (1.0 + igv) * igv, ' ', 2);
    SYSTEM->justified(str_i, 7);
    QString str_t = QString().setNum(total, ' ', 2);
    SYSTEM->justified(str_t, 8);
    QString str_d = QString().setNum(0.0, ' ', 1);
    SYSTEM->justified(str_d, 6);
    //QString str_v = QString().setNum(ui->doubleSpinBox_vuelto->value(), ' ', 1);
    //SYSTEM->justified(str_v, 6);
    SYSTEM->justified(str_t, 13);
    str_st = QString("%L1").arg(str_st.toDouble(), 0, 'f', 2);
    str_i = QString("%L1").arg(str_i.toDouble(), 0, 'f', 2);
    str_t = QString("%L1").arg(str_t.toDouble(), 0, 'f', 2);
    QString str_moneda;
    if(ui->comboBox_modalidad->currentIndex() == 0)
        str_moneda = "S/.";
    else
        str_moneda = "$";
    QString str_sub_total = "Sub-Total "+str_moneda+": " + str_st;
    out << (qint64)0x001B2108;
    out << (qint64)0x001B2100;
    QString str_igv = "PLACA: "+ui->lineEdit_placa->text().mid(0,7)+"               IGV "+str_moneda+": " + str_i;
    QString str_total = "Total "+str_moneda+": " + str_t;
    //QString str_delivery = "Delivery: " + str_d;
    //QString str_vuelto = "Vuelto: " + str_v;
    //QVector<QString> totales;
    SYSTEM->epson_lineFeed(out);
    SYSTEM->epson_printText(out, SYSTEM->rightText(QString("------------------------"), 48));
    SYSTEM->epson_printText(out, SYSTEM->rightText(str_sub_total, 48));
    SYSTEM->epson_printText(out, SYSTEM->rightText(str_igv, 48));
    SYSTEM->epson_printText(out, SYSTEM->rightText(str_total, 48));
    //totales.push_back("------------------------");
    //totales.push_back(str_delivery);
    //totales.push_back(str_vuelto);
    SYSTEM->epson_printText(out, SYSTEM->rightText(QString(" "), 48));
    QString cbc_value = "SON: " + SYSTEM->generate_cbc_value(total, ui->comboBox_modalidad->currentIndex());
    if(cbc_value.length() > 48){
        SYSTEM->epson_printText(out, SYSTEM->centerText(cbc_value.mid(0, 48), 48));
        SYSTEM->epson_printText(out, SYSTEM->centerText(cbc_value.mid(48, 48), 48));
    }else{
        SYSTEM->epson_printText(out, SYSTEM->centerText(cbc_value, 48));
    }
    SYSTEM->epson_printText(out, SYSTEM->rightText(QString(" "), 48));
    QString forma_de_pago = QString("Forma de Pago:" + pago.toUpper());
    SYSTEM->epson_printText(out, SYSTEM->centerText(forma_de_pago, 48));
    SYSTEM->epson_printText(out, SYSTEM->rightText(QString(" "), 48));
    QString clave_wifi = "*** Clave Wifi: " + clave.mid(0,20) + " ***";
    SYSTEM->epson_printText(out, SYSTEM->centerText(clave_wifi, 48));

    //SYSTEM->rightTexts(totales, 48);

    //for(int i = 0; i < totales.size(); i++){
        //SYSTEM->epson_printText(out, totales[i]);
        //SYSTEM->epson_lineFeed(out);
    //}
    //SYSTEM->epson_lineFeed(out);

    //SYSTEM->insertImage(out, "footer.png");

    SYSTEM->epson_lineFeed(out);
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("PAGOS LLAMAR A: CRISS: 967252119")));
    //SYSTEM->epson_lineFeed(out);
    SYSTEM->epson_lineFeed(out);
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("")));
    SYSTEM->epson_printText(out, SYSTEM->centerText(digestValue, 48));
    SYSTEM->epson_printText(out, SYSTEM->align_left(QString("*NO SE ACEPTAN CAMBIOS NI DEVOLUCIONES"), 48));
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("\"'Cambiar a Boleta o Factura'\""), 48));1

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
    qDebug()<<command<<Qt::endl;

    QProcess::execute(command);
}
void Comprobante::on_pushButton_google_maps_clicked()
{
    //QString link = "https://www.google.com/maps/d/viewer?mid=1j-mQQ_g0HqMh7Xjvul9MWKUUzDI&hl=es&ll=-16.409078690356864%2C-71.51622014410395&z=14";
    //QDesktopServices::openUrl(QUrl(link));


    qDebug() << "gg" << endl;
    //if(view_mapa){

    //}
    system("start chrome https://www.google.com/maps/d/viewer?mid=1j-mQQ_g0HqMh7Xjvul9MWKUUzDI&hl=es&ll=-16.409078690356864%2C-71.51622014410395&z=14");

    qDebug() << "uhm" << endl;

    //view_mapa->show();
    //view_mapa->raise();
    /*
    QThread* thread = new QThread;
    connect(thread, SIGNAL(started()), this, SLOT(on_thread_loadWeb()));
    connect(thread, SIGNAL(finished()), this, SLOT(on_thread_finished()));

    thread->start();
    */
}

void Comprobante::on_thread_loadWeb()
{
    /*
    view_mapa->load(tr("https://www.google.com/maps/d/viewer?mid=1j-mQQ_g0HqMh7Xjvul9MWKUUzDI&hl=es&ll=-16.409078690356864%2C-71.51622014410395&z=14"));
    view_mapa->showMaximized();
    view_mapa->raise();
    */
}
void Comprobante::loadFinished(bool b)
{
    /*
    if(b){
        view_mapa->showMaximized();
        view_mapa->raise();
    }*/

}

void Comprobante::print_comanda_aux()
{
    const int Timeout = 5 * 1000;

    if (!m_ConnectStatus)
    {
        //m_pSocket->setSocketOption(QAbstractSocket::KeepAliveOption, 1);
        m_pSocket->connectToHost(QHostAddress("192.168.1.39"), 9100, QIODevice::WriteOnly);
        //m_pSocket->connectToHost(QHostAddress("192.168.1.36"), 9100, QIODevice::WriteOnly);
    }

    if (!m_pSocket->waitForConnected(Timeout))
    {
        //sent error
        qDebug ("error in waitForConnected()");
        qDebug (qPrintable(m_pSocket->errorString()));
        m_ConnectStatus = false;
        return;
    }
    m_ConnectStatus = true;

    m_pSocket->write(blockWritten);



    //m_pSocket->write(b);

    m_pSocket->flush();

    m_pSocket->waitForBytesWritten();

    m_pSocket->disconnectFromHost();

    m_ConnectStatus = false;
}

void Comprobante::on_socket_bytesWritten(qint64 bytes)
{
    qDebug()<<bytes;
    if(bytes < blockWritten.length() && countPrintComanda <= 5){
        countPrintComanda++;
        //print_comanda_aux();
    }
}

void Comprobante::on_comboBox_familia_currentTextChanged(const QString &arg1)
{
    on_comboBox_familia_activated(arg1);
}

void Comprobante::on_pushButton_imageLogo_clicked()
{
    if(SYSTEM->tipo_persona.compare(Persona::master) == 0){
        ConfigGeneral* w = new ConfigGeneral;
        w->setAttribute(Qt::WA_DeleteOnClose);

        w->setFondoTapiz(fondoTapiz);
        w->setOperacion(ui->comboBox_operacion->currentText());
        qDebug() << "comprobante image logo clicked: " << fondoTapiz << endl;

        connect(w, SIGNAL(closing()), this, SLOT(on_configGeneral_closing()));
        w->showMaximized();
    }else{
        QMessageBox::warning(this, "Advertencia", "Debe ser administrador.");
    }
    /*
    if(ui->comboBox_operacion->currentText().compare(COMPRA) == 0){
        //return;
    }
    ConfigGeneral* w = new ConfigGeneral;
    w->setAttribute(Qt::WA_DeleteOnClose);

    w->setFondoTapiz(fondoTapiz);
    w->setOperacion(ui->comboBox_operacion->currentText());
    qDebug() << "comprobante image logo clicked: " << fondoTapiz << endl;    

    connect(w, SIGNAL(closing()), this, SLOT(on_configGeneral_closing()));
    w->showMaximized();
    */
}

void Comprobante::on_configGeneral_closing()
{
    ConfigGeneral* w = (ConfigGeneral*) sender();

    this->clave = w->getClave();

    ui->spinBox_familia_filas->setValue(2);
    ui->spinBox_familia_columnas->setValue(5);
    ui->spinBox_plato_filas->setValue(1);
    ui->spinBox_plato_columnas->setValue(1);
    /*
    disconnect(ui->spinBox_familia_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_familia_filas_valueChanged()));
    disconnect(ui->spinBox_familia_columnas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_familia_columnas_valueChanged()));
    disconnect(ui->spinBox_plato_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_plato_filas_valueChanged()));
    disconnect(ui->spinBox_plato_columnas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_plato_columnas_valueChanged()));

    ui->spinBox_familia_filas->setValue(w->getFamiliaFilas());
    ui->spinBox_familia_columnas->setValue(w->getFamiliaColumnas());
    ui->spinBox_plato_filas->setValue(w->getPlatoFilas());
    ui->spinBox_plato_columnas->setValue(w->getPlatoColumnas());

    ui->spinBox_familia_filas->setValue(ui->spinBox_familia_filas->value()+1);
    connect(ui->spinBox_familia_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_familia_filas_valueChanged()));
    ui->spinBox_familia_filas->setValue(ui->spinBox_familia_filas->value()-1);

    ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()+1);
    connect(ui->spinBox_plato_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_plato_filas_valueChanged()));
    ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()-1);

    connect(ui->spinBox_familia_columnas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_familia_columnas_valueChanged()));
    connect(ui->spinBox_plato_columnas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_plato_columnas_valueChanged()));

               */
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

    when_detalleModified();
}

void Comprobante::on_lineEdit_pago_textEdited(const QString &arg1)
{
    qDebug() << arg1 << endl;

    double pago = arg1.toDouble();
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total;

    //ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_lineEdit_pago_textChanged(const QString &arg1)
{
    qDebug() << arg1 << endl;

    double pago = arg1.toDouble();
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total;

    //ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_pushButton_liberarColaImpresion_clicked()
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
    qDebug()<<"ret: "<<ret;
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
    //qDebug() << cmp_release << endl;
    if(cmp_release.compare("/release") == 0){
        str_rel = "/release";
        //qDebug() << str_rel << endl;
    }

    app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
    app_dir.replace("/","\\");

    app_dir = "\"" + app_dir + "\"\\" + fileName + "";

    //QString command = ""+ save_app_dir + "/chp.exe cmd.exe /C " + app_dir;
    //QString command = "cmd.exe /C " + app_dir;
    QString command = "cmd.exe /b cmd.exe /c " + app_dir;


    qDebug()<<command;

    connect(myProcess, SIGNAL(finished(int, QProcess::ExitStatus))
        , this, SLOT(on_myProccessLiberarColaImpresion_finished(int, QProcess::ExitStatus)));

    myProcess->start(command);
}

void Comprobante::on_checkBox_habilitarEdicion_stateChanged(int arg1)
{
    /*
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    if(!item){
        return;
    }*/

    if(arg1 == Qt::Unchecked){
        for(int i=0; i<ui->tableWidget->rowCount(); i++){
            ui->tableWidget->item(i, PRECIO)->setFlags(Qt::ItemIsEnabled
                                                       |Qt::ItemIsSelectable);
        }
        return;
    }else{
        if(SYSTEM->tipo_persona.compare(Persona::cajero) == 0){
            AdminPass* ap = new AdminPass(this);
            ap->setModalidad(AdminPass::CONFIRM_MY_PASS);
            //ap->setAttribute(Qt::WA_DeleteOnClose);
            ap->exec();
            bool confirmado = ap->get_confirmado();

            qDebug()<<confirmado;
            if(confirmado){
                for(int i=0; i<ui->tableWidget->rowCount(); i++){
                    ui->tableWidget->item(i, PRECIO)->setFlags(Qt::ItemIsEnabled
                                                               |Qt::ItemIsSelectable
                                                               |Qt::ItemIsEditable);
                }
                delete ap;
            }
        }else{
            for(int i=0; i<ui->tableWidget->rowCount(); i++){
                ui->tableWidget->item(i, PRECIO)->setFlags(Qt::ItemIsEnabled
                                                           |Qt::ItemIsSelectable
                                                           |Qt::ItemIsEditable);
            }
        }
    }
}

void Comprobante::on_comboBox_operacion_currentTextChanged(const QString &arg1)
{
    if(arg1.compare("Compra") == 0){
        ui->comboBox_documento->clear();
        ui->comboBox_documento->addItem("Boleta");
        ui->comboBox_documento->addItem("Factura");
        ui->comboBox_documento->setCurrentText("Boleta");

        QString tipo_operacion, tipo_documento;
        if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
            tipo_operacion = VENTA;
        }
        if(ui->comboBox_operacion->currentText().compare("Compra") == 0){
            tipo_operacion = COMPRA;
        }
        if(ui->comboBox_operacion->currentText().compare("Egresos") == 0){
            tipo_operacion = EGRESOS;
        }
        if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
            tipo_documento = TICKET;
        }        
        if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
            tipo_documento = BOLETA;
        }
        if(ui->comboBox_documento->currentText().compare("Factura") == 0){
            tipo_documento = FACTURA;
        }
        QSqlQuery query;
        QString str_query = "";
        str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
        str_query += QString()+" WHERE operacion_item_nombre = '"+COMPRA"' AND tipo_item_nombre = '"+BOLETA+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){
                ui->lineEdit_serie->setText(query.value(0).toString());
                ui->lineEdit_numero->setText(query.value(1).toString());
            }else{
                if(tipo_documento.compare(BOLETA) == 0){
                    if(SYSTEM->sistema == Sistema::PRINCIPAL){
                        ui->lineEdit_serie->setText("B001");
                    }else{
                        ui->lineEdit_serie->setText("B003");
                    }
                    ui->lineEdit_numero->setText("1");
                }
                if(tipo_documento.compare(FACTURA) == 0){
                    if(SYSTEM->sistema == Sistema::PRINCIPAL){
                        ui->lineEdit_serie->setText("F001");
                    }else{
                        ui->lineEdit_serie->setText("F003");
                    }
                    ui->lineEdit_numero->setText("1");
                }
            }
        }
    }
    if(arg1.compare("Venta") == 0){
        ui->comboBox_documento->clear();
        ui->comboBox_documento->addItem("Cotizacion");
        ui->comboBox_documento->addItem("Pre-Venta");
        ui->comboBox_documento->addItem("Boleta");
        ui->comboBox_documento->addItem("Factura");

        ui->comboBox_documento->setCurrentText("Pre-Venta");
        QString tipo_operacion, tipo_documento;
        if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
            tipo_operacion = VENTA;
        }
        if(ui->comboBox_operacion->currentText().compare("Compra") == 0){
            tipo_operacion = COMPRA;
        }
        if(ui->comboBox_operacion->currentText().compare("Egresos") == 0){
            tipo_operacion = EGRESOS;
        }
        if(ui->comboBox_documento->currentText().compare("Cotizacion") == 0){
            tipo_documento = COTIZACION;
        }
        if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
            tipo_documento = TICKET;
        }
        if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
            tipo_documento = BOLETA;
        }
        if(ui->comboBox_documento->currentText().compare("Factura") == 0){
            tipo_documento = FACTURA;
        }
        QSqlQuery query;
        QString str_query = "";
        str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
        str_query += QString()+" WHERE operacion_item_nombre = '"+VENTA"' AND tipo_item_nombre = '"+TICKET+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){
                ui->lineEdit_serie->setText(query.value(0).toString());
                ui->lineEdit_numero->setText(query.value(1).toString());
            }else{
                if(tipo_documento.compare(BOLETA) == 0){
                    if(SYSTEM->sistema == Sistema::PRINCIPAL){
                        ui->lineEdit_serie->setText("B001");
                    }else{
                        ui->lineEdit_serie->setText("B003");
                    }
                    ui->lineEdit_numero->setText("1");
                }
                if(tipo_documento.compare(COTIZACION) == 0){
                    if(SYSTEM->sistema == Sistema::PRINCIPAL){
                        ui->lineEdit_serie->setText("C001");
                    }else{
                        ui->lineEdit_serie->setText("C003");
                    }
                    ui->lineEdit_numero->setText("1");
                }
                if(tipo_documento.compare(TICKET) == 0){
                    if(SYSTEM->sistema == Sistema::PRINCIPAL){
                        ui->lineEdit_serie->setText("P001");
                    }else{
                        ui->lineEdit_serie->setText("P003");
                    }
                    ui->lineEdit_numero->setText("1");
                }
                if(tipo_documento.compare(FACTURA) == 0){
                    if(SYSTEM->sistema == Sistema::PRINCIPAL){
                        ui->lineEdit_serie->setText("F001");
                    }else{
                        ui->lineEdit_serie->setText("F003");
                    }
                    ui->lineEdit_numero->setText("1");
                }
            }
        }
    }
    if(arg1.compare("Egresos") == 0){
        ui->comboBox_documento->clear();
        ui->comboBox_documento->addItem("Pre-Venta");
        ui->comboBox_documento->setCurrentText("Pre-Venta");

        QSqlQuery query;
        QString str_query = "";
        str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
        str_query += QString()+" WHERE operacion_item_nombre = '"+EGRESOS"' AND tipo_item_nombre = '"+TICKET+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){
                ui->lineEdit_serie->setText(query.value(0).toString());
                ui->lineEdit_numero->setText(query.value(1).toString());
            }else{
                ui->lineEdit_serie->setText("P001");
                ui->lineEdit_numero->setText("1");
            }
        }
    }
    ui->lineEdit_codigo->clear();
    ui->lineEdit_direccion->clear();
    ui->lineEdit_nombre->clear();
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    //ui->doubleSpinBox_pago->setValue(0.0);
    ui->doubleSpinBox_total->setValue(0.0);
    //ui->doubleSpinBox_vuelto->setValue(0.0);

    disconnect(ui->spinBox_familia_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_familia_filas_valueChanged()));
    disconnect(ui->spinBox_familia_columnas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_familia_columnas_valueChanged()));

    disconnect(ui->spinBox_plato_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_plato_filas_valueChanged()));
    disconnect(ui->spinBox_plato_columnas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_plato_columnas_valueChanged()));

    ui->spinBox_familia_filas->setValue(ui->spinBox_familia_filas->value()+1);
    connect(ui->spinBox_familia_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_familia_filas_valueChanged()));
    ui->spinBox_familia_filas->setValue(ui->spinBox_familia_filas->value()-1);

    ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()+1);
    connect(ui->spinBox_plato_filas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_plato_filas_valueChanged()));
    ui->spinBox_plato_filas->setValue(ui->spinBox_plato_filas->value()-1);

    connect(ui->spinBox_familia_columnas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_familia_columnas_valueChanged()));

    connect(ui->spinBox_plato_columnas, SIGNAL(valueChanged(int))
               , this, SLOT(on_spinBox_plato_columnas_valueChanged()));

}

void Comprobante::on_pushButton_pagar_clicked()
{
    Pagar* w = new Pagar(this);
    w->setWindowFlag(Qt::Dialog);
    w->setWindowModality(Qt::WindowModal);
    w->setAttribute(Qt::WA_DeleteOnClose);

    connect(w, SIGNAL(closing()), this, SLOT(on_pagar_closing()));
    w->show();
}

void Comprobante::on_pagar_closing()
{
    Pagar* w = (Pagar*)sender();
    //ui->doubleSpinBox_pago->setValue(w->getTotal());

    //double pago = ui->doubleSpinBox_pago->value();
    double total = ui->doubleSpinBox_total->value();
    //double vuelto = pago - total;

    //ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_doubleSpinBox_delivery_valueChanged(double arg1)
{
    //double pago = ui->doubleSpinBox_pago->value();
    double total = ui->doubleSpinBox_total->value();
    //double vuelto = pago - total - arg1;

    //ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_checkBox_switch_caja_clicked()
{

}

void Comprobante::on_pushButton_clicked()
{
    QString password="123456";
    QFile pkcs("C:\\Users\\lorda\\Desktop\\new.pfx");
    pkcs.open(QFile::ReadOnly);
    QSslKey key;
    QSslCertificate cert;
    QList<QSslCertificate> imported_certs;
    static bool import=QSslCertificate::importPkcs12(&pkcs,&key,&cert,&imported_certs,QByteArray::fromStdString(password.toStdString()));

    pkcs.close();
    qDebug()<<import;;

    /*
    bool loadPfxCertifcate(QString certFilename, QString passphrase) {

        QFile certFile(certFilename);
        certFile.open(QFile::ReadOnly);
        QSslCertificate certificate;
        QSslKey key;
        QList<QSslCertificate> importedCerts;

        bool imported = QSslCertificate::importPkcs12(&certFile, &key, &certificate, &importedCerts, QByteArray::fromStdString(passphrase.toStdString()));

        certFile.close();

        qDebug() << "Imported cert:" << imported;

        if (imported) {
            QSslConfiguration sslConfig = QSslConfiguration::defaultConfiguration();
            QList<QSslCertificate> certs = sslConfig.caCertificates();
            QList<QSslCertificate> localCerts = sslConfig.localCertificateChain();
            localCerts.append(certificate);
            certs.append(importedCerts);

            sslConfig.setLocalCertificateChain(localCerts);
            sslConfig.setCaCertificates(certs);
            sslConfig.setPrivateKey(key);
            QSslConfiguration::setDefaultConfiguration(sslConfig);
        }

        return imported;
    }*/
}


void Comprobante::on_comboBox_documento_currentTextChanged(const QString &arg1)
{

    QSqlQuery query;
    QString str_query;
    QString tipo_operacion, tipo_documento;
    if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
        tipo_operacion = VENTA;
    }
    if(ui->comboBox_operacion->currentText().compare("Compra") == 0){
        tipo_operacion = COMPRA;
    }
    if(ui->comboBox_operacion->currentText().compare("Egresos") == 0){
        tipo_operacion = EGRESOS;
    }
    if(ui->comboBox_documento->currentText().compare("Cotizacion") == 0){
        tipo_documento = COTIZACION;
    }
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
        tipo_documento = TICKET;
    }
    if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
        tipo_documento = BOLETA;
    }
    if(ui->comboBox_documento->currentText().compare("Factura") == 0){
        tipo_documento = FACTURA;
    }
    str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
    str_query += QString()+" WHERE operacion_item_nombre = '"+tipo_operacion+"' AND tipo_item_nombre = '"+tipo_documento+"'";
    str_query += QString()+" ORDER BY numero DESC LIMIT 1";
    qDebug()<<str_query;
    if(query.exec(str_query)){
        if(query.next()){
            ui->lineEdit_serie->setText(query.value(0).toString());
            ui->lineEdit_numero->setText(query.value(1).toString());
        }else{
            if(tipo_documento.compare(BOLETA) == 0){
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    ui->lineEdit_serie->setText("B001");
                }else{
                    ui->lineEdit_serie->setText("B003");
                }
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(COTIZACION) == 0){
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    ui->lineEdit_serie->setText("C001");
                }else{
                    ui->lineEdit_serie->setText("C003");
                }
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(TICKET) == 0){
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    ui->lineEdit_serie->setText("P001");
                }else{
                    ui->lineEdit_serie->setText("P003");
                }
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(FACTURA) == 0){
                if(SYSTEM->sistema == Sistema::PRINCIPAL){
                    ui->lineEdit_serie->setText("F001");
                }else{
                    ui->lineEdit_serie->setText("F003");
                }
                ui->lineEdit_numero->setText("1");
            }
        }
    }
}

void Comprobante::on_lineEdit_numero_textChanged(const QString &arg1)
{
    QSqlQuery query;
    QString str_query;
    QString tipo_operacion, tipo_documento;
    if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
        tipo_operacion = VENTA;
    }
    if(ui->comboBox_operacion->currentText().compare("Compra") == 0){
        tipo_operacion = COMPRA;
    }
    if(ui->comboBox_operacion->currentText().compare("Egresos") == 0){
        tipo_operacion = EGRESOS;
    }
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
        tipo_documento = TICKET;
    }
    if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
        tipo_documento = BOLETA;
    }
    if(ui->comboBox_documento->currentText().compare("Factura") == 0){
        tipo_documento = FACTURA;
    }
    str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
    str_query += QString()+" WHERE operacion_item_nombre = '"+tipo_operacion+"' AND tipo_item_nombre = '"+tipo_documento+"'";
    str_query += QString()+" ORDER BY numero DESC LIMIT 1";
    qDebug()<<str_query;
    if(query.exec(str_query)){
        if(query.next()){
            int numero = query.value(1).toInt();
            int num = arg1.toInt();
            if(num > (numero+1)){
                disconnect(ui->lineEdit_numero, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_numero_textChanged(QString)));
                ui->lineEdit_numero->setText(QString().setNum(numero));
                connect(ui->lineEdit_numero, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_numero_textChanged(QString)));
            }
        }else{

        }
    }
}
void Comprobante::clear_form()
{
    ui->lineEdit_codigo->clear();
    ui->lineEdit_direccion->clear();
    ui->lineEdit_nombre->clear();
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    //ui->doubleSpinBox_pago->setValue(0.0);
    ui->doubleSpinBox_total->setValue(0.0);
    //ui->doubleSpinBox_vuelto->setValue(0.0);
    //ui->radioButton_mesa->setChecked(true);

    tipo_persona = Persona::cliente_dni;
}

void Comprobante::on_pushButton_limpiar_clicked()
{
    clear_form();
}

void Comprobante::on_comboBox_plato_currentTextChanged(const QString &arg1)
{
    //ui->comboBox_plato->hidePopup();
}

void Comprobante::on_comboBox_plato_editTextChanged(const QString &arg1)
{
    QSqlQuery query;
    QString str_query = "";
    str_query += "SELECT producto.nombre";
    str_query += " FROM producto";
    str_query += " JOIN familia ON familia.id = producto.familia_id";
    str_query += " WHERE familia.nombre = '"+ui->comboBox_familia->currentText()+"'";
    str_query += " AND familia.operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"'";
    str_query += " AND producto.operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"'";
    str_query += QString() + " AND producto.estado_item_nombre = '"+ACTIVO+"'";
    str_query += " AND producto.nombre LIKE '%"+arg1+"%'";
    str_query += " ORDER BY producto.nombre";

    qDebug()<<str_query;
    if(query.exec(str_query)){
        disconnect(ui->comboBox_plato, SIGNAL(editTextChanged(QString))
                   , this, SLOT(on_comboBox_plato_editTextChanged(QString)));


        ui->comboBox_plato->clear();

        while(query.next()){
            QString nombre = query.value(0).toString();
            ui->comboBox_plato->addItem(nombre);
        }
        ui->comboBox_plato->setEditText(arg1);
        //QCompleter* c = new QCompleter(this);
        //c->setCompletionMode(QCompleter::PopupCompletion);
        //c->setCaseSensitivity(1);
        //ui->comboBox_plato->lineEdit()->setCompleter(c);
        ui->comboBox_plato->setAutoCompletion(false);
        ui->comboBox_plato->hidePopup();


        //timer->setSingleShot(true);
        //timer->setInterval(1000);

        timer->start(1000);
        //ui->comboBox_plato->completer()->popup()->lower();
        //ui->comboBox_plato->raise();

        connect(ui->comboBox_plato, SIGNAL(editTextChanged(QString))
                   , this, SLOT(on_comboBox_plato_editTextChanged(QString)));
    }
}
void Comprobante::on_timer_timeout()
{
    ui->comboBox_plato->showPopup();
    timer->stop();
    //delete sender();
}
void Comprobante::on_lineEdit_buscarCodigo_returnPressed()
{
    QString arg1 = ui->comboBox_plato->currentText();
    QString str_query = "";
    QSqlQuery query;
    str_query  = "SELECT producto.codigo, producto.precio, IFNULL(SUM(com_h_prod.precio)/SUM(com_h_prod.cantidad),0), producto.descripcion, producto.id, u.nombre";
    str_query += ", producto.nombre FROM producto";
    str_query += " LEFT JOIN unidad u ON u.id = producto.unidad_id";
    str_query += " LEFT JOIN comprobante_has_producto com_h_prod ON producto.id = com_h_prod.producto_id";
    str_query += " LEFT JOIN comprobante com ON com.id = com_h_prod.comprobante_id";
    str_query += " WHERE producto.codigo = '"+ui->lineEdit_buscarCodigo->text()+"'";
    str_query += " AND producto.familia_id = (SELECT t.id FROM familia t WHERE t.nombre = '"+ui->comboBox_familia->currentText()+"'";
    str_query += " AND t.operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"')";
    str_query += " AND producto.operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"'";
    str_query += QString() + " AND producto.estado_item_nombre = '"+ACTIVO+"'";
    str_query += " GROUP BY com.id";
    str_query += " ORDER BY com.fecha_emision DESC, com.id DESC";
    str_query += " LIMIT 1";

    qDebug()<<str_query;
    if(query.exec(str_query)){
        QString codigo, precio_lista = "0.0", precio = "0.0", descripcion, id, unidad_nombre, producto_nombre;
        if(query.next()){
            codigo = query.value(0).toString();
            precio_lista = QString().setNum(query.value(1).toDouble(), ' ', 3);
            precio = QString().setNum(query.value(2).toDouble(), ' ', 3);
            descripcion = query.value(3).toString();
            id = query.value(4).toString();
            unidad_nombre = query.value(5).toString();
            producto_nombre = query.value(6).toString();

            arg1 = producto_nombre;

            if(precio.toDouble() == 0.0)
                precio = precio_lista;
        }else{
            return;
        }
            /*
            str_query  = "SELECT plato.precio, plato.descripcion";
            str_query += " FROM plato";
            str_query += " WHERE plato.nombre = '"+arg1+"'";

            qDebug()<<str_query;
            if(query.exec(str_query)){
                if(query.next()){
                    precio = QString().setNum(query.value(0).toDouble(), ' ', 1);
                    descripcion = query.value(1).toString();
                }
            }*/


        disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(arg1.compare(ui->tableWidget->item(i, NOMBRE)->text()) == 0){
                double cant = ui->tableWidget->item(i, CANTIDAD)->text().toDouble();
                ui->tableWidget->item(i,  CANTIDAD)->setText(QString().setNum(cant+1));

                double d_precio = precio.toDouble();
                cant++;
                d_precio *= cant;
                qDebug()<<cant;
                qDebug()<<d_precio;
                ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(d_precio, ' ', 2));

                double total = 0.0;
                for(int i = 0; i < ui->tableWidget->rowCount(); i++){
                    double d_precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
                    total += d_precio;
                }
                ui->doubleSpinBox_total->setValue(total);

                connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                           , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
                return;
            }
        }

        int rowCount = ui->tableWidget->rowCount();
        ui->tableWidget->setRowCount(rowCount+1);

        QTableWidgetItem* item_codigo = new QTableWidgetItem(codigo);
        QTableWidgetItem* item_desc = new QTableWidgetItem(arg1);
        QTableWidgetItem* item_unidad = new QTableWidgetItem(unidad_nombre);
        QTableWidgetItem* item_cant = new QTableWidgetItem("1");
        QTableWidgetItem* item_precio = new QTableWidgetItem("0.0");
        QTableWidgetItem* item_descripcion = new QTableWidgetItem("");
        QTableWidgetItem* item_id = new QTableWidgetItem("");
        QTableWidgetItem* item_categoria = new QTableWidgetItem(ui->comboBox_familia->currentText());

        ui->tableWidget->setItem(rowCount, CODIGO, item_codigo);
        ui->tableWidget->item(rowCount, CODIGO)->setFlags(Qt::ItemIsSelectable
                                                          | Qt::ItemIsEnabled
                                                          | Qt::ItemIsEditable);

        ui->tableWidget->setItem(rowCount, NOMBRE, item_desc);
        ui->tableWidget->item(rowCount, NOMBRE)->setFlags(Qt::ItemIsSelectable
                                                          | Qt::ItemIsEnabled
                                                          | Qt::ItemIsEditable);

        ui->tableWidget->setItem(rowCount, UNIDAD, item_unidad);
        ui->tableWidget->item(rowCount, UNIDAD)->setFlags(Qt::ItemIsSelectable
                                                     | Qt::ItemIsEnabled);

        ui->tableWidget->setItem(rowCount, CANTIDAD, item_cant);
        ui->tableWidget->item(rowCount, CANTIDAD)->setFlags(Qt::ItemIsSelectable
                                                     | Qt::ItemIsEnabled
                                                     | Qt::ItemIsEditable);

        QString precio_final = precio;
        item_precio->setText(precio_final);
        ui->tableWidget->setItem(rowCount, PRECIO, item_precio);
        if(ui->checkBox_habilitarEdicion->checkState() == Qt::Unchecked){
            ui->tableWidget->item(rowCount, PRECIO)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled);
        }else{
            ui->tableWidget->item(rowCount, PRECIO)->setFlags(Qt::ItemIsSelectable
                                                         | Qt::ItemIsEnabled
                                                         | Qt::ItemIsEditable);
        }

        QString descripcion_final = descripcion;
        item_descripcion->setText(descripcion_final);
        ui->tableWidget->setItem(rowCount, DESCRIPCION_PLATO, item_descripcion);

        item_id->setText(id);
        ui->tableWidget->setItem(rowCount, ID, item_id);

        ui->tableWidget->setItem(rowCount, CATEGORIA, item_categoria);

        connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

        //SYSTEM->table_resize_to_contents(0, ui->tableWidget);

        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            double precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
            total += precio;
        }
        ui->doubleSpinBox_total->setValue(total);
    }
}

void Comprobante::on_lineEdit_buscarNombreProducto_textEdited(const QString &arg1)
{
    QString temp_arg1 = arg1;

    QString str_query;
    str_query += "SELECT prod.id, prod.nombre, fam.nombre";
    str_query += " FROM producto prod";
    str_query += " JOIN familia fam ON fam.id = prod.familia_id";
    str_query += " WHERE prod.operacion_item_nombre = 'Venta'";
    str_query += " AND prod.nombre LIKE '%" + temp_arg1 + "%'";
    str_query += " AND prod.estado_item_nombre = 'Activo'";
    str_query += " ORDER BY prod.nombre";

    QSqlQuery query;
    qDebug() << str_query << endl;

    if(query.exec(str_query)) {
        if(query.size() == 0){
            return;
        }
        QStringList list;
        while(query.next()) {
            QString cod = query.value(0).toString();
            QString nombre = query.value(1).toString();
            //QString familia_nombre = query.value(2).toString();

            //ui->comboBox_familia->setCurrentText(familia_nombre);

            list << nombre;

            //pos++;
        }
        //model->setStringList(list);
        QCompleter* c = new QCompleter(list);
        c->setCaseSensitivity(Qt::CaseInsensitive);
        c->setCompletionMode(QCompleter::PopupCompletion);
        c->setModelSorting(QCompleter::CaseInsensitivelySortedModel);
        c->setCompletionRole(Qt::DisplayRole);
        c->setFilterMode(Qt::MatchContains);

        connect(c, SIGNAL(activated(QString)), this, SLOT(on_completer_buscarNombreProducto_activated(QString)));
        //connect(c, SIGNAL(highlighted(QString)), this, SLOT(on_completer_buscarNombre_highlighted(QString)));
        //c->popup()->installEventFilter(this);

        //ui->lineEdit_buscarNombre->setCompleter(0);
        ui->lineEdit_buscarNombreProducto->setCompleter(c);
        c->complete();

        //ui->lineEdit_buscarNombre->setFocus(Qt::TabFocusReason);
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Comprobante::on_comboBox_modalidad_currentIndexChanged(int index)
{
    if(index == 0){
        ui->label_subtotal->setText("Sub-total S/");
        ui->label_igv->setText("IGV 18% S/");
        ui->label_total->setText("Total S/");
    }else{
        ui->label_subtotal->setText("Sub-total $");
        ui->label_igv->setText("IGV 18% $");
        ui->label_total->setText("Total $");
    }
}
void Comprobante::on_completer_buscarNombreProducto_activated(const QString &arg1)
{
    /*QString temp_arg1;
    QStringList list = arg1.split(" && ", QString::SkipEmptyParts);
    if(list.size()>1)
        temp_arg1 = list[1];*/
    QString str_query;
    str_query += "SELECT prod.id, prod.nombre, fam.nombre";
    str_query += " FROM producto prod";
    str_query += " JOIN familia fam ON fam.id = prod.familia_id";
    str_query += " WHERE prod.nombre = '" + arg1 + "'";
    str_query += " AND prod.operacion_item_nombre = 'Venta'";
    str_query += " AND prod.estado_item_nombre = 'Activo'";
    str_query += " ORDER BY prod.nombre";
    str_query += " LIMIT 1";

    QSqlQuery query;
    qDebug() << str_query << endl;

    if(query.exec(str_query)) {
        if(query.size() == 0){
            return;
        }
        QStringList list;
        if(query.next()) {
            QString familia_nombre = query.value(2).toString();

            ui->comboBox_familia->setCurrentText(familia_nombre);

            on_comboBox_plato_activated(query.value(1).toString()+" && "+query.value(0).toString());
            ui->lineEdit_buscarNombreProducto->clear();
            ui->lineEdit_buscarNombreProducto->setCompleter(0);
        }

    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Comprobante::on_lineEdit_placa_textChanged(const QString &arg1)
{
    disconnect(ui->lineEdit_placa, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_placa_textChanged(QString)));
    ui->lineEdit_placa->setText(arg1.toUpper());
    connect(ui->lineEdit_placa, SIGNAL(textChanged(QString)), this, SLOT(on_lineEdit_placa_textChanged(QString)));
}
void Comprobante::on_lineEdit_direccion_textChanged(const QString &arg1)
{
    disconnect(ui->lineEdit_direccion, SIGNAL(textChanged()), this, SLOT(on_lineEdit_direccion_textChanged()));
    int position = ui->lineEdit_direccion->cursorPosition();
    ui->lineEdit_direccion->setText(ui->lineEdit_direccion->text().toUpper());
    ui->lineEdit_direccion->setCursorPosition(position);
    connect(ui->lineEdit_direccion, SIGNAL(textChanged()), this, SLOT(on_lineEdit_direccion_textChanged()));
}

void Comprobante::on_lineEdit_nombre_textChanged(const QString &arg1)
{
    disconnect(ui->lineEdit_nombre, SIGNAL(textChanged()), this, SLOT(on_lineEdit_direccion_textChanged()));
    int position = ui->lineEdit_nombre->cursorPosition();
    ui->lineEdit_nombre->setText(ui->lineEdit_nombre->text().toUpper());
    ui->lineEdit_nombre->setCursorPosition(position);
    connect(ui->lineEdit_nombre, SIGNAL(textChanged()), this, SLOT(on_lineEdit_nombre_textChanged()));
}
