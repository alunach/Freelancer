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

    disconnect(ui->comboBox_origen, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_origen_currentTextChanged(QString)));
    ui->comboBox_origen->addItem("AREQUIPA");
    ui->comboBox_origen->setCurrentText("AREQUIPA");
    connect(ui->comboBox_origen, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_origen_currentTextChanged(QString)));
    disconnect(ui->comboBox_destino, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_destino_currentTextChanged(QString)));
    ui->comboBox_destino->addItem("CHALLHUAHUACHO");
    ui->comboBox_destino->addItem("HAQUIRA");
    ui->comboBox_destino->addItem("SANTO TOMAS");
    ui->comboBox_destino->addItem("ESPINAR");
    ui->comboBox_destino->addItem("QUIÑOTA");
    ui->comboBox_destino->setCurrentText("CHALLHUAHUACHO");
    connect(ui->comboBox_destino, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_destino_currentTextChanged(QString)));

    ui->comboBox_placa->hide();

    ui->checkBox_exo->setDisabled(true);

    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(12);
    ui->comboBox_origen->setFont(font);
    ui->comboBox_destino->setFont(font);
    ui->comboBox_placa->setFont(font);
    /*
    ui->comboBox_origen->lineEdit()->setFont(font);
    ui->comboBox_destino->lineEdit()->setFont(font);
    ui->comboBox_placa->lineEdit()->setFont(font);*/


    //setInfoBuses();
    disconnect(ui->dateEdit_fviaje, SIGNAL(dateChanged(QDate)), this, SLOT(on_dateEdit_fviaje_dateChanged(QDate)));
    ui->dateEdit_fviaje->setDate(QDate::currentDate());
    connect(ui->dateEdit_fviaje, SIGNAL(dateChanged(QDate)), this, SLOT(on_dateEdit_fviaje_dateChanged(QDate)));
    disconnect(ui->timeEdit_hviaje, SIGNAL(timeChanged(QDate)), this, SLOT(on_timeEdit_hviaje_timeChanged(QDate)));
    ui->timeEdit_hviaje->setTime(QTime(15,30,00));
    connect(ui->timeEdit_hviaje, SIGNAL(timeChanged(QDate)), this, SLOT(on_timeEdit_hviaje_timeChanged(QDate)));

    ui->dateTimeEdit_fecha_emision->setDateTime(QDateTime::currentDateTime());

    if(SYSTEM->tipo_persona.compare(Persona::master) == 0){
        ui->dateTimeEdit_fecha_emision->setReadOnly(true);
    }else{
        ui->dateTimeEdit_fecha_emision->setReadOnly(true);
    }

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
    }
    if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
        tipo_documento = BOLETA;
    }
    if(ui->comboBox_documento->currentText().compare("Factura") == 0){
        tipo_documento = FACTURA;
    }
    ui->label_codigo_emisor->hide();
    ui->lineEdit_codigo_emisor->hide();
    ui->label_nombre_emisor->hide();
    ui->lineEdit_nombre_emisor->hide();
    ui->label_direccion_emisor->hide();
    ui->lineEdit_direccion_emisor->hide();
    ui->pushButton_edit_emisor->hide();

    str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
    str_query += QString()+" WHERE operacion_item_nombre = '"+tipo_operacion+"' AND tipo_item_nombre = '"+TICKET+"'";
    str_query += QString()+" ORDER BY numero DESC LIMIT 1";
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            ui->lineEdit_serie->setText(query.value(0).toString());
            ui->lineEdit_numero->setText(query.value(1).toString());
        }else{
            if(tipo_documento.compare(BOLETA) == 0){
                ui->lineEdit_serie->setText("B001");
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(TICKET) == 0){
                ui->lineEdit_serie->setText("T001");
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(FACTURA) == 0){
                ui->lineEdit_serie->setText("F001");
                ui->lineEdit_numero->setText("1");
            }
        }
    }

    countPrintComanda = 0;

    blockWritten = 0;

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



    afterShow = false;

    firstShow = false;

    QRegExp regExp_dni("[0-9]{8,8}");
    ui->lineEdit_codigo_consignatario->setValidator(new QRegExpValidator(regExp_dni));
    QRegExp regExp_ruc("[0-9]{11,11}");
    ui->lineEdit_codigo_emisor->setValidator(new QRegExpValidator(regExp_ruc));
    QRegExp regExp_serie("[B|F]{1,1}[0-9]{3,3}");
    ui->lineEdit_serie->setValidator(new QRegExpValidator(regExp_serie));
    QRegExp regExp_numero("[0-9]{8,8}");
    ui->lineEdit_numero->setValidator(new QRegExpValidator(regExp_numero));
    QRegExp regExp_telefono("[-0-9]{20,20}");
    ui->lineEdit_telefono->setValidator(new QRegExpValidator(regExp_telefono));
    QRegExp mailREX("\\b[A-Z0-9._%+-]+@[A-Z0-9.-]+\\.[A-Z]{2,4}\\b");
    mailREX.setCaseSensitivity(Qt::CaseInsensitive);
    mailREX.setPatternSyntax(QRegExp::RegExp);
    ui->lineEdit_email->setValidator(new QRegExpValidator(mailREX));
    QRegExp regExp_origen("[a-z|A-Z|0-9]{145,145}");
    ui->comboBox_origen->setValidator(new QRegExpValidator(regExp_origen));
    QRegExp regExp_destino("[a-z|A-Z|0-9]{145,145}");
    ui->comboBox_destino->setValidator(new QRegExpValidator(regExp_destino));
    QRegExp regExp_placa("[a-z|A-Z|\\-|0-9]{3,3}[\\-]{1,1}[0-9]{3,3}");
    ui->comboBox_placa->setValidator(new QRegExpValidator(regExp_placa));

    ui->lineEdit_codigo_emisor->setFocus();

    this->installEventFilter(this);
}

Comprobante::~Comprobante()
{
    qDebug()<<"delete comprobante"<<endl;
    delete ui;
    if(m_pSocket){
        m_pSocket->disconnectFromHost();
    }
    //delete view_mapa;
    delete m_pSocket;
}

