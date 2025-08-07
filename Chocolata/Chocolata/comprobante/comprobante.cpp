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

    ui->checkBox_icbper->hide();
    ui->pushButton_masterCard->hide();

    ui->dateTimeEdit_fecha_emision->setDateTime(QDateTime::currentDateTime());
    //ui->pushButton_imprimir->hide();
/*
    if(SYSTEM->tipo_persona.compare(Persona::master) == 0){
        ui->dateTimeEdit_fecha_emision->setReadOnly(false);
    }else{
        ui->dateTimeEdit_fecha_emision->setReadOnly(true);
    }*/
    select_cajero();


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
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
        tipo_documento = TICKET;
        ui->comboBox_documento->setStyleSheet("background-color: rgb(255, 255, 127);");
        ui->lineEdit_serie->setStyleSheet("background-color: rgb(255, 255, 127);");
    }
    if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
        tipo_documento = BOLETA;
        ui->comboBox_documento->setStyleSheet("background-color: rgb(170, 255, 127);");
        ui->lineEdit_serie->setStyleSheet("background-color: rgb(170, 255, 127);");
    }
    if(ui->comboBox_documento->currentText().compare("Factura") == 0){
        tipo_documento = FACTURA;
        ui->comboBox_documento->setStyleSheet("background-color: rgb(85, 170, 255);");
        ui->lineEdit_serie->setStyleSheet("background-color: rgb(85, 170, 255);");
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
                if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
                    ui->lineEdit_serie->setText("B001");
                }else{
                    ui->lineEdit_serie->setText("B002");
                }

                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(TICKET) == 0){
                if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
                    ui->lineEdit_serie->setText("T001");
                }else{
                    ui->lineEdit_serie->setText("T002");
                }
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(FACTURA) == 0){
                if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
                    ui->lineEdit_serie->setText("F001");
                }else{
                    ui->lineEdit_serie->setText("F002");
                }
                ui->lineEdit_numero->setText("1");
            }
        }
    }
    ui->tableWidget->verticalHeader()->setVisible(false);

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
    ui->horizontalSpacer_plato->changeSize(0, 0);

    ui->tableWidget->hideColumn(DESCRIPCION_PLATO);
    ui->tableWidget->hideColumn(ID);
    ui->tableWidget->hideColumn(CATEGORIA);
    ui->tableWidget->setColumnWidth(NOMBRE, 300);
    ui->tableWidget->setColumnWidth(UNIDAD, 80);    
    ui->tableWidget->setColumnWidth(CANTIDAD, 80);
    ui->tableWidget->setColumnWidth(PRECIO, 120);
    ui->tableWidget->setColumnWidth(ICBPER, 0);
    ui->tableWidget->setColumnWidth(PUNIT, 50);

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
    delegate->setDecimals(2);
    ui->tableWidget->setItemDelegateForColumn(PRECIO, delegate);

    afterShow = false;

    firstShow = false;

    QRegExp regExp_ruc("[0-9]{11,11}");
    ui->lineEdit_codigo->setValidator(new QRegExpValidator(regExp_ruc));
    QRegExp regExp_serie("[BF0-9]{4,4}");
    ui->lineEdit_serie->setValidator(new QRegExpValidator(regExp_serie));
    QRegExp regExp_numero("[0-9]{8,8}");
    ui->lineEdit_numero->setValidator(new QRegExpValidator(regExp_numero));
    QRegExp regExp_telefono("[-0-9]{20,20}");
    ui->lineEdit_telefono->setValidator(new QRegExpValidator(regExp_telefono));
    QRegExp mailREX("\\b[A-Z0-9._%+-]+@[A-Z0-9.-]+\\.[A-Z]{2,4}\\b");
    mailREX.setCaseSensitivity(Qt::CaseInsensitive);
    mailREX.setPatternSyntax(QRegExp::RegExp);
    ui->lineEdit_email->setValidator(new QRegExpValidator(mailREX));

    ui->lineEdit_codigo->setFocus();    

    this->installEventFilter(this);
}

Comprobante::~Comprobante()
{
    qDebug()<<"delete comprobante"<<endl;
    delete ui;
}

void Comprobante::when_detalleModified()
{
    double total = 0.0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++) {
        double precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
        total += precio;
    }
    ui->doubleSpinBox_total->setValue(total);

    on_doubleSpinBox_pago_valueChanged(ui->doubleSpinBox_pago->value());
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

    //qDebug()<<str_query<<endl;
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
                tb->setIconSize(QSize(100, 100));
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
    str_query += " JOIN (SELECT id FROM familia WHERE operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"') AS fam_nom ON 1";
    str_query += " JOIN (SELECT * FROM familia WHERE nombre = '"+familia+"') AS fam ON (fam.id = fam_nom.id AND fam.id = producto.familia_id)";
    str_query += " WHERE producto.operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"'";
    str_query += QString() + " AND producto.estado_item_nombre = '" + ACTIVO + "'";

    if(query.exec(str_query)){
        ui->comboBox_plato->clear();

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

            int val_x = ui->spinBox_plato_filas->value();
            int val_y = ui->spinBox_plato_columnas->value();

            if(x < val_x && x >= 0 && y < val_y && y >= 0) {
                ui->comboBox_plato->addItem(nombre);

                SYSTEM->set_toolButton_css(ui->gridLayout_platos, nombre
                                           , x, y, font
                                           , color, background_color);

                QToolButton* tb = (QToolButton*)ui->gridLayout_platos->itemAtPosition(x, y)->widget();
            }
        }

        if(ui->comboBox_plato->count() > 0){

        }else{
            ui->comboBox_plato->clear();
            ui->comboBox_plato->clearEditText();
        }
    }
}
void Comprobante::insert_venta()
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
    if(ui->comboBox_operacion->currentText().compare("Venta") == 0) {
        for(int i=0; i<ui->tableWidget->rowCount(); i++){
            double cantidad = ui->tableWidget->item(i, CANTIDAD)->text().toDouble();
            double punit = ui->tableWidget->item(i, PUNIT)->text().toDouble();
            double precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
            if(precio == 0.0)
                continue;
            double total = cantidad*punit;
            bool isInt = true;

            QString().setNum(precio/punit).toInt(&isInt);

            if(isInt){
                ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(total, ' ', 2));
            }

        }
    }
    if(ui->comboBox_operacion->currentText().compare("Compra") == 0) {
        for(int i=0; i<ui->tableWidget->rowCount(); i++){
            double punit = 0.0;
            double precio = 0.0;

            ui->tableWidget->item(i, PUNIT)->setText(QString().setNum(punit, ' ', 2));
            ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(precio, ' ', 2));
        }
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
        }else{
            return;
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
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0)
        opc_documento = TICKET;

    QString nombre_persona = ui->lineEdit_nombre->text();
    nombre_persona = nombre_persona.simplified();
    nombre_persona = nombre_persona.replace("\"","");
    nombre_persona = nombre_persona.replace("'","");    

    ui->lineEdit_nombre->setText(nombre_persona);

    QString documento;

    if(opc_operacion.compare(VENTA) == 0){
        if(opc_documento.compare(BOLETA) == 0){
            documento = BOLETA;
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
                if(count++ < 3){
                    QMessageBox::warning(0, "Advertencia", "El nombre debe contener 3 letras o números como mínimo", "Aceptar");
                    return;
                }
                
                QString str_query;
                str_query += "SELECT * FROM persona WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
                QSqlQuery query;
                if(query.exec(str_query)){
                    if(!query.next()){
                        ui->lineEdit_nombre->setText(ui->lineEdit_nombre->text().toUpper());
                        str_query  = "INSERT INTO persona(cod, nombre, direccion, telefono, email, estado_item_nombre, tipo_item_nombre)";
                        str_query += "VALUES('"+ui->lineEdit_codigo->text()+"'";
                        str_query += ", '"+ui->lineEdit_nombre->text()+"'";
                        str_query += ", '"+ui->lineEdit_direccion->text()+"'";
                        str_query += ", '"+ui->lineEdit_telefono->text()+"'";
                        str_query += ", '"+ui->lineEdit_email->text()+"'";
                        str_query += ", 'Activo'";
                        str_query += ", '"+Persona::cliente_dni+"')";
                        if(!query.exec(str_query)){
                            QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                            return;
                        }
                    }else{
                        ui->lineEdit_nombre->setText(ui->lineEdit_nombre->text().toUpper());
                        str_query  = "UPDATE persona";
                        str_query += " SET nombre = '"+ui->lineEdit_nombre->text()+"'";
                        str_query += ", direccion = '"+ui->lineEdit_direccion->text()+"'";
                        str_query += ", telefono = '"+ui->lineEdit_telefono->text()+"'";
                        str_query += ", email = '"+ui->lineEdit_email->text()+"'";
                        str_query += ", estado_item_nombre = 'Activo'";
                        str_query += ", tipo_item_nombre = '"+Persona::cliente_dni+"'";
                        str_query += " WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
                    }
                }
            }else{
                ui->lineEdit_nombre->setText(ui->lineEdit_nombre->text().trimmed());
                if(ui->lineEdit_nombre->text().length() == 0)
                    ui->lineEdit_nombre->setText("CLIENTES VARIOS");
            }
            QMessageBox msgBox(this);
            msgBox.setIcon(QMessageBox::Warning);
            QFont font;
            font.setFamily("MS Shell Dlg 2");
            font.setBold(false);
            font.setPointSize(11);
            msgBox.setFont(font);
            QPushButton* bt_guardar = new QPushButton("Boleta(Enter) en "+pago);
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

            switch(ret){
            case 0:{
            }break;
            case 1:{

                return;
            }break;
            }
        }
        if(opc_documento.compare(FACTURA) == 0){
            documento = FACTURA;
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
            if(count++ < 3){
                QMessageBox::warning(0, "Advertencia", "El nombre debe contener 3 letras o números como mínimo", "Aceptar");
                return;
            }
            QString str_query;
            str_query += "SELECT * FROM persona WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
            QSqlQuery query;
            if(query.exec(str_query)){
                if(!query.next()){
                    ui->lineEdit_nombre->setText(ui->lineEdit_nombre->text().toUpper());
                    str_query  = "INSERT INTO persona(cod, nombre, direccion, telefono, email, estado_item_nombre, tipo_item_nombre)";
                    str_query += "VALUES('"+ui->lineEdit_codigo->text()+"'";
                    str_query += ", '"+ui->lineEdit_nombre->text()+"'";
                    str_query += ", '"+ui->lineEdit_direccion->text()+"'";
                    str_query += ", '"+ui->lineEdit_telefono->text()+"'";
                    str_query += ", '"+ui->lineEdit_email->text()+"'";
                    str_query += ", 'Activo'";
                    str_query += ", '"+Persona::cliente_dni+"')";
                    if(!query.exec(str_query)){
                        QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                        return;
                    }
                }else{
                    ui->lineEdit_nombre->setText(ui->lineEdit_nombre->text().toUpper());
                    str_query  = "UPDATE persona";
                    str_query += " SET nombre = '"+ui->lineEdit_nombre->text()+"'";
                    str_query += ", direccion = '"+ui->lineEdit_direccion->text()+"'";
                    str_query += ", telefono = '"+ui->lineEdit_telefono->text()+"'";
                    str_query += ", email = '"+ui->lineEdit_email->text()+"'";
                    str_query += ", estado_item_nombre = 'Activo'";
                    str_query += ", tipo_item_nombre = '"+Persona::cliente_dni+"'";
                    str_query += " WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
                }
            }
            QMessageBox msgBox(this);
            msgBox.setIcon(QMessageBox::Warning);
            QFont font;
            font.setFamily("MS Shell Dlg 2");
            font.setBold(false);
            font.setPointSize(11);
            msgBox.setFont(font);
            QPushButton* bt_guardar = new QPushButton("Factura(Enter) en " + pago);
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

            switch(ret){
            case 0:{
            }break;
            case 1:{

                return;
            }break;
            }
        }
        if(opc_documento.compare(TICKET) == 0){
            documento = TICKET;
            ui->lineEdit_nombre->setText(ui->lineEdit_nombre->text().trimmed());
            if(ui->lineEdit_nombre->text().compare("") == 0) {
                ui->lineEdit_nombre->setText("CLIENTES VARIOS");
            }else{
                ui->lineEdit_nombre->setText(ui->lineEdit_nombre->text().toUpper());
            }
        }
    }else{
        documento = TICKET;
    }


    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);
    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);

    QPushButton* bt_guardar = new QPushButton("Guardar(Enter) en " + pago);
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

    switch(ret){
    case 0:{

    }break;
    case 1:{

        return;
    }break;
    }

    QString str_query = "";
    QSqlQuery query;


    /*
    if(ui->radioButton_llevar->isChecked())
        ui->lineEdit_nombre->setText(ui->lineEdit_nombre->text()+" ¡PARA LLEVAR!");*/

    QString nombre = ui->lineEdit_nombre->text();

    nombre = nombre.replace("\"", "");
    nombre = nombre.replace("'", "");

    str_query = "INSERT INTO comprobante(serie, numero, fecha_emision";
    str_query += ", anulado, pago_item_nombre, estado_item_nombre, estado_sunat, estado_nube";
    str_query += ", operacion_item_nombre, tipo_item_nombre, nombre, direccion, delivery";
    str_query += ", delivery_estado_item_nombre, pago, vuelto, telefono, email, cajero"
