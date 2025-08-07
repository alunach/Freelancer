#include "comprobante.h"
#include "ui_comprobante.h"

#include "edittextdelegate.h"
#include <QtXml>
#include "SoapSunatCall.h"
#include <openssl/applink.c>
#include "smtpclient.h"
#include "mimemessage.h"
#include "mimetext.h"
#include "mimehtml.h"
#include "mimeattachment.h"

QString Comprobante::venta = "Venta";
QString Comprobante::compra = "Compra";
QString Comprobante::egresos = "Egresos";

Comprobante::Comprobante(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Comprobante)
{
    ui->setupUi(this);
    //Sistema::sistema == Sistema::NECAG;

    if(SYSTEM->sistema == Sistema::NECAG){
        on_radioButton_necag_toggled(true);
        ui->radioButton_necag->setChecked(true);
    }else{
        on_radioButton_gomez_toggled(true);
        ui->radioButton_gomez->setChecked(true);
    }

    ui->dateTimeEdit_fecha_emision->setDateTime(QDateTime::currentDateTime());

    if(SYSTEM->tipo_persona.compare(Persona::master) == 0){
        ui->dateTimeEdit_fecha_emision->setReadOnly(false);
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
    if(ui->comboBox_documento->currentText().compare("Cotizacion") == 0){
        tipo_documento = COTIZACION;
    }
    if(ui->comboBox_documento->currentText().compare("NPedido") == 0){
        tipo_documento = NOTA_PEDIDO;
    }
    if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
        tipo_documento = BOLETA;
    }
    if(ui->comboBox_documento->currentText().compare("Factura") == 0){
        tipo_documento = FACTURA;
    }
    str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
    str_query += QString()+" WHERE operacion_item_nombre = '"+tipo_operacion+"' AND tipo_item_nombre = '"+COTIZACION+"'";
    str_query += " AND empresa = '"+QString().setNum(Sistema::sistema)+"'";
    str_query += QString()+" ORDER BY numero DESC LIMIT 1";
    qDebug()<<str_query<<Qt::endl;
    if(query.exec(str_query)){
        if(query.next()){
            ui->lineEdit_serie->setText(query.value(0).toString());
            ui->lineEdit_numero->setText(query.value(1).toString());
        }else{
            if(tipo_documento.compare(BOLETA) == 0){
                ui->lineEdit_serie->setText("B001");
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(NOTA_PEDIDO) == 0){
                ui->lineEdit_serie->setText("P001");
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(FACTURA) == 0){
                ui->lineEdit_serie->setText("F001");
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(COTIZACION) == 0){
                ui->lineEdit_serie->setText("C001");
                ui->lineEdit_numero->setText("1");
            }
        }
    }

    ui->tableWidget->verticalHeader()->setVisible(false);
    ui->lineEdit_numero->setReadOnly(true);
    ui->pushButton_visa->hide();
    ui->pushButton_masterCard->hide();
    ui->label_contacto->hide();
    ui->lineEdit_contacto->hide();

    ui->tableWidget->hideColumn(CODIGO);
    ui->tableWidget->hideColumn(DESCRIPCION);
    ui->tableWidget->hideColumn(ID);
    ui->tableWidget->hideColumn(FAMILIA);
    ui->tableWidget->hideColumn(NOMBRE_2);
    //ui->tableWidget->hideColumn(ID);
    ui->tableWidget->hideColumn(FAMILIA);
    ui->tableWidget->setColumnWidth(CODIGO, 180);
    ui->tableWidget->setColumnWidth(NOMBRE, 700);
    ui->tableWidget_listaProductos->setColumnWidth(0, 700);
    ui->tableWidget_listaProductos->setMinimumHeight(0);
    ui->tableWidget_listaProductos->setMaximumHeight(0);
    //ui->tableWidget->setColumnWidth(NUMERO, 120);
    ui->tableWidget->setColumnWidth(UNIDAD, 80);
    ui->tableWidget->setColumnWidth(CANTIDAD, 100);
    ui->tableWidget->setColumnWidth(P_UNIT, 140);
    ui->tableWidget->setColumnWidth(PRECIO, 140);

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    LabelDelegate* edit_delegate = new LabelDelegate;
    ui->tableWidget->setItemDelegateForColumn(NOMBRE, edit_delegate);
    ui->tableWidget_listaProductos->setItemDelegateForColumn(0, edit_delegate);
    //ui->listWidget_productos->setItemDelegate(edit_delegate);

    DoubleSpinBoxDelegate* delegate = new DoubleSpinBoxDelegate;
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(0);
    ui->tableWidget->setItemDelegateForColumn(CANTIDAD, delegate);

    delegate = new DoubleSpinBoxDelegate;
    delegate->setMinimum(0);
    delegate->setMaximum(10000000);
    delegate->setDecimals(2);
    ui->tableWidget->setItemDelegateForColumn(P_UNIT, delegate);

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
    QRegExp regExp_numero("[BF0-9]{8,8}");
    ui->lineEdit_numero->setValidator(new QRegExpValidator(regExp_numero));

    ui->lineEdit_codigo->setFocus();    

    this->installEventFilter(this);
    ui->tableWidget->installEventFilter(this);

}

Comprobante::~Comprobante()
{
    qDebug()<<"delete comprobante"<<Qt::endl;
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

}