void Comprobante::setInfoBuses()
{    
    QString str_query = "DELETE FROM bus WHERE DATE(fecha_viaje) < '"+QDate::currentDate().addDays(-15).toString("yyyy-MM-dd")+"'";
    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){

    }else{
        return;
    }
    str_query = "SELECT nro_asientos, fecha_viaje, hora_viaje, origen, destino, placa, id FROM bus";
    str_query += " WHERE DATE(fecha_viaje) >= '"+QDate::currentDate().addDays(-30).toString("yyyy-MM-dd")+"'";


    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        int i=0;
        QString temp = ui->comboBox_fviaje->currentText();
        ui->comboBox_fviaje->clear();
        if(temp.compare("") != 0)
            ui->comboBox_fviaje->addItem(temp);
        ui->comboBox_fviaje->setCurrentText(temp);
        temp = ui->comboBox_hviaje->currentText();
        ui->comboBox_hviaje->clear();
        if(temp.compare("") != 0)
            ui->comboBox_hviaje->addItem(temp);
        ui->comboBox_hviaje->setCurrentText(temp);
        temp = ui->comboBox_origen->currentText();
        ui->comboBox_origen->clear();
        if(temp.compare("") != 0)
            ui->comboBox_origen->addItem(temp);
        ui->comboBox_origen->setCurrentText(temp);
        temp = ui->comboBox_destino->currentText();
        ui->comboBox_destino->clear();
        if(temp.compare("") != 0)
            ui->comboBox_destino->addItem(temp);
        ui->comboBox_destino->setCurrentText(temp);
        temp = ui->comboBox_placa->currentText();
        ui->comboBox_placa->clear();
        if(temp.compare("") != 0)
            ui->comboBox_placa->addItem(temp);
        ui->comboBox_placa->setCurrentText(temp);
        while(query.next()){

            QString nro_asientos = query.value(0).toString();
            QDate fecha_viaje = query.value(1).toDate();
            QTime hora_viaje = query.value(2).toTime();
            QString origen = query.value(3).toString();
            QString destino = query.value(4).toString();
            QString placa = query.value(5).toString();
            QString id = query.value(6).toString();

            int pos = -1;
            if(fecha_viaje >= QDate::currentDate().addDays(-4)){
                pos = ui->comboBox_fviaje->findText(fecha_viaje.toString("yyyy-MM-dd"));
                if(pos == -1)
                    ui->comboBox_fviaje->addItem(fecha_viaje.toString("yyyy-MM-dd"));

            }
            //if(QTime::fromString(hora_viaje, "hh:mm") >= QTime::currentTime()){
                pos = ui->comboBox_hviaje->findText(hora_viaje.toString("hh:mm"));
                if(pos == -1 && (hora_viaje.minute()%15) == 0)
                    ui->comboBox_hviaje->addItem(hora_viaje.toString("hh:mm"));
            //}
            pos = ui->comboBox_origen->findText(origen);
            if(pos == -1)
                ui->comboBox_origen->addItem(origen);
            pos = ui->comboBox_destino->findText(destino);
            if(pos == -1){
                qDebug()<<destino<<endl;
                ui->comboBox_destino->addItem(destino);
            }
            pos = ui->comboBox_placa->findText(placa);
            if(pos == -1)
                ui->comboBox_placa->addItem(placa);

            ui->comboBox_fviaje->model()->sort(0, Qt::DescendingOrder);
            ui->comboBox_hviaje->model()->sort(0, Qt::DescendingOrder);
            ui->comboBox_origen->model()->sort(0, Qt::AscendingOrder);
            ui->comboBox_destino->model()->sort(0, Qt::AscendingOrder);
            ui->comboBox_placa->model()->sort(0, Qt::AscendingOrder);
            i++;
        }
    }
    str_query = "SELECT nro_asientos FROM bus";
    str_query += " WHERE DATE(fecha_viaje) >= '"+ui->timeEdit_hviaje->time().toString("hh:mm:ss")+"'";
    str_query += " AND TIME(hora_viaje) = '"+ui->timeEdit_hviaje->time().toString("hh:mm:ss")+"'";
    //str_query += " AND origen = '"+ui->comboBox_origen->currentText()+"'";
    //str_query += " AND destino = '"+ui->comboBox_origen->currentText()+"'";
    str_query += " AND placa = '"+ui->comboBox_placa->currentText()+"'";

    if(query.exec(str_query)){
        if(query.next()){
            int nro_asientos = query.value(0).toInt();
            ui->spinBox_nro_asientos->setValue(nro_asientos);
        }
    }

    setAsientos();    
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

    qDebug()<<str_query<<endl;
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

            if(ui->checkBox_tipoBoleto->isChecked()){
                if(nombre.compare("Servicio", Qt::CaseInsensitive) != 0){
                    continue;
                }
            }else{
                if(nombre.compare("Encomienda", Qt::CaseInsensitive) != 0){
                    continue;
                }
            }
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

    qDebug()<<str_query<<endl;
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
                ui->comboBox_plato->addItem(nombre);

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
void Comprobante::insert_venta(QString estado_item_nombre)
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
        qDebug()<<str_query<<endl;
        if(query.exec(str_query)){
            if(query.next()){
                int numero = query.value(1).toInt();
                int num = ui->lineEdit_numero->text().toInt();
                if(num < numero){                    
                    QMessageBox::warning(this, "Advertencia", "Este número ya fue usado. Cambiaremos al primero disponible.", "Aceptar");
                    ui->lineEdit_numero->setText(QString().setNum(numero));                    
                }
            }else{

            }
        }
    }
    if(SYSTEM->tipo_persona.compare(Persona::master) == 0){
        AdminPass* ap = new AdminPass(this);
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

    QString documento;

    if(opc_operacion.compare(VENTA) == 0){
        if(opc_documento.compare(BOLETA) == 0){
            documento = BOLETA;
            if(ui->doubleSpinBox_total->value() >= 700.0){
                if(ui->lineEdit_codigo_consignatario->text().length() != 8){
                    QMessageBox::warning(this, "Advertencia", "Ingrese DNI con 8 dígitos", "Aceptar");
                    return;
                }
            }
            if(ui->lineEdit_codigo_consignatario->text().length() != 8 && ui->lineEdit_codigo_consignatario->text().length() != 0){
                QMessageBox::warning(this, "Advertencia", "No es un DNI válido con 8 dígitos.\nAl menos deje el campo en blanco.", "Aceptar");
                return;
            }

            if(ui->lineEdit_codigo_consignatario->text().length() == 8){
                if(ui->lineEdit_nombre_consignatario->text().compare("") == 0) {
                    QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
                    return;
                }
                QString nombre_persona = ui->lineEdit_nombre_consignatario->text();
                nombre_persona = nombre_persona.simplified();
                nombre_persona = nombre_persona.replace("\"","");
                nombre_persona = nombre_persona.replace("'","");

                ui->lineEdit_nombre_consignatario->setText(nombre_persona);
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
                str_query += "SELECT * FROM persona WHERE cod = '"+ui->lineEdit_codigo_consignatario->text()+"'";
                QSqlQuery query;
                qDebug()<<str_query<<endl;
                if(query.exec(str_query)){
                    if(!query.next()){
                        ui->lineEdit_nombre_consignatario->setText(ui->lineEdit_nombre_consignatario->text().toUpper());
                        str_query  = "INSERT INTO persona(cod, nombre, direccion, telefono, email, estado_item_nombre, tipo_item_nombre)";
                        str_query += "VALUES('"+ui->lineEdit_codigo_consignatario->text()+"'";
                        str_query += ", '"+ui->lineEdit_nombre_consignatario->text()+"'";
                        str_query += ", ''";
                        str_query += ", '"+ui->lineEdit_telefono->text()+"'";
                        str_query += ", '"+ui->lineEdit_email->text()+"'";
                        str_query += ", 'Activo'";
                        str_query += ", '"+Persona::cliente_dni+"')";
                        qDebug()<<str_query<<endl;
                        if(!query.exec(str_query)){
                            QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                            return;
                        }
                    }else{
                        ui->lineEdit_nombre_consignatario->setText(ui->lineEdit_nombre_consignatario->text().toUpper());
                        str_query  = "UPDATE persona";
                        str_query += " SET nombre = '"+ui->lineEdit_nombre_consignatario->text()+"'";
                        str_query += ", direccion = ''";
                        str_query += ", telefono = '"+ui->lineEdit_telefono->text()+"'";
                        str_query += ", email = '"+ui->lineEdit_email->text()+"'";
                        str_query += ", estado_item_nombre = 'Activo'";
                        str_query += ", tipo_item_nombre = '"+Persona::cliente_dni+"'";
                        str_query += " WHERE cod = '"+ui->lineEdit_codigo_consignatario->text()+"'";
                        qDebug()<<str_query<<endl;
                        if(!query.exec(str_query)){
                            QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                            return;
                        }
                    }
                }
            }else{
                ui->lineEdit_nombre_emisor->setText("CLIENTES VARIOS");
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
            qDebug()<<"ret: "<<ret<<endl;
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
            if(ui->lineEdit_codigo_emisor->text().length() != 11){
                QMessageBox::warning(this, "Advertencia", "No es un RUC válido con 11 dígitos.\nEste campo no puede ir vacío.", "Aceptar");
                return;
            }
            if(ui->lineEdit_nombre_emisor->text().compare("") == 0) {
                QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
                return;
            }
            QString nombre_persona = ui->lineEdit_nombre_emisor->text();
            nombre_persona = nombre_persona.simplified();
            nombre_persona = nombre_persona.replace("\"","");
            nombre_persona = nombre_persona.replace("'","");

            ui->lineEdit_nombre_emisor->setText(nombre_persona);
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
            str_query += "SELECT * FROM persona WHERE cod = '"+ui->lineEdit_codigo_emisor->text()+"'";
            QSqlQuery query;
            ui->lineEdit_nombre_emisor->setText(ui->lineEdit_nombre_emisor->text().toUpper());
            str_query  = "INSERT INTO persona(cod, nombre, direccion, telefono, email, estado_item_nombre, tipo_item_nombre)";
            str_query += "VALUES('"+ui->lineEdit_codigo_emisor->text()+"'";
            str_query += ", '"+ui->lineEdit_nombre_emisor->text()+"'";
            str_query += ", '"+ui->lineEdit_direccion_emisor->text()+"'";
            str_query += ", '"+ui->lineEdit_telefono->text()+"'";
            str_query += ", '"+ui->lineEdit_email->text()+"'";
            str_query += ", 'Activo'";
            str_query += ", '"+Persona::cliente_ruc+"')";
            str_query += " ON DUPLICATE KEY UPDATE cod=VALUES(cod), nombre=VALUES(nombre), direccion=VALUES(direccion)";
            str_query += ", telefono=VALUES(telefono), email=VALUES(email), estado_item_nombre=VALUES(estado_item_nombre), tipo_item_nombre=VALUES(tipo_item_nombre)";
            qDebug()<<str_query<<endl;
            if(!query.exec(str_query)){
                //QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                //return;
            }
            //str_query += "&&END_QUERY&&";
            ui->lineEdit_nombre_consignatario->setText(ui->lineEdit_nombre_consignatario->text().toUpper());
            str_query  = "INSERT INTO persona(cod, nombre, direccion, telefono, email, estado_item_nombre, tipo_item_nombre)";
            str_query += "VALUES('"+ui->lineEdit_codigo_consignatario->text()+"'";
            str_query += ", '"+ui->lineEdit_nombre_consignatario->text()+"'";
            str_query += ", ''";
            str_query += ", ''";
            str_query += ", ''";
            str_query += ", 'Activo'";
            str_query += ", '"+Persona::cliente_dni+"')";
            str_query += " ON DUPLICATE KEY UPDATE cod=VALUES(cod), nombre=VALUES(nombre), direccion=VALUES(direccion)";
            str_query += ", telefono=VALUES(telefono), email=VALUES(email), estado_item_nombre=VALUES(estado_item_nombre), tipo_item_nombre=VALUES(tipo_item_nombre)";
            qDebug()<<str_query<<endl;
            if(!query.exec(str_query)){
                QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                return;
            }
            //str_query += "&&END_QUERY&&";

            //SYSTEM->multiple_query(str_query);

            QMessageBox msgBox(this);
            msgBox.setIcon(QMessageBox::Warning);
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
            qDebug()<<"ret: "<<ret<<endl;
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
            if(ui->lineEdit_nombre_consignatario->text().compare("") == 0) {
                ui->lineEdit_nombre_consignatario->setText("CLIENTES VARIOS");
            }else{
                ui->lineEdit_nombre_consignatario->setText(ui->lineEdit_nombre_consignatario->text().toUpper());
            }
            if(ui->doubleSpinBox_total->value() >= 700.0){
                if(ui->lineEdit_codigo_consignatario->text().length() != 8){
                    QMessageBox::warning(this, "Advertencia", "Ingrese DNI con 8 dígitos", "Aceptar");
                    return;
                }
            }
            if(ui->lineEdit_codigo_consignatario->text().length() != 8 && ui->lineEdit_codigo_consignatario->text().length() != 0){
                QMessageBox::warning(this, "Advertencia", "No es un DNI válido con 8 dígitos.\nAl menos deje el campo en blanco.", "Aceptar");
                return;
            }

            if(ui->lineEdit_codigo_consignatario->text().length() == 8){
                if(ui->lineEdit_nombre_consignatario->text().compare("") == 0) {
                    QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
                    return;
                }
                QString nombre_persona = ui->lineEdit_nombre_consignatario->text();
                nombre_persona = nombre_persona.simplified();
                nombre_persona = nombre_persona.replace("\"","");
                nombre_persona = nombre_persona.replace("'","");

                ui->lineEdit_nombre_consignatario->setText(nombre_persona);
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
                str_query += "SELECT * FROM persona WHERE cod = '"+ui->lineEdit_codigo_consignatario->text()+"'";
                QSqlQuery query;
                if(query.exec(str_query)){
                    if(!query.next()){
                        ui->lineEdit_nombre_consignatario->setText(ui->lineEdit_nombre_consignatario->text().toUpper());
                        str_query  = "INSERT INTO persona(cod, nombre, direccion, telefono, email, estado_item_nombre, tipo_item_nombre)";
                        str_query += "VALUES('"+ui->lineEdit_codigo_consignatario->text()+"'";
                        str_query += ", '"+ui->lineEdit_nombre_consignatario->text()+"'";
                        str_query += ", ''";
                        str_query += ", '"+ui->lineEdit_telefono->text()+"'";
                        str_query += ", '"+ui->lineEdit_email->text()+"'";
                        str_query += ", 'Activo'";
                        str_query += ", '"+Persona::cliente_dni+"')";
                        if(!query.exec(str_query)){
                            QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                            return;
                        }
                    }else{
                        ui->lineEdit_nombre_consignatario->setText(ui->lineEdit_nombre_consignatario->text().toUpper());
                        str_query  = "UPDATE persona";
                        str_query += " SET nombre = '"+ui->lineEdit_nombre_consignatario->text()+"'";
                        str_query += ", direccion = ''";
                        str_query += ", telefono = '"+ui->lineEdit_telefono->text()+"'";
                        str_query += ", email = '"+ui->lineEdit_email->text()+"'";
                        str_query += ", estado_item_nombre = 'Activo'";
                        str_query += ", tipo_item_nombre = '"+Persona::cliente_dni+"'";
                        str_query += " WHERE cod = '"+ui->lineEdit_codigo_consignatario->text()+"'";
                        if(!query.exec(str_query)){
                            QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                            return;
                        }
                    }
                }
            }else{
                ui->lineEdit_nombre_emisor->setText("CLIENTES VARIOS");
            }

        }
    }else{

    }    
    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);
    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);
    QPushButton* bt_guardar = new QPushButton("Guardar(Enter)");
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
    qDebug()<<"ret: "<<ret<<endl;
    switch(ret){
    case 0:{
    }break;
    case 1:{
        qDebug()<<"cancel"<<endl;
        return;
    }break;
    }

    QString str_query = "";
    QSqlQuery query;

    str_query += "SELECT IFNULL(MAX(numero), 0) + 1 FROM comprobante";
    str_query += " WHERE operacion_item_nombre = '"+ui->comboBox_operacion->currentText()+"'";
    str_query += QString()+" AND tipo_item_nombre = '"+TICKET+"'";
    if(query.exec(str_query)){
        if(query.next()){
            nro_ticket = QString().setNum(query.value(0).toInt());
            int n = 7 - nro_ticket.length();
            nro_ticket = SYSTEM->zeros(n) + nro_ticket;
        }
    }else{
        QMessageBox::critical(this, "Error", "Error inesperado", "Ok");
        return;
    }

    QString nombre;
    if(ui->comboBox_documento->currentText().compare(FACTURA) == 0)
        nombre = ui->lineEdit_nombre_emisor->text();
    else{
        nombre = ui->lineEdit_nombre_consignatario->text();
    }

    nombre = nombre.replace("\"", "");
    nombre = nombre.replace("'", "");

    str_query = "INSERT INTO comprobante(serie, numero, fecha_emision";
    str_query += ", anulado, pago_item_nombre, estado_item_nombre, estado_sunat, estado_nube";
    str_query += ", operacion_item_nombre, tipo_item_nombre, nombre, direccion, delivery";
    str_query += ", delivery_estado_item_nombre, pago, vuelto, telefono, email";
    str_query += ", fecha_viaje, hora_viaje, origen, destino";
    str_query += ", asiento, placa, boleto)";
    str_query += "VALUES(";
    str_query += QString() + "'" + ui->lineEdit_serie->text() + "'";
    str_query += QString() + ", '" + ui->lineEdit_numero->text() + "'";
    if(SYSTEM->tipo_persona.compare(Persona::master) == 0){

    }else{
        ui->dateTimeEdit_fecha_emision->setDateTime(QDateTime::currentDateTime());
    }
    str_query += ", '" + ui->dateTimeEdit_fecha_emision->dateTime().toString("yyyy-MM-dd hh:mm:ss") + "'";
    //str_query += ", '2018-07-23'";
    str_query += QString() + ", '" + "1" + "'";
    str_query += QString() + ", '" + pago + "'";
    str_query += QString() + ", '" + estado_item_nombre + "'";
    if(opc_operacion.compare(VENTA) == 0 && (opc_documento.compare(BOLETA) == 0 || opc_documento.compare(FACTURA) == 0)){
        str_query += QString() + ", '" + "Pendiente" + "'";        
    }else{
        str_query += QString() + ", '" + "Activo" + "'";
    }
    str_query += QString() + ", '" + "Pendiente" + "'";
    str_query += QString() + ", '" + ui->comboBox_operacion->currentText() + "'";
    str_query += QString() + ", '" + documento + "'";
    str_query += ", '" + nombre + "'";
    str_query += ", '" + ui->lineEdit_direccion_emisor->text() + "'";
    str_query += ", '" + QString().setNum(0.00, ' ', 2) + "'";
    //if(5.0 != 0.0){
        //str_query += ", 'Activo'";
    //}else{
        str_query += ", 'Inactivo'";
    //}
    str_query += ", '" + QString().setNum(ui->doubleSpinBox_pago->value(), ' ', 1) + "'";
    str_query += ", '" + QString().setNum(ui->doubleSpinBox_vuelto->value(), ' ', 2) + "'";
    str_query += ", '" + ui->lineEdit_telefono->text() + "'";
    str_query += ", '" + ui->lineEdit_email->text() + "'";
    str_query += ", '" + ui->dateEdit_fviaje->date().toString("yyyy-MM-dd") + "'";
    str_query += ", '" + ui->timeEdit_hviaje->time().toString("hh:mm:ss") + "'";
    str_query += ", '" + ui->comboBox_origen->currentText() + "'";
    str_query += ", '" + ui->comboBox_destino->currentText() + "'";
    str_query += ", '" + QString().setNum(ui->spinBox_asiento->value()) + "'";
    str_query += ", '" + ui->comboBox_placa->currentText() + "'";
    str_query += ", '" + QString().setNum(ui->checkBox_tipoBoleto->isChecked()) + "'";
    str_query += ")";

    str_query += "&&END_QUERY&&";


    if(ui->lineEdit_codigo_consignatario->text().length() == 8){
        str_query += "INSERT INTO comprobante_has_persona(persona_cod, comprobante_id, nombre)";
        str_query += "VALUES(";
        str_query += "'" + ui->lineEdit_codigo_consignatario->text() + "'";
        str_query += ", (SELECT MAX(t.id) FROM comprobante AS t)";
        str_query += ", '" + ui->lineEdit_nombre_consignatario->text() + "'";
        str_query += ")";
        str_query += "&&END_QUERY&&";
    }else{

    }

    if(ui->lineEdit_codigo_emisor->text().length() == 11){
        str_query += "INSERT INTO comprobante_has_persona(persona_cod, comprobante_id, nombre)";
        str_query += "VALUES(";
        str_query += "'" + ui->lineEdit_codigo_emisor->text() + "'";
        str_query += ", (SELECT MAX(t.id) FROM comprobante AS t)";
        str_query += ", '" + ui->lineEdit_nombre_emisor->text() + "'";
        str_query += ")";
        str_query += "&&END_QUERY&&";
    }else{

    }



    if(ui->lineEdit_codigo_emisor->text().length() == 11){

    }
    if(ui->lineEdit_codigo_emisor->text().length() == 8){

    }
    if(ui->lineEdit_codigo_emisor->text().length() != 11 && ui->lineEdit_codigo_emisor->text().length() != 8){

    }

    ui->tableWidget->item(0, NOMBRE)->setText(ui->tableWidget->item(0, NOMBRE)->text()+" ORIGEN: "+ui->comboBox_origen->currentText()+" DESTINO: "+ui->comboBox_destino->currentText()+" ASIENTO: "+QString().setNum(ui->spinBox_asiento->value()));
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

            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
            obj.set_str_keyfile((char *)"mykey.pem");
            obj.set_str_password((char *)"xp4Dhe55aQRNP7F");
            obj.set_str_cafile((char *)"myca.pem");
            obj.set_str_certfile((char *)"mycert.pem");

            obj.set_str_sec_username((char *)"20605830464ETRANPUN");
            obj.set_str_sec_password((char *)"corypidT4");

            QString str_ruc = "20605830464";


            QString str_serie = ui->lineEdit_serie->text();
            QString str_numero = ui->lineEdit_numero->text();

            string fileName_zip = "";
            string fileName_xml = "";

            if(ui->comboBox_documento->currentText().compare(BOLETA) == 0){
                if(!SYSTEM->create_boleta("", ui->lineEdit_serie->text(), ui->lineEdit_numero->text()
                                          , total, ui->dateTimeEdit_fecha_emision->dateTime(), ui->lineEdit_codigo_consignatario->text()
                                          , ui->lineEdit_nombre_consignatario->text(), ui->lineEdit_direccion_emisor->text(), ui->lineEdit_telefono->text(), ui->lineEdit_email->text()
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
                                          , total, ui->dateTimeEdit_fecha_emision->dateTime(), ui->lineEdit_codigo_emisor->text()
                                          , ui->lineEdit_nombre_emisor->text(), ui->lineEdit_direccion_emisor->text(), ui->lineEdit_telefono->text(), ui->lineEdit_email->text()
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
    //str_query += "SELECT MAX(id) FROM comprobante";
    //str_query += "&&END_QUERY&&";
    QLineEdit* le = new QLineEdit;
    le->show();

    SYSTEM->multiple_query(str_query);
    le->setText(str_query);

    SYSTEM->start_transaction();

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        qDebug()<<"query ok"<<endl;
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
                print_pdf();
                clear_form();
                int numero = ui->lineEdit_numero->text().toInt();
                ui->lineEdit_numero->setText(QString().setNum(numero+1));
            }
            if(ui->comboBox_documento->currentText().compare(BOLETA) == 0){
                SYSTEM->commit();

                if(ui->checkBox_icbper->isChecked()){
                    ui->checkBox_icbper->setChecked(false);
                    ui->checkBox_icbper->setChecked(true);
                }

                int_commit = 0;
                print_pdf();
                //print_epson();
                clear_form();
                int numero = ui->lineEdit_numero->text().toInt();
                ui->lineEdit_numero->setText(QString().setNum(numero+1));
            }
            // ////////////////////////////////////////////////////////////////////////////////////
            if(ui->comboBox_documento->currentText().compare(FACTURA) == 0){
                SYSTEM->commit();

                if(ui->checkBox_icbper->isChecked()){
                    ui->checkBox_icbper->setChecked(false);
                    ui->checkBox_icbper->setChecked(true);
                }

                int_commit = 0;                                              
                print_pdf();
                //print_epson();
                clear_form();
                int numero = ui->lineEdit_numero->text().toInt();
                ui->lineEdit_numero->setText(QString().setNum(numero+1));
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
void Comprobante::select_bus()
{
    if(tb_currentPiso && tb_currentPiso->text().compare("____") != 0)return;
    if(tb_currentMesa && tb_currentMesa->text().compare("__") != 0)return;
    QString id = "SELECT cc.id FROM comprobante cc WHERE";
    id += " cc.placa='"+tb_currentPiso->text()+"'";
    id += " AND cc.asiento='"+tb_currentMesa->text()+"'";
    id += " AND DATE(cc.fecha_viaje)='"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
    id += " AND TIME_FORMAT(cc.hora_viaje, '%H:%i')='"+ui->timeEdit_hviaje->time().toString("hh:mm")+"'";
    QSqlQuery query;
    if(query.exec(id)){
        query.next();
        id = query.value(0).toString();
    }else{
        return;
    }

    QString str_query = "(SELECT c.nombre, c.serie, c.numero, c.fecha_emision, c.direccion";
    str_query += ", c.pago_item_nombre, c.estado_item_nombre, c.operacion_item_nombre";
    str_query += ", c.tipo_item_nombre, c.estado_sunat, c.estado_nube, c.responseCode";
    str_query += ", c2.id, c2.serie, c2.numero, c.motivo, c.telefono, c.email";
    str_query += " FROM comprobante c";
    str_query += " LEFT JOIN comprobante_has_comprobante ch ON ch.comprobante_id = c.id";
    str_query += " LEFT JOIN comprobante c2 ON ch.comprobante_id1 = c2.id";
    str_query += " WHERE c.id="+id+")";
    str_query += "UNION ALL";
    str_query += "(SELECT ch.persona_cod, per.tipo_item_nombre, (SELECT COUNT(*) FROM comprobante_has_persona ch WHERE ch.comprobante_id="+id+"), ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', '', '', '' FROM comprobante_has_persona ch";
    str_query += " JOIN persona per ON ch.persona_cod = per.cod";
    str_query += " WHERE ch.comprobante_id="+id+")";
    str_query += "UNION ALL";
    str_query += "(SELECT fam.nombre, ch.cantidad, ch.precio, ch.icbper";
    str_query += ", ch.nombre, prod.id, '', ''";
    str_query += ", '', '', '', ''";
    str_query += ", '', '', '', '', '', '' FROM comprobante_has_producto ch";
    str_query += " JOIN producto prod ON ch.producto_id = prod.id";
    str_query += " JOIN familia fam ON prod.familia_id = fam.id";
    str_query += " WHERE ch.comprobante_id="+id+" GROUP BY ch.id)";



    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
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

        ui->lineEdit_serie->setText(str_serie);
        ui->lineEdit_numero->setText(str_numero);
        ui->dateEdit_fviaje->setDate(dt.date());
        if(str_serie[0] == 'B')
            ui->lineEdit_nombre_consignatario->setText(per_nombre);
        else
            ui->lineEdit_nombre_emisor->setText(per_nombre);
        disconnect(ui->comboBox_operacion, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_operacion_currentTextChanged(QString)));
        ui->comboBox_operacion->setCurrentText(operacion_com);
        connect(ui->comboBox_operacion, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_operacion_currentTextChanged(QString)));
        disconnect(ui->comboBox_documento, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_documento_currentTextChanged(QString)));
        ui->comboBox_documento->setCurrentText(tipo_com);
        connect(ui->comboBox_documento, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_documento_currentTextChanged(QString)));
        ui->lineEdit_direccion_emisor->setText(per_direccion);
        ui->lineEdit_telefono->setText(str_telefono);
        ui->lineEdit_email->setText(str_email);

        string fileName_zip = "";
        string fileName_xml = "";

        if(operacion_com.compare(VENTA) != 0)return;

        if(!query.next()) return;

        QString per_cod = query.value(0).toString();
        int per_count = query.value(2).toInt();
        if(per_cod.compare("00000002") == 0){
            per_cod = "";
        }

        if(per_count == 2){
            query.next();
            QString per_tipo = query.value(1).toString();
            if(per_tipo.compare(Persona::cliente_ruc) == 0){
                per_cod = query.value(0).toString();
            }
        }


        double total = 0.0;
        QVector<QString> v_categoria, v_cantidad, v_precio, v_icbper, v_nombre, v_id;
        while(query.next()){
            QString fam_nombre = query.value(0).toString();
            double cantidad = query.value(1).toDouble();
            double precio = query.value(2).toDouble();
            double icbper = query.value(3).toDouble();
            QString prod_nombre = query.value(4).toString();
            QString prod_id = query.value(5).toString();

            v_categoria.push_back(fam_nombre);
            v_cantidad.push_back(QString().setNum(cantidad, ' ', 2));
            v_precio.push_back(QString().setNum(precio, ' ', 2));
            v_icbper.push_back(QString().setNum(icbper, ' ', 2));
            v_nombre.push_back(prod_nombre);
            v_id.push_back(prod_id);

            total += precio;
        }



    }
}
void Comprobante::select_buses()
{
    QString str_query;
    str_query = "SELECT id FROM bus";
    //str_query += " WHERE nro_asientos = '"+QString().setNum(ui->spinBox_nro_asientos->value())+"'";
    str_query += " WHERE DATE(fecha_viaje) = '"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
    str_query += " AND TIME(hora_viaje) = '"+ui->timeEdit_hviaje->time().toString("hh:mm:ss")+"'";
    //str_query += " AND origen = '"+ui->comboBox_origen->currentText()+"'";
    //str_query += " AND destino = '"+ui->comboBox_destino->currentText()+"'";
    str_query += " AND placa = '"+ui->comboBox_placa->currentText()+"'";

    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(!query.next()){
            str_query = "INSERT INTO bus(nro_asientos, fecha_viaje, hora_viaje, origen, destino, placa)VALUES(";
            str_query += "'"+QString().setNum(ui->spinBox_nro_asientos->value())+"'";
            str_query += ", '"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
            str_query += ", '"+ui->timeEdit_hviaje->time().toString("hh:mm:ss")+"'";
            str_query += ", '"+ui->comboBox_origen->currentText()+"'";
            str_query += ", '"+ui->comboBox_destino->currentText()+"'";
            str_query += ", '"+ui->comboBox_placa->currentText()+"')";

            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){

            }
        }else{
            str_query = "UPDATE bus SET";
            str_query += " nro_asientos = '"+QString().setNum(ui->spinBox_nro_asientos->value())+"'";
            str_query += ", fecha_viaje = '"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
            str_query += ", hora_viaje= '"+ui->timeEdit_hviaje->time().toString("hh:mm:ss")+"'";
            str_query += ", origen = '"+ui->comboBox_origen->currentText()+"'";
            str_query += ", destino = '"+ui->comboBox_destino->currentText()+"'";
            str_query += ", placa = '"+ui->comboBox_placa->currentText()+"'";
            str_query += " WHERE id = '"+query.value(0).toString()+"'";
            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){

            }
        }
    }else{

    }

    setInfoBuses();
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

    qDebug()<<"familia_closing"<<endl;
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

    qDebug()<<"plato_closing"<<endl;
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

    if(index_persona == 1){
        this->tipo_persona1 = tipo_persona;
        ui->lineEdit_codigo_emisor->setText(cod);
        ui->lineEdit_nombre_emisor->setText(nombre);
        ui->lineEdit_direccion_emisor->setText(direccion);

        //this->tipo_persona = tipo_persona;
        if(this->tipo_persona1.compare(Persona::cliente_dni) == 0){
            ui->lineEdit_codigo_consignatario->setText(cod);
            ui->lineEdit_nombre_consignatario->setText(nombre);
        }
    }
    if(index_persona == 2){
        this->tipo_persona2 = tipo_persona;

        ui->lineEdit_codigo_consignatario->setText(cod);
        ui->lineEdit_nombre_consignatario->setText(nombre);
    }
    if(index_persona == 3){
        this->tipo_persona3 = tipo_persona;

        ui->lineEdit_codigo_licencia1->setText(cod);
        ui->lineEdit_nombre_conductor1->setText(nombre);
    }
    if(index_persona == 4){
        this->tipo_persona4 = tipo_persona;

        ui->lineEdit_codigo_licencia2->setText(cod);
        ui->lineEdit_nombre_conductor2->setText(nombre);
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

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        QString precio = "0.0", descripcion, id, nombre_alias, id_2;
        if(query.next()){
            precio = QString().setNum(query.value(0).toDouble(), ' ', 2);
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
                cant++;
                d_precio *= cant;
                qDebug()<<cant<<endl;
                qDebug()<<d_precio<<endl;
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
                                                          | Qt::ItemIsEnabled);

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
    insert_venta("Activo");
}