", cajero_usuario_id, mozo, piso, mesa)";
    str_query += "VALUES(";
    str_query += QString() + "'" + ui->lineEdit_serie->text() + "'";
    str_query += QString() + ", '" + ui->lineEdit_numero->text() + "'";
    //if(SYSTEM->tipo_persona.compare(Persona::master) == 0){

    //}else{
        ui->dateTimeEdit_fecha_emision->setDateTime(QDateTime::currentDateTime());
    //}
    str_query += ", '" + ui->dateTimeEdit_fecha_emision->dateTime().toString("yyyy-MM-dd hh:mm:ss") + "'";
    //str_query += ", '2018-07-23'";
    str_query += QString() + ", '" + "1" + "'";
    str_query += QString() + ", '" + pago + "'";
    str_query += QString() + ", '" + "Activo" + "'";
    if(opc_operacion.compare(VENTA) == 0 && (opc_documento.compare(BOLETA) == 0 || opc_documento.compare(FACTURA) == 0)){
        str_query += QString() + ", '" + "Pendiente" + "'";        
    }else{
        str_query += QString() + ", '" + "Activo" + "'";
    }
    str_query += QString() + ", '" + "Pendiente" + "'";
    str_query += QString() + ", '" + ui->comboBox_operacion->currentText() + "'";
    str_query += QString() + ", '" + documento + "'";
    str_query += ", '" + nombre + "'";
    str_query += ", '" + ui->lineEdit_direccion->text() + "'";
    str_query += ", '" + QString().setNum(ui->doubleSpinBox_delivery->value(), ' ', 2) + "'";
    if(ui->doubleSpinBox_delivery->value() != 0.0){
        str_query += ", 'Activo'";
    }else{
        str_query += ", 'Inactivo'";
    }
    str_query += ", '" + QString().setNum(ui->doubleSpinBox_pago->value(), ' ', 1) + "'";
    str_query += ", '" + QString().setNum(ui->doubleSpinBox_vuelto->value(), ' ', 2) + "'";
    str_query += ", '" + ui->lineEdit_telefono->text() + "'";
    str_query += ", '" + ui->lineEdit_email->text() + "'";
    str_query += ", '" + ui->comboBox_cajero->currentText() + "'";
    str_query += ", '" + SYSTEM->id_usuario + "'";
    str_query += ", ''";
    str_query += ", '1'";
    str_query += ", '2'";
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

    if(ui->tableWidget->rowCount() > 0){
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            str_query += "INSERT INTO comprobante_has_producto(comprobante_id, producto_id";
            str_query += ", cantidad, precio, icbper, nombre)";
            str_query += "VALUES(";
            str_query += "(SELECT MAX(t.id) FROM comprobante AS t)";
            str_query += ", '" + ui->tableWidget->item(i, ID)->text() + "'";
            //str_query += ", '" + ui->tableWidget->item(i, UNIDAD)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, CANTIDAD)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, PRECIO)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, ICBPER)->text() + "'";
            str_query += ", '" + ui->tableWidget->item(i, NOMBRE)->text() + "'";
            str_query += ")";
            str_query += "&&END_QUERY&&";
        }
    }else{
        QMessageBox::warning(this, "Advertencia", "Ingrese productos", "Aceptar");
        return;
    }


    if(ui->comboBox_operacion->currentText().compare(VENTA) == 0){
        if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){

        }else{            
            double total = 0.0;
            QVector<QString> v_categoria, v_cantidad, v_precio, v_icbper, v_nombre, v_id;
            for(int i=0; i<ui->tableWidget->rowCount(); i++){
                QString cantidad = QString().setNum(ui->tableWidget->item(i, CANTIDAD)->text().toDouble(), ' ', 0);
                QString precio = ui->tableWidget->item(i, PRECIO)->text();
                QString icbper = ui->tableWidget->item(i, ICBPER)->text();
                QString nombre = ui->tableWidget->item(i, NOMBRE)->text();
                QString id = ui->tableWidget->item(i, ID)->text();
                QString familia_nombre = ui->tableWidget->item(i, CATEGORIA)->text();

                v_categoria.push_back(familia_nombre);
                v_cantidad.push_back(cantidad);
                v_precio.push_back(precio);
                v_icbper.push_back(icbper);
                v_nombre.push_back(nombre);
                v_id.push_back(id);
                total += precio.toDouble();
            }

            SoapSunatCall obj;

            QString str_ruc;
            if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
                // MMELGAR
                obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                obj.set_str_keyfile((char *)"mykey.pem");
                obj.set_str_password((char *)"karlatorres9");
                obj.set_str_cafile((char *)"myca.pem");
                obj.set_str_certfile((char *)"mycert.pem");
                obj.set_str_sec_username((char *)"10403999259KARLATON");
                obj.set_str_sec_password((char *)"TorresKarla1");
                str_ruc = "10403999259";
            }else{
                // MMELGAR
                obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                obj.set_str_keyfile((char *)"mykey.pem");
                obj.set_str_password((char *)"karlatorres9");
                obj.set_str_cafile((char *)"myca.pem");
                obj.set_str_certfile((char *)"mycert.pem");
                obj.set_str_sec_username((char *)"10403999259KARLOTON");
                obj.set_str_sec_password((char *)"TorresKarla1");
                str_ruc = "10403999259";
            }


            QString str_serie = ui->lineEdit_serie->text();
            QString str_numero = ui->lineEdit_numero->text();

            std::string fileName_zip = "";
            std::string fileName_xml = "";

            if(ui->comboBox_documento->currentText().compare(BOLETA) == 0){
                QString nombreCliente;
                if(ui->lineEdit_nombre->text().length() == 0){
                    nombreCliente = "CLIENTES VARIOS";
                }else{
                    nombreCliente = ui->lineEdit_nombre->text();
                }

                if(!SYSTEM->create_boleta("", ui->lineEdit_serie->text(), ui->lineEdit_numero->text()
                                          , total, ui->dateTimeEdit_fecha_emision->dateTime(), ui->lineEdit_codigo->text()
                                          , ui->lineEdit_nombre->text(), ui->lineEdit_direccion->text(), ui->lineEdit_telefono->text(), ui->lineEdit_email->text()
                                          , v_categoria, v_cantidad, v_precio
                                          , v_icbper, v_nombre, v_id)){
                    return;
                }else{
                    obj.set_str_id_signature((char *)"SignatureKG");
                    fileName_zip = QString(str_ruc+"-"+"03"+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
                    fileName_xml = QString(str_ruc+"-"+"03"+"-"+str_serie+"-"+str_numero+".XML").toStdString();
                }
            }
            // ////////////////////////////////////////////////////////////////////////////////////
            if(ui->comboBox_documento->currentText().compare(FACTURA) == 0){
                if(!SYSTEM->create_factura("", ui->lineEdit_serie->text(), ui->lineEdit_numero->text()
                                          , total, ui->dateTimeEdit_fecha_emision->dateTime(), ui->lineEdit_codigo->text()
                                          , ui->lineEdit_nombre->text(), ui->lineEdit_direccion->text(), ui->lineEdit_telefono->text(), ui->lineEdit_email->text()
                                          , v_categoria, v_cantidad, v_precio
                                          , v_icbper, v_nombre, v_id)){
                    return;
                }else{
                    obj.set_str_id_signature((char *)"SignatureSP");
                    fileName_zip = QString(str_ruc+"-"+"01"+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
                    fileName_xml = QString(str_ruc+"-"+"01"+"-"+str_serie+"-"+str_numero+".XML").toStdString();
                }

            }
            obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
            obj.set_str_zip_xml_out_filename((char *)"res.zip");
            obj.set_str_xml_file((char *)fileName_xml.c_str());

            if(obj.xmlDSig() < 0){
                QMessageBox::information(this, "Informacion", "No se puede firmar el documento","Aceptar");
                return;
            }else{

            }
            {
                QString app_dir = QCoreApplication::applicationDirPath();

                QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
                QString str_rel = "";

                if(cmp_release.compare("/release") == 0){
                    str_rel = "/release";

                }

                app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
                app_dir.replace("/","\\");
                QString str_zip_dir = "\"" + app_dir + "\\"+QString(fileName_zip.c_str())+"\"";

                QString command = "\"c:\\Program Files\\7-Zip\\7z.exe\" a -tzip"
                                  " "+str_zip_dir+" "+QString(fileName_xml.c_str());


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
        }
    }

    str_query += "SELECT MAX(id) FROM comprobante";
    str_query += "&&END_QUERY&&";

    SYSTEM->multiple_query(str_query);

    SYSTEM->start_transaction();
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        query.next();
        comprobanteID = query.value(0).toString();

        int int_commit = -1;

        if(ui->comboBox_operacion->currentText().compare(EGRESOS) == 0){
            SYSTEM->commit();
            int_commit = 0;
            clear_form();
            int numero = ui->lineEdit_numero->text().toInt();
            ui->lineEdit_numero->setText(QString().setNum(numero+1));
        }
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
                ui->pushButton_imprimir->click();
                clear_form();
                ui->lineEdit_numero->setText(QString().setNum(ui->lineEdit_numero->text().toInt()+1));
            }
            if(ui->comboBox_documento->currentText().compare(BOLETA) == 0){
                SYSTEM->commit();


                if(ui->checkBox_icbper->isChecked()){
                    ui->checkBox_icbper->setChecked(false);
                    ui->checkBox_icbper->setChecked(true);
                }
                ui->pushButton_imprimir->click();
                clear_form();

                int_commit = 0;

                ui->lineEdit_numero->setText(QString().setNum(ui->lineEdit_numero->text().toInt()+1));
            }
            // ////////////////////////////////////////////////////////////////////////////////////
            if(ui->comboBox_documento->currentText().compare(FACTURA) == 0){
                SYSTEM->commit();                

                if(ui->checkBox_icbper->isChecked()){
                    ui->checkBox_icbper->setChecked(false);
                    ui->checkBox_icbper->setChecked(true);
                }

                ui->pushButton_imprimir->click();
                clear_form();

                int_commit = 0;                                              

                ui->lineEdit_numero->setText(QString().setNum(ui->lineEdit_numero->text().toInt()+1));
            }
        }
        ui->checkBox_icbper->setChecked(false);
        if(int_commit == -1)
            SYSTEM->rollback();
    }else{
        SYSTEM->rollback();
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
    str_query = "SELECT SUM(com_h_pla.precio)/SUM(com_h_pla.cantidad), plato.descripcion FROM plato plato";
    str_query += " JOIN comprobante_has_plato com_h_pla ON plato.nombre = com_h_pla.plato_nombre";
    str_query += " JOIN comprobante com ON com.id = com_h_pla.comprobante_id";
    str_query += " WHERE plato.nombre = '"+arg1+"'";
    str_query += " AND com_h_pla.unidad_item_nombre = 'UND'";
    str_query += " ORDER BY com.fecha_emision DESC";
    str_query += " LIMIT 1";*/
    str_query  = "SELECT producto.precio, producto.nombre, producto.id";
    str_query += " FROM producto";
    str_query += " WHERE producto.nombre = '"+arg1+"'";
    str_query += " AND producto.familia_id = (SELECT t.id FROM familia t WHERE t.nombre = '"+ui->comboBox_familia->currentText()+"'";
    str_query += " AND t.operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"')";
    str_query += " AND producto.operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"'";
    str_query += QString() + " AND producto.estado_item_nombre = '"+ACTIVO+"' LIMIT 1";

    if(query.exec(str_query)){
        QString precio = "0.0", descripcion, id, nombre_alias, id_2;
        if(query.next()){
            QString categoria = ui->comboBox_familia->currentText();
            if(ui->checkBox_aumentar1->isChecked()){
                if(categoria.compare("ESPECIALES") == 0 || categoria.compare("EXTRAS 1") == 0 || categoria.compare("EXTRAS 2") == 0){
                    precio = QString().setNum(query.value(0).toDouble()+1.0, ' ', 2);
                }else{
                    precio = QString().setNum(query.value(0).toDouble(), ' ', 2);
                }
            }else{
                precio = QString().setNum(query.value(0).toDouble(), ' ', 2);
            }
            //precio = QString().setNum(query.value(0).toDouble(), ' ', 2);
            descripcion = query.value(1).toString();
            id = query.value(2).toString();

            if(precio.toDouble() == 0.0){
                //return;
            }

        }else{
            return;
        }

        disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));



        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(id.compare(ui->tableWidget->item(i, ID)->text()) == 0){
                double cant = ui->tableWidget->item(i, CANTIDAD)->text().toDouble();
                ui->tableWidget->item(i,  CANTIDAD)->setText(QString().setNum(cant+1));

                double d_precio = precio.toDouble();
                ui->tableWidget->item(i, PUNIT)->setText(QString().setNum(d_precio, ' ', 2));
                cant++;
                d_precio *= cant;

                ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(d_precio, ' ', 2));

                double total = 0.0;
                for(int i = 0; i < ui->tableWidget->rowCount(); i++){
                    double d_precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
                    total += d_precio;
                }
                ui->doubleSpinBox_total->setValue(total);

                if(ui->checkBox_icbper->isChecked()){
                    ui->checkBox_icbper->setChecked(false);
                    ui->checkBox_icbper->setChecked(true);
                }
                if(arg1.compare("Bolsa") == 0){
                    ui->checkBox_icbper->setChecked(!ui->checkBox_icbper->isChecked());
                    ui->checkBox_icbper->setChecked(!ui->checkBox_icbper->isChecked());
                }                                                

                connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                           , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

                return;
            }
        }

        int rowCount = ui->tableWidget->rowCount();
        ui->tableWidget->setRowCount(rowCount+1);

        QTableWidgetItem* item_desc = new QTableWidgetItem(arg1);
        QTableWidgetItem* item_unidad = new QTableWidgetItem("UND");
        QTableWidgetItem* item_cant = new QTableWidgetItem("1");
        QTableWidgetItem* item_precio = new QTableWidgetItem("0.00");
        QTableWidgetItem* item_descripcion = new QTableWidgetItem("");
        QTableWidgetItem* item_id = new QTableWidgetItem("");
        QTableWidgetItem* item_categoria = new QTableWidgetItem(ui->comboBox_familia->currentText());
        QTableWidgetItem* item_icbper;
        QTableWidgetItem* item_punit = new QTableWidgetItem("0.00");
        if(arg1.compare("Bolsa")==0)
            item_icbper = new QTableWidgetItem("0.10");
        else
            item_icbper = new QTableWidgetItem("0.00");
        /*
        if(ui->radioButton_llevar->isChecked()){
            if(ui->comboBox_familia->currentText().compare("Pollo a la Brasa") == 0
                    || ui->comboBox_familia->currentText().compare("Pollo Broaster") == 0
                    || ui->comboBox_familia->currentText().compare("Parrilladas") == 0
                    || ui->comboBox_familia->currentText().compare("Criollo") == 0)
                item_icbper->setText("0.10");
        }*/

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
        ui->tableWidget->setItem(rowCount, PUNIT, item_punit);
        item_punit->setText(precio_final);
        ui->tableWidget->item(rowCount, PUNIT)->setFlags(Qt::ItemIsSelectable
                                                        | Qt::ItemIsEnabled);

        QString descripcion_final = descripcion;
        item_descripcion->setText(descripcion_final);
        ui->tableWidget->setItem(rowCount, DESCRIPCION_PLATO, item_descripcion);

        item_id->setText(id);
        ui->tableWidget->setItem(rowCount, ID, item_id);

        ui->tableWidget->setItem(rowCount, CATEGORIA, item_categoria);

        ui->tableWidget->setItem(rowCount, ICBPER, item_icbper);
        ui->tableWidget->item(rowCount, ICBPER)->setFlags(Qt::ItemIsSelectable
                                                     | Qt::ItemIsEnabled);


        if(ui->checkBox_icbper->isChecked()){
            ui->checkBox_icbper->setChecked(false);
            ui->checkBox_icbper->setChecked(true);
        }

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
    select_platos(ui->comboBox_familia->currentText());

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
    //return;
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

    switch(ret){
    case 0:{
        disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
        for(int i=0; i<ui->tableWidget->rowCount(); i++){
            ui->tableWidget->item(i, PRECIO)->setText("0.0");
        }
        ui->doubleSpinBox_total->setValue(0.0);
        connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    }break;
    case 1:{
        return;
    }break;
    }
    insert_venta();
}
void Comprobante::showEvent(QShowEvent *event)
{
    event->accept();

    afterShow = true;    

    select_cajero();
    //if(isMaximized()){


        QString str_query = "";
        QSqlQuery query;

        str_query += "SELECT splitter_1, splitter_2, splitter_3";
        str_query += ", familia_filas, familia_columnas";
        str_query += ", plato_filas, plato_columnas, clave_wifi, fondo_tapiz FROM datos";


        if(query.exec(str_query)){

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
            qDebug()<<"query bad"<<endl;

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
            //qDebug() << resizeEv->size()<<endl;
            //qDebug()<<this->size().height()<<endl;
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
            }

            return true;
        }
        if(event->type() == QEvent::ApplicationStateChange){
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
                ui->doubleSpinBox_pago->setFocus(Qt::TabFocusReason);
                ui->doubleSpinBox_pago->selectAll();
                return true;
            }break;
            case Qt::Key_Enter:{
                ui->doubleSpinBox_pago->setFocus(Qt::TabFocusReason);
                ui->doubleSpinBox_pago->selectAll();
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

    double cantidad_total = 0.0, icbper_total = 0.0;
    for(int i=0; i<ui->tableWidget->rowCount(); i++){
        double cantidad = ui->tableWidget->item(i, CANTIDAD)->text().toDouble();
        double icbper = cantidad*0.1;
        QString categoria = ui->tableWidget->item(i, CATEGORIA)->text();
        if(categoria.compare("Pollo a la Brasa") == 0
                || categoria.compare("Pollo Broaster") == 0
                || categoria.compare("Parrilladas") == 0
                || categoria.compare("Criollo") == 0){
            cantidad_total += cantidad;
            icbper_total += icbper;
            //ui->tableWidget->item(i, ICBPER)->setText(QString().setNum(icbper, ' ', 2));
        }
    }
    if(cantidad_total != 0.0){

        QString arg1 = "Bolsa";
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(arg1.compare(ui->tableWidget->item(i, NOMBRE)->text()) == 0){
                double cant = cantidad_total;
                ui->tableWidget->item(i,  CANTIDAD)->setText(QString().setNum(cant));
                double d_precio = icbper_total;
                qDebug()<<cant<<endl;
                qDebug()<<d_precio<<endl;
                ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(d_precio, ' ', 2));
                ui->tableWidget->item(i, ICBPER)->setText(QString().setNum(d_precio, ' ', 2));

                /*if(ui->radioButton_llevar->isChecked()){
                    if(ui->comboBox_familia->currentText().compare("Pollo a la Brasa") == 0
                            || ui->comboBox_familia->currentText().compare("Pollo Broaster") == 0
                            || ui->comboBox_familia->currentText().compare("Parrilladas") == 0
                            || ui->comboBox_familia->currentText().compare("Criollo") == 0)
                        ui->tableWidget->item(i, ICBPER)->setText(QString().setNum(cant*0.10, ' ', 2));
                }*/

            }
        }
    }else{
        QString arg1 = "Bolsa";
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(arg1.compare(ui->tableWidget->item(i, NOMBRE)->text()) == 0){
                ui->tableWidget->removeRow(i);
            }
        }
    }

    double total = 0.0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        double precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
        total += precio;
    }
    ui->doubleSpinBox_total->setValue(total);

    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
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
    if(ui->comboBox_familia->currentText().compare("ICBPER") == 0)
        return;
    on_comboBox_plato_activated(toolB->text());
    //if(toolB->text().compare("Pollo con gaseosa", Qt::CaseInsensitive) == 0)
       //on_comboBox_plato_activated("1 1/2 Litro Escocesa");
}

