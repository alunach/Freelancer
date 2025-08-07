#include "anularcpe.h"
#include "ui_anularcpe.h"

#include <QtXml>
#include "SoapSunatCall.h"

AnularCPE::AnularCPE(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AnularCPE)
{
    ui->setupUi(this);

    ui->pushButton_ver->hide();

    digestValue = "";
    id_doc = "";
    per_nombre = "";
    per_direccion = "";
    per_cod = "";

    nro_ticket = "";

    ui->pushButton_ok->setDisabled(true);
    ui->comboBox_responseName->setDisabled(true);

    disconnect(ui->comboBox_responseName, SIGNAL(currentTextChanged(QString))
               , this, SLOT(on_comboBox_responseName_currentTextChanged(QString)));
}

AnularCPE::~AnularCPE()
{
    delete ui;
}
void AnularCPE::set_serie_numero(QString serie, QString numero, QString tipo)
{
    ui->lineEdit_serie_doc->setText(serie);
    ui->lineEdit_numero_doc->setText(numero);

    QString tipo_operacion = VENTA, tipo_documento = NCREDITO;
    QSqlQuery query;
    QString str_query;

    str_query += QString()+"SELECT serie, numero+1, telefono, email FROM comprobante";
    str_query += QString()+" WHERE operacion_item_nombre = '"+tipo_operacion+"' AND tipo_item_nombre = '"+tipo_documento+"'";
    if(tipo.compare(BOLETA) == 0){
        str_query += QString()+" AND SUBSTRING(serie, 1, 1) = 'B'";
    }
    if(tipo.compare(FACTURA) == 0){
        str_query += QString()+" AND SUBSTRING(serie, 1, 1) = 'F'";
    }
    str_query += QString()+" ORDER BY numero DESC LIMIT 1";
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            QString serie = query.value(0).toString();
            QString numero = QString().setNum(query.value(1).toInt());
            telefono = query.value(2).toString();
            email = query.value(3).toString();

            ui->lineEdit_serie->setText(serie);
            ui->lineEdit_numero->setText(numero);

        }else{
            if(tipo.compare(BOLETA) == 0){
                ui->lineEdit_serie->setText("BC01");
                ui->lineEdit_numero->setText("1");
            }
            if(tipo.compare(FACTURA) == 0){
                ui->lineEdit_serie->setText("FC01");
                ui->lineEdit_numero->setText("1");
            }
        }
    }
}
void AnularCPE::on_pushButton_ver_clicked()
{

}

void AnularCPE::on_lineEdit_motivo_textChanged(const QString &arg1)
{
    if(arg1.compare("") == 0){
        ui->pushButton_ok->setDisabled(true);
    }else{
        ui->pushButton_ok->setEnabled(true);
    }
}

void AnularCPE::on_pushButton_ok_clicked()
{
    if(cantidades.size() == 0){
        on_comboBox_responseName_currentTextChanged(ui->comboBox_responseName->currentText());
        if(ui->comboBox_responseName->currentText().compare("Devolucion por item") == 0){
            return;
        }
        if(cantidades.size() == 0){
            return;
        }
    }else{
        insert_venta();
        this->close();
    }

}

void AnularCPE::on_pushButton_cancelar_clicked()
{
    this->close();
}

void AnularCPE::on_comboBox_responseName_currentTextChanged(const QString &arg1)
{
    if(arg1.compare("Anulacion de la operacion") == 0){
        FraccionarCP* w = new FraccionarCP(this);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowFlag(Qt::Dialog);
        w->setWindowModality(Qt::WindowModal);

        w->select_CPE(ui->lineEdit_serie_doc->text(), ui->lineEdit_numero_doc->text(), true);

        connect(w, SIGNAL(closing()), this, SLOT(on_fraccionarCP_closing()));
        w->show();
        w->on_pushButton_ok_clicked();
    }
    if(arg1.compare("Anulacion por error en el RUC") == 0){
        FraccionarCP* w = new FraccionarCP(this);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowFlag(Qt::Dialog);
        w->setWindowModality(Qt::WindowModal);

        w->select_CPE(ui->lineEdit_serie_doc->text(), ui->lineEdit_numero_doc->text(), true);

        connect(w, SIGNAL(closing()), this, SLOT(on_fraccionarCP_closing()));
        w->show();
        w->on_pushButton_ok_clicked();
    }
    if(arg1.compare("Devolucion total") == 0){
        FraccionarCP* w = new FraccionarCP(this);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowFlag(Qt::Dialog);
        w->setWindowModality(Qt::WindowModal);

        w->select_CPE(ui->lineEdit_serie_doc->text(), ui->lineEdit_numero_doc->text(), true);

        connect(w, SIGNAL(closing()), this, SLOT(on_fraccionarCP_closing()));
        w->show();
        w->on_pushButton_ok_clicked();
    }
    if(arg1.compare("Devolucion parcial") == 0){
        FraccionarCP* w = new FraccionarCP(this);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->setWindowFlag(Qt::Dialog);
        w->setWindowModality(Qt::WindowModal);

        w->select_CPE(ui->lineEdit_serie_doc->text(), ui->lineEdit_numero_doc->text(), false);

        connect(w, SIGNAL(closing()), this, SLOT(on_fraccionarCP_closing()));
        w->show();
    }
}