void Comprobante::on_pushButton_masterCard_clicked()
{
    this->pago = "Master Card";
    insert_venta("Activo");
}

void Comprobante::on_pushButton_visa_clicked()
{
    this->pago = "Visa";
    insert_venta("Activo");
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
    qDebug()<<"ret: "<<ret<<endl;
    switch(ret){
    /*
    case 0:{
        qDebug()<<"boleta"<<endl;
        documento = BOLETA;
    }break;
    case 1:{
        qDebug()<<"factura"<<endl;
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
        //qDebug()<<"guardar"<<endl;
        //documento = TICKET;
    }break;
    case 1:{
        qDebug()<<"cancel"<<endl;
        return;
    }break;
    }
    insert_venta("Activo");
}
void Comprobante::showEvent(QShowEvent *event)
{
    event->accept();

    afterShow = true;    

    ui->spinBox_col_pisos->setValue(2);
    ui->spinBox_fil_mesas->setValue(5);
    ui->spinBox_col_mesas->setValue(5);
    //if(isMaximized()){
        qDebug()<<"isMaximized"<<endl;

        QString str_query = "";
        QSqlQuery query;

        str_query += "SELECT splitter_1, splitter_2, splitter_3";
        str_query += ", familia_filas, familia_columnas";
        str_query += ", plato_filas, plato_columnas, clave_wifi, fondo_tapiz FROM datos";

        qDebug()<<str_query<<endl;
        if(query.exec(str_query)){
            qDebug()<<"query ok"<<endl;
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

            on_comboBox_destino_currentTextChanged("CHALLHUAHUACHO");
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
    event->accept();


    QString str_query = "";
    QSqlQuery query;

    str_query += "UPDATE datos SET";
    //str_query += " splitter_1 = " + QString().setNum(0.0);
    //str_query += ", splitter_2 = " + QString().setNum(0.0);
    str_query += " familia_filas = " + QString().setNum(ui->spinBox_familia_filas->value());
    str_query += ", familia_columnas = " + QString().setNum(ui->spinBox_familia_columnas->value());
    str_query += ", plato_filas = " + QString().setNum(ui->spinBox_plato_filas->value());
    str_query += ", plato_columnas = " + QString().setNum(ui->spinBox_plato_columnas->value());
    str_query += ", fondo_tapiz = '" + fondoTapiz + "'";

    qDebug() << "0.0" << endl;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){        
        qDebug()<<"query ok"<<endl;
    }else{
        qDebug()<<"query bad"<<endl;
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


                sunat_consultaRUC.set_data(label_captcha, ui->lineEdit_codigo_emisor
                                           , lineEdit_captcha, ui->lineEdit_nombre_emisor, 0, 0
                                           , ui->lineEdit_direccion_emisor, 0, 0
                                           , tableWidget_establecimientos);

                label_captcha->hide();
                lineEdit_captcha->hide();
                tableWidget_establecimientos->hide();

                reniec_consultDNI1.set_data(label_captcha, ui->lineEdit_codigo_emisor
                                           , lineEdit_captcha, ui->lineEdit_nombre_emisor
                                           , ui->lineEdit_direccion_emisor);

                reniec_consultDNI2.set_data(new QLabel(this), ui->lineEdit_codigo_consignatario
                                           , new QLineEdit(this), ui->lineEdit_nombre_consignatario
                                           , new QLineEdit(this));
            }

            return true;
        }
        if(event->type() == QEvent::ApplicationStateChange){
            qDebug()<<"wheel"<<endl;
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
                //ui->pushButton_efectivo->click();
                return true;
            }break;
            case Qt::Key_F2:{
                //ui->pushButton_izipay->click();
                return true;
            }break;
            case Qt::Key_F3:{
                //ui->pushButton_visa->click();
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
            qDebug()<<"return comboBox"<<endl;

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

    if(ui->tableWidget->rowCount() == 1){
        ui->tableWidget->removeRow(0);
    }
    on_comboBox_plato_activated(toolB->text());

    if(ui->comboBox_familia->currentText().compare("Encomienda", Qt::CaseInsensitive) == 0){
        ui->checkBox_exo->setChecked(false);
    }else{
        ui->checkBox_exo->setChecked(false);
    }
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
                //double cantidad = 1.0;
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
        on_checkBox_exo_toggled(ui->checkBox_exo->isChecked());
    }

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
    /*
    double pago = ui->doubleSpinBox_pago->value();
    double total = arg1;
    double vuelto = pago - total - ui->doubleSpinBox_delivery->value();

    qDebug()<<pago<<" "<<total<<" "<<vuelto<<endl;
    ui->doubleSpinBox_vuelto->setValue(vuelto);*/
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
        if(ui->lineEdit_nombre_emisor->text().compare("") == 0) {
            QMessageBox::warning(this, "Advertencia", "Ingrese nombre.", "Aceptar");
            return;
        }

        if(ui->tableWidget->rowCount() == 0){
            QMessageBox::warning(this, "Advertencia", "No hay detalle en la venta.", "Aceptar");
            return;
        }

        QFile file("print_dorado.dat");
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
        //out << (qint64)0x001B7402;

        //SYSTEM->insertImage(out, "npedido_leal_gris_epson.png");
        /*
        for(int j = 0; j < 4; j++){
            out<<(qint64)0x0A;
        }*/
        //qDebug()<<getchar()<<endl;
        //SYSTEM->epson_lineFeed(out);

        QVector<QString> centerTexts;

        centerTexts.push_back("RUC: 20603138351");
        centerTexts.push_back("R. Social: GRUPO INVERSIONES");
        centerTexts.push_back("EL DORADO E.I.R.L.");
        centerTexts.push_back("Direccion: ASOC. CIUDAD MUNUCIPAL");
        centerTexts.push_back("MZA. E, LTE, 8");
        centerTexts.push_back(" AREQUIPA - AREQUIPA - CERRO COLORADO");
        centerTexts.push_back(" PERU Tel. 054-315471");
        centerTexts.push_back("                                          ");
        centerTexts.push_back("                                          ");
    /*
        if(str_tipo_item == str_npedido)
            centerTexts.push_back("Ticket Nota de Pedido");

        if(str_tipo_item == str_salida)
            centerTexts.push_back("Ticket Salida");
    */
        QString operacion = ui->comboBox_operacion->currentText();
        QString documento = ui->comboBox_documento->currentText();
        if(documento.compare("Pre-Venta") == 0){
            centerTexts.push_back("TICKET");
            centerTexts.push_back("                                          ");
            QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
            centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);
            if(ui->lineEdit_codigo_emisor->text().length() == 8){
                centerTexts.push_back("DNI: "+ui->lineEdit_codigo_emisor->text());
            }
            if(ui->lineEdit_codigo_emisor->text().length() == 11){
                centerTexts.push_back("RUC: "+ui->lineEdit_codigo_emisor->text());
            }
            QString nombre = "Nombre: " + ui->lineEdit_nombre_emisor->text();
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
        if(documento.compare("Boleta") == 0){
            centerTexts.push_back("BOLETA ELECTRONICA");
            centerTexts.push_back("                                          ");
            QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
            centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);
            if(ui->lineEdit_codigo_emisor->text().length() == 8){
                centerTexts.push_back("DNI: "+ui->lineEdit_codigo_emisor->text());
            }
            QString nombre = "Nombre: " + ui->lineEdit_nombre_emisor->text();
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
            QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
            centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);

            centerTexts.push_back("RUC: " + ui->lineEdit_codigo_emisor->text());

            QString nombre = "Razon S.: " + ui->lineEdit_nombre_emisor->text();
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

        QString direccion = "Direccion: " + ui->lineEdit_direccion_emisor->text();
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

        QString str_d = QString().setNum(0.00, ' ', 2);
        SYSTEM->justified(str_d, 6);
        QString str_v = QString().setNum(0.00, ' ', 2);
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
        if(documento.compare("Factura") == 0){
            totales.push_back(str_sub_total);
            totales.push_back(str_igv);
            totales.push_back(str_icbper);
        }
        totales.push_back(str_total);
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
        //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Para descargar su comprobante"), 42));
        //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Ingrese a \"elpolloleal.com\""), 42));
        //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("\"'Cambiar a Boleta o Factura'\""), 48));

        SYSTEM->epson_lineFeed(out);
        SYSTEM->epson_lineFeed(out);
        SYSTEM->epson_lineFeed(out);
        SYSTEM->epson_lineFeed(out);
        SYSTEM->epson_lineFeed(out);
        SYSTEM->epson_lineFeed(out);
        SYSTEM->epson_lineFeed(out);


        out << (qint64)0x001B6401;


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
        QString lpt_print = "\"\\\\localhost\\STAR-SP700R\"";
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
    if(ui->lineEdit_nombre_emisor->text().compare("") == 0) {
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

    // DLE ENQ
    out << (qint64)0x00100502;

    // SELECT CHARACTER CODE TABLE PC850 MULTILINGUAL
    //out << (qint64)0x001B7402;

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
    //centerTexts.push_back("                                          ");
/*
    if(str_tipo_item == str_npedido)
        centerTexts.push_back("Ticket Nota de Pedido");

    if(str_tipo_item == str_salida)
        centerTexts.push_back("Ticket Salida");
*/
    QString operacion = ui->comboBox_operacion->currentText();
    QString documento = ui->comboBox_documento->currentText();
    if(documento.compare("Boleta") == 0){
        centerTexts.push_back("BOLETA ELECTRONICA");
        centerTexts.push_back("                                          ");
        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);
        if(ui->lineEdit_codigo_emisor->text().length() == 8){
            centerTexts.push_back("DNI: "+ui->lineEdit_codigo_emisor->text());
        }
        //ui->radioButton_llevar->isChecked();
        QString nombre = "Nombre: " + ui->lineEdit_nombre_emisor->text();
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
        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);

        centerTexts.push_back("RUC: " + ui->lineEdit_codigo_emisor->text());

        QString nombre = "Razon S.: " + ui->lineEdit_nombre_emisor->text();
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

    QString direccion = "Direccion: " + ui->lineEdit_direccion_emisor->text();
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

        //QString peso = ui->tableWidget->item(i, 3)->text();
        //QString p_unit = ui->tableWidget->item(i, 4)->text();
        QString p_total = ui->tableWidget->item(i, PRECIO)->text();

        //int indexPos = descripcion.indexOf("parrilla", Qt::CaseInsensitive);
        if(descripcion.compare("Res a la Parrilla") == 0 || descripcion.compare("Lechon a la Parrilla") == 0
                || descripcion.compare("Pechuga a la Parrilla") == 0){
            val_cantidad += cantidad.toDouble();
            val_p_total += p_total.toDouble();
            hasParrilla = true;
            continue;
        }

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
    }
    if(hasParrilla){
        QString categoria = "Parrillas";
        QString cantidad = QString().setNum(val_cantidad, ' ', 0);
        QString unidad = "UND";
        QString descripcion = "Parrilla";

        QString p_total = QString().setNum(val_p_total, ' ', 2);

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

    QString str_d = QString().setNum(0.00, ' ', 2);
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
    //if(documento.compare("Factura") == 0){
        totales.push_back(str_sub_total);
        totales.push_back(str_igv);
        totales.push_back(str_icbper);
    //}
    totales.push_back(str_total);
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
    SYSTEM->epson_printText(out, SYSTEM->centerText(digestValue, 42));
    SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Para descargar su comprobante"), 42));
    SYSTEM->epson_printText(out, SYSTEM->centerText(QString("Ingrese a \"www.elpolloleal.com\""), 42));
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

    QString lpt_print = "\"\\\\localhost\\EPSON TM-T88V Receipt\"";

    QString command = "copy /b " + app_dir
                        + " " + lpt_print + " < nul";

    qDebug() << command << endl;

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
    qDebug() << arg1 << endl;

    double pago = arg1.toDouble();
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total;

    ui->doubleSpinBox_vuelto->setValue(vuelto);
}