void Comprobante::on_tableWidget_itemChanged(QTableWidgetItem *item)
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    if(item->column() == CANTIDAD){
        if(item->text().toDouble() == 0.0){
            ui->tableWidget->item(item->row(), CANTIDAD)->setText("1");
        }
        QString str_query = "";
        QSqlQuery query;
        QString id = ui->tableWidget->item(item->row(), ID)->text();
        str_query  = "SELECT producto.precio";
        str_query += " FROM producto";
        str_query += " WHERE producto.id = '"+id+"'";
        str_query += " AND producto.familia_id = (SELECT t.id FROM familia t WHERE t.nombre = '"+ui->comboBox_familia->currentText()+"'";
        str_query += " AND t.operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"')";
        str_query += " AND producto.operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"'";
        str_query += QString() + " AND producto.estado_item_nombre = '"+ACTIVO+"'";

        if(ui->checkBox_icbper->isChecked()){
            ui->checkBox_icbper->setChecked(false);
            ui->checkBox_icbper->setChecked(true);
        }
        qDebug()<<str_query<<endl;
        if(query.exec(str_query)){
            QString precio = "0.00";
            if(query.next()){
                precio = QString().setNum(query.value(0).toDouble(), ' ', 2);

                double p_total = precio.toDouble();
                double cantidad = item->text().toDouble();
                double new_p_total = p_total*cantidad;
                ui->tableWidget->item(item->row(), PRECIO)->setText(QString().setNum(new_p_total, ' ', 2));

            }else{

            }
        }

        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            double precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
            total += precio;
        }
        ui->doubleSpinBox_total->setValue(total);
    }
    if(item->column() == PRECIO){
        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            double precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
            total += precio;
        }
        qDebug()<<total<<endl;
        ui->doubleSpinBox_total->setValue(total);
    }

    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
}