void AnularCPE::on_fraccionarCP_closing()
{
    FraccionarCP* w = (FraccionarCP*)sender();
    categorias = w->getCategorias();
    cantidades = w->getCantidades();
    nombres = w->getNombres();
    precios = w->getPrecios();
    icbpers = w->getIcbpers();
    ids = w->getIDs();

    id_doc = w->get_id_doc();
    per_nombre = w->get_per_nombre();
    per_direccion = w->get_per_direccion();
    per_cod = w->get_per_cod();
}

void AnularCPE::insert_venta()
{
    QString tipo_operacion, tipo_documento;
    tipo_operacion = VENTA;
    tipo_documento = NCREDITO;

    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Warning);
    //msgBox.setParent();
    //msgBox.setStandardButtons(QMessageBox::Ok);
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
        //qDebug()<<"guardar"<<endl;
        //documento = TICKET;
    }break;
    case 1:{
        qDebug()<<"cancel"<<endl;
        return;
    }break;
    }

    QString str_query = "";
    QSqlQuery query;

    QString nombre = per_nombre;

    nombre = nombre.replace("\"", "");
    nombre = nombre.replace("'", "");

    str_query = "INSERT INTO comprobante(serie, numero, fecha_emision";
    str_query += ", anulado, pago_item_nombre, estado_item_nombre, estado_sunat";
    str_query += ", operacion_item_nombre, tipo_item_nombre, nombre, direccion, delivery";
    str_query += ", delivery_estado_item_nombre, pago, vuelto, responseCode, motivo, cajero, cajero_usuario_id)";
    str_query += "VALUES(";
    str_query += QString() + "'" + ui->lineEdit_serie->text() + "'";
    str_query += QString() + ", '" + ui->lineEdit_numero->text() + "'";
    str_query += ", '" + QDateTime::currentDateTime().toString("yyyy-MM-dd hh-mm-ss") + "'";
    //str_query += ", '2018-07-23'";
    str_query += QString() + ", '" + "1" + "'";
    str_query += QString() + ", 'Efectivo'";
    str_query += QString() + ", '" + "Activo" + "'";

    str_query += QString() + ", '" + "Pendiente" + "'";

    str_query += QString() + ", '" + tipo_operacion + "'";
    str_query += QString() + ", '" + tipo_documento + "'";
    str_query += ", '" + nombre + "'";
    str_query += ", '" + per_direccion + "'";
    str_query += ", '0.00'";
    str_query += ", 'Inactivo'";

    str_query += ", '0.0'";
    str_query += ", '0.00'";

    QString responseCode;
    if(ui->comboBox_responseName->currentText().compare("Anulacion de la operacion") == 0){
        responseCode = "01";
    }
    if(ui->comboBox_responseName->currentText().compare("Anulacion por error en el RUC") == 0){
        responseCode = "02";
    }
    if(ui->comboBox_responseName->currentText().compare("Devolucion total") == 0){
        responseCode = "06";
    }
    if(ui->comboBox_responseName->currentText().compare("Devolucion parcial") == 0){
        responseCode = "07";
    }

    str_query += ", '"+responseCode+"'";
    str_query += ", '"+ui->lineEdit_motivo->text()+"'";
    str_query += ", '" + SYSTEM->name_persona + "'";
    str_query += ", '" + SYSTEM->id_usuario + "'";
    str_query += ")";

    str_query += "&&END_QUERY&&";

    if(id_doc.compare("") != 0){
        str_query += "INSERT INTO comprobante_has_persona(comprobante_id, persona_cod)";
        str_query += "VALUES(";
        str_query += "(SELECT MAX(t.id) FROM comprobante AS t)";
        str_query += ", '" + per_cod + "'";
        str_query += ")";
        str_query += "&&END_QUERY&&";
    }else{

    }

    if(id_doc.compare("") != 0){
        str_query += "INSERT INTO comprobante_has_comprobante(comprobante_id, comprobante_id1)";
        str_query += "VALUES(";
        str_query += "(SELECT MAX(t.id) FROM comprobante AS t)";
        str_query += ", '" + id_doc + "'";
        str_query += ")";
        str_query += "&&END_QUERY&&";
    }else{

    }

    if(ids.size() > 0){
        for(int i = 0; i < ids.size(); i++){
            str_query += "INSERT INTO comprobante_has_producto(comprobante_id, producto_id";
            str_query += ", cantidad, precio, icbper, nombre)";
            str_query += "VALUES(";
            str_query += "(SELECT MAX(t.id) FROM comprobante AS t)";
            str_query += ", '" + ids[i] + "'";
            //str_query += ", '" + ui->tableWidget->item(i, UNIDAD)->text() + "'";
            str_query += ", '" + cantidades[i] + "'";
            double precio = precios[i].toDouble()*cantidades[i].toDouble();
            str_query += ", '"+QString().setNum(precio, ' ', 2)+"'";
            str_query += ", '"+QString().setNum(icbpers[i].toDouble(), ' ', 2)+"'";
            str_query += ", '"+nombres[i]+"'";
            str_query += ")";
            str_query += "&&END_QUERY&&";
        }
    }else{
        QMessageBox::warning(this, "Advertencia", "Ingrese productos", "Aceptar");
        return;
    }

    bool hasParrilla = false;
    double val_cantidad = 0.0, val_p_total = 0.0, val_icbper = 0.0;
    double total = 0.0;
    QVector<QString> v_categoria, v_cantidad, v_precio, v_icbper, v_nombre, v_id;
    for(int i=0; i<ids.size(); i++){
        QString cantidad = QString().setNum(cantidades[i].toDouble(), ' ', 0);
        double d_precio = precios[i].toDouble()*cantidades[i].toDouble();
        QString precio = QString().setNum(d_precio, ' ', 2);
        QString icbper = QString().setNum(icbpers[i].toDouble(), ' ', 2);
        QString nombre = nombres[i];
        QString id = ids[i];
        QString familia_nombre = categorias[i];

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
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        // BENITA
        obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
        obj.set_str_keyfile((char *)"mykey.pem");
        obj.set_str_password((char *)"AAiMwmViHxXh4Kg");
        obj.set_str_cafile((char *)"myca.pem");
        obj.set_str_certfile((char *)"mycert.pem");
        obj.set_str_sec_username((char *)"20603780923ONARLATA");
        obj.set_str_sec_password((char *)"Benita124");
        str_ruc = "20603780923";
    }else{
        // AGUSTINA MIRAFLORES
        if(SYSTEM->sistema == SYSTEM->AGUSTINA_MIRAFLORES){
            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
            obj.set_str_keyfile((char *)"mykey.pem");
            obj.set_str_password((char *)"Cx5YvUsZpPgvUU");
            obj.set_str_cafile((char *)"myca.pem");
            obj.set_str_certfile((char *)"mycert.pem");
            obj.set_str_sec_username((char *)"20605340360AGUSTINN");
            obj.set_str_sec_password((char *)"Lourdes20");
            str_ruc = "20605340360";
        }else{
            // MORENA MIRAFLORES
            if(SYSTEM->sistema == SYSTEM->MORENA_MIRAFLORES){
                obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                obj.set_str_keyfile((char *)"mykey.pem");
                obj.set_str_password((char *)"36eD8fxHczZbXrQ");
                obj.set_str_cafile((char *)"myca.pem");
                obj.set_str_certfile((char *)"mycert.pem");
                obj.set_str_sec_username((char *)"20603638744ERADENMA");
                obj.set_str_sec_password((char *)"Toustors4");
                str_ruc = "20603638744";
            }else{
                if(SYSTEM->sistema == SYSTEM->MORENA_CAYMA){
                    obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                    obj.set_str_keyfile((char *)"mykey.pem");
                    obj.set_str_password((char *)"rUwW2BAY2vS5UVa");
                    obj.set_str_cafile((char *)"myca.pem");
                    obj.set_str_certfile((char *)"mycert.pem");
                    obj.set_str_sec_username((char *)"10293274962ALLYELSY");
                    obj.set_str_sec_password((char *)"Lourdes2022");
                    str_ruc = "10293274962";
                }else{
                    if(SYSTEM->sistema == SYSTEM->MORENITA_LAMBRAMANI){
                        obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                        obj.set_str_keyfile((char *)"mykey.pem");
                        obj.set_str_password((char *)"rUwW2BAY2vS5UVa");
                        obj.set_str_cafile((char *)"myca.pem");
                        obj.set_str_certfile((char *)"mycert.pem");
                        obj.set_str_sec_username((char *)"10293274962ALLYELSY");
                        obj.set_str_sec_password((char *)"Lourdes2022");
                        str_ruc = "10293274962";
                    }
                }
            }
        }
    }


    QString str_serie = ui->lineEdit_serie->text();
    QString str_numero = ui->lineEdit_numero->text();

    std::string fileName_zip = "";
    std::string fileName_xml = "";

    // ////////////////////////////////////////////////////////////////////////////////////
    if(per_cod.compare("00000002") == 0){
        per_cod = "";
    }
    QString nombreCliente;
    if(per_nombre.length() == 0){
        nombreCliente = "CLIENTES VARIOS";
    }else{
        nombreCliente = per_nombre;
    }
    if(!SYSTEM->create_ncredito(id_doc, ui->lineEdit_serie->text(), ui->lineEdit_numero->text()
                              , ui->lineEdit_serie_doc->text(), ui->lineEdit_numero_doc->text()
                              , responseCode, ui->lineEdit_motivo->text()
                              , total, QDateTime::currentDateTime(), per_cod
                              , nombreCliente, per_direccion, telefono, email
                              , v_categoria, v_cantidad, v_precio
                              , v_icbper, v_nombre, v_id)){
        return;
    }else{
        obj.set_str_id_signature((char *)"SignatureST");
        fileName_zip = QString(str_ruc+"-"+"07"+"-"+str_serie+"-"+str_numero+".ZIP").toStdString();
        fileName_xml = QString(str_ruc+"-"+"07"+"-"+str_serie+"-"+str_numero+".XML").toStdString();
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
        QDomElement root = dom.firstChildElement("CreditNote");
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
        //QString str_send_xml = dom.toString(-1);
        //qDebug()<<"str_send_xml: "<<str_send_xml.mid(0,200)<<endl;
        // print out the element names of all elements that are direct children
        // of the outermost element.
        root = dom.firstChildElement("CreditNote");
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
    str_query += "VALUES((SELECT MAX(t.id) FROM comprobante AS t), '"+str_content+"', ''";
    str_query += ", '"+digestValue+"'";
    str_query += ", '"+signatureValue+"'";
    str_query += ")";
    str_query += "&&END_QUERY&&";


    //str_query += "SELECT MAX(id) FROM comprobante";
    //str_query += "&&END_QUERY&&";

    SYSTEM->multiple_query(str_query);

    SYSTEM->start_transaction();
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        qDebug()<<"query ok"<<endl;
        int int_commit = -1;

        SYSTEM->commit();
        int_commit = 0;
        print_epson();

        if(int_commit == -1)
            SYSTEM->rollback();
    }else{
        SYSTEM->rollback();
        return;
    }
}