void Comprobante::on_lineEdit_pago_textChanged(const QString &arg1)
{
    qDebug() << arg1 << endl;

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
    qDebug()<<"ret: "<<ret<<endl;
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


    qDebug()<<command<<endl;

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

            qDebug()<<confirmado<<endl;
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
        if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
            tipo_documento = TICKET;
            ui->label_codigo_emisor->hide();
            ui->lineEdit_codigo_emisor->hide();
            ui->label_nombre_emisor->hide();
            ui->lineEdit_nombre_emisor->hide();
            ui->label_direccion_emisor->hide();
            ui->lineEdit_direccion_emisor->hide();
            ui->pushButton_edit_emisor->hide();
        }
        if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
            tipo_documento = BOLETA;
            ui->label_codigo_emisor->hide();
            ui->lineEdit_codigo_emisor->hide();
            ui->label_nombre_emisor->hide();
            ui->lineEdit_nombre_emisor->hide();
            ui->label_direccion_emisor->hide();
            ui->lineEdit_direccion_emisor->hide();
            ui->pushButton_edit_emisor->hide();
        }
        if(ui->comboBox_documento->currentText().compare("Factura") == 0){
            tipo_documento = FACTURA;
            ui->label_codigo_emisor->show();
            ui->lineEdit_codigo_emisor->show();
            ui->label_nombre_emisor->show();
            ui->lineEdit_nombre_emisor->show();
            ui->label_direccion_emisor->show();
            ui->lineEdit_direccion_emisor->show();
            ui->pushButton_edit_emisor->show();
        }
        QSqlQuery query;
        QString str_query = "";
        str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
        str_query += QString()+" WHERE operacion_item_nombre = '"+VENTA"' AND tipo_item_nombre = '"+TICKET+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query<<endl;
        if(query.exec(str_query)){
            if(query.next()){
                ui->lineEdit_serie->setText(query.value(0).toString());
                ui->lineEdit_numero->setText(query.value(1).toString());
            }else{
                if(tipo_documento.compare(BOLETA) == 0){
                    ui->lineEdit_serie->setText("B001");
                    ui->lineEdit_numero->setText("1");
                }
                if(tipo_documento.compare(TICKET) == 0){
                    ui->lineEdit_serie->setText("T001");
                    ui->lineEdit_numero->setText("1");
                }
                if(tipo_documento.compare(FACTURA) == 0){
                    ui->lineEdit_serie->setText("F001");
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
    ui->lineEdit_codigo_emisor->clear();
    ui->lineEdit_direccion_emisor->clear();
    ui->lineEdit_nombre_emisor->clear();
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
    double vuelto = pago - total;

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
        if(ui->checkBox_tipoBoleto->isChecked()){
            ui->label_codigo_emisor->hide();
            ui->lineEdit_codigo_emisor->hide();
            ui->label_nombre_emisor->hide();
            ui->lineEdit_nombre_emisor->hide();
            ui->label_direccion_emisor->hide();
            ui->lineEdit_direccion_emisor->hide();
            ui->pushButton_edit_emisor->hide();
        }else{

        }

    }
    if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
        tipo_documento = BOLETA;
        if(ui->checkBox_tipoBoleto->isChecked()){
            ui->label_codigo_emisor->hide();
            ui->lineEdit_codigo_emisor->hide();
            ui->label_nombre_emisor->hide();
            ui->lineEdit_nombre_emisor->hide();
            ui->label_direccion_emisor->hide();
            ui->lineEdit_direccion_emisor->hide();
            ui->pushButton_edit_emisor->hide();
        }

    }
    if(ui->comboBox_documento->currentText().compare("Factura") == 0){
        tipo_documento = FACTURA;
        if(ui->checkBox_tipoBoleto->isChecked()){
            ui->label_codigo_emisor->show();
            ui->lineEdit_codigo_emisor->show();
            ui->label_nombre_emisor->show();
            ui->lineEdit_nombre_emisor->show();
            ui->label_direccion_emisor->show();
            ui->lineEdit_direccion_emisor->show();
            ui->pushButton_edit_emisor->show();
        }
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
            if(tipo_documento.compare(BOLETA)==0 || tipo_documento.compare(FACTURA)==0){
                if(serie.compare("B001")==0)
                    serie="B001";
                if(serie.compare("F001")==0)
                    serie="F001";
            }
            ui->lineEdit_serie->setText(serie);
            ui->lineEdit_numero->setText(query.value(1).toString());
        }else{
            if(tipo_documento.compare(BOLETA) == 0){
                ui->lineEdit_serie->setText("B001");
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(TICKET) == 0){
                ui->lineEdit_serie->setText("T001");
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(FACTURA) == 0){
                ui->lineEdit_serie->setText("F001");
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
    }
}
void Comprobante::clear_form()
{
    ui->lineEdit_codigo_emisor->clear();
    ui->lineEdit_direccion_emisor->clear();
    ui->lineEdit_nombre_emisor->clear();
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    ui->doubleSpinBox_pago->setValue(0.0);
    ui->doubleSpinBox_total->setValue(0.0);
    ui->doubleSpinBox_vuelto->setValue(0.0);

    //tipo_persona1 = Persona::cliente_dni;
}

void Comprobante::print_pdf()
{
    QProcess::execute("taskkill /IM AcroRd32.exe /F");

    QString fileName = "20605830464-"+ui->lineEdit_serie->text()+"-"+ui->lineEdit_numero->text()+".PDF";
    QPrinter printer(QPrinter::HighResolution);

    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    //printer.setResolution(524);
    printer.setPageSize(QPageSize(QPageSize::A5));

    //printer.setFullPage(true);
    printer.setPageMargins(QMarginsF(0, 0, 0, 0));

    QPainter painter;
    painter.begin(&printer);

    QPen myPen(Qt::black, 2, Qt::SolidLine);
    painter.setPen(myPen);

    float factor = 0.7f;
    float posX = 450.0F;
    float posY = 450.0F;

    painter.drawImage(QRectF(posX*factor, posY*factor, 6500.0f*factor, 1500.0f*factor),
                     QImage(":/new/Iconos/logo.png"));

    int font_size = 8;
    QFont font;
    font.setFamily("Times New Roman");
    font.setPointSize(font_size);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    painter.drawRect(QRectF((posX + 6500.0F + 150.0F)*factor, posY*factor, 2350.0f*factor, 1500.0f*factor));

    font.setFamily("Times New Roman");
    font.setPointSize(font_size);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    QString documento;
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
        documento = "Pre-Venta";
    }
    if(ui->comboBox_documento->currentText().compare(BOLETA) == 0){
        documento = QString()+BOLETA+" ELECTRONICA";
    }
    if(ui->comboBox_documento->currentText().compare(FACTURA) == 0){
        documento = QString()+FACTURA+" ELECTRONICA";
    }
    painter.drawText(QRectF((posX + 6500.0F + 150.0F)*factor, (posY+350.0F)*factor, 2350.0f*factor, 200.0f*factor),
                     Qt::AlignCenter, documento.toUpper());
    painter.drawText(QRectF((posX + 6500.0F + 150.0F)*factor, (posY+700.0F)*factor, 2350.0f*factor, 200.0f*factor),
                     Qt::AlignCenter, "RUC: 20605830464");
    painter.drawText(QRectF((posX + 6500.0F + 150.0F)*factor, (posY+1050.0F)*factor, 2350.0f*factor, 200.0f*factor),
                     Qt::AlignCenter, ui->lineEdit_serie->text()+" - "+ui->lineEdit_numero->text());

    //  /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    posY = 450.0F + 1500.0F + 150.0F;

    painter.drawLine(QPointF(posX*factor, posY*factor), QPointF(9150.0f*factor, posY*factor));

    font.setFamily("Times New Roman");
    font.setPointSize(font_size);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX*factor, (posY += 150.0F)*factor, 1500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, "Fecha Emision   ");
    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF((posX+1500.F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, ui->dateTimeEdit_fecha_emision->date().toString("dd/MM/yyyy"));
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF((posX+3000.F)*factor, posY*factor, 1500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, "Hora de viaje   ");
    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF((posX+4500.F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, ui->timeEdit_hviaje->time().toString("hh:mm"));
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF((posX+6000.F)*factor, posY*factor, 1500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, "Asiento   ");
    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF((posX+7500.F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, QString().setNum(ui->spinBox_asiento->value()));



    font.setFamily("Times New Roman");
    font.setPointSize(font_size);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    if(ui->checkBox_tipoBoleto->isChecked() == true){
        painter.drawText(QRectF(posX*factor, (posY += 200.0F)*factor, 1500.0f*factor, 200.0f*factor),
                         Qt::AlignLeft, "Pasajero(a)   ");
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF((posX+1500.0F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                         Qt::AlignLeft, ui->lineEdit_nombre_consignatario->text());

        font.setBold(true);
        painter.setFont(font);

        painter.drawText(QRectF(posX*factor, (posY += 200.0F)*factor, 1500.0f*factor, 200.0f*factor),
                         Qt::AlignLeft, "DNI     ");
        font.setBold(false);
        painter.setFont(font);
        painter.drawText(QRectF((posX+1500.0F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                         Qt::AlignLeft, ui->lineEdit_codigo_consignatario->text());

        if(ui->comboBox_documento->currentText().compare(FACTURA) == 0){
            painter.drawText(QRectF(posX*factor, (posY += 200.0F)*factor, 1500.0f*factor, 200.0f*factor),
                             Qt::AlignLeft, "Señor(es)   ");
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF((posX+1500.0F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                             Qt::AlignLeft, ui->lineEdit_nombre_emisor->text());

            if(ui->lineEdit_codigo_emisor->text().length() == 11){
                font.setBold(true);
                painter.setFont(font);

                painter.drawText(QRectF(posX*factor, (posY += 200.0F)*factor, 1500.0f*factor, 200.0f*factor),
                             Qt::AlignLeft, "RUC   ");
                font.setBold(false);
                painter.setFont(font);
                painter.drawText(QRectF((posX+1500.0F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                                 Qt::AlignLeft, ui->lineEdit_codigo_emisor->text());
            }
        }
    }else{
        if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0 || ui->comboBox_documento->currentText().compare(BOLETA) == 0 || ui->comboBox_documento->currentText().compare(FACTURA) == 0){
            painter.drawText(QRectF(posX*factor, (posY += 200.0F)*factor, 1500.0f*factor, 200.0f*factor),
                             Qt::AlignLeft, "Consignatario(a)   ");
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF((posX+1500.0F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                             Qt::AlignLeft, ui->lineEdit_nombre_consignatario->text());

            font.setBold(true);
            painter.setFont(font);

            painter.drawText(QRectF(posX*factor, (posY += 200.0F)*factor, 1500.0f*factor, 200.0f*factor),
                             Qt::AlignLeft, "DNI     ");
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF((posX+1500.0F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                             Qt::AlignLeft, ui->lineEdit_codigo_consignatario->text());

            painter.drawText(QRectF(posX*factor, (posY += 200.0F)*factor, 1500.0f*factor, 200.0f*factor),
                             Qt::AlignLeft, "Señor(es)   ");
            font.setBold(false);
            painter.setFont(font);
            painter.drawText(QRectF((posX+1500.0F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                             Qt::AlignLeft, ui->lineEdit_nombre_emisor->text());
            if(ui->lineEdit_codigo_emisor->text().length() == 8){
                font.setBold(true);
                painter.setFont(font);

                painter.drawText(QRectF(posX*factor, (posY += 200.0F)*factor, 1500.0f*factor, 200.0f*factor),
                                 Qt::AlignLeft, "DNI     ");
                font.setBold(false);
                painter.setFont(font);
                painter.drawText(QRectF((posX+1500.0F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                                 Qt::AlignLeft, ui->lineEdit_codigo_emisor->text());
            }

            if(ui->lineEdit_codigo_emisor->text().length() == 11){
                font.setBold(true);
                painter.setFont(font);

                painter.drawText(QRectF(posX*factor, (posY += 200.0F)*factor, 1500.0f*factor, 200.0f*factor),
                             Qt::AlignLeft, "RUC   ");
                font.setBold(false);
                painter.setFont(font);
                painter.drawText(QRectF((posX+1500.0F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                                 Qt::AlignLeft, ui->lineEdit_codigo_emisor->text());
            }
            if(ui->lineEdit_codigo_emisor->text().length() != 11 || ui->lineEdit_codigo_emisor->text().length() != 8){

            }
        }
    }



    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX*factor, (posY += 200.0F)*factor, 1500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, "Dirección   ");
    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF((posX+1500.0F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, ui->lineEdit_direccion_emisor->text().mid(0, 70));
    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF((posX+1500.0F)*factor, (posY += 200.0F)*factor, 7500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, ui->lineEdit_direccion_emisor->text().mid(70, 70));

    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX*factor, (posY += 200.0F)*factor, 1500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, "Tel/Cel   ");
    font.setBold(false);
    painter.setFont(font);
    painter.drawText(QRectF((posX+1500.0F)*factor, posY*factor, 7500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, ui->lineEdit_telefono->text());


    font.setFamily("Times New Roman");
    font.setPointSize(font_size*2);
    font.setUnderline(false);
    painter.setFont(font);

    painter.drawLine(QPointF(posX*factor, (posY += 350.0F)*factor), QPointF(9150.0f*factor, posY*factor));

    posY += 150.0F;

    font.setFamily("Times New Roman");
    font.setPointSize(font_size);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRectF(posX*factor, posY*factor, 500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, "NUM");
    painter.drawRect(QRectF(posX*factor, posY*factor, 500.0f*factor, 200.0f*factor));


    painter.drawText(QRectF((posX+500.0F)*factor, posY*factor, 4500.0f*factor, 200.0f*factor),
                     Qt::AlignLeft, "DESCRIPCION");
    painter.drawRect(QRectF((posX+500.0F)*factor, posY*factor, 4500.0f*factor, 200.0f*factor));

    painter.drawText(QRectF((posX+5000.0F)*factor, posY*factor, 1000.0f*factor, 200.0f*factor),
                    Qt::AlignLeft, "UNIDAD");
    painter.drawRect(QRectF((posX+5000.0F)*factor, posY*factor, 1000.0f*factor, 200.0f*factor));

    painter.drawText(QRectF((posX+6000.0F)*factor, posY*factor, 1000.0f*factor, 200.0f*factor),
                    Qt::AlignLeft, "CANTIDAD");
    painter.drawRect(QRectF((posX+6000.0F)*factor, posY*factor, 1000.0f*factor, 200.0f*factor));

    painter.drawText(QRectF((posX+7000.0F)*factor, posY*factor, 1000.0f*factor, 200.0f*factor),
                    Qt::AlignLeft, "P. UNIT");
    painter.drawRect(QRectF((posX+7000.0F)*factor, posY*factor, 1000.0f*factor, 200.0f*factor));

    painter.drawText(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0f*factor),
                    Qt::AlignLeft, "TOTAL");
    painter.drawRect(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0f*factor));

    for(int i=0; i<ui->tableWidget->rowCount(); i++){
        QString nombre ;
        if(ui->lineEdit_serie->text().compare("") == 0)
            nombre = ui->tableWidget->item(i, NOMBRE)->text();
        else
            nombre = ui->tableWidget->item(i, NOMBRE)->text();
        QString unidad = ui->tableWidget->item(i, UNIDAD)->text();
        QString cantidad = QString().setNum(ui->tableWidget->item(i, CANTIDAD)->text().toDouble(), ' ', 2);
        QString temp_precio = ui->tableWidget->item(i, PRECIO)->text();
        temp_precio.replace(",","");
        QString precio = QString().setNum(temp_precio.toDouble(), ' ', 2);
        double pu = precio.toDouble()/cantidad.toDouble();
        QString p_unit = QString().setNum(pu, ' ', 2);

        precio = QString("%L1").arg(precio.toDouble(), 0, 'f', 2);
        p_unit = QString("%L1").arg(p_unit.toDouble(), 0, 'f', 2);

        nombre.replace("\t", " ");
        nombre.replace("\n", " ");
        nombre.replace("\r", " ");

        float altura = 0.0F;
        int size = 35;
        if(nombre.length() > size){
            int recorrido = 0;
            while(recorrido < nombre.length()) {
                if(nombre[recorrido+size-1] == ' '){
                    painter.drawText(QRectF((posX+500.0F)*factor, (posY += 200.0F)*factor, 4500.0f*factor, 200.0f*factor),
                                     Qt::AlignLeft, nombre.mid(recorrido, size));
                    recorrido += size;
                    altura += 200.0F;
                }else{
                    if(nombre[recorrido+size] == ' '){
                        painter.drawText(QRectF((posX+500.0F)*factor, (posY += 200.0F)*factor, 4500.0f*factor, 200.0f*factor),
                                         Qt::AlignLeft, nombre.mid(recorrido, size));
                        recorrido += size;
                        altura += 200.0F;
                    }else{
                        if((recorrido+size) > nombre.length()){
                            painter.drawText(QRectF((posX+500.0F)*factor, (posY += 200.0F)*factor, 4500.0f*factor, 200.0f*factor),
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
                            painter.drawText(QRectF((posX+500.0F)*factor, (posY += 200.0F)*factor, 4500.0f*factor, 200.0f*factor),
                                             Qt::AlignLeft, nombre.mid(recorrido, size));
                            recorrido += size;
                            altura += 200.0F;
                        }else{
                            painter.drawText(QRectF((posX+500.0F)*factor, (posY += 200.0F)*factor, 4500.0f*factor, 200.0f*factor),
                                             Qt::AlignLeft, nombre.mid(recorrido, size-count-1));
                            recorrido += size-count-1;
                            altura += 200.0F;
                        }
                    }
                }

            }

        }else{

            posY += 200.0F;
            painter.drawText(QRectF((posX+500.0F)*factor, posY*factor, 4500.0f*factor, 200.0f*factor),
                             Qt::AlignLeft, nombre);
            altura += 200.0F;
        }

        font.setFamily("Times New Roman");
        font.setPointSize(font_size);
        font.setUnderline(false);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QRectF(posX*factor, (posY-altura+200.0F)*factor, 500.0f*factor, altura*factor),
                         Qt::AlignLeft, QString().setNum(i+1));
        painter.drawRect(QRectF(posX*factor, (posY-altura+200.0F)*factor, 500.0f*factor, altura*factor));

        painter.drawRect(QRectF((posX+500.0F)*factor, (posY-altura+200.0F)*factor, 4500.0f*factor, altura*factor));

        painter.drawText(QRectF((posX+5000.0F)*factor, (posY-altura+200.0F)*factor, 1000.0f*factor, altura*factor),
                        Qt::AlignLeft, unidad);
        painter.drawRect(QRectF((posX+5000.0F)*factor, (posY-altura+200.0F)*factor, 1000.0f*factor, altura*factor));

        painter.drawText(QRectF((posX+6000.0F)*factor, (posY-altura+200.0F)*factor, 1000.0f*factor, altura*factor),
                        Qt::AlignLeft, cantidad);
        painter.drawRect(QRectF((posX+6000.0F)*factor, (posY-altura+200.0F)*factor, 1000.0f*factor, altura*factor));

        painter.drawText(QRectF((posX+7000.0F)*factor, (posY-altura+200.0F)*factor, 1000.0f*factor, altura*factor),
                        Qt::AlignLeft, p_unit);
        painter.drawRect(QRectF((posX+7000.0F)*factor, (posY-altura+200.0F)*factor, 1000.0f*factor, altura*factor));

        painter.drawText(QRectF((posX+8000.0F)*factor, (posY-altura+200.0F)*factor, 1000.0f*factor, altura*factor),
                        Qt::AlignRight, precio);
        painter.drawRect(QRectF((posX+8000.0F)*factor, (posY-altura+200.0F)*factor, 1000.0f*factor, altura*factor));
        qDebug()<<"end: "<<i<<endl;
    }
        painter.drawText(QRectF(posX*factor, (posY+400.0F)*factor, 7000.0f*factor, 200.0F*factor),
                        Qt::AlignLeft, SYSTEM->generate_cbc_value(ui->doubleSpinBox_total->value(), 0));

    // //////////////////////////////////////////////////////////////////////////////////////////////////
    font.setFamily("Times New Roman");
    font.setPointSize(font_size);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    double val_total = ui->doubleSpinBox_total->value();

    font.setFamily("Times New Roman");
    font.setPointSize(font_size);
    font.setUnderline(false);
    font.setBold(true);
    painter.setFont(font);

    QString str_moneda;
    if(0 == 0)
        str_moneda = "S/.";
    else
        str_moneda = "$";

    painter.drawText(QRectF((posX+7000.0F)*factor, (posY+=200.0F)*factor, 1000.0f*factor, 200.0F*factor),
                    Qt::AlignRight, "Op. Exo. "+str_moneda);
    painter.drawRect(QRectF((posX+7000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor));

    if(ui->checkBox_exo->isChecked() == true){
        painter.drawText(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor),
                        Qt::AlignRight, QString("%L1").arg(val_total, 0, 'f', 2));
        painter.drawRect(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor));
    }else{
        painter.drawText(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor),
                        Qt::AlignRight, QString("%L1").arg(0.00, 0, 'f', 2));
        painter.drawRect(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor));
    }

    painter.drawText(QRectF((posX+7000.0F)*factor, (posY+=200.0F)*factor, 1000.0f*factor, 200.0F*factor),
                    Qt::AlignRight, "Sub-total "+str_moneda);
    painter.drawRect(QRectF((posX+7000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor));

    if(ui->checkBox_exo->isChecked() == true){
        painter.drawText(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor),
                        Qt::AlignRight, QString("%L1").arg(0.00, 0, 'f', 2));
        painter.drawRect(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor));
    }else{
        painter.drawText(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor),
                        Qt::AlignRight, QString("%L1").arg(val_total/1.18, 0, 'f', 2));
        painter.drawRect(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor));
    }

    painter.drawText(QRectF((posX+7000.0F)*factor, (posY+=200.0F)*factor, 1000.0f*factor, 200.0F*factor),
                    Qt::AlignRight, "IGV "+str_moneda);
    painter.drawRect(QRectF((posX+7000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor));

    if(ui->checkBox_exo->isChecked() == true){
        painter.drawText(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor),
                        Qt::AlignRight, QString("%L1").arg(0.00, 0, 'f', 2));
        painter.drawRect(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor));
    }else{
        painter.drawText(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor),
                        Qt::AlignRight, QString("%L1").arg(val_total/1.18*0.18, 0, 'f', 2));
        painter.drawRect(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor));
    }

    painter.drawText(QRectF((posX+7000.0F)*factor, (posY+=200.0F)*factor, 1000.0f*factor, 200.0F*factor),
                    Qt::AlignRight, "TOTAL "+str_moneda);
    painter.drawRect(QRectF((posX+7000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor));

    painter.drawText(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor),
                    Qt::AlignRight, QString("%L1").arg(val_total, 0, 'f', 2));
    painter.drawRect(QRectF((posX+8000.0F)*factor, posY*factor, 1000.0f*factor, 200.0F*factor));

    if(digestValue.length() != 0)
        painter.drawText(QRectF(posX*factor, (posY+=400.0F)*factor, 9000.0f*factor, 200.0F*factor),
                        Qt::AlignLeft, "Hash: "+this->digestValue);
    painter.drawText(QRectF(posX*factor, (posY+=400.0F)*factor, 9000.0f*factor, 200.0F*factor),
                    Qt::AlignLeft, "*NO SE ACEPTAN CAMBIOS NI DEVOLUCIONES.");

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
    QProcess::startDetached(command);
}

void Comprobante::on_pushButton_limpiar_clicked()
{
    clear_form();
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
        //on_comboBox_plato_activated("ICBPER");
        //on_comboBox_plato_activated("Descuento");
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
        }/*
        arg1 = "ICBPER";
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(arg1.compare(ui->tableWidget->item(i, NOMBRE)->text()) == 0){
                double cant = cantidad_total;
                ui->tableWidget->item(i,  CANTIDAD)->setText(QString().setNum(cant));
                double d_precio = icbper_total;
                qDebug()<<cant<<endl;
                qDebug()<<d_precio<<endl;
                ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(d_precio, ' ', 1));
            }
        }
        arg1 = "Descuento";
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(arg1.compare(ui->tableWidget->item(i, NOMBRE)->text()) == 0){
                double cant = cantidad_total;
                ui->tableWidget->item(i,  CANTIDAD)->setText(QString().setNum(cant));
                double d_precio = icbper_total;
                qDebug()<<cant<<endl;
                qDebug()<<d_precio<<endl;
                ui->tableWidget->item(i, PRECIO)->setText(QString().setNum(d_precio, ' ', 1));
            }
        }*/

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
        /*
        arg1 = "ICBPER";
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(arg1.compare(ui->tableWidget->item(i, NOMBRE)->text()) == 0){
                ui->tableWidget->removeRow(i);
            }
        }
        arg1 = "Descuento";
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            if(arg1.compare(ui->tableWidget->item(i, NOMBRE)->text()) == 0){
                ui->tableWidget->removeRow(i);
            }
        }*/
        double total = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            double d_precio = ui->tableWidget->item(i, PRECIO)->text().toDouble();
            total += d_precio;
        }
        ui->doubleSpinBox_total->setValue(total);
    }
    connect(ui->checkBox_icbper, SIGNAL(toggled(bool)), this, SLOT(on_checkBox_icbper_toggled(bool)));
}

void Comprobante::on_pushButton_croquis_clicked()
{
    DragWidget* w = new DragWidget(this);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setWindowFlag(Qt::Dialog);
    w->setWindowModality(Qt::WindowModal);

    w->set_hviaje(ui->timeEdit_hviaje->time());
    w->set_destino(ui->comboBox_destino->currentText());

    w->show();
}
void Comprobante::on_comboBox_fviaje_currentTextChanged(const QString &arg1)
{
    /*ui->dateEdit_fviaje->setTime(QDate::fromString(arg1));

    disconnect(ui->comboBox_fviaje, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_fviaje_currentTextChanged(QString)));
    QString str_query = "SELECT nro_asientos, id FROM bus";
    str_query += " WHERE fecha_viaje = '"+ui->timeEdit_hviaje->time().toString("hh:mm:ss")+"'";
    str_query += " AND hora_viaje = '"+ui->timeEdit_hviaje->time().toString("hh:mm:ss")+"'";
    str_query += " AND origen = '"+ui->comboBox_origen->currentText()+"'";
    str_query += " AND destino = '"+ui->comboBox_origen->currentText()+"'";
    str_query += " AND placa = '"+ui->comboBox_origen->currentText()+"'";

    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            int numero = query.value(0).toInt();
            QString id = query.value(1).toString();

            ui->spinBox_nro_asientos->setValue(numero);
            ui->lineEdit_idBus->setText(id);
        }
    }
    connect(ui->comboBox_fviaje, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_fviaje_currentTextChanged(QString)));*/
}

void Comprobante::on_dateEdit_fviaje_dateChanged(const QDate &date)
{
    disconnect(ui->dateEdit_fviaje, SIGNAL(dateChanged(QDate)), this, SLOT(on_dateEdit_fviaje_dateChanged(QDate)));
    if(date.year() > QDate::currentDate().year()){
        QMessageBox msgBox(this);
        msgBox.setIcon(QMessageBox::Warning);
        QFont font;
        font.setFamily("MS Shell Dlg 2");
        font.setBold(false);
        font.setPointSize(11);
        msgBox.setFont(font);
        QPushButton* bt_guardar = new QPushButton("Si(Enter)");
        QPushButton* bt_cancelar = new QPushButton("Cancelar(Esc)");
        bt_guardar->setFont(font);
        bt_cancelar->setFont(font);
        msgBox.addButton(bt_guardar, QMessageBox::NoRole);
        msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
        msgBox.setDefaultButton(bt_guardar);
        msgBox.setEscapeButton(bt_cancelar);
        msgBox.setWindowTitle("Advertencia");
        msgBox.setText("¿Esta seguro del AÑO?");
        int ret = msgBox.exec();
        qDebug()<<"ret: "<<ret<<endl;
        switch(ret){
        case 0:{
        }break;
        case 1:{
            ui->dateEdit_fviaje->setDate(QDate(QDate::currentDate().year(), ui->dateEdit_fviaje->date().month(), ui->dateEdit_fviaje->date().day()));
        }break;
        }
    }
    if(date < QDate::currentDate().addDays(-4)){
        QMessageBox::warning(this, "Advertencia", "El rango de días es -4 hacia adelante.", "Aceptar");
        ui->dateEdit_fviaje->setDate(QDate::currentDate());
        //ui->dateTimeEdit_fecha_emision->setDateTime(QDateTime::currentDateTime());
    }
    if(date > QDate::currentDate()){
        ui->dateTimeEdit_fecha_emision->setDateTime(QDateTime::currentDateTime());
    }else{
        ui->dateTimeEdit_fecha_emision->setDateTime(ui->dateEdit_fviaje->dateTime());
    }

    connect(ui->dateEdit_fviaje, SIGNAL(dateChanged(QDate)), this, SLOT(on_dateEdit_fviaje_dateChanged(QDate)));
}

void Comprobante::on_comboBox_hviaje_currentTextChanged(const QString &arg1)
{
    disconnect(ui->timeEdit_hviaje, SIGNAL(timeChanged(QDate)), this, SLOT(on_timeEdit_hviaje_timeChanged(QDate)));

    ui->timeEdit_hviaje->setTime(QTime::fromString(arg1, "hh:mm"));

    connect(ui->timeEdit_hviaje, SIGNAL(timeChanged(QDate)), this, SLOT(on_timeEdit_hviaje_timeChanged(QDate)));
}

void Comprobante::on_timeEdit_hviaje_timeChanged(const QTime &time)
{
    disconnect(ui->timeEdit_hviaje, SIGNAL(timeChanged(QDate)), this, SLOT(on_timeEdit_hviaje_timeChanged(QDate)));
    if((time.minute()%30) != 0){
        int h = ui->timeEdit_hviaje->time().hour();
        int m = ui->timeEdit_hviaje->time().minute();
        if(time.minute() == 0)
            m=0;
        else
            m=30;
        int s = ui->timeEdit_hviaje->time().second();
        ui->timeEdit_hviaje->setTime(QTime(h,m,s));
    }
    connect(ui->timeEdit_hviaje, SIGNAL(timeChanged(QDate)), this, SLOT(on_timeEdit_hviaje_timeChanged(QDate)));
}

void Comprobante::on_comboBox_placa_currentTextChanged(const QString &arg1)
{

    disconnect(ui->comboBox_placa, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_placa_currentTextChanged(QString)));
    ui->comboBox_placa->setCurrentText(arg1.toUpper());
    connect(ui->comboBox_placa, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_placa_currentTextChanged(QString)));
}