void Comprobante::on_doubleSpinBox_pago_valueChanged(double arg1)
{
    double pago = arg1;
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total - ui->doubleSpinBox_delivery->value();

    ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_doubleSpinBox_total_valueChanged(double arg1)
{
    /*
    double pago = ui->doubleSpinBox_pago->value();
    double total = arg1;
    double vuelto = pago - total - ui->doubleSpinBox_delivery->value();

    qDebug()<<pago<<" "<<total<<" "<<vuelto<<endl;
    ui->doubleSpinBox_vuelto->setValue(vuelto);*/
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
    /*
    if(ui->lineEdit_nombre->text().compare("") == 0) {
        QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
        return;
    }*/

    if(ui->tableWidget->rowCount() == 0){
        QMessageBox::warning(this, "Advertencia", "No hay detalle en la venta.", "Aceptar");
        return;
    }

    QFile file("print_epson.dat");
    file.remove();
    if (!file.open(QFile::WriteOnly)) {
        return;
    }
    QDataStream out(&file);
    out.setVersion(QDataStream::Qt_4_8);

    // INITIALIZE PRINTER
    out << (qint64)0x00001B40;

    // DLE ENQ
    out << (qint64)0x00100502;

    // SELECT CHARACTER CODE TABLE PC850 MULTILINGUAL
    //out << (qint64)0x001B7402;

    //SYSTEM->insertImage(out, "npedido_agustina.png");
    /*
    for(int j = 0; j < 4; j++){
        out<<(qint64)0x0A;
    }*/

    //SYSTEM->epson_lineFeed(out);
    QString llevar;
    if(ui->radioButton_llevar->isChecked()){
        llevar = QString(QChar(0x001D))+QString(QChar(0x2110))+"       \"LLEVAR\"      "+QString(QChar(0x001D))+QString(QChar(0x2100));
        //SYSTEM->centerText(llevar, 42);
    }else{
        llevar = QString(QChar(0x001D))+QString(QChar(0x2110))+"       \"EN MESA\"     "+QString(QChar(0x001D))+QString(QChar(0x2100));
    }
    SYSTEM->epson_printText(out, llevar);

    QVector<QString> centerTexts;

    QString operacion = ui->comboBox_operacion->currentText();
    QString documento = ui->comboBox_documento->currentText();

    if(documento.compare("Pre-Venta") == 0){
        //out << (qint64)0x001B4501;
        if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
            // MORENA CAYMA
            centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"CHOCOLLATA"+QString(QChar(0x001B))+QString(QChar(0x4500)));
            //out << (qint64)0x001B4500;

        }else{
            // AGUSTINA MIRAFLORES
            centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"CHOCOLLATA"+QString(QChar(0x001B))+QString(QChar(0x4500)));
        }
        centerTexts.push_back("                                          ");
    }else{
        if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
            centerTexts.push_back("RUC: 20603780923");
            //out << (qint64)0x001B4501;
            centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"CHOCOLLATA"+QString(QChar(0x001B))+QString(QChar(0x4500)));
            //out << (qint64)0x001B4500;
            centerTexts.push_back("Direccion: AV. EJERCITO N°913");
            centerTexts.push_back("RES. QUINTA GAMERO");
            centerTexts.push_back("(CRUCE AV. EJERCITO CON AV. CAYMA)");
            centerTexts.push_back("AREQUIPA - AREQUIPA - CAYMA");
            centerTexts.push_back("                                          ");
        }else{
            centerTexts.push_back("RUC: 20605340360");
            //out << (qint64)0x001B4501;
            centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"CHOCOLLATA"+QString(QChar(0x001B))+QString(QChar(0x4500)));
            //out << (qint64)0x001B4500;
            centerTexts.push_back("Direccion: AV. SAN MARTIN NRO. 701");
            centerTexts.push_back("(ESQUINA AVENIDA PROGRESO-PARQUE MAYTA CA)");
            centerTexts.push_back("AREQUIPA - AREQUIPA - MIRAFLORES");
            centerTexts.push_back("                                          ");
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
    if(SYSTEM->name_usuario.compare("mañana", Qt::CaseInsensitive) == 0)
        turno = "TURNO MAÑANA";
    if(SYSTEM->name_usuario.compare("tarde", Qt::CaseInsensitive) == 0)
        turno = "TURNO TARDE";
    if(SYSTEM->name_usuario.compare("noche", Qt::CaseInsensitive) == 0)
        turno = "TURNO NOCHE";
    centerTexts.push_back(turno + " " + ui->comboBox_cajero->currentText());
    centerTexts.push_back("                                          ");

    if(documento.compare("Pre-Venta") == 0){
        //centerTexts.push_back("");
        //centerTexts.push_back("                                          ");
        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        if(countPrints == 1)
            centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);
        if(ui->lineEdit_codigo->text().length() == 8){
            centerTexts.push_back("DNI: "+ui->lineEdit_codigo->text());
        }
        if(ui->lineEdit_codigo->text().length() == 11){
            centerTexts.push_back("RUC: " + ui->lineEdit_codigo->text());
        }
        //ui->radioButton_llevar->isChecked();
        QString nombre = "Nombre: " + ui->lineEdit_nombre->text();
        SYSTEM->epson_vector_text(centerTexts, nombre, 42);
    }
    if(documento.compare("Boleta") == 0){
        centerTexts.push_back("BOLETA ELECTRONICA");
        centerTexts.push_back("                                          ");
        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);
        if(ui->lineEdit_codigo->text().length() == 8){
            centerTexts.push_back("DNI: "+ui->lineEdit_codigo->text());
        }        
        //ui->radioButton_llevar->isChecked();
        QString nombre = "Nombre: " + ui->lineEdit_nombre->text();
        SYSTEM->epson_vector_text(centerTexts, nombre, 42);
    }
    if(documento.compare("Factura") == 0){
        centerTexts.push_back("FACTURA ELECTRONICA");
        centerTexts.push_back("                                          ");
        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);

        centerTexts.push_back("RUC: " + ui->lineEdit_codigo->text());

        QString nombre = "Razon S.: " + ui->lineEdit_nombre->text();
        SYSTEM->epson_vector_text(centerTexts, nombre, 42);
    }

    QString direccion;
    if(documento.compare("Pre-Venta") != 0){
        direccion = "Direccion: " + ui->lineEdit_direccion->text();
        SYSTEM->epson_vector_text(centerTexts, direccion, 42);
    }else{
        direccion = "";
    }
    //if(countPrints == 2)


    centerTexts.push_back("                                          ");

    centerTexts.push_back("Fecha: " + ui->dateTimeEdit_fecha_emision->date().toString("dd/MM/yyyy")
    +" "+"Hora: " + ui->dateTimeEdit_fecha_emision->time().toString("hh:mm:ss"));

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
    bool hasParrilla = false;
    double val_cantidad = 0.0, val_p_total = 0.0;
    //SYSTEM->epson_lineFeed(out);
    double total = ui->doubleSpinBox_total->value(), igv = 0.18;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        QString categoria = ui->tableWidget->item(i, CATEGORIA)->text();
        //if(categoria.compare("bebidas", Qt::CaseInsensitive) != 0) continue;
        QString cantidad = ui->tableWidget->item(i, CANTIDAD)->text();
        QString unidad = ui->tableWidget->item(i, UNIDAD)->text();
        QString descripcion = ui->tableWidget->item(i, NOMBRE)->text();

        QString p_total = ui->tableWidget->item(i, PRECIO)->text();

        SYSTEM->align_left(cantidad, 10);
        SYSTEM->align_left(unidad, 8);
        SYSTEM->align_left(descripcion, 49);
        SYSTEM->justified(p_total, 13);

        QString text = cantidad + unidad
                + descripcion + "    "
                + p_total;
        SYSTEM->epson_printText(out, text);
    }

    double val_icbper = 0.0;
    for(int i=0; i<ui->tableWidget->rowCount(); i++)
        val_icbper += ui->tableWidget->item(i, ICBPER)->text().toDouble();

    QString str_st = QString().setNum(total / (1.0 + igv), ' ', 2);
    SYSTEM->justified(str_st, 6);
    QString str_i = QString().setNum(total / (1.0 + igv) * igv, ' ', 2);
    SYSTEM->justified(str_i, 6);
    QString str_icbper_valtext = QString().setNum(val_icbper, ' ', 2);
    SYSTEM->justified(str_icbper_valtext, 6);

    QString str_t;

    str_t = QString().setNum(total+val_icbper, ' ', 2);
    SYSTEM->justified(str_t, 6);

    QString str_d = QString().setNum(ui->doubleSpinBox_delivery->value(), ' ', 2);
    SYSTEM->justified(str_d, 6);
    QString str_v = QString().setNum(ui->doubleSpinBox_vuelto->value(), ' ', 2);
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
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") != 0 && ui->comboBox_documento->currentText().compare("Boleta") != 0){
        totales.push_back(str_sub_total);
        totales.push_back(str_igv);
        totales.push_back(str_icbper);
    }
    totales.push_back(QString(QChar(0x001B))+QString(QChar(0x4501)) + str_total + QString(QChar(0x001B))+QString(QChar(0x4500)));
    totales.push_back("------------------------");
    totales.push_back(str_delivery);
    totales.push_back(str_vuelto);

    QString forma_de_pago = QString("Forma de Pago:" + pago.toUpper());
    totales.push_back(SYSTEM->centerText(forma_de_pago, 42));
    //totales.push_back(" ");
    //QString clave_wifi = "*** Clave Wifi: " + clave + " ***";
    //totales.push_back(SYSTEM->centerText(clave_wifi, 42));

    SYSTEM->rightTexts(totales, 42);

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
    if(pago.compare("A TITULO GRATUITO", Qt::CaseInsensitive) == 0){
        SYSTEM->epson_printText(out, "Obs: Esta venta es tranferencia gratuita.");
        SYSTEM->epson_lineFeed(out);
    }
    if(ui->comboBox_operacion->currentText().compare(VENTA) == 0 && (ui->comboBox_documento->currentText().compare(BOLETA) == 0 || ui->comboBox_documento->currentText().compare(FACTURA) == 0)){
        SYSTEM->epson_printText(out, SYSTEM->centerText(digestValue, 42));
    }
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Para descargar su comprobante"), 42));
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Ingrese a \"www.elpolloleal.com\""), 42));
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Programador de Sistemas: 953627684"), 42));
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

    file.close();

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
    if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
        // BENITA CAYMA
        lpt_print = "\"\\\\localhost\\EPSON TM-T88V Receipt5\"";
    }else{
        // AGUSTINA MIRAFLORES
        lpt_print = "\"\\\\localhost\\EPSON TM-T88V Receipt\"";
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

    QProcess::execute(command);
    if(countPrints == 2){
        clear_form();
        countPrints = 0;
    }
}
void Comprobante::print_epson_tm20ii()
{
    if(ui->tableWidget->rowCount() == 0){
        QMessageBox::warning(this, "Advertencia", "No hay detalle en la venta.", "Aceptar");
        return;
    }
    QString operacion = ui->comboBox_operacion->currentText();
    QString documento = ui->comboBox_documento->currentText();
    QFile file;
    if(documento.compare("Pre-Venta") == 0){
        file.setFileName("print_epson_preventa.dat");
    }else{
        file.setFileName("print_epson_comprobante.dat");
    }
    file.remove();
    if (!file.open(QFile::WriteOnly)) {
        return;
    }
    QDataStream out(&file);
    out.setVersion(QDataStream::Qt_4_8);

    // INITIALIZE PRINTER
    out << (qint64)0x00001B40;

    // DLE ENQ
    out << (qint64)0x00100502;

    // SELECT CHARACTER CODE TABLE PC850 MULTILINGUAL
    //out << (qint64)0x001B7402;

    //SYSTEM->insertImage(out, "npedido_agustina.png");
    /*
    for(int j = 0; j < 4; j++){
        out<<(qint64)0x0A;
    }*/

    //SYSTEM->epson_lineFeed(out);
    /*QString llevar;

    if(ui->radioButton_llevar->isChecked()){
        llevar = QString(QChar(0x001D))+QString(QChar(0x2110))+"         \"LLEVAR\"       "+QString(QChar(0x001D))+QString(QChar(0x2100));
        //SYSTEM->centerText(llevar, 42);
    }else{
        llevar = QString(QChar(0x001D))+QString(QChar(0x2110))+"         \"EN MESA\"      "+QString(QChar(0x001D))+QString(QChar(0x2100));
    }
    SYSTEM->epson_printText(out, llevar);*/

    QVector<QString> centerTexts;



    if(documento.compare("Pre-Venta") == 0){
        //out << (qint64)0x001B4501;
        if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
            // MORENA CAYMA
            centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"CHOCOLLATA"+QString(QChar(0x001B))+QString(QChar(0x4500)));
            //out << (qint64)0x001B4500;

        }else{
            // AGUSTINA MIRAFLORES
            centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"CHOCOLLATA"+QString(QChar(0x001B))+QString(QChar(0x4500)));
        }
        centerTexts.push_back("                                                ");
    }else{
        if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
            centerTexts.push_back("RUC: 10403999259");
            //out << (qint64)0x001B4501;
            centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"CHOCOLLATA"+QString(QChar(0x001B))+QString(QChar(0x4500)));
            //out << (qint64)0x001B4500;
            centerTexts.push_back("De: Torres Galarza Patricia Karla");
            centerTexts.push_back("Direccion: Calle Viena 402 Urb. Santa Rosa");
            centerTexts.push_back("AREQUIPA - AREQUIPA - MARIANO MELGAR");
            centerTexts.push_back("                                                ");
        }else{
            centerTexts.push_back("RUC: 10403999259");
            //out << (qint64)0x001B4501;
            centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"CHOCOLLATA"+QString(QChar(0x001B))+QString(QChar(0x4500)));
            //out << (qint64)0x001B4500;
            centerTexts.push_back("De: Torres Galarza Patricia Karla");
            centerTexts.push_back("Direccion: AV. LAMBRAMANI 221");
            centerTexts.push_back("AREQUIPA - AREQUIPA - AREQUIPA");
            centerTexts.push_back("                                                ");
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
    if(SYSTEM->name_usuario.compare("mañana", Qt::CaseInsensitive) == 0)
        turno = "TURNO ";
    if(SYSTEM->name_usuario.compare("tarde", Qt::CaseInsensitive) == 0)
        turno = "TURNO ";
    if(SYSTEM->name_usuario.compare("noche", Qt::CaseInsensitive) == 0)
        turno = "TURNO ";
    centerTexts.push_back(turno + " " + ui->comboBox_cajero->currentText());
    centerTexts.push_back("                                                ");

    if(documento.compare("Pre-Venta") == 0){
        //centerTexts.push_back("");
        //centerTexts.push_back("                                          ");
        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        //if(countPrints == 1)
            centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);
        if(ui->lineEdit_codigo->text().length() == 8){
            centerTexts.push_back("DNI: "+ui->lineEdit_codigo->text());
        }
        if(ui->lineEdit_codigo->text().length() == 11){
            centerTexts.push_back("RUC: " + ui->lineEdit_codigo->text());
        }
        //ui->radioButton_llevar->isChecked();
        QString nombre = "Nombre: " + ui->lineEdit_nombre->text();
        SYSTEM->epson_vector_text(centerTexts, nombre, 48);
    }
    if(documento.compare("Boleta") == 0){
        centerTexts.push_back("BOLETA ELECTRONICA");
        centerTexts.push_back("                                                ");
        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);
        if(ui->lineEdit_codigo->text().length() == 8){
            centerTexts.push_back("DNI: "+ui->lineEdit_codigo->text());
        }
        //ui->radioButton_llevar->isChecked();
        QString nombre = "Nombre: " + ui->lineEdit_nombre->text();
        SYSTEM->epson_vector_text(centerTexts, nombre, 48);
    }
    if(documento.compare("Factura") == 0){
        centerTexts.push_back("FACTURA ELECTRONICA");
        centerTexts.push_back("                                                ");
        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);

        centerTexts.push_back("RUC: " + ui->lineEdit_codigo->text());

        QString nombre = "Razon S.: " + ui->lineEdit_nombre->text();
        SYSTEM->epson_vector_text(centerTexts, nombre, 48);
    }

    QString direccion;
    if(documento.compare("Pre-Venta") != 0){
        direccion = "Direccion: " + ui->lineEdit_direccion->text();
        SYSTEM->epson_vector_text(centerTexts, direccion, 48);
    }else{
        direccion = "";
    }
    //if(countPrints == 2)


    centerTexts.push_back("                                                ");

    centerTexts.push_back("Fecha: " + ui->dateTimeEdit_fecha_emision->date().toString("dd/MM/yyyy")
    +" "+"Hora: " + ui->dateTimeEdit_fecha_emision->time().toString("hh:mm:ss"));

    centerTexts.push_back("================================================");
    centerTexts.push_back("Cant      Unidad  Descripcion                   ");
    centerTexts.push_back("                             P.Total(S/.)       ");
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
    bool hasParrilla = false;
    double val_cantidad = 0.0, val_p_total = 0.0;
    //SYSTEM->epson_lineFeed(out);
    double total = ui->doubleSpinBox_total->value(), igv = 0.18;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        QString categoria = ui->tableWidget->item(i, CATEGORIA)->text();
        //if(categoria.compare("bebidas", Qt::CaseInsensitive) != 0) continue;
        QString cantidad = ui->tableWidget->item(i, CANTIDAD)->text();
        QString unidad = ui->tableWidget->item(i, UNIDAD)->text();
        QString descripcion = ui->tableWidget->item(i, NOMBRE)->text();

        QString p_total = ui->tableWidget->item(i, PRECIO)->text();

        SYSTEM->align_left(cantidad, 10);
        SYSTEM->align_left(unidad, 8);
        SYSTEM->align_left(descripcion, 55);
        SYSTEM->justified(p_total, 13);

        QString text = cantidad + unidad
                + descripcion + "          "
                + p_total;
        SYSTEM->epson_printText(out, text);
    }

    double val_icbper = 0.0;
    for(int i=0; i<ui->tableWidget->rowCount(); i++)
        val_icbper += ui->tableWidget->item(i, ICBPER)->text().toDouble();

    QString str_st = QString().setNum(total / (1.0 + igv), ' ', 2);
    SYSTEM->justified(str_st, 6);
    QString str_i = QString().setNum(total / (1.0 + igv) * igv, ' ', 2);
    SYSTEM->justified(str_i, 6);
    QString str_icbper_valtext = QString().setNum(val_icbper, ' ', 2);
    SYSTEM->justified(str_icbper_valtext, 6);

    QString str_t;

    str_t = QString().setNum(total+val_icbper, ' ', 2);
    SYSTEM->justified(str_t, 6);

    QString str_d = QString().setNum(ui->doubleSpinBox_delivery->value(), ' ', 2);
    SYSTEM->justified(str_d, 6);
    QString str_v = QString().setNum(ui->doubleSpinBox_vuelto->value(), ' ', 2);
    SYSTEM->justified(str_v, 6);
    SYSTEM->justified(str_t, 13);
    QString str_sub_total = "Sub-Total(S/.): " + str_st;
    QString str_igv = "IGV(S/.): " + str_i;
    QString str_icbper = "ICBPER(S/.): " + str_icbper_valtext;
    QString str_total = "Total(S/.): " + str_t;
    QString str_delivery = "Delivery(S/.): " + str_d;
    QString str_vuelto = "Vuelto(S/.): " + str_v;
    QVector<QString> totales;
    totales.push_back("------------------------");
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") != 0 && ui->comboBox_documento->currentText().compare("Boleta") != 0){
        totales.push_back(str_sub_total);
        totales.push_back(str_igv);
        totales.push_back(str_icbper);
    }
    totales.push_back(QString(QChar(0x001B))+QString(QChar(0x4501)) + str_total + QString(QChar(0x001B))+QString(QChar(0x4500)));
    totales.push_back("------------------------");
    totales.push_back(str_delivery);
    totales.push_back(str_vuelto);

    QString forma_de_pago = QString("Forma de Pago:" + this->pago.toUpper());
    totales.push_back(SYSTEM->centerText(forma_de_pago, 48));
    //totales.push_back(" ");
    //QString clave_wifi = "*** Clave Wifi: " + clave + " ***";
    //totales.push_back(SYSTEM->centerText(clave_wifi, 42));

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
    if(pago.compare("A TITULO GRATUITO", Qt::CaseInsensitive) == 0){
        SYSTEM->epson_printText(out, "Obs: Esta venta es tranferencia gratuita.");
        SYSTEM->epson_lineFeed(out);
    }
    if(ui->comboBox_operacion->currentText().compare(VENTA) == 0 && (ui->comboBox_documento->currentText().compare(BOLETA) == 0 || ui->comboBox_documento->currentText().compare(FACTURA) == 0)){
        SYSTEM->epson_printText(out, SYSTEM->centerText(digestValue, 48));
    }
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Para descargar su comprobante"), 42));
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Ingrese a \"www.elpolloleal.com\""), 42));
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Programador de Sistemas: 953627684"), 42));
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

    file.close();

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
    if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
        // BENITA CAYMA
        lpt_print = "\"\\\\localhost\\EPSON TM-T20II (1)\"";
    }else{
        // AGUSTINA MIRAFLORES
        lpt_print = "\"\\\\localhost\\POS-D\"";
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

    QProcess::execute(command);
    if(countPrints == 2){
        clear_form();
        countPrints = 0;
    }
}
void Comprobante::on_comboBox_familia_currentTextChanged(const QString &arg1)
{
    on_comboBox_familia_activated(arg1);
}