void AnularCPE::print_epson()
{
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
    out << (qint64)0x001B7402;

    SYSTEM->insertImage(out, "npedido_agustina.png");
    /*
    for(int j = 0; j < 4; j++){
        out<<(qint64)0x0A;
    }*/
    //qDebug()<<getchar()<<endl;
    SYSTEM->epson_lineFeed(out);

    QVector<QString> centerTexts;

    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        centerTexts.push_back("RUC: 20603780923");
        //out << (qint64)0x001B4501;
        centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"REST. LA ESQUINA DE LA BENITA E.I.R.L."+QString(QChar(0x001B))+QString(QChar(0x4500)));
        //out << (qint64)0x001B4500;
        centerTexts.push_back("Direccion: AV. EJERCITO N°913");
        centerTexts.push_back("RES. QUINTA GAMERO");
        centerTexts.push_back("(CRUCE AV. EJERCITO CON AV. CAYMA)");
        centerTexts.push_back("AREQUIPA - AREQUIPA - CAYMA");
        centerTexts.push_back("                                          ");
    }else{
        centerTexts.push_back("RUC: 20605340360");
        //out << (qint64)0x001B4501;
        centerTexts.push_back(QString(QChar(0x001B))+QString(QChar(0x4501))+"REST. AGUSTINA TRADICION E.I.R.L."+QString(QChar(0x001B))+QString(QChar(0x4500)));
        //out << (qint64)0x001B4500;
        centerTexts.push_back("Direccion: AV. SAN MARTIN NRO. 701");
        centerTexts.push_back("(ESQUINA AVENIDA PROGRESO-PARQUE MAYTA CA)");
        centerTexts.push_back("AREQUIPA - AREQUIPA - MIRAFLORES");
        centerTexts.push_back("                                          ");
    }