void Comprobante::on_comboBox_origen_currentTextChanged(const QString &arg1)
{
    /*
    disconnect(ui->comboBox_origen, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_origen_currentTextChanged(QString)));
    QString str_query = "SELECT numero, id FROM bus";
    str_query += " WHERE hora_viaje = '"+ui->timeEdit_hviaje->time().toString("hh:mm:ss")+"'";
    str_query += " AND origen = '"+ui->comboBox_origen->currentText()+"'";
    str_query += " AND destino = '"+ui->comboBox_origen->currentText()+"'";
    str_query += " AND placa = '"+ui->comboBox_origen->currentText()+"'";
    
    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            int numero = query.value(0).toInt();
            QString id = query.value(1).toString();
            
            ui->spinBox_nro_asientos->setValue(numero);
            ui->lineEdit_idBus->setText(id);
        }        
    }
    connect(ui->comboBox_origen, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_origen_currentTextChanged(QString)));*/
}

void Comprobante::on_comboBox_destino_currentTextChanged(const QString &arg1)
{
    if(ui->checkBox_tipoBoleto->isChecked()){

        ui->comboBox_familia->setCurrentText("SERVICIO");
        if(ui->tableWidget->rowCount() == 1){
            ui->tableWidget->removeRow(0);
        }
        on_comboBox_plato_activated("PASAJE");
        if(ui->comboBox_familia->currentText().compare("Encomienda", Qt::CaseInsensitive) == 0){
            ui->checkBox_exo->setChecked(false);
        }else{
            ui->checkBox_exo->setChecked(false);
        }

        if(arg1.compare("CHALLHUAHUACHO") == 0){
            ui->tableWidget->item(0, PRECIO)->setText("70.00");
        }
        if(arg1.compare("HAQUIRA") == 0){
            ui->tableWidget->item(0, PRECIO)->setText("60.00");
        }
        if(arg1.compare("SANTO TOMAS") == 0){
            ui->tableWidget->item(0, PRECIO)->setText("50.00");
        }
        if(arg1.compare("ESPINAR") == 0){
            ui->tableWidget->item(0, PRECIO)->setText("25.00");
        }
        if(arg1.compare("QUIÑOTA") == 0){
            ui->tableWidget->item(0, PRECIO)->setText("50.00");
        }
    }
    /*
    disconnect(ui->comboBox_destino, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_destino_currentTextChanged(QString)));
    QString str_query = "SELECT numero, id FROM bus";
    str_query += " WHERE hora_viaje = '"+ui->timeEdit_hviaje->time().toString("hh:mm:ss")+"'";
    str_query += " AND origen = '"+ui->comboBox_origen->currentText()+"'";
    str_query += " AND destino = '"+ui->comboBox_origen->currentText()+"'";
    str_query += " AND placa = '"+ui->comboBox_origen->currentText()+"'";
    
    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            int numero = query.value(0).toInt();
            QString id = query.value(1).toString();
            
            ui->spinBox_nro_asientos->setValue(numero);
            ui->lineEdit_idBus->setText(id);
        }        
    }
    connect(ui->comboBox_destino, SIGNAL(currentTextChanged(QString)), this, SLOT(on_comboBox_destino_currentTextChanged(QString)));*/
}