void Comprobante::on_pushButton_imageLogo_clicked()
{
    if(SYSTEM->tipo_persona.compare(Persona::master) == 0 || SYSTEM->tipo_persona.compare(Persona::administrador) == 0){
        ConfigGeneral* w = new ConfigGeneral;
        w->setAttribute(Qt::WA_DeleteOnClose);

        w->setFondoTapiz(fondoTapiz);
        w->setOperacion(ui->comboBox_operacion->currentText());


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


    connect(w, SIGNAL(closing()), this, SLOT(on_configGeneral_closing()));
    w->showMaximized();
    */
}

void Comprobante::on_configGeneral_closing()
{
    ConfigGeneral* w = (ConfigGeneral*) sender();

    this->clave = w->getClave();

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


    double pago = arg1.toDouble();
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total;

    ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_lineEdit_pago_textChanged(const QString &arg1)
{


    double pago = arg1.toDouble();
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total;

    ui->doubleSpinBox_vuelto->setValue(vuelto);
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

    if(cmp_release.compare("/release") == 0){
        str_rel = "/release";

    }

    app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
    app_dir.replace("/","\\");

    app_dir = "\"" + app_dir + "\"\\" + fileName + "";

    //QString command = ""+ save_app_dir + "/chp.exe cmd.exe /C " + app_dir;
    //QString command = "cmd.exe /C " + app_dir;
    QString command = "cmd.exe /b cmd.exe /c " + app_dir;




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


            if(confirmado){
                for(int i=0; i<ui->tableWidget->rowCount(); i++){
                    ui->tableWidget->item(i, PRECIO)->setFlags(Qt::ItemIsEnabled
                                                               |Qt::ItemIsSelectable
                                                               |Qt::ItemIsEditable);
                }
                delete ap;
            }else{
                disconnect(ui->checkBox_habilitarEdicion, SIGNAL(stateChanged(int)), this, SLOT(on_checkBox_habilitarEdicion_stateChanged(int)));
                ui->checkBox_habilitarEdicion->setCheckState(Qt::Unchecked);
                connect(ui->checkBox_habilitarEdicion, SIGNAL(stateChanged(int)), this, SLOT(on_checkBox_habilitarEdicion_stateChanged(int)));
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
        QSqlQuery query;
        QString str_query = "";
        str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
        str_query += QString()+" WHERE operacion_item_nombre = '"+COMPRA"' AND tipo_item_nombre = '"+TICKET+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query<<endl;
        if(query.exec(str_query)){
            if(query.next()){
                ui->lineEdit_serie->setText(query.value(0).toString());
                ui->lineEdit_numero->setText(query.value(1).toString());
            }else{
                ui->lineEdit_serie->setText("T001");
                ui->lineEdit_numero->setText("1");
            }
        }
    }
    if(arg1.compare("Venta") == 0){
        ui->comboBox_documento->addItem("Boleta");
        ui->comboBox_documento->addItem("Factura");
        ui->comboBox_documento->addItem("Pre-Venta");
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
        str_query += QString()+" WHERE operacion_item_nombre = '"+VENTA"' AND tipo_item_nombre = '"+BOLETA+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query<<endl;
        if(query.exec(str_query)){
            if(query.next()){
                ui->lineEdit_serie->setText(query.value(0).toString());
                ui->lineEdit_numero->setText(query.value(1).toString());
            }else{
                if(tipo_documento.compare(BOLETA) == 0){
                    if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
                        ui->lineEdit_serie->setText("B001");
                    }else{
                        ui->lineEdit_serie->setText("B002");
                    }

                    ui->lineEdit_numero->setText("1");
                }
                if(tipo_documento.compare(TICKET) == 0){
                    if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
                        ui->lineEdit_serie->setText("T001");
                    }else{
                        ui->lineEdit_serie->setText("T002");
                    }
                    ui->lineEdit_numero->setText("1");
                }
                if(tipo_documento.compare(FACTURA) == 0){
                    if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
                        ui->lineEdit_serie->setText("F001");
                    }else{
                        ui->lineEdit_serie->setText("F002");
                    }
                    ui->lineEdit_numero->setText("1");
                }
            }
        }
    }
    if(arg1.compare("Egresos") == 0){
        ui->comboBox_documento->clear();

        QSqlQuery query;
        QString str_query = "";
        str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
        str_query += QString()+" WHERE operacion_item_nombre = '"+EGRESOS"' AND tipo_item_nombre = '"+TICKET+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query<<endl;
        if(query.exec(str_query)){
            if(query.next()){
                ui->lineEdit_serie->setText(query.value(0).toString());
                ui->lineEdit_numero->setText(query.value(1).toString());
            }else{
                ui->lineEdit_serie->setText("T004");
                ui->lineEdit_numero->setText("1");
            }
        }
    }
    ui->lineEdit_codigo->clear();
    ui->lineEdit_direccion->clear();
    ui->lineEdit_nombre->clear();
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    ui->doubleSpinBox_pago->setValue(0.0);
    ui->doubleSpinBox_total->setValue(0.0);
    ui->doubleSpinBox_vuelto->setValue(0.0);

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
    ui->doubleSpinBox_pago->setValue(w->getTotal());

    double pago = ui->doubleSpinBox_pago->value();
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total - ui->doubleSpinBox_delivery->value();

    ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_doubleSpinBox_delivery_valueChanged(double arg1)
{
    double pago = ui->doubleSpinBox_pago->value();
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total - arg1;

    ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_checkBox_switch_caja_clicked()
{

}

void Comprobante::on_checkBox_switch_caja_toggled(bool checked)
{
    if(ui->checkBox_switch_caja->checkState() == Qt::Checked){
        AdminPass* ap = new AdminPass(this);
        //ap->setAttribute(Qt::WA_DeleteOnClose);
        ap->setModalidad(AdminPass::CONFIRM_MY_PASS);
        ap->exec();
        bool confirmado = ap->get_confirmado();

        if(!confirmado){
            disconnect(ui->checkBox_switch_caja, SIGNAL(toggled(bool)), this, SLOT(on_checkBox_switch_caja_toggled(bool)));
            ui->checkBox_switch_caja->setCheckState(Qt::Unchecked);
            connect(ui->checkBox_switch_caja, SIGNAL(toggled(bool)), this, SLOT(on_checkBox_switch_caja_toggled(bool)));
            return;
        }
        delete ap;
    }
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
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
        tipo_documento = TICKET;
        ui->comboBox_documento->setStyleSheet("background-color: rgb(255, 255, 127);");
        ui->lineEdit_serie->setStyleSheet("background-color: rgb(255, 255, 127);");
    }
    if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
        tipo_documento = BOLETA;
        ui->comboBox_documento->setStyleSheet("background-color: rgb(170, 255, 127);");
        ui->lineEdit_serie->setStyleSheet("background-color: rgb(170, 255, 127);");
    }
    if(ui->comboBox_documento->currentText().compare("Factura") == 0){
        tipo_documento = FACTURA;
        ui->comboBox_documento->setStyleSheet("background-color: rgb(85, 170, 255);");
        ui->lineEdit_serie->setStyleSheet("background-color: rgb(85, 170, 255);");
    }
    /*
    str_query += QString()+"SELECT cc.serie, cc.numero+1 FROM comprobante cc"
                           " JOIN (SELECT cc.id FROM comprobante AS cc"
                           " JOIN (SELECT c.id FROM comprobante AS c"
                           " WHERE c.operacion_item_nombre = '"+tipo_operacion+"') AS c ON c.id = cc.id"
                           " WHERE cc.tipo_item_nombre = '"+tipo_documento+"') AS c ON c.id = cc.id"
                           " ORDER BY cc.numero DESC LIMIT 1";*/
    str_query += QString()+"SELECT serie, numero+1 FROM comprobante"
                           " WHERE operacion_item_nombre='"+tipo_operacion+"'"
                           " AND tipo_item_nombre='"+tipo_documento+"'"
                           " ORDER BY numero DESC LIMIT 1";
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            QString serie = query.value(0).toString();

            ui->lineEdit_serie->setText(serie);
            ui->lineEdit_numero->setText(query.value(1).toString());
        }else{
            if(tipo_documento.compare(BOLETA) == 0){
                if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
                    ui->lineEdit_serie->setText("B001");
                }else{
                    ui->lineEdit_serie->setText("B002");
                }

                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(TICKET) == 0){
                if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
                    ui->lineEdit_serie->setText("T001");
                }else{
                    ui->lineEdit_serie->setText("T002");
                }
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(FACTURA) == 0){
                if(SYSTEM->sistema == SYSTEM->CHOCOLATA_MMELGAR){
                    ui->lineEdit_serie->setText("F001");
                }else{
                    ui->lineEdit_serie->setText("F002");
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
    /*
    str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
    str_query += QString()+" WHERE operacion_item_nombre = '"+tipo_operacion+"' AND tipo_item_nombre = '"+tipo_documento+"'";
    str_query += QString()+" ORDER BY numero DESC LIMIT 1";
    qDebug()<<str_query<<endl;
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
    }*/
}
void Comprobante::clear_form()
{
    ui->lineEdit_codigo->clear();
    ui->lineEdit_direccion->clear();
    ui->lineEdit_nombre->clear();
    ui->lineEdit_telefono->clear();
    ui->lineEdit_email->clear();
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    ui->doubleSpinBox_pago->setValue(0.0);
    ui->doubleSpinBox_total->setValue(0.0);
    ui->doubleSpinBox_vuelto->setValue(0.0);
    ui->radioButton_mesa->setChecked(true);

    ui->checkBox_delivery->setChecked(false);

    tipo_persona = Persona::cliente_dni;
}

void Comprobante::on_checkBox_delivery_clicked()
{

}

void Comprobante::on_checkBox_delivery_toggled(bool checked)
{
    if(ui->checkBox_delivery->checkState() == Qt::Checked){
        ui->doubleSpinBox_delivery->setReadOnly(false);
        ui->checkBox_delivery->setText("Si");
        ui->doubleSpinBox_delivery->setValue(5.0);
    }else{
        ui->doubleSpinBox_delivery->setReadOnly(true);
        ui->checkBox_delivery->setText("No");
        ui->doubleSpinBox_delivery->setValue(0.0);
    }
}

void Comprobante::on_radioButton_mesa_toggled(bool checked)
{
    /*
    if(checked){
        for(int i=0; i<ui->tableWidget->rowCount(); i++){
            ui->tableWidget->item(i, ICBPER)->setText(QString().setNum(0.0, ' ', 2));
        }
    }
*/
}

void Comprobante::on_radioButton_llevar_toggled(bool checked)
{

}

void Comprobante::on_checkBox_icbper_toggled(bool checked)
{
    disconnect(ui->checkBox_icbper, SIGNAL(toggled(bool)), this, SLOT(on_checkBox_icbper_toggled(bool)));
    if(checked){
        if(ui->comboBox_operacion->currentText().compare("Venta") != 0){
            connect(ui->checkBox_icbper, SIGNAL(toggled(bool)), this, SLOT(on_checkBox_icbper_toggled(bool)));
            return;
        }

        double cantidad_total = 0.0, icbper_total = 0.0;
        for(int i=0; i<ui->tableWidget->rowCount(); i++){
            double cantidad = ui->tableWidget->item(i, CANTIDAD)->text().toDouble();
            double icbper = cantidad*0.2;
            QString categoria = ui->tableWidget->item(i, CATEGORIA)->text();
            if(categoria.compare("Pollo a la Brasa") == 0
                    || categoria.compare("Pollo Broaster") == 0
                    || categoria.compare("Parrilladas") == 0
                    || categoria.compare("Criollo") == 0){
                cantidad_total += cantidad;
                icbper_total += icbper;
                //ui->tableWidget->item(i, ICBPER)->setText(QString().setNum(icbper, ' ', 2));
            }
        }
        if(cantidad_total == 0.0){
            connect(ui->checkBox_icbper, SIGNAL(toggled(bool)), this, SLOT(on_checkBox_icbper_toggled(bool)));
            return;
        }
        disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

        QString arg1 = "Bolsa";

        QString temp_currentFamilia = ui->comboBox_familia->currentText();
        ui->comboBox_familia->setCurrentText("ICBPER");
        on_comboBox_plato_activated("Bolsa");

        ui->comboBox_familia->setCurrentText(temp_currentFamilia);

        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(arg1.compare(ui->tableWidget->item(i, NOMBRE)->text()) == 0){
                double cant = cantidad_total;
                ui->tableWidget->item(i,  CANTIDAD)->setText(QString().setNum(cant));
                double d_precio = cant*0.05;
                qDebug()<<cant<<endl;
                qDebug()<<d_precio<<endl;
                ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(d_precio, ' ', 2));
                ui->tableWidget->item(i, ICBPER)->setText(QString().setNum(cant*0.20, ' ', 2));
            }
        }

        connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
                   , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

        //SYSTEM->table_resize_to_contents(0, ui->tableWidget);

        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            double precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
            total += precio;
        }
        ui->doubleSpinBox_total->setValue(total);
    }else{

        QString arg1 = "Bolsa";
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(arg1.compare(ui->tableWidget->item(i, NOMBRE)->text()) == 0){
                ui->tableWidget->removeRow(i);
            }
        }

        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            double d_precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
            total += d_precio;
        }
        ui->doubleSpinBox_total->setValue(total);
    }
    connect(ui->checkBox_icbper, SIGNAL(toggled(bool)), this, SLOT(on_checkBox_icbper_toggled(bool)));
}