/*
    if(str_tipo_item == str_npedido)
        centerTexts.push_back("Ticket Nota de Pedido");

    if(str_tipo_item == str_salida)
        centerTexts.push_back("Ticket Salida");
*/
    QString operacion = VENTA;
    QString documento = NCREDITO;

    if(documento.compare("NCredito") == 0){
        centerTexts.push_back("NOTA DE CREDITO");
        centerTexts.push_back("                                          ");
        QString numero = QString().setNum(ui->lineEdit_numero->text().toInt());
        centerTexts.push_back("Serie-Nro: " + ui->lineEdit_serie->text() + "-" + numero);
        centerTexts.push_back("Doc. Referencia: " + ui->lineEdit_serie_doc->text() + "-" + ui->lineEdit_numero_doc->text());
        SYSTEM->epson_vector_text(centerTexts, ui->lineEdit_motivo->text(), 42);
        QString nombre;
        if(per_cod.length() == 11){
            centerTexts.push_back("RUC: " + per_cod);

            nombre = "Razon S.: " + per_nombre;
        }
        if(per_cod.length() == 8){
            centerTexts.push_back("DNI: " + per_cod);

            nombre = "Nombre: " + per_nombre;
        }
        if(per_cod.length() == 0){
            nombre = "Nombre: " + per_nombre;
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

    QString direccion = "Direccion: " + per_direccion;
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
    centerTexts.push_back("Fecha: " + QDate::currentDate().toString("dd/MM/yyyy"));
    centerTexts.push_back("Hora: " + QTime::currentTime().toString("hh:mm:ss"));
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
    double total = 0.0, igv = 0.18;
    for(int i = 0; i < ids.size(); i++){
        //QString categoria = ui->tableWidget->item(i, CATEGORIA)->text();
        //if(categoria.compare("bebidas", Qt::CaseInsensitive) != 0) continue;
        QString cantidad = cantidades[i];
        QString unidad = "UND";
        QString descripcion = nombres[i];
        //QString peso = ui->tableWidget->item(i, 3)->text();
        //QString p_unit = ui->tableWidget->item(i, 4)->text();
        double d_p_total = cantidades[i].toDouble()*precios[i].toDouble();
        QString p_total = QString().setNum(d_p_total, ' ', 2);
        total += d_p_total;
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
    QString str_st = QString().setNum(total / (1.0 + igv), ' ', 2);
    SYSTEM->justified(str_st, 6);
    QString str_i = QString().setNum(total / (1.0 + igv) * igv, ' ', 2);
    SYSTEM->justified(str_i, 6);
    QString str_t = QString().setNum(total, ' ', 2);
    SYSTEM->justified(str_t, 6);
    SYSTEM->justified(str_t, 13);
    QString str_sub_total = "Sub-Total: " + str_st;
    QString str_igv = "IGV: " + str_i;
    QString str_total = "Total: " + str_t;
    QVector<QString> totales;
    totales.push_back("------------------------");
    totales.push_back(str_sub_total);
    totales.push_back(str_igv);
    totales.push_back(str_total);
    QString forma_de_pago = QString("Forma de Pago: EFECTIVO");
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
    //SYSTEM->epson_lineFeed(out);

    //SYSTEM->insertImage(out, "footer.png");

    SYSTEM->epson_lineFeed(out);
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("PAGOS LLAMAR A: CRISS: 967252119")));
    //SYSTEM->epson_lineFeed(out);
    SYSTEM->epson_lineFeed(out);
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("")));
    SYSTEM->epson_printText(out, SYSTEM->centerText(digestValue, 42));
    //SYSTEM->epson_printText(out, SYSTEM->centerText(QString("\"'Cambiar a Boleta o Factura'\""), 48));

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

    //app_dir = QDir::fromNativeSeparators(app_dir);

    QString lpt_print;
    if(SYSTEM->sistema == SYSTEM->BENITA_CAYMA){
        // BENITA CAYMA
        lpt_print = "\"\\\\localhost\\EPSON TM-T88V Receipt5\"";
    }else{
        // AGUSTINA MIRAFLORES
        lpt_print = "\"\\\\localhost\\EPSON TM-T88V Receipt\"";
    }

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