void Comprobante::setAsientos()
{
    ui->comboBox_asiento->clear();
    for(int i=0; i<ui->spinBox_nro_asientos->value(); i++){
        ui->comboBox_asiento->addItem(QString().setNum(i+1));
    }
    ui->comboBox_asiento->setCurrentText("");
    /*
    QString str_query = "SELECT asiento FROM comprobante";
    str_query += " WHERE fecha_viaje = '"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
    str_query += " AND TIME_FORMAT(hora_viaje, '%H:%i') = '"+ui->timeEdit_hviaje->time().toString("hh:mm")+"'";
    str_query += " AND origen = '"+ui->comboBox_origen->currentText()+"'";
    str_query += " AND destino = '"+ui->comboBox_destino->currentText()+"'";
    str_query += " AND placa = '"+ui->comboBox_placa->currentText()+"'";

    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){

        while(query.next()){
            //int asiento = query.value(0).toInt();
                        
            //ui->comboBox_asiento->removeItem(asiento-1);
        }        
    }*/
}

void Comprobante::on_comboBox_fviaje_activated(const QString &arg1)
{
    //ui->dateEdit_fviaje->setDate(QDate::fromString(arg1, "yyyy-MM-dd"));
    //setInfoBuses();
}

void Comprobante::on_comboBox_hviaje_activated(const QString &arg1)
{    
    //ui->timeEdit_hviaje->setTime(QTime::fromString(arg1, "hh:mm"));
    //setInfoBuses();
}