void Comprobante::on_pushButton_key_cajero_clicked()
{
    /*
    if(ui->comboBox_cajero->isEnabled()){
        ui->comboBox_cajero->setDisabled(true);
    }else{
        ui->comboBox_cajero->setEnabled(true);
    }*/
}

void Comprobante::on_comboBox_cajero_activated(const QString &arg1)
{
    ui->comboBox_cajero->setDisabled(true);
}

void Comprobante::select_cajero()
{
    QString turno;
    if(SYSTEM->name_usuario.compare("mañana", Qt::CaseInsensitive) == 0)
        turno = "MAÑANA";
    if(SYSTEM->name_usuario.compare("tarde", Qt::CaseInsensitive) == 0)
        turno = "TARDE";
    if(SYSTEM->name_usuario.compare("noche", Qt::CaseInsensitive) == 0)
        turno = "NOCHE";
    ui->comboBox_cajero->addItem(turno + " " + SYSTEM->name_persona);
    ui->comboBox_cajero->setCurrentText(turno + " " + SYSTEM->name_persona);
    ui->comboBox_cajero->setDisabled(true);

}


void Comprobante::on_pushButton_imprimir_clicked()
{
    select_cajero();
    countPrints = 0;
    if(ui->comboBox_operacion->currentText().compare(VENTA) == 0 && (ui->comboBox_documento->currentText().compare("Pre-Venta") != 0)){
        countPrints = 1;
        print_epson_tm20ii();
        QEventLoop eventLoop;
        QTimer tT;
        tT.setSingleShot(true);
        QObject::connect(&tT, SIGNAL(timeout()), &eventLoop, SLOT(quit()));
        tT.start(500);
        eventLoop.exec();

        if(ui->comboBox_operacion->currentText().compare(VENTA) == 0 && (ui->comboBox_documento->currentText().compare(BOLETA) == 0 || ui->comboBox_documento->currentText().compare(FACTURA) == 0)){
            QString currentDocumento = ui->comboBox_documento->currentText();
            disconnect(ui->comboBox_documento, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_documento_currentTextChanged(QString)));
            ui->comboBox_documento->setCurrentText("Pre-Venta");


            countPrints = 2;            
            print_epson_tm20ii();


            ui->comboBox_documento->setCurrentText(currentDocumento);
            connect(ui->comboBox_documento, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_documento_currentTextChanged(QString)));
        }
    }else{
        print_epson_tm20ii();
        clear_form();
    }

    //if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){

    //}else{

    //}
    //clear_form();
}