void Comprobante::insert_venta()
{
    insert_productos();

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
        if(ui->comboBox_documento->currentText().compare("NPedido") == 0){
            tipo_documento = NOTA_PEDIDO;
        }
        if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
            tipo_documento = BOLETA;
        }
        if(ui->comboBox_documento->currentText().compare("Factura") == 0){
            tipo_documento = FACTURA;
        }
        str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
        str_query += QString()+" WHERE operacion_item_nombre = '"+tipo_operacion+"' AND tipo_item_nombre = '"+tipo_documento+"'";
        str_query += " AND empresa = '"+QString().setNum(Sistema::sistema)+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query<<Qt::endl;
        if(query.exec(str_query)){

            if(query.next()){
                int numero = query.value(1).toInt();
                int num = ui->lineEdit_numero->text().toInt();
                if(num < numero){
                    //QMessageBox::warning(this, "Advertencia", "Este número ya fue usado. Cambiaremos al primero disponible.", "Aceptar");
                }
                if(num > numero){
                    //QMessageBox::warning(this, "Advertencia", "Ese número no puede usarse. Cambiaremos al primero disponible.", "Aceptar");
                }
                ui->lineEdit_numero->setText(QString().setNum(numero));
            }else{
                int num = ui->lineEdit_numero->text().toInt();
                if(num > 1){
                    return;
                }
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
    if(ui->comboBox_documento->currentText().compare("Cotizacion") == 0)
        opc_documento = COTIZACION;
    if(ui->comboBox_documento->currentText().compare("NPedido") == 0)
        opc_documento = NOTA_PEDIDO;    

    QString nom = ui->lineEdit_nombre->text();
    nom = nom.simplified();
    ui->lineEdit_nombre->setText(nom);


    if(!insert_cliente(opc_operacion, opc_documento))
        return;

    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);

    QFont font;
    font.setFamily("MS Shell Dlg 2");
    font.setBold(false);
    font.setPointSize(11);
    msgBox.setFont(font);
    QPushButton* bt_guardar = new QPushButton("Guardar(Enter)");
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

    QString nombre = ui->lineEdit_nombre->text(), direccion = ui->lineEdit_direccion->text();
    nombre = SYSTEM->replace_quotes(nombre);
    direccion = SYSTEM->replace_quotes(direccion);

    str_query = "INSERT INTO comprobante(serie, numero, fecha_emision";
    str_query += ", anulado, pago_item_nombre, estado_item_nombre, estado_sunat, estado_nube";
    str_query += ", operacion_item_nombre, tipo_item_nombre, nombre, direccion, delivery";
    str_query += ", delivery_estado_item_nombre, pago, vuelto, moneda, contacto, email, empresa)";
    str_query += "VALUES(";
    str_query += QString() + "'" + ui->lineEdit_serie->text() + "'";
    str_query += QString() + ", '" + ui->lineEdit_numero->text() + "'";
    if(SYSTEM->tipo_persona.compare(Persona::master) == 0){

    }else{
        ui->dateTimeEdit_fecha_emision->setDateTime(QDateTime::currentDateTime());
    }
    str_query += ", '" + ui->dateTimeEdit_fecha_emision->dateTime().toString("yyyy-MM-dd hh:mm:ss") + "'";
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
    str_query += QString() + ", '" + opc_documento + "'";
    str_query += ", '" + nombre + "'";
    str_query += ", '" + direccion + "'";
    str_query += ", '" + QString().setNum(0.0, ' ', 2) + "'";
    //if(ui->doubleSpinBox_delivery->value() != 0.0){
        //str_query += ", 'Activo'";
    //}else{
        str_query += ", 'Inactivo'";
    //}
    str_query += ", '" + QString().setNum(0.0, ' ', 1) + "'";
    str_query += ", '" + QString().setNum(0.0, ' ', 2) + "'";
    str_query += ", '" + QString().setNum(ui->comboBox_modalidad->currentIndex()) + "'";
    str_query += ", '" + ui->lineEdit_contacto->text()+ "'";
    str_query += ", '" + ui->lineEdit_correo->text()+ "'";
    str_query += ", '" + QString().setNum(Sistema::sistema)+ "'";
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
            str_query += "INSERT INTO comprobante_has_producto(comprobante_id, producto_id, descripcion";
            str_query += ", cantidad, precio)";
            str_query += "VALUES(";
            str_query += "(SELECT MAX(t.id) FROM comprobante AS t)";
            str_query += ", '" + ui->tableWidget->item(i, ID)->text() + "'";
            QString nombre = ui->tableWidget->item(i, NOMBRE)->text();
            //nombre.simplified();
            nombre = SYSTEM->replace_quotes(nombre);

            str_query += ", '" + nombre + "'";
            QString str_cantidad = ui->tableWidget->item(i, CANTIDAD)->text();
            str_cantidad.replace(",", "");
            str_query += ", '" + str_cantidad + "'";
            QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
            str_precio.replace(",", "");
            str_query += ", '" + str_precio + "'";
            //str_query += ", '" + ui->tableWidget->item(i, NUMERO)->text() + "'";
            str_query += ")";
            str_query += "&&END_QUERY&&";

            //total += str_precio.toDouble();
        }

    }else{
        QMessageBox::warning(this, "Advertencia", "Ingrese productos", "Aceptar");
        return;
    }    

    if(ui->comboBox_operacion->currentText().compare(VENTA) == 0){
        if(ui->comboBox_documento->currentText().compare(NOTA_PEDIDO) == 0 || ui->comboBox_documento->currentText().compare(COTIZACION) == 0){

        }else{
            double total = 0.0;
            QVector<QString> v_cantidad, v_precio, v_nombre, v_id;
            for(int i=0; i<ui->tableWidget->rowCount(); i++){
                QString str_cantidad = ui->tableWidget->item(i, CANTIDAD)->text();
                str_cantidad.replace(",", "");
                QString cantidad = QString().setNum(str_cantidad.toDouble(), ' ', 0);
                QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
                str_precio.replace(",", "");
                QString precio = str_precio;
                QString marca = ui->tableWidget->item(i, FAMILIA)->text();
                if(marca.compare("NO ESP.") == 0)
                    marca = "";
                qDebug()<<"1"<<Qt::endl;
                QString nombre = ui->tableWidget->item(i, NOMBRE_2)->text();
                qDebug()<<"2"<<Qt::endl;
                nombre = SYSTEM->replace_quotes(nombre);
                nombre = nombre.simplified();
                //nombre = nombre.simplified();
                QString id = ui->tableWidget->item(i, ID)->text();

                v_cantidad.push_back(cantidad);
                v_precio.push_back(precio);
                v_id.push_back(id);

                qDebug()<<nombre;
                if(marca.compare("") == 0)
                    v_nombre.push_back(nombre);
                else
                    v_nombre.push_back(nombre+ " " + marca);
                total += precio.toDouble();
            }

            SoapSunatCall obj = SYSTEM->setCompany(Sistema::sistema);

            QString str_ruc = "";
            if(SYSTEM->sistema == Sistema::GOMEZ) str_ruc = "20455163006";
            if(SYSTEM->sistema == Sistema::NECAG) str_ruc = "20604048312";

            QString str_serie = ui->lineEdit_serie->text();
            QString str_numero = ui->lineEdit_numero->text();

            std::string fileName_zip = "";
            std::string fileName_xml = "";

            if(ui->comboBox_documento->currentText().compare(BOLETA) == 0){
                if(!SYSTEM->create_boleta("", ui->lineEdit_serie->text(), ui->lineEdit_numero->text()
                                          , total, ui->dateTimeEdit_fecha_emision->dateTime(), ui->lineEdit_codigo->text()
                                          , ui->lineEdit_nombre->text(), ui->lineEdit_direccion->text()
                                          , ui->lineEdit_contacto->text(), ui->lineEdit_correo->text()
                                          , QVector<QString>(), v_cantidad, v_precio, QVector<QString>()
                                          , v_nombre, v_id, ui->comboBox_modalidad->currentIndex())){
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
                                          , ui->lineEdit_nombre->text(), ui->lineEdit_direccion->text()
                                           , ui->lineEdit_contacto->text(), ui->lineEdit_correo->text()
                                           , QVector<QString>(), v_cantidad, v_precio, QVector<QString>()
                                          , v_nombre, v_id, ui->comboBox_modalidad->currentIndex())){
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
            qDebug()<<"1"<<Qt::endl;
            if(obj.xmlDSig() < 0){
                QMessageBox::information(this, "Informacion", "No se puede firmar el documento","Aceptar");
                return;
            }else{
                qDebug() << "Se firmo el doc" << Qt::endl;
            }
            qDebug()<<"2"<<Qt::endl;
            {
                QString app_dir = QCoreApplication::applicationDirPath();

                QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
                QString str_rel = "";
                //qDebug() << cmp_release << Qt::endl;
                if(cmp_release.compare("/release") == 0){
                    str_rel = "/release";
                    //qDebug() << str_rel << Qt::endl;
                }

                app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
                app_dir.replace("/","\\");
                QString str_zip_dir = "\"" + app_dir + "\\"+QString(fileName_zip.c_str())+"\"";

                QString command = "\"c:\\Program Files\\7-Zip\\7z.exe\" a -tzip"
                                  " "+str_zip_dir+" "+QString(fileName_xml.c_str());

                qDebug()<<command<<Qt::endl;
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

                qDebug()<<"DigestValue: "<<str_digestValue<<Qt::endl;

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
                qDebug()<<str_signatureValue<<Qt::endl;
                //QString str_send_xml = dom.toString(-1);
                //qDebug()<<"str_send_xml: "<<str_send_xml.mid(0,200)<<Qt::endl;

                QFile::remove(QDir::currentPath() + "/../comprobantes/" + QString(fileName_xml.c_str()));
                QFile::remove(QStandardPaths::writableLocation(QStandardPaths::DesktopLocation)+ "/comprobantes/" + QString(fileName_xml.c_str()));
                QFile::copy(QDir::currentPath() + "/" + fileName_xml.c_str(), QDir::currentPath() + "/../comprobantes/" + QString(fileName_xml.c_str()));
                QFile::copy(QDir::currentPath() + "/" + fileName_xml.c_str(), QStandardPaths::writableLocation(QStandardPaths::DesktopLocation)+ "/comprobantes/" + QString(fileName_xml.c_str()));
                qDebug()<<QDir::currentPath() + "/" + fileName_xml.c_str()<<Qt::endl;
                qDebug()<<QDir::currentPath() + "/../comprobantes/" + QString(fileName_xml.c_str())<<Qt::endl;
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

    qDebug()<<str_query<<Qt::endl;

    if(query.exec(str_query)){
        qDebug()<<"query ok"<<Qt::endl;
        query.next();
        QString id = query.value(0).toString();
        //int int_commit = -1;

        if(ui->comboBox_operacion->currentText().compare(COMPRA) == 0){
            //int_commit = 0;
            clear_form();
            int numero = ui->lineEdit_numero->text().toInt();
            ui->lineEdit_numero->setText(QString().setNum(numero+1));
        }
        if(ui->comboBox_operacion->currentText().compare(VENTA) == 0){
            if(ui->comboBox_documento->currentText().compare(NOTA_PEDIDO) == 0){
                //int_commit = 0;
                print_pdf();
                clear_form();
                int numero = ui->lineEdit_numero->text().toInt();
                ui->lineEdit_numero->setText(QString().setNum(numero+1));
            }
            if(ui->comboBox_documento->currentText().compare(BOLETA) == 0){
                //int_commit = 0;
                print_pdf();
                enviarCorreo(id);
                clear_form();
                int numero = ui->lineEdit_numero->text().toInt();
                ui->lineEdit_numero->setText(QString().setNum(numero+1));
            }
            // ////////////////////////////////////////////////////////////////////////////////////
            if(ui->comboBox_documento->currentText().compare(FACTURA) == 0){
                //int_commit = 0;
                print_pdf();
                enviarCorreo(id);
                clear_form();
                int numero = ui->lineEdit_numero->text().toInt();
                ui->lineEdit_numero->setText(QString().setNum(numero+1));
            }
            // ////////////////////////////////////////////////////////////////////////////////////
            if(ui->comboBox_documento->currentText().compare(COTIZACION) == 0){
                //int_commit = 0;
                print_pdf();
                clear_form();
                int numero = ui->lineEdit_numero->text().toInt();
                ui->lineEdit_numero->setText(QString().setNum(numero+1));
            }
        }

    }else{        

    }
}
bool Comprobante::insert_cliente(QString opc_operacion, QString opc_documento)
{
    if(ui->doubleSpinBox_total->value() == 0.0){
        QMessageBox::warning(this, "Advertencia", "El monto total no puede ser cero.", "Aceptar");
        return false;
    }

    if(opc_operacion.compare(VENTA) == 0){
        if(opc_documento.compare(BOLETA) == 0){
            if(ui->doubleSpinBox_total->value() >= 700.0){
                if(ui->lineEdit_codigo->text().length() != 8){
                    QMessageBox::warning(this, "Advertencia", "Ingrese DNI con 8 dígitos", "Aceptar");
                    return false;
                }
            }
            if(ui->lineEdit_codigo->text().length() != 8 && ui->lineEdit_codigo->text().length() != 0){
                QMessageBox::warning(this, "Advertencia", "No es un DNI válido con 8 dígitos.\nAl menos deje el campo en blanco.", "Aceptar");
                return false;
            }

            if(ui->lineEdit_codigo->text().length() != 8){
                ui->lineEdit_nombre->setText("CLIENTES VARIOS");
            }
        }
        if(opc_documento.compare(FACTURA) == 0){
            if(ui->lineEdit_codigo->text().length() != 11){
                QMessageBox::warning(this, "Advertencia", "No es un RUC válido con 11 dígitos.\nEste campo no puede ir vacío.", "Aceptar");
                return false;
            }

        }
        if(opc_documento.compare(NOTA_PEDIDO) == 0){

        }
        if(opc_documento.compare(COTIZACION) == 0){

        }
    }
    if(ui->lineEdit_nombre->text().compare("") == 0 || ui->lineEdit_nombre->text().length() < 3) {
        QMessageBox::warning(this, "Advertencia", "Ingrese nombre del cliente mayor a 3 dígitos.", "Aceptar");
        return false;
    }
    if(ui->lineEdit_codigo->text().length() == 8 || ui->lineEdit_codigo->text().length() == 11){

        QString nombre = ui->lineEdit_nombre->text(), direccion = ui->lineEdit_direccion->text();
        SYSTEM->replace_quotes(nombre);
        SYSTEM->replace_quotes(direccion);
        QString str_query;
        str_query += "SELECT * FROM persona WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
        QSqlQuery query;
        if(query.exec(str_query)){
            if(!query.next()){
                str_query  = "INSERT INTO persona(cod, nombre, direccion, estado_item_nombre, email, telefono, tipo_item_nombre)";
                str_query += "VALUES('"+ui->lineEdit_codigo->text()+"'";
                str_query += ", '"+nombre+"'";
                str_query += ", '"+direccion+"'";
                str_query += ", 'Activo'";
                str_query += ", '"+ui->lineEdit_correo->text()+"'";
                str_query += ", '"+ui->lineEdit_contacto->text()+"'";
                if(ui->lineEdit_codigo->text().length() == 8)
                    str_query += ", '"+Persona::cliente_dni+"')";
                if(ui->lineEdit_codigo->text().length() == 11)
                    str_query += ", '"+Persona::cliente_ruc+"')";
                if(!query.exec(str_query)){
                    QMessageBox::warning(this, "Advertencia", "No se puede crear el cliente.", "Aceptar");
                    return false;
                }
            }else{
                str_query  = "UPDATE persona";
                str_query += " SET nombre = '"+nombre+"'";
                str_query += ", direccion = '"+direccion+"'";
                str_query += ", estado_item_nombre = 'Activo'";
                str_query += ", email = '"+ui->lineEdit_correo->text()+"'";
                str_query += ", telefono = '"+ui->lineEdit_contacto->text()+"'";
                if(ui->lineEdit_codigo->text().length() == 8)
                    str_query += ", tipo_item_nombre = '"+Persona::cliente_dni+"'";
                if(ui->lineEdit_codigo->text().length() == 11)
                    str_query += ", tipo_item_nombre = '"+Persona::cliente_ruc+"'";
                str_query += " WHERE cod = '"+ui->lineEdit_codigo->text()+"'";
                qDebug()<<str_query<<Qt::endl;
                if(!query.exec(str_query)){
                    QMessageBox::warning(this, "Advertencia", "No se puede actualizar el cliente.", "Aceptar");
                    return false;
                }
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

    QPushButton* bt_guardar = new QPushButton(opc_documento+"(Enter)");
    QPushButton* bt_cancelar = new QPushButton("Vista Previa(Esc)");

    font.setBold(true);
    bt_guardar->setFont(font);
    font.setBold(false);
    bt_cancelar->setFont(font);

    msgBox.addButton(bt_guardar, QMessageBox::NoRole);
    msgBox.addButton(bt_cancelar, QMessageBox::RejectRole);
    msgBox.setDefaultButton(bt_guardar);
    msgBox.setEscapeButton(bt_cancelar);

    msgBox.setWindowTitle("Advertencia");
    msgBox.setText("¿Cual opción eligirá usted?");

    int ret = msgBox.exec();
    qDebug()<<"ret: "<<ret<<Qt::endl;
    switch(ret){
    case 0:{

    }break;
    case 1:{
        print_pdf();
        return false;
    }break;
    }
    return true;
}
void Comprobante::insert_productos()
{
    /*QString str_query;
    for(int i = 0; i<ui->tableWidget->rowCount(); ++i){
        QString id = ui->tableWidget->item(i, ID)->text();
        QString codigo = ui->tableWidget->item(i, CODIGO)->text(); SYSTEM->replace_quotes(codigo);
        QString textString = ui->tableWidget->item(i, NOMBRE)->text();
        textString = textString.replace("<br>", "\n");
        textString.remove( QRegExp( "<(?:/|div|b|br|span|tr|td|br|body|html|tt|a|strong|p)[^>]*>", Qt::CaseInsensitive ) );
        QStringList list = textString.split("Nombre: ", QString::SkipEmptyParts);
        qDebug()<<"insert: "<<list<<Qt::endl;
        if(list.size()>0)
            list = list[0].split("Descripción: ", QString::SkipEmptyParts);

        QString nombre, descripcion;
        if(list.size() == 2){
            nombre = list[0];
            //nombre = nombre.trimmed();
            nombre.remove(nombre.length()-1,1);
            descripcion = list[1];
            //descripcion = descripcion.trimmed();
        }
        //QString nombre = ui->tableWidget->item(i, NOMBRE)->text(); SYSTEM->replace_quotes(nombre);
        //QString descripcion = ui->tableWidget->item(i, DESCRIPCION)->text(); SYSTEM->replace_quotes(descripcion);
        QString unidad_id = "1";
        QString familia; ui->tableWidget->item(i, FAMILIA)->text();
        if(familia.compare("Producto") == 0)
            familia = "1";
        else
            familia = "2";
        QString operacion = "Venta";
        QString estado = "Activo";
        if(ui->tableWidget->item(i, ID)->text().compare("") == 0){
            str_query += "INSERT INTO producto (nombre, descripcion, unidad_id, ";
            str_query += "familia_id, operacion_item_nombre, estado_item_nombre)VALUES(";
            str_query += "'" + nombre + "', '" + descripcion + "', '";
            str_query += unidad_id + "', '" + familia + "', '" + operacion + "', '" + estado + "')";
            str_query += "&&END_QUERY&&";
        }else{
            str_query += "UPDATE producto SET ";
            //str_query += "codigo = '"+codigo+"', ";
            str_query += "nombre = '"+nombre+"', ";
            str_query += "unidad_id = '"+unidad_id+"', ";
            str_query += "familia_id = '"+familia+"', ";
            str_query += "nombre = '"+nombre+"', ";
            str_query += "operacion_item_nombre = '"+operacion+"', ";
            str_query += "estado_item_nombre = '"+estado+"'";
            str_query += "&&END_QUERY&&";
        }
    }
    str_query += "SELECT MAX(id) FROM producto";
    str_query += "&&END_QUERY&&";
    SYSTEM->multiple_query(str_query);
    QSqlQuery query;
    qDebug()<<str_query<<Qt::endl;
    if(query.exec(str_query)){
        if(query.next()){
            int val_id = query.value(0).toInt();
            qDebug()<<"val_id: "<<val_id<<Qt::endl;
            for(int i = ui->tableWidget->rowCount()-1; i >= 0; --i){
                QString id = ui->tableWidget->item(i, ID)->text();
                qDebug()<<"id: "<<id<<Qt::endl;
                if(id.compare("") == 0){
                    QString new_id = QString().setNum(val_id--);
                    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
                    ui->tableWidget->item(i, ID)->setText(new_id);
                    connect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));
                }
            }
        }
    }
    for(int i = 0; i<ui->tableWidget->rowCount(); ++i){
        QString id = ui->tableWidget->item(i, ID)->text();
        qDebug()<<id<<Qt::endl;
    }*/
}
void Comprobante::enviarCorreo(QString id)
{
    SmtpClient smtp("smtp.gmail.com", 465, SmtpClient::SslConnection);

    // We need to set the username (your email address) and the password
    // for smtp authentification.

    smtp.setUser("billmcquack.peru@gmail.com");
    smtp.setPassword("Billmcquack6");    

    MimeMessage message;

    message.setSender(new EmailAddress("billmcquack.peru@gmail.com", "MAQUINDUSTRIAS SAC"));
    message.addRecipient(new EmailAddress(ui->lineEdit_correo->text(), "Sr(es)."));
    message.setSubject("Factura Electronica de MAQUINDUSTRIAS SAC");

    // Now we need to create a MimeHtml object for HTML content
    message.addPart(new MimeAttachment(new QFile("ventas.pdf")));

       // the file type can be setted. (by default is application/octet-stream)
    //attachment.setContentType("application/pdf");


    // Now the email can be sended

    smtp.connectToHost();
    smtp.login();

    if(smtp.sendMail(message)){
        QString str_query = "UPDATE comprobante SET email='"+ui->lineEdit_correo->text()+"', enviado_email='1' WHERE id="+id;
        QSqlQuery query;
        if(query.exec(str_query)){

        }
        //QMessageBox::information(this, "Informacion", "Ya esta", "Aceptar");
    }else{
        QString str_query = "UPDATE comprobante SET email='"+ui->lineEdit_correo->text()+"', enviado_email='0' WHERE id="+id;
        QSqlQuery query;
        if(query.exec(str_query)){

        }
        //QMessageBox::warning(this, "Advertencia", "Hubo algun error y no pude enviar el correo", "Aceptar");
    }
    smtp.quit();
}
void Comprobante::setProducto(QString codigo, QString nombre, QString descripcion, QString unidad,
                 QString cantidad, QString precio, QString id, QString familia_nombre, QString nombre_2)
{
    disconnect(ui->tableWidget, SIGNAL(itemChanged(QTableWidgetItem*))
               , this, SLOT(on_tableWidget_itemChanged(QTableWidgetItem*)));

    int rowCount = ui->tableWidget->rowCount();
    ui->tableWidget->setRowCount(rowCount+1);
    ui->tableWidget->setRowHeight(rowCount, 180);

    QTableWidgetItem* item_codigo = new QTableWidgetItem(codigo);
    QTableWidgetItem* item_nombre= new QTableWidgetItem(nombre);
    QTableWidgetItem* item_descripcion = new QTableWidgetItem(descripcion);
    QTableWidgetItem* item_unidad = new QTableWidgetItem(unidad);
    QTableWidgetItem* item_cant = new QTableWidgetItem(cantidad);
    QTableWidgetItem* item_p_unit = new QTableWidgetItem("1.0");
    item_p_unit->setText(QString().setNum(precio.toDouble()/cantidad.toDouble(), ' ', 2));
    QTableWidgetItem* item_precio = new QTableWidgetItem(precio);

    QTableWidgetItem* item_id = new QTableWidgetItem(id);
    QTableWidgetItem* item_familia = new QTableWidgetItem(familia_nombre);
    QTableWidgetItem* item_nombre_2 = new QTableWidgetItem(nombre_2);

    ui->tableWidget->setItem(rowCount, CODIGO, item_codigo);
    ui->tableWidget->item(rowCount, CODIGO)->setFlags(Qt::ItemIsSelectable
                                                      | Qt::ItemIsEnabled);

    ui->tableWidget->setItem(rowCount, NOMBRE, item_nombre);
    ui->tableWidget->item(rowCount, NOMBRE)->setFlags(Qt::ItemIsSelectable
                                                      | Qt::ItemIsEnabled);
    //ui->tableWidget->openPersistentEditor(item_nombre);

    ui->tableWidget->setItem(rowCount, DESCRIPCION, item_descripcion);
    ui->tableWidget->item(rowCount, DESCRIPCION)->setFlags(Qt::ItemIsSelectable
                                                      | Qt::ItemIsEnabled
                                                      | Qt::ItemIsEditable);

    ui->tableWidget->setItem(rowCount, UNIDAD, item_unidad);
    ui->tableWidget->item(rowCount, UNIDAD)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled);

    ui->tableWidget->setItem(rowCount, CANTIDAD, item_cant);
    ui->tableWidget->item(rowCount, CANTIDAD)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled
                                                 | Qt::ItemIsEditable);

    ui->tableWidget->setItem(rowCount, P_UNIT, item_p_unit);
    ui->tableWidget->item(rowCount, P_UNIT)->setFlags(Qt::ItemIsSelectable
                                                 | Qt::ItemIsEnabled
                                                 | Qt::ItemIsEditable);

    ui->tableWidget->setItem(rowCount, PRECIO, item_precio);
    if(ui->checkBox_habilitarEdicion->checkState() == Qt::Unchecked){
        ui->tableWidget->item(rowCount, PRECIO)->setFlags(Qt::ItemIsSelectable
                                                     | Qt::ItemIsEnabled);
    }else{
        ui->tableWidget->item(rowCount, PRECIO)->setFlags(Qt::ItemIsSelectable
                                                     | Qt::ItemIsEnabled
                                                     | Qt::ItemIsEditable);
    }

    ui->tableWidget->setItem(rowCount, ID, item_id);

    ui->tableWidget->setItem(rowCount, FAMILIA, item_familia);

    ui->tableWidget->setItem(rowCount, NOMBRE_2, item_nombre_2);
    ui->tableWidget->item(rowCount, NOMBRE_2)->setFlags(Qt::ItemIsSelectable
                                                      | Qt::ItemIsEnabled);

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

void Comprobante::on_pushButton_efectivo_clicked()
{
    this->pago = "Efectivo";
    int countPrecio = 0;
    int countNombre = 0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){

        QString nombre = ui->tableWidget->item(i, NOMBRE)->text();
        //nombre.simplified();
        nombre = SYSTEM->replace_quotes(nombre);

        if(nombre.length() < 3){
            countNombre++;
        }
        QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
        str_precio.replace(",", "");

        if(str_precio.toDouble() == 0.0){
            countPrecio++;
        }
        //total += str_precio.toDouble();
    }
    if(countNombre > 0){
        QMessageBox::warning(this, "Advertencia", "No dejar en blanco un item o mayor a tres letras", "Aceptar");
        return;
    }
    if(countPrecio > 0){
        QMessageBox::warning(this, "Advertencia", "El importe de un item no puede ser cero.", "Aceptar");
        return;
    }

    insert_venta();
}

void Comprobante::on_pushButton_masterCard_clicked()
{
    this->pago = "Master Card";
    int countPrecio = 0;
    int countNombre = 0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){

        QString nombre = ui->tableWidget->item(i, NOMBRE)->text();
        //nombre.simplified();
        nombre = SYSTEM->replace_quotes(nombre);

        if(nombre.length() < 3){
            countNombre++;
        }
        QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
        str_precio.replace(",", "");

        if(str_precio.toDouble() == 0.0){
            countPrecio++;
        }
        //total += str_precio.toDouble();
    }
    if(countNombre > 0){
        QMessageBox::warning(this, "Advertencia", "No dejar en blanco un item o mayor a tres letras", "Aceptar");
        return;
    }
    if(countPrecio > 0){
        QMessageBox::warning(this, "Advertencia", "El importe un item no puede ser cero.", "Aceptar");
        return;
    }
    insert_venta();
}

void Comprobante::on_pushButton_visa_clicked()
{
    this->pago = "Visa";
    int countPrecio = 0;
    int countNombre = 0;
    for(int i = 0; i < ui->tableWidget->rowCount(); i++){

        QString nombre = ui->tableWidget->item(i, NOMBRE)->text();
        //nombre.simplified();
        nombre = SYSTEM->replace_quotes(nombre);

        if(nombre.length() < 3){
            countNombre++;
        }
        QString str_precio = ui->tableWidget->item(i, PRECIO)->text();
        str_precio.replace(",", "");

        if(str_precio.toDouble() == 0.0){
            countPrecio++;
        }
        //total += str_precio.toDouble();
    }
    if(countNombre > 0){
        QMessageBox::warning(this, "Advertencia", "No dejar en blanco un item o mayor a tres letras", "Aceptar");
        return;
    }
    if(countPrecio > 0){
        QMessageBox::warning(this, "Advertencia", "El importe de un item no puede ser cero.", "Aceptar");
        return;
    }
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
    qDebug()<<"ret: "<<ret<<Qt::endl;
    switch(ret){
    /*
    case 0:{
        qDebug()<<"boleta"<<Qt::endl;
        documento = BOLETA;
    }break;
    case 1:{
        qDebug()<<"factura"<<Qt::endl;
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
        //qDebug()<<"guardar"<<Qt::endl;
        //documento = TICKET;
    }break;
    case 1:{
        qDebug()<<"cancel"<<Qt::endl;
        return;
    }break;
    }
    insert_venta();
}
void Comprobante::showEvent(QShowEvent *event)
{
    event->accept();

    if(SYSTEM->sistema == Sistema::NECAG){
        on_radioButton_necag_toggled(true);
        ui->radioButton_necag->setChecked(true);
    }else{
        on_radioButton_gomez_toggled(true);
        ui->radioButton_gomez->setChecked(true);
    }
    afterShow = true;    

    //if(isMaximized()){
        qDebug()<<"isMaximized"<<Qt::endl;

        QString str_query = "";
        QSqlQuery query;

        str_query += "SELECT splitter_1, splitter_2, splitter_3";
        str_query += ", familia_filas, familia_columnas";
        str_query += ", plato_filas, plato_columnas, clave_wifi, fondo_tapiz FROM datos";

        qDebug()<<str_query<<Qt::endl;
        if(query.exec(str_query)){
            qDebug()<<"query ok"<<Qt::endl;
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



            this->clave = clave_wifi;            

            this->fondoTapiz = fondoTapiz;
            qDebug() << "comprobante show: " << fondoTapiz << Qt::endl;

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
                 "QTextEdit{ background-color: rgb(255, 255, 255) }\n"
                 "QMenu{ background-color: rgb(255, 255, 255) }";
            this->setStyleSheet(ss);
        }else{
            qDebug()<<"query bad"<<Qt::endl;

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
            //qDebug() << resizeEv->size()<<Qt::endl;
            //qDebug()<<this->size().height()<<Qt::endl;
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

                checkServices();
            }

            return true;
        }
        if(event->type() == QEvent::ApplicationStateChange){
            qDebug()<<"wheel"<<Qt::endl;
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

    if(watched == ui->tableWidget){
        QKeyEvent* ke = (QKeyEvent*)event;
        switch(ke->key()){
        case Qt::Key_Return:{

            return true;
        }break;
        case Qt::Key_Enter:{

            return true;
        }break;
        case Qt::Key_Shift:{
                ui->tableWidget->setFocus(Qt::TabFocusReason);
            return true;
        }break;
        }
        return false;
    }

    if(watched && watched == ui->lineEdit_buscarNombre->completer()->popup()) {

        if(event->type() == QEvent::KeyPress){
            QKeyEvent *KeyEvent = (QKeyEvent*)event;
            switch(KeyEvent->key())
            {
            case Qt::Key_Down:{
                qDebug() << "key down" << Qt::endl;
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
}

void Comprobante::on_doubleSpinBox_total_valueChanged(double arg1)
{
    /*
    double pago = ui->doubleSpinBox_pago->value();
    double total = arg1;
    double vuelto = pago - total - ui->doubleSpinBox_delivery->value();

    qDebug()<<pago<<" "<<total<<" "<<vuelto<<Qt::endl;
    ui->doubleSpinBox_vuelto->setValue(vuelto);*/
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
        QString marca = ui->tableWidget->item(i, FAMILIA)->text();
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
                      , cantidades, unidades, nombres, precios, total, digestValue, signatureValue, 1);
}


void Comprobante::on_pushButton_imageLogo_clicked()
{
    if(SYSTEM->tipo_persona.compare(Persona::master) == 0){
        ConfigGeneral* w = new ConfigGeneral;
        w->setAttribute(Qt::WA_DeleteOnClose);

        w->setFondoTapiz(fondoTapiz);
        w->setOperacion(ui->comboBox_operacion->currentText());
        qDebug() << "comprobante image logo clicked: " << fondoTapiz << Qt::endl;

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
    qDebug() << "comprobante image logo clicked: " << fondoTapiz << Qt::endl;

    connect(w, SIGNAL(closing()), this, SLOT(on_configGeneral_closing()));
    w->showMaximized();
    */
}

void Comprobante::on_configGeneral_closing()
{
    ConfigGeneral* w = (ConfigGeneral*) sender();

    this->clave = w->getClave();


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
    qDebug() << arg1 << Qt::endl;

    double pago = arg1.toDouble();
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total;

}

void Comprobante::on_lineEdit_pago_textChanged(const QString &arg1)
{
    qDebug() << arg1 << Qt::endl;

    double pago = arg1.toDouble();
    double total = ui->doubleSpinBox_total->value();
    double vuelto = pago - total;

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
    qDebug()<<"ret: "<<ret<<Qt::endl;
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
    //qDebug() << cmp_release << Qt::endl;
    if(cmp_release.compare("/release") == 0){
        str_rel = "/release";
        //qDebug() << str_rel << Qt::endl;
    }

    app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
    app_dir.replace("/","\\");

    app_dir = "\"" + app_dir + "\"\\" + fileName + "";

    //QString command = ""+ save_app_dir + "/chp.exe cmd.exe /C " + app_dir;
    //QString command = "cmd.exe /C " + app_dir;
    QString command = "cmd.exe /b cmd.exe /c " + app_dir;


    qDebug()<<command<<Qt::endl;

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

            qDebug()<<confirmado<<Qt::endl;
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
        ui->comboBox_operacion->setStyleSheet("background-color: rgb(100, 150, 255);\ncolor: rgb(0, 0, 0);");
        ui->comboBox_documento->clear();
        ui->comboBox_documento->addItem("Boleta");
        ui->comboBox_documento->addItem("Factura");
        ui->comboBox_documento->setCurrentText("Boleta");

        QString tipo_operacion, tipo_documento;
        if(ui->comboBox_operacion->currentText().compare("Compra") == 0){
            tipo_operacion = COMPRA;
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
        str_query += QString()+" WHERE operacion_item_nombre = '"+COMPRA"' AND tipo_item_nombre = '"+tipo_documento+"'";
        str_query += " AND empresa = '"+QString().setNum(Sistema::sistema)+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query<<Qt::endl;
        if(query.exec(str_query)){
            if(query.next()){
                ui->lineEdit_serie->setText(query.value(0).toString());
                ui->lineEdit_numero->setText(query.value(1).toString());
            }else{
                if(tipo_documento.compare(BOLETA) == 0){
                    ui->lineEdit_serie->setText("B001");
                    ui->lineEdit_numero->setText("1");
                }
                if(tipo_documento.compare(FACTURA) == 0){
                    ui->lineEdit_serie->setText("F001");
                    ui->lineEdit_numero->setText("1");
                }
            }
        }
    }
    if(arg1.compare("Venta") == 0){
        ui->comboBox_operacion->setStyleSheet("background-color: rgb(150, 255, 100);\ncolor: rgb(0, 0, 0);");
        ui->comboBox_documento->clear();
        ui->comboBox_documento->addItem("Cotizacion");
        ui->comboBox_documento->addItem("NPedido");
        ui->comboBox_documento->addItem("Boleta");
        ui->comboBox_documento->addItem("Factura");

        ui->comboBox_documento->setCurrentText("Pre-Venta");
        QString tipo_operacion, tipo_documento;
        if(ui->comboBox_operacion->currentText().compare("Venta") == 0){
            tipo_operacion = VENTA;
        }
        if(ui->comboBox_documento->currentText().compare("Cotizacion") == 0){
            tipo_documento = COTIZACION;
        }
        if(ui->comboBox_documento->currentText().compare("NPedido") == 0){
            tipo_documento = NOTA_PEDIDO;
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
        str_query += QString()+" WHERE operacion_item_nombre = '"+VENTA"' AND tipo_item_nombre = '"+tipo_documento+"'";
        str_query += " AND empresa = '"+QString().setNum(Sistema::sistema)+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query<<Qt::endl;
        if(query.exec(str_query)){
            if(query.next()){
                ui->lineEdit_serie->setText(query.value(0).toString());
                ui->lineEdit_numero->setText(query.value(1).toString());
            }else{
                if(tipo_documento.compare(BOLETA) == 0){
                    ui->lineEdit_serie->setText("B001");
                    ui->lineEdit_numero->setText("1");
                }
                if(tipo_documento.compare(COTIZACION) == 0){
                    ui->lineEdit_serie->setText("C001");
                    ui->lineEdit_numero->setText("1");
                }
                if(tipo_documento.compare(NOTA_PEDIDO) == 0){
                    ui->lineEdit_serie->setText("P001");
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
        ui->comboBox_documento->addItem("Pre-Venta");
        ui->comboBox_documento->setCurrentText("Pre-Venta");

        QSqlQuery query;
        QString str_query = "";
        str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
        str_query += QString()+" WHERE operacion_item_nombre = '"+EGRESOS"' AND tipo_item_nombre = '"+TICKET+"'";
        str_query += " AND empresa = '"+QString().setNum(Sistema::sistema)+"'";
        str_query += QString()+" ORDER BY numero DESC LIMIT 1";
        qDebug()<<str_query<<Qt::endl;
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

    ui->doubleSpinBox_total->setValue(0.0);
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

void Comprobante::on_checkBox_switch_caja_clicked()
{

}


void Comprobante::on_comboBox_documento_currentTextChanged(const QString &arg1)
{
    checkServices();

    QSqlQuery query;
    QString str_query;
    QString tipo_operacion, tipo_documento = arg1;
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
    if(ui->comboBox_documento->currentText().compare("NPedido") == 0){
        tipo_documento = NOTA_PEDIDO;
    }
    if(ui->comboBox_documento->currentText().compare("Boleta") == 0){
        tipo_documento = BOLETA;
    }
    if(ui->comboBox_documento->currentText().compare("Factura") == 0){
        tipo_documento = FACTURA;
    }
    str_query += QString()+"SELECT serie, numero+1 FROM comprobante";
    str_query += QString()+" WHERE operacion_item_nombre = '"+tipo_operacion+"' AND tipo_item_nombre = '"+tipo_documento+"'";
    str_query += " AND empresa = '"+QString().setNum(Sistema::sistema)+"'";
    str_query += QString()+" ORDER BY numero DESC LIMIT 1";
    qDebug()<<str_query<<Qt::endl;
    if(query.exec(str_query)){
        if(query.next()){
            ui->lineEdit_serie->setText(query.value(0).toString());
            ui->lineEdit_numero->setText(query.value(1).toString());
        }else{
            if(tipo_documento.compare(BOLETA) == 0){
                ui->lineEdit_serie->setText("B001");
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(COTIZACION) == 0){
                ui->lineEdit_serie->setText("C001");
                ui->lineEdit_numero->setText("1");
            }
            if(tipo_documento.compare(NOTA_PEDIDO) == 0){
                ui->lineEdit_serie->setText("P001");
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
    qDebug()<<str_query<<Qt::endl;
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
    ui->lineEdit_contacto->clear();
    ui->lineEdit_correo->clear();
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);

    ui->doubleSpinBox_total->setValue(0.0);
    //ui->radioButton_mesa->setChecked(true);

    tipo_persona = Persona::cliente_dni;
}

void Comprobante::on_pushButton_limpiar_clicked()
{
    clear_form();
}

void Comprobante::on_comboBox_modalidad_currentIndexChanged(int index)
{
    if(index == 0)
        ui->label_total->setText("Total S/");
    else
        ui->label_total->setText("Total $");
}

void Comprobante::on_pushButton_nuevoArticulo_clicked()
{
    ProductoComprobante* pc = new ProductoComprobante(this);
    pc->setAttribute(Qt::WA_DeleteOnClose);
    pc->setWindowFlag(Qt::Dialog);
    pc->setWindowModality(Qt::WindowModal);
    pc->setDatos("", "", "UND", "", "", "");
    connect(pc, SIGNAL(closing()), this, SLOT(on_productoComprobante_closing()));
    transactionType = INGRESAR;
    pc->show();
    //if(ui->radioButton_producto->isChecked())
    //setProducto("", "", "", "UND", "1.0", "0.0", "", "Producto", "");

    //else
        //setProducto("", "", "", "UND", "0.0", "0.0", "", "Servicio", "");
}

void Comprobante::on_lineEdit_buscarNombre_textEdited(const QString &arg1)
{
    QString temp_arg1 = arg1;

    QString str_query;
    str_query += "SELECT prod.codigo, prod.nombre, fam.nombre";
    str_query += " FROM producto prod";
    str_query += " JOIN familia fam ON fam.id = prod.familia_id";
    str_query += " WHERE prod.operacion_item_nombre = 'Venta'";
    str_query += " AND prod.nombre LIKE '%" + temp_arg1 + "%'";
    str_query += " AND prod.estado_item_nombre = 'Activo'";
    str_query += " ORDER BY prod.nombre";

    QSqlQuery query;
    qDebug() << str_query << Qt::endl;

    if(query.exec(str_query)) {
        if(query.size() == 0){
            return;
        }
        QStringList list;
        while(query.next()) {
            QString codigo = query.value(0).toString();
            QString nombre = query.value(1).toString();
            QString familia_nombre = query.value(2).toString();

            list << nombre;
            //list << nombre + " | " + codigo;
        }        
        QCompleter* c = new QCompleter(list);

        c->setCaseSensitivity(Qt::CaseInsensitive);
        c->setCompletionMode(QCompleter::PopupCompletion);
        c->setModelSorting(QCompleter::CaseInsensitivelySortedModel);
        c->setCompletionRole(Qt::DisplayRole);
        c->setFilterMode(Qt::MatchContains);
        c->popup()->setObjectName("completerPopup");
        c->popup()->setStyleSheet("QAbstractItemView#completerPopup"
            "{"
            "	border: 2px solid rgb(81, 81, 81);"
            "	padding: 1px;"
            "	border-radius: 15px;"
            "}"

            "QAbstractItemView#completerPopup::item"
            "{"
            "	padding-top: 2px;"
            "	padding-bottom: 2px;"
            "	border-radius: 15px;"
            "}"
            "QAbstractItemView#completerPopup::item:hover"
            "{"
            "	background-color:lightGrey;"
            "}");

        connect(c, SIGNAL(activated(QString)), this, SLOT(on_completer_buscarNombre_activated(QString)));

        ui->lineEdit_buscarNombre->setCompleter(c);
        c->complete();
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Comprobante::on_completer_buscarNombre_activated(const QString &arg1)
{
    QString temp_arg1 = arg1;

    //QString codigo = temp_arg1.split(" | ", QString::SkipEmptyParts).at(1);
    //qDebug()<<temp_arg1.split(" | ", QString::SkipEmptyParts)<<Qt::endl;
    QString str_query;
    str_query += "SELECT prod.codigo, prod.nombre, prod.descripcion, prod.precio, prod.id, fam.nombre, unid.nombre";
    str_query += " FROM producto prod";
    str_query += " JOIN unidad unid ON unid.id = prod.unidad_id";
    str_query += " JOIN familia fam ON fam.id = prod.familia_id";
    str_query += " WHERE prod.operacion_item_nombre = 'Venta'";
    //str_query += " AND prod.codigo = '" + codigo + "'";
    str_query += " AND prod.nombre = '" + arg1 + "'";
    str_query += " AND prod.estado_item_nombre = 'Activo'";
    str_query += " ORDER BY prod.nombre";
    str_query += " LIMIT 1";

    QSqlQuery query;
    qDebug() << str_query << Qt::endl;

    if(query.exec(str_query)) {
        if(query.size() == 0){
            return;
        }        
        if(query.next()) {
            QString codigo = query.value(0).toString();
            QString id = query.value(4).toString();
            QString marca = query.value(5).toString();
            QString nombre = query.value(1).toString();
            QString descripcion = query.value(2).toString();
            QString precio = query.value(3).toString();
            QString unidad = query.value(6).toString();

            QString descripcionRich = "<p style=\"font-size:18px\"><b>Código: </b>"+codigo+"<b><br>Marca: </b>"+marca+"<b><br>Nombre: </b>"+nombre+"<b><br>Descripción: </b>"+descripcion+"</p>";
            //QString descripcionRich = "<p style=\"font-size:18px\"><b>Nombre: </b>"+nombre+"<b><br>Descripción: </b>"+descripcion+"</p>";
            setProducto(codigo, descripcionRich, descripcion
                        , unidad, "1", precio, id, marca, nombre);
            /*
            if(query.value(5).toString().compare("Producto") == 0)
                ui->radioButton_producto->setChecked(true);
            else
                ui->radioButton_servicio->setChecked(true);*/
            ui->lineEdit_buscarNombre->clear();
            ui->lineEdit_buscarNombre->setCompleter(0);
        }

    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Comprobante::on_tableWidget_itemDoubleClicked(QTableWidgetItem *item)
{
    if(item->column() == NOMBRE){
        ProductoComprobante* pc = new ProductoComprobante(this);
        pc->setAttribute(Qt::WA_DeleteOnClose);
        pc->setWindowFlag(Qt::Dialog);
        pc->setWindowModality(Qt::WindowModal);
        qDebug()<<item->text()<<Qt::endl;
        QString textString = item->text();
        textString = textString.replace("<br>", "\n");
        textString.remove( QRegExp( "<(?:/|div|b|br|span|tr|td|br|body|html|tt|a|strong|p)[^>]*>", Qt::CaseInsensitive ) );
        QStringList list = textString.split(QRegExp("Código: |Marca: |Nombre: |Descripción: "), QString::SkipEmptyParts);
        qDebug()<<list<<Qt::endl;
        QString codigo, marca, nombre, descripcion;
        if(list.length() == 4){
            codigo = list[0];
            codigo.remove(codigo.length()-1,1);
            marca = list[1];
            marca.remove(marca.length()-1,1);
            nombre = list[2];
            nombre.remove(nombre.length()-1,1);
            descripcion = list[3];
        }

        nombre = nombre.replace("\n", "<br>");
        descripcion = descripcion.replace("\n", "<br>");
        qDebug()<<"|"<<marca<<"|"<<nombre<<"|"<<descripcion<<"|"<<Qt::endl;

        //textString.remove( QRegExp( "<(?:div|span|tr|td|br|body|html|tt|a|strong|p)[^>]*>", Qt::CaseInsensitive ) );
        qDebug()<<textString<<Qt::endl;
        QString id = ui->tableWidget->item(item->row(), ID)->text();
        QString unidad = ui->tableWidget->item(item->row(), UNIDAD)->text();
        pc->setDatos(id, codigo, unidad, marca, nombre, descripcion);
        connect(pc, SIGNAL(closing()), this, SLOT(on_productoComprobante_closing()));

        transactionType = MODIFICAR;
        pc->show();
    }
}
void Comprobante::on_productoComprobante_closing()
{
    QTableWidgetItem* item = ui->tableWidget->currentItem();
    ProductoComprobante* pc = (ProductoComprobante*)sender();
    QString id = pc->getID();
    qDebug()<<"id: "<<id<<Qt::endl;
    if(id.compare("") == 0) return;
    QString codigo = pc->getCodigo();
    QString unidad = pc->getUnidad();
    QString marca = pc->getMarca();
    QString nombre = pc->getNombre();
    QString descripcion = pc->getDescripcion();
    if(transactionType == INGRESAR){
        if(nombre.length() < 5){
            return;
        }
        setProducto("", "", "", "UND", "1.0", "0.0", "", "Producto", "");
        item = ui->tableWidget->item(ui->tableWidget->rowCount()-1, 3);
        item->setSelected(true);
    }
    if(transactionType == MODIFICAR){

    }
    QString nombrecito = "<p style=\"font-size:18px\"><b>Código: </b>"+codigo+"<b><br>Marca: </b>"+marca+"<b><br>Nombre: </b>"+nombre+"<b><br>Descripción: </b>"+descripcion+"</p>";
    //QString nombrecito = "<p style=\"font-size:18px\"><b>Nombre: </b>"+nombre+"<b><br>Descripción: </b>"+descripcion+"</p>";
    ui->tableWidget->item(item->row(), ID)->setText(id);
    ui->tableWidget->item(item->row(), NOMBRE)->setText(nombrecito);
    ui->tableWidget->item(item->row(), UNIDAD)->setText(unidad);
    ui->tableWidget->item(item->row(), FAMILIA)->setText(marca);
    ui->tableWidget->item(item->row(), NOMBRE_2)->setText(nombre);
    qDebug()<<ui->tableWidget->item(item->row(), NOMBRE)->text();
}
void Comprobante::on_lineEdit_buscarCodigo_textChanged(const QString &arg1)
{

}

void Comprobante::on_lineEdit_buscarDescripcion_textChanged(const QString &arg1)
{
    if(arg1.length() == 0) {
        ui->tableWidget_listaProductos->setMinimumHeight(0);
        ui->tableWidget_listaProductos->setMaximumHeight(0);
        ui->tableWidget_listaProductos->hide();
        return;
    }

    QString temp_arg1 = arg1;

    QString str_query;
    str_query += "SELECT prod.codigo, prod.nombre, prod.descripcion, prod.precio, prod.id, fam.nombre";
    str_query += " FROM producto prod";
    str_query += " JOIN familia fam ON fam.id = prod.familia_id";
    str_query += " WHERE prod.operacion_item_nombre = 'Venta'";
    str_query += " AND prod.descripcion LIKE '%" + temp_arg1 + "%'";
    str_query += " AND prod.estado_item_nombre = 'Activo'";
    str_query += " ORDER BY prod.nombre";

    QSqlQuery query;
    qDebug() << str_query << Qt::endl;

    if(query.exec(str_query)) {
        if(query.size() == 0){
            return;
        }
        /*ui->listWidget_productos->setFlow(QListView::LeftToRight);
        ui->listWidget_productos->setGridSize(QSize(410, 180));
        ui->listWidget_productos->setResizeMode(QListView::Adjust);
        ui->listWidget_productos->setViewMode(QListView::ListMode);
        ui->listWidget_productos->setWrapping(true);*/
        for(int i=0; i<ui->tableWidget_listaProductos->rowCount(); ++i)
            ui->tableWidget_listaProductos->removeRow(0);
        int rowCount = 0;
        ui->tableWidget_listaProductos->setMinimumHeight(600);
        ui->tableWidget_listaProductos->setMaximumHeight(600);
        ui->tableWidget_listaProductos->show();
        while(query.next()) {
            QString id = query.value(4).toString();
            QString marca = query.value(5).toString();
            QString codigo = query.value(0).toString();
            QString nombre = query.value(1).toString();
            QString descripcion = query.value(2).toString();
            nombre = nombre.replace("\n", "<br>");
            descripcion = descripcion.replace("\n", "<br>");
            QTableWidgetItem* item_nombre= new QTableWidgetItem("<p style=\"font-size:18px\"><b>Código: </b>"+codigo+"<b><br>Marca: </b>"+marca+"<b><br>Nombre: </b>"+nombre+"<b><br>Descripción: </b>"+descripcion+"</p>");
            //QTableWidgetItem* item_nombre= new QTableWidgetItem("<p style=\"font-size:18px\"><b>Nombre: </b>"+nombre+"<b><br>Descripción: </b>"+descripcion+"</p>");
            item_nombre->setWhatsThis(id);
            ui->tableWidget_listaProductos->setRowCount(rowCount+1);
            ui->tableWidget_listaProductos->setRowHeight(rowCount, 180);
            ui->tableWidget_listaProductos->setItem(rowCount, 0, item_nombre);
            ui->tableWidget_listaProductos->item(rowCount, 0)->setFlags(Qt::ItemIsSelectable
                                                              | Qt::ItemIsEnabled);
            rowCount++;
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Comprobante::on_tableWidget_listaProductos_itemDoubleClicked(QTableWidgetItem *item)
{
    ui->tableWidget_listaProductos->setMinimumHeight(0);
    ui->tableWidget_listaProductos->setMaximumHeight(0);
    QString id = item->whatsThis();
    QString str_query;
    str_query += "SELECT prod.codigo, prod.nombre, prod.descripcion, prod.precio, prod.id, fam.nombre, unid.nombre";
    str_query += " FROM producto prod";
    str_query += " JOIN unidad unid ON unid.id = prod.unidad_id";
    str_query += " JOIN familia fam ON fam.id = prod.familia_id";
    str_query += " WHERE prod.id = '" + id + "'";

    QSqlQuery query;
    qDebug() << str_query << Qt::endl;

    if(query.exec(str_query)) {
        if(query.size() == 0){
            return;
        }

        if(query.next()) {
            QString codigo = query.value(0).toString();
            QString id = query.value(4).toString();
            QString marca = query.value(5).toString();
            QString nombre = query.value(1).toString();
            QString descripcion = query.value(2).toString();
            QString precio = query.value(3).toString();
            QString unidad = query.value(6).toString();
            QString descripcionRich = "<p style=\"font-size:18px\"><b>Código: </b>"+codigo+"<b><br>Marca: </b>"+marca+"<b><br>Nombre: </b>"+nombre+"<b><br>Descripción: </b>"+descripcion+"</p>";
            //QString descripcionRich = "<p style=\"font-size:18px\"><b>Nombre: </b>"+nombre+"<b><br>Descripción: </b>"+descripcion+"</p>";
            setProducto(codigo, descripcionRich, descripcion
                        , unidad, "1", precio, id, marca, nombre);
        }
    }
}

void Comprobante::on_pushButton_addProductByCodigo_clicked()
{
    QString temp_arg1 = ui->lineEdit_buscarCodigo->text();

    QString str_query;
    str_query += "SELECT prod.codigo, prod.nombre, prod.descripcion, prod.precio, prod.id, fam.nombre, unid.nombre";
    str_query += " FROM producto prod";
    str_query += " JOIN unidad unid ON unid.id = prod.unidad_id";
    str_query += " JOIN familia fam ON fam.id = prod.familia_id";
    str_query += " WHERE prod.operacion_item_nombre = 'Venta'";
    str_query += " AND prod.codigo = '" + temp_arg1 + "'";
    str_query += " AND prod.estado_item_nombre = 'Activo'";
    str_query += " LIMIT 1";

    QSqlQuery query;
    qDebug() << str_query << Qt::endl;

    if(query.exec(str_query)) {
        if(query.size() == 0){
            return;
        }
        if(query.next()) {
            QString codigo = query.value(0).toString();
            QString id = query.value(4).toString();
            QString marca = query.value(5).toString();
            QString nombre = query.value(1).toString();
            QString descripcion = query.value(2).toString();
            //QString precio = query.value(3).toString();
            QString precio = "0.00";
            QString unidad = query.value(6).toString();            

            QString descripcionRich = "<p style=\"font-size:18px\"><b>Código: </b>"+codigo+"<b><br>Marca: </b>"+marca+"<b><br>Nombre: </b>"+nombre+"<b><br>Descripción: </b>"+descripcion+"</p>";
            //QString descripcionRich = "<p style=\"font-size:18px\"><b>Nombre: </b>"+nombre+"<b><br>Descripción: </b>"+descripcion+"</p>";
            setProducto(codigo, descripcionRich, descripcion
                        , unidad, "1", precio, id, marca, nombre);
        }
    }else{
        QMessageBox::critical(this, "Error", "No se pudo realizar dicha acción", "Ok");
    }
}

void Comprobante::on_radioButton_necag_toggled(bool checked)
{
    if(checked){
        Sistema::sistema = Sistema::NECAG;
        ui->radioButton_necag->setStyleSheet("background-color: rgb(255, 0, 0);\ncolor: rgb(255, 255, 255);");
        ui->radioButton_gomez->setStyleSheet("background-color: rgb(255, 255, 255);\ncolor: rgb(0, 0, 0);");

        ui->lineEdit_serie->setStyleSheet("background-color: rgb(255, 0, 0);\ncolor: rgb(255, 255, 255);");
        ui->lineEdit_numero->setStyleSheet("background-color: rgb(255, 0, 0);\ncolor: rgb(255, 255, 255);");
    }else{
        Sistema::sistema = Sistema::GOMEZ;
        ui->radioButton_necag->setStyleSheet("background-color: rgb(255, 255, 255);\ncolor: rgb(0, 0, 0);");
        ui->radioButton_gomez->setStyleSheet("background-color: rgb(0, 0, 255);\ncolor: rgb(255, 255, 255);");

        ui->lineEdit_serie->setStyleSheet("background-color: rgb(0, 0, 255);\ncolor: rgb(255, 255, 255);");
        ui->lineEdit_numero->setStyleSheet("background-color: rgb(0, 0, 255);\ncolor: rgb(255, 255, 255);");
    }
    on_comboBox_documento_currentTextChanged(ui->comboBox_documento->currentText());
}

void Comprobante::on_radioButton_gomez_toggled(bool checked)
{
    if(checked){
        Sistema::sistema = Sistema::GOMEZ;
        ui->radioButton_necag->setStyleSheet("background-color: rgb(255, 255, 255);\ncolor: rgb(0, 0, 0);");
        ui->radioButton_gomez->setStyleSheet("background-color: rgb(0, 0, 255);\ncolor: rgb(255, 255, 255);");

        ui->lineEdit_serie->setStyleSheet("background-color: rgb(0, 0, 255);\ncolor: rgb(255, 255, 255);");
        ui->lineEdit_numero->setStyleSheet("background-color: rgb(0, 0, 255);\ncolor: rgb(255, 255, 255);");
    }else{
        Sistema::sistema = Sistema::NECAG;
        ui->radioButton_necag->setStyleSheet("background-color: rgb(255, 0, 0);\ncolor: rgb(255, 255, 255);");
        ui->radioButton_gomez->setStyleSheet("background-color: rgb(255, 255, 255);\ncolor: rgb(0, 0, 0);");

        ui->lineEdit_serie->setStyleSheet("background-color: rgb(255, 0, 0);\ncolor: rgb(255, 255, 255);");
        ui->lineEdit_numero->setStyleSheet("background-color: rgb(255, 0, 0);\ncolor: rgb(255, 255, 255);");
    }
    on_comboBox_documento_currentTextChanged(ui->comboBox_documento->currentText());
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
void Comprobante::checkServices()
{
    QString tipo_operacion, tipo_documento;
    tipo_operacion = ui->comboBox_operacion->currentText();
    tipo_documento = ui->comboBox_documento->currentText();
    if(ui->comboBox_documento->currentText().compare("Pre-Venta") == 0){
        tipo_documento = TICKET;
    }
    if(tipo_operacion.compare(VENTA) == 0){
        if(tipo_documento.compare(COTIZACION) == 0){
            reniec_consultDNI.setSearch(false);
            sunat_consultaRUC.setSearch(false);
        }
        if(tipo_documento.compare(TICKET) == 0){
            reniec_consultDNI.setSearch(false);
            sunat_consultaRUC.setSearch(false);
        }
        if(tipo_documento.compare(BOLETA) == 0){
            reniec_consultDNI.setSearch(true);
            sunat_consultaRUC.setSearch(false);
        }
        if(tipo_documento.compare(FACTURA) == 0){
            reniec_consultDNI.setSearch(false);
            sunat_consultaRUC.setSearch(true);
        }
        /*if(tipo_documento.compare(NOTAPEDIDO) == 0){
            reniec_consultDNI1.setSearch(false);
            reniec_consultDNI2.setSearch(false);
            sunat_consultaRUC.setSearch(false);
        }*/
    }else{
        reniec_consultDNI.setSearch(false);
        sunat_consultaRUC.setSearch(false);
    }
}