void Comprobante::on_comboBox_placa_activated(const QString &arg1)
{
    //setInfoBuses();
}

void Comprobante::on_comboBox_origen_activated(const QString &arg1)
{
    //setInfoBuses();
}

void Comprobante::on_comboBox_destino_activated(const QString &arg1)
{
    //setInfoBuses();
}

void Comprobante::on_pushButton_borrar_todo_clicked()
{
    /*
    ui->comboBox_fviaje->clear();
    ui->comboBox_hviaje->clear();
    ui->comboBox_origen->clear();
    ui->comboBox_destino->clear();
    ui->comboBox_placa->clear();

    setInfoBuses();*/
}

void Comprobante::on_comboBox_asiento_currentTextChanged(const QString &arg1)
{

}

void Comprobante::on_pushButton_edit_emisor_clicked()
{
    if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
        PersonaBuscar* w = new PersonaBuscar(this);
        w->setWindowFlag(Qt::Dialog);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowModality(Qt::WindowModal);

        w->setOpcPersona(Persona::opc_clientes);
        w->setTipoPersona(Persona::cliente_ruc);

        connect(w, SIGNAL(closing()), this, SLOT(on_cliente_closing()));

        index_persona = 1;
        w->show();
    }
}

void Comprobante::on_pushButton_edit_consignatario_clicked()
{
    if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
        PersonaBuscar* w = new PersonaBuscar(this);
        w->setWindowFlag(Qt::Dialog);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowModality(Qt::WindowModal);

        w->setOpcPersona(Persona::opc_clientes);
        w->setTipoPersona(Persona::cliente_dni);

        connect(w, SIGNAL(closing()), this, SLOT(on_cliente_closing()));

        index_persona = 2;
        w->show();
    }
}

void Comprobante::on_pushButton_edit_conductor1_clicked()
{
    if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
        PersonaBuscar* w = new PersonaBuscar(this);
        w->setWindowFlag(Qt::Dialog);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowModality(Qt::WindowModal);

        w->setOpcPersona(Persona::opc_clientes);
        w->setTipoPersona(Persona::cliente_conductor);

        connect(w, SIGNAL(closing()), this, SLOT(on_cliente_closing()));

        index_persona = 3;
        w->show();
    }
}

void Comprobante::on_pushButton_edit_conductor2_clicked()
{
    if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
        PersonaBuscar* w = new PersonaBuscar(this);
        w->setWindowFlag(Qt::Dialog);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowModality(Qt::WindowModal);

        w->setOpcPersona(Persona::opc_clientes);
        w->setTipoPersona(Persona::cliente_conductor);

        connect(w, SIGNAL(closing()), this, SLOT(on_cliente_closing()));

        index_persona = 4;
        w->show();
    }
}

void Comprobante::on_checkBox_tipoBoleto_toggled(bool checked)
{
    disconnect(ui->checkBox_tipoBoleto, SIGNAL(toggled(bool)), this, SLOT(on_checkBox_tipoBoleto_toggled(bool)));
    ui->checkBox_tipoBoleto->setChecked(checked);
    if(checked){
        ui->checkBox_tipoBoleto->setText("Boleto");
        ui->label_nombre_emisor->setText("CLIENTE");
        ui->label_nombre_consignatario->setText("PASAJERO");

        if(ui->comboBox_documento->currentText().compare(FACTURA) == 0){
            ui->label_codigo_emisor->show();
            ui->lineEdit_codigo_emisor->show();
            ui->label_nombre_emisor->show();
            ui->lineEdit_nombre_emisor->show();
            ui->label_direccion_emisor->show();
            ui->lineEdit_direccion_emisor->show();
            ui->pushButton_edit_emisor->show();
        }else{
            ui->label_codigo_emisor->hide();
            ui->lineEdit_codigo_emisor->hide();
            ui->label_nombre_emisor->hide();
            ui->lineEdit_nombre_emisor->hide();
            ui->label_direccion_emisor->hide();
            ui->lineEdit_direccion_emisor->hide();
            ui->pushButton_edit_emisor->hide();
        }
        ui->checkBox_exo->setChecked(false);
        ui->checkBox_exo->setEnabled(true);
    }else{
        ui->checkBox_tipoBoleto->setText("Encomienda");
        ui->label_nombre_emisor->setText("EMISOR");
        ui->label_nombre_consignatario->setText("CONSIGNATARIO");

        ui->label_codigo_emisor->show();
        ui->lineEdit_codigo_emisor->show();
        ui->label_nombre_emisor->show();
        ui->lineEdit_nombre_emisor->show();
        ui->label_direccion_emisor->show();
        ui->lineEdit_direccion_emisor->show();
        ui->pushButton_edit_emisor->show();

        ui->checkBox_exo->setChecked(false);
        ui->checkBox_exo->setDisabled(true);
    }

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
    //clean_void_familias();

    connect(ui->checkBox_tipoBoleto, SIGNAL(toggled(bool)), this, SLOT(on_checkBox_tipoBoleto_toggled(bool)));
}