void Comprobante::on_pushButton_reporte_clicked()
{
    Reporte* w = new Reporte(this);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowModality(Qt::WindowModal);
    w->setWindowFlag(Qt::Dialog);

    w->setNombreCajero(ui->comboBox_cajero->currentText());
    w->show();
}

void Comprobante::on_checkBox_modificar_toggled(bool checked)
{
    if(checked){
        ui->lineEdit_numero->setReadOnly(false);
    }else{
        ui->lineEdit_numero->setReadOnly(true);
    }
}

void Comprobante::on_pushButton_obtener_clicked()
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
    QDateTime dt;
    SYSTEM->setComprobante(ui->lineEdit_serie->text(), ui->lineEdit_numero->text()
                           , ui->lineEdit_codigo, ui->lineEdit_nombre, ui->lineEdit_direccion
                           , dt, ui->lineEdit_telefono, ui->lineEdit_email
                           , ui->comboBox_cajero, ui->tableWidget, ui->doubleSpinBox_pago, ui->doubleSpinBox_vuelto, digestValue, pago);
    ui->dateTimeEdit_fecha_emision->setDateTime(dt);
    double total = 0.0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        double precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
        total += precio;
    }
    ui->doubleSpinBox_total->setValue(total);

    ui->pushButton_efectivo->setDisabled(true);
    ui->pushButton_visa->setDisabled(true);
    ui->pushButton_masterCard->setDisabled(true);
    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
}

void Comprobante::on_pushButton_antComprobante_clicked()
{
    int numero = ui->lineEdit_numero->text().toInt();
    numero--;
    ui->lineEdit_numero->setText(QString().setNum(numero));

    clear_form();
    ui->pushButton_obtener->click();
}

void Comprobante::on_pushButton_nuevo_clicked()
{
    ui->pushButton_efectivo->setEnabled(true);
    ui->pushButton_visa->setEnabled(true);
    ui->pushButton_masterCard->setEnabled(true);

    QString str_query;
    str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
    QString documento = ui->comboBox_documento->currentText();
    if(documento.compare("Pre-Venta") == 0)
        documento = TICKET;
    str_query += QString()+" WHERE operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"' AND tipo_item_nombre = '"+documento+"'";
    str_query += QString()+" ORDER BY numero DESC LIMIT 1";

    QSqlQuery query;
    if(query.exec(str_query)){
        if(query.next()){
            int numero = query.value(1).toInt();
            ui->lineEdit_numero->setText(QString().setNum(numero));

            clear_form();
        }else{

        }
    }else{

    }


}

void Comprobante::on_pushButton_anular_clicked()
{
    if(ui->comboBox_operacion->currentText().compare(VENTA) != 0){
        return;
    }
    if(ui->comboBox_documento->currentText().compare(BOLETA) != 0 && ui->comboBox_documento->currentText().compare(FACTURA) != 0){
        return;
    }
    QString str_query = "SELECT cc.id, c.serie, c.numero FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_comprobante cc ON cc.comprobante_id1 = c.id";
    str_query += " WHERE c.serie = '"+ui->lineEdit_serie->text()+"'";
    str_query += " AND c.numero = '"+ui->lineEdit_numero->text()+"'";
    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            QString ccID = query.value(0).toString();
            qDebug()<<ccID<<endl;
            if(ccID.compare("0") != 0) return;
            int ret = QMessageBox::warning(this, "Advertencia", "Ingrese contraseña de Usuario", "Ok", "Cancelar");
            switch(ret){
            case 0:{
                AdminPass* ap = new AdminPass(this);
                //ap->setAttribute(Qt::WA_DeleteOnClose);
                ap->setModalidad(AdminPass::CONFIRM_MY_PASS);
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

            AnularCPE* w = new AnularCPE(this);
            w->setAttribute(Qt::WA_DeleteOnClose);
            w->setWindowFlag(Qt::Dialog);
            w->setWindowModality(Qt::WindowModal);

            w->set_serie_numero(ui->lineEdit_serie->text(), ui->lineEdit_numero->text(), ui->comboBox_documento->currentText());

            w->show();
        }
    }
}

void Comprobante::on_checkBox_aumentar1_toggled(bool checked)
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
    if(checked){
        for(int i=0; i<ui->tableWidget->rowCount(); i++){
            QString categoria = ui->tableWidget->item(i, CATEGORIA)->text();
            qDebug()<<categoria<<endl;
            if(categoria.compare("ESPECIALES") == 0 || categoria.compare("EXTRAS 1") == 0 || categoria.compare("EXTRAS 2") == 0){
                double punit = ui->tableWidget->item(i, PUNIT)->text().toDouble()+1.0;
                ui->tableWidget->item(i, PUNIT)->setText(QString().setNum(punit, ' ', 2));
                double cantidad = ui->tableWidget->item(i, CANTIDAD)->text().toDouble();
                double precio = punit * cantidad;
                ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(precio, ' ', 2));
            }
        }
    }else{
        for(int i=0; i<ui->tableWidget->rowCount(); i++){
            QString categoria = ui->tableWidget->item(i, CATEGORIA)->text();
            if(categoria.compare("ESPECIALES") == 0 || categoria.compare("EXTRAS 1") == 0 || categoria.compare("EXTRAS 2") == 0){
                double punit = ui->tableWidget->item(i, PUNIT)->text().toDouble()-1.0;
                ui->tableWidget->item(i, PUNIT)->setText(QString().setNum(punit, ' ', 2));
                double cantidad = ui->tableWidget->item(i, CANTIDAD)->text().toDouble();
                double precio = punit * cantidad;
                ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(precio, ' ', 2));
            }
        }
    }
    double total = 0.0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){
        double precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
        total += precio;
    }
    ui->doubleSpinBox_total->setValue(total);
    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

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
void Comprobante::on_completer_buscarNombreProducto_activated(const QString &arg1)
{
    QString temp_arg1 = arg1;

    QString str_query;
    str_query += "SELECT prod.id, prod.nombre, fam.nombre";
    str_query += " FROM producto prod";
    str_query += " JOIN familia fam ON fam.id = prod.familia_id";
    str_query += " WHERE prod.operacion_item_nombre = 'Venta'";
    str_query += " AND prod.nombre = '" + temp_arg1 + "'";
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

            on_comboBox_plato_activated(query.value(1).toString());
            ui->lineEdit_buscarNombreProducto->clear();
            ui->lineEdit_buscarNombreProducto->setCompleter(0);
        }

    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Comprobante::on_pushButton_sunat_clicked()
{
    QWebEngineView* view_consultaRuc = new QWebEngineView;
    view_consultaRuc->setAttribute(Qt::WA_DeleteOnClose);
    view_consultaRuc->load(tr("https://e-consultaruc.sunat.gob.pe/cl-ti-itmrconsruc/jcrS00Alias"));
    view_consultaRuc->show();
}