void Comprobante::on_lineEdit_codigo_consignatario_textChanged(const QString &arg1)
{

}

void Comprobante::on_checkBox_exo_toggled(bool checked)
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
    if(checked){
        ui->doubleSpinBox_igv->setValue(0.0);
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            ui->tableWidget->item(i, ICBPER)->setText(QString().setNum(0.00, ' ', 2));
        }
    }else{
        double igv = 0.0;
        for(int i = 0; i < ui->tableWidget->rowCount(); i++){
            double for_igv = ui->tableWidget->item(i, PRECIO)->text().toDouble()/1.18*0.18;
            ui->tableWidget->item(i, ICBPER)->setText(QString().setNum(for_igv, ' ', 2));
            igv += for_igv;

        }
        ui->doubleSpinBox_igv->setValue(igv);
    }
    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
}
void Comprobante::fill_pisos()
{
    int x = ui->spinBox_fil_pisos->value();
    int y = ui->spinBox_col_pisos->value();

    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            QToolButton* tb = new QToolButton;
            tb->setText("____");
            tb->setObjectName("Piso "+QString().setNum(i)+" "+QString().setNum(j));

            QFont font;
            font.setFamily("MS Shell Dlg 2");
            font.setBold(true);
            font.setPointSize(12);
            tb->setFont(font);

            tb->setPopupMode(QToolButton::InstantPopup);

            tb->setArrowType(Qt::NoArrow);

            QAction* escogerAct = new QAction(tr("&Escoger"), this);
            tb->addAction(escogerAct);

            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_piso_escogerAct_triggered(QAction*)));

            QAction* nuevoAct = new QAction(tr("&Nuevo"), this);
            tb->addAction(nuevoAct);

            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_piso_nuevoAct_triggered(QAction*)));

            ui->gridLayout_pisos->addWidget(tb, i, j);
        }
    }
    QString str_query = "SELECT placa, x, y, stylesheet FROM bus";
    //str_query += " WHERE DATE(fecha_viaje) = '"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
    //str_query += " AND TIME_FORMAT(hora_viaje, '%H:%i') = '"+ui->timeEdit_hviaje->time().toString("hh:mm")+"'";
    QSqlQuery query;
    qDebug()<<ui->spinBox_fil_pisos->value()<<endl;
    qDebug()<<ui->spinBox_col_pisos->value()<<endl;

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            query.seek(-1);
            while(query.next()){
                QString placa = query.value(0).toString();
                QString x = query.value(1).toString();
                QString y = query.value(2).toString();
                qDebug()<<x<<endl;
                qDebug()<<y<<endl;
                QToolButton* tb = (QToolButton*)ui->gridLayout_pisos->itemAtPosition(x.toInt(), y.toInt())->widget();
                tb->setObjectName("Piso "+x+" "+y);
                tb->setText(placa);
            }
        }else{
            /*
            QString buses, asientos;            
            asientos += " (SELECT a.numero, a.x, a.y FROM (SELECT MAX(a.id), a.numero, a.x, a.y FROM asiento a GROUP BY a.numero, a.x, a.y) a)";

            str_query = "INSERT INTO asiento(numero, x, y) ";
            str_query += asientos;
            str_query += "&&END_QUERY&&";

            buses += " (SELECT b.placa, b.fecha_viaje, b.hora_viaje, b.x, b.y FROM (SELECT MAX(id), placa, '"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"' AS fecha_viaje, '"+ui->timeEdit_hviaje->time().toString("hh:mm:00")+"' AS hora_viaje, x, y FROM bus";
            buses += " GROUP BY placa, x, y) b)";

            str_query += "INSERT INTO bus(placa, fecha_viaje, hora_viaje, x, y) ";
            str_query += buses;
            str_query += "&&END_QUERY&&";                        
            str_query += "INSERT INTO bus_has_asiento(bus_id, asiento_id) ";
            str_query += " (SELECT b.id, a.id FROM (SELECT MAX(id) AS id, numero FROM asiento GROUP BY numero) AS a JOIN (SELECT MAX(id) AS id, placa FROM bus GROUP BY placa) AS b ON 1)";
            str_query += "&&END_QUERY&&";
            SYSTEM->multiple_query(str_query);
            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){

            }*/
        }

        //clean_void_pisos();
    }
}
void Comprobante::fill_mesas()
{
    int x = ui->spinBox_fil_mesas->value();
    int y = ui->spinBox_col_mesas->value();

    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            QToolButton* tb = new QToolButton;
            tb->setMinimumWidth(80);
            tb->setMinimumHeight(64);
            tb->setText("__");
            tb->setObjectName("Mesa "+QString().setNum(i)+" "+QString().setNum(j));

            QFont font;
            font.setFamily("Helvetica [Cronyx]");
            font.setBold(true);
            font.setPointSize(18);
            tb->setFont(font);

            QMenu* menu = new QMenu;
            menu->setFont(font);
            tb->setMenu(menu);
            tb->setPopupMode(QToolButton::InstantPopup);

            tb->setArrowType(Qt::NoArrow);


            QAction* venderAct = new QAction(tr("&Vender"), this);
            menu->addAction(venderAct);

            QAction* reservarAct = new QAction(tr("&Reservar"), this);
            menu->addAction(reservarAct);

            QAction* quitarAct = new QAction(tr("&Quitar"), this);
            menu->addAction(quitarAct);

            QAction* nuevoAct = new QAction(tr("&Nuevo"), this);
            menu->addAction(nuevoAct);

            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_mesa_venderAct_triggered(QAction*)));
            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_mesa_reservarAct_triggered(QAction*)));
            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_mesa_quitarAct_triggered(QAction*)));
            connect(tb, SIGNAL(triggered(QAction*)), this, SLOT(on_mesa_nuevoAct_triggered(QAction*)));


            ui->gridLayout_mesas->addWidget(tb, i, j);
        }
    }
}
void Comprobante::on_spinBox_fil_pisos_valueChanged(int arg1)
{
    clean_pisos();

    fill_pisos();
}

void Comprobante::on_spinBox_col_pisos_valueChanged(int arg1)
{
    clean_pisos();

    fill_pisos();
}

void Comprobante::on_spinBox_fil_mesas_valueChanged(int arg1)
{
    clean_mesas();

    fill_mesas();
}

void Comprobante::on_spinBox_col_mesas_valueChanged(int arg1)
{
    clean_mesas();

    fill_mesas();
}
void Comprobante::on_piso_escogerAct_triggered(QAction* action)
{
    if(action->text().compare("&Escoger") == 0){
        QToolButton* tb = (QToolButton*)sender();
        if(tb->text().compare("____") == 0) return;

        int x = ui->spinBox_fil_pisos->value();
        int y = ui->spinBox_col_pisos->value();

        for(int i = 0; i < x; i++){
            for(int j = 0; j < y; j++){
                QToolButton* tb = (QToolButton*)ui->gridLayout_pisos->itemAtPosition(i, j)->widget();
                tb->setStyleSheet("");
            }
        }

        tb->setStyleSheet("background-color: rgb(170, 255, 255)");
        tb_currentPiso = tb;

        QString str_query = "SELECT a.numero, a.x, a.y FROM asiento a";
        str_query += " JOIN bus_has_asiento ba ON ba.asiento_id = a.id";
        str_query += " JOIN bus b ON ba.bus_id = b.id";
        str_query += " WHERE b.placa = '"+tb->text()+"'";
        //str_query += " AND DATE(b.fecha_viaje)='"+ui->dateEdit_fviaje->date().toString("yyyy-MM-dd")+"'";
        //str_query += " AND TIME_FORMAT(b.hora_viaje, '%H:%i')='"+ui->timeEdit_hviaje->time().toString("hh:mm")+"'";

        QSqlQuery query;
        qDebug()<<str_query<<endl;
        if(query.exec(str_query)){
            clean_mesas();
            fill_mesas();
            while(query.next()){
                QString num = query.value(0).toString();
                QString x = query.value(1).toString();
                QString y = query.value(2).toString();

                QToolButton* tb = (QToolButton*)ui->gridLayout_mesas->itemAtPosition(x.toInt(), y.toInt())->widget();
                tb->setObjectName("Mesa "+x+" "+y);
                tb->setText(num);
            }
        }
    }
}
void Comprobante::on_piso_nuevoAct_triggered(QAction* action)
{
    if(action->text().compare("&Nuevo") == 0){
        Piso* p = new Piso(this);
        p->setAttribute(Qt::WA_DeleteOnClose);
        p->setWindowFlag(Qt::Dialog);
        p->setWindowModality(Qt::WindowModal);
        p->setWindowTitle("ESCRIBIR BUS");

        connect(p, SIGNAL(closing()), this, SLOT(on_closing_piso()));

        QToolButton* tb = (QToolButton*)sender();
        tb_currentPiso = tb;

        QString objectName = tb->objectName();
        QStringList list = objectName.split(" ", QString::SkipEmptyParts);

        p->set_x_y_fviaje_hviaje(list[1].toInt(), list[2].toInt(), ui->dateEdit_fviaje->date(), ui->timeEdit_hviaje->time());

        p->show();
    }
}
void Comprobante::on_mesa_venderAct_triggered(QAction* action)
{
    if(action->text().compare("&Vender") == 0){
        QToolButton* tb = (QToolButton*)sender();
        if(tb->text().compare("__") == 0) return;
        //if(tb->styleSheet().compare("") == 0)
        tb->setStyleSheet("background-color: rgb(138, 255, 105)");
        tb_currentMesa = tb;
    }
}
void Comprobante::on_mesa_reservarAct_triggered(QAction* action)
{
    if(action->text().compare("&Reservar") == 0){
        QToolButton* tb = (QToolButton*)sender();
        if(tb->text().compare("__") == 0) return;
        if(tb->styleSheet().compare("background-color: rgb(138, 255, 105)") != 0)
            tb->setStyleSheet("background-color: rgb(247, 131, 255)");
        tb_currentMesa = tb;
    }
}
void Comprobante::on_mesa_nuevoAct_triggered(QAction* action)
{
    if(action->text().compare("&Nuevo") == 0){
        if(!tb_currentPiso) return;
        Mesa* m = new Mesa(this);
        m->setAttribute(Qt::WA_DeleteOnClose);
        m->setWindowFlag(Qt::Dialog);
        m->setWindowModality(Qt::WindowModal);
        m->setWindowTitle("ESCRIBIR ASIENTO");

        connect(m, SIGNAL(closing()), this, SLOT(on_closing_mesa()));

        QToolButton* tb = (QToolButton*)sender();
        tb_currentMesa = tb;

        QString objectName = tb->objectName();
        QStringList list = objectName.split(" ", QString::SkipEmptyParts);
        QString x = list[1], y = list[2];
        QString text = tb_currentPiso->text();

        QString placa = text;

        m->set_placa_x_y_fviaje_hviaje(placa, x.toInt(), y.toInt(), ui->dateEdit_fviaje->date(), ui->timeEdit_hviaje->time());

        m->show();
    }
}

void Comprobante::on_closing_piso()
{
    if(tb_currentPiso){
        Piso* p = (Piso*)sender();
        if(p->get_placa().compare("____") != 0){
            for(int i = 0; i < ui->spinBox_fil_pisos->value(); i++){
                for(int j = 0; j < ui->spinBox_col_pisos->value(); j++){
                    QString placa = p->get_placa();
                    QToolButton* tb = (QToolButton*)ui->gridLayout_pisos->itemAtPosition(i, j)->widget();
                    if(placa.compare(tb->text()) == 0){
                        tb->setText("____");
                        tb->setStyleSheet("");
                    }

                }
            }

            tb_currentPiso->setText(p->get_placa());
        }
    }
}
void Comprobante::on_closing_mesa()
{
    if(tb_currentMesa){
        Mesa* m = (Mesa*)sender();
        if(m->get_numero().compare("__") != 0){
            for(int i = 0; i < ui->spinBox_fil_mesas->value(); i++){
                for(int j = 0; j < ui->spinBox_col_mesas->value(); j++){
                    QString numero = m->get_numero();
                    QToolButton* tb = (QToolButton*)ui->gridLayout_mesas->itemAtPosition(i, j)->widget();
                    if(numero.compare(tb->text()) == 0){
                        tb->setText("__");
                        tb->setStyleSheet("");
                    }
                }
            }
            tb_currentMesa->setText(m->get_numero());
        }
    }
}

void Comprobante::on_pushButton_imprimir_clicked()
{

}

