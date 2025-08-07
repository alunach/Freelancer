#include "managersystem.h"
#include "ui_managersystem.h"

#include <QtXml>
#include "SoapSunatCall.h"
#include <openssl/applink.c>
#include <windows.h>

ManagerSystem::ManagerSystem(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ManagerSystem)
{
    ui->setupUi(this);

    //ui->dateEdit_fechaEmision->setDate(QDate::currentDate());
    setWindowIcon(QIcon(":/new/Iconos/backup.png"));
    setWindowTitle("ENVIANDO A LA SUNAT...");
    //ui->statusBar->addWidget(new SnackBarInfo);

    afterShow = false;

    snackBar = NULL;
    DATABASE_CONFIG(C_DB_FILE_CONFIG_NAME);
    if(!DATABASE_CONNECT)// Se conecto a la base de datos.
    {
        qDebug()<<"db open"<<endl;
        QMessageBox::information(this, "Info", "no db open", "ok");
        //return;
    }
    timer = new QTimer(this);

    connect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));

    timer->setSingleShot(true);
    timer->start(0);

    shortCut_salir = new QShortcut(QKeySequence(Qt::Key_Alt+Qt::Key_F4), this);
    shortCut_salir->setEnabled(true);
    connect(shortCut_salir, SIGNAL(activated()), this, SLOT(on_shortCut_salir()));
    connect((QGuiApplication*)QGuiApplication::instance(), SIGNAL(applicationStateChanged(Qt::ApplicationState))
            , this, SLOT(on_application_state_changed(Qt::ApplicationState)));

    this->installEventFilter(this);
}

ManagerSystem::~ManagerSystem()
{
    delete SYSTEM;
    delete DATABASE;
    delete shortCut_salir;
    delete ui;
    delete timer;
}



void ManagerSystem::on_timer_timeout()
{
    bool hasComprobante = false;
    {
        QString str_query;
        str_query += "SELECT id FROM comprobante";
        str_query += " WHERE operacion_item_nombre = '"+QString(VENTA)+"'";
        str_query += " AND (tipo_item_nombre = '"+QString(BOLETA)+"'";
        str_query += " OR tipo_item_nombre = '"+QString(NCREDITO)+"'";
        str_query += " OR tipo_item_nombre = '"+QString(FACTURA)+"')";
        str_query += " AND estado_sunat = 'Pendiente'";
        str_query += " ORDER BY id LIMIT 1";

        QSqlQuery query;
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){
                hasComprobante = true;
                setWindowIcon(QIcon(":/new/Iconos/backup.png"));
                setWindowTitle("ENVIANDO A LA SUNAT...");
                on_thread_started();
            }else{
                if(snackBar)
                    ui->statusBar->removeWidget(snackBar);
                snackBar = new SnackBarInfo;
                snackBar->set_data("YA PASARON TODOS LOS DOCUMENTOS", ":/new/Iconos/info.png");
                ui->statusBar->addWidget(snackBar);
                setWindowIcon(QIcon(":/new/Iconos/info.png"));
                setWindowTitle("YA PASARON TODOS LOS DOCUMENTOS");
            }
        }else{

        }
    }
    bool hasResumen = false;
    {
        if(hasComprobante) return;
        QString str_query;
        str_query = "SELECT id, empresa, fecha_emision, fecha_resumen, numero, tipo FROM resumen";
        str_query += " WHERE tipo = 1";
        str_query += " AND estado_sunat = 'Pendiente'";
        str_query += " ORDER BY id LIMIT 1";

        QSqlQuery query;
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){
                hasResumen = true;
                setWindowIcon(QIcon(":/new/Iconos/backup.png"));
                setWindowTitle("ENVIANDO A LA SUNAT...");

                QString str_ruc = "20603574380";
                QString id_resumen = query.value(0).toString();
                int empresa = query.value(1).toInt();
                SoapSunatCall obj;
                obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                obj.set_str_keyfile((char *)"mykey.pem");
                obj.set_str_password((char *)"Valeria123");
                obj.set_str_cafile((char *)"myca.pem");
                obj.set_str_certfile((char *)"mycert.pem");
                obj.set_str_sec_username((char *)"20603574380ELBIBAM9");
                obj.set_str_sec_password((char *)"nArputo5");

                std::string fileName_xml, fileName_zip;
                QDateTime dt_fechaEmision = query.value(2).toDateTime();
                QString numero = query.value(4).toString();
                QString tipo = query.value(5).toString(); // para saber si es resumen o comunicacion de baja

                obj.set_str_id_signature((char *)"SignatureKG");
                fileName_zip = QString(str_ruc+"-"+"RA"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".ZIP").toStdString();
                fileName_xml = QString(str_ruc+"-"+"RA"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".XML").toStdString();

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
                process.start(command, QStringList());
                if(!process.waitForStarted()) return;
                if(!process.waitForFinished()) return;

                QFile file(QString(fileName_zip.c_str()));
                if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
                    return;
                }
                file.close();

                obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
                obj.set_str_zip_xml_out_filename((char *)"res.zip");
                obj.set_str_xml_file((char *)fileName_xml.c_str());

                if(obj.sendXML_summary()<0){
                    qDebug()<<"error send summary comunicacion de baja";
                }else{
                    qDebug()<<"ticket";
                    QString ticket = obj.get_str_ticket()->c_str();
                    QString str_query = "UPDATE resumen SET ticket = '"+ticket+"'";
                    str_query += " WHERE id = '"+id_resumen+"'";
                    qDebug()<<str_query;
                    if(query.exec(str_query)){
                        qDebug()<<"OK :)";
                    }
                    str_query = "UPDATE resumen SET estado_sunat= 'Enviado'";
                    str_query += " WHERE id = '"+id_resumen+"'";
                    qDebug()<<str_query;
                    if(query.exec(str_query)){
                        qDebug()<<"OK :)";
                    }
                }
                qDebug()<<"error";
            }else{
                if(snackBar)
                    ui->statusBar->removeWidget(snackBar);
                snackBar = new SnackBarInfo;
                snackBar->set_data("YA PASARON TODOS LOS DOCUMENTOS", ":/new/Iconos/info.png");
                ui->statusBar->addWidget(snackBar);
                setWindowIcon(QIcon(":/new/Iconos/info.png"));
                setWindowTitle("YA PASARON TODOS LOS DOCUMENTOS");
            }
        }else{

        }
    }

    {
        if(hasResumen) return;
        QString str_query;
        str_query = "SELECT id, empresa, fecha_emision, numero, tipo, ticket FROM resumen";
        str_query += " WHERE tipo = 1";
        str_query += " AND estado_sunat = 'Enviado'";
        str_query += " ORDER BY id LIMIT 1";

        QSqlQuery query;
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){

                setWindowIcon(QIcon(":/new/Iconos/backup.png"));
                setWindowTitle("Esperando Respuesta...");

                QString str_ruc = "20603574380";
                QString id_resumen = query.value(0).toString();
                int empresa = query.value(1).toInt();
                SoapSunatCall obj;
                obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                obj.set_str_keyfile((char *)"mykey.pem");
                obj.set_str_password((char *)"Valeria123");
                obj.set_str_cafile((char *)"myca.pem");
                obj.set_str_certfile((char *)"mycert.pem");
                obj.set_str_sec_username((char *)"20603574380ELBIBAM9");
                obj.set_str_sec_password((char *)"nArputo5");


                std::string fileName_xml, fileName_zip;
                QDateTime dt_fechaEmision = query.value(2).toDateTime();
                QString numero = query.value(3).toString();
                QString tipo = query.value(4).toString(); // para saber si es resumen o comunicacion de baja
                QString ticket = query.value(5).toString();

                obj.set_str_id_signature((char *)"SignatureKG");
                fileName_zip = QString(str_ruc+"-"+"RA"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".ZIP").toStdString();
                fileName_xml = QString(str_ruc+"-"+"RA"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".XML").toStdString();

                obj.set_str_ticket((char*)ticket.toStdString().c_str());
                obj.set_str_zip_xml_out_filename((char *)"res.zip");

                if(obj.getStatus() < 0){
                    QMessageBox::warning(this, "Advertencia",QString("error antes de enviar\n")+fileName_zip.c_str(),"ok");
                    qDebug()<<"error :(";
                    qDebug()<<"eNVIANDO";
                    QFile file("error.txt");
                    if(file.open(QIODevice::ReadOnly | QIODevice::Text)){
                        QString error = file.readAll().toStdString().c_str();

                        if(snackBar)
                            ui->statusBar->removeWidget(snackBar);
                        snackBar = new SnackBarInfo;
                        snackBar->set_data(error, ":/new/Iconos/exclamation.png");
                        ui->statusBar->addWidget(snackBar);

                        setWindowIcon(QIcon(":/new/Iconos/exclamation.png"));
                        setWindowTitle(error);

                        if(obj.get_str_statusCode() && obj.get_str_statusCode()->compare("0099") == 0){
                            QString str_query;
                            str_query = "UPDATE resumen SET estado_sunat= 'Anulado'";
                            str_query += " WHERE id = '"+id_resumen+"'";
                            qDebug()<<str_query;
                            if(query.exec(str_query)){
                                qDebug()<<"OK :)";
                            }
                            /*QString str_query;
                            str_query = "DELETE FROM resumen";
                            str_query += " WHERE id = '"+id_resumen+"'";
                            qDebug()<<str_query;
                            if(query.exec(str_query)){
                                qDebug()<<"OK :)";
                            }*/
                        }
                    }
                }else{
                    qDebug()<<"OK :)";
                    //QMessageBox::warning(this, "Advertencia",QString("que pasa")+fileName_zip.c_str(),"ok");
                    if(obj.get_str_statusCode() && obj.get_str_statusCode()->compare("0098") == 0){
                        return;
                    }
                    if(obj.get_str_statusCode() && obj.get_str_statusCode()->compare("0099") == 0){
                        QString str_query;
                        str_query = "UPDATE resumen SET estado_sunat= 'Anulado'";
                        str_query += " WHERE id = '"+id_resumen+"'";
                        qDebug()<<str_query;
                        if(query.exec(str_query)){
                            qDebug()<<"OK :)";
                        }
                        return;
                        /*QString str_query;
                        str_query = "DELETE FROM resumen";
                        str_query += " WHERE id = '"+id_resumen+"'";
                        qDebug()<<str_query;
                        if(query.exec(str_query)){
                            qDebug()<<"OK :)";
                        }*/
                        //return;
                    }
                    //QMessageBox::warning(this, "Advertencia","extraer res.zip","ok");
                    {
                        QString app_dir = QCoreApplication::applicationDirPath();

                        QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
                        QString str_rel = "";
                        if(cmp_release.compare("/release") == 0){
                            str_rel = "/release";
                        }

                        app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
                        app_dir.replace("/","\\");
                        QString str_zip_dir = "\"" + app_dir + "\\res.zip\"";

                        QString command = "\"C:\\Program Files\\7-Zip\\7z.exe\" x"
                                          " "+str_zip_dir+ " -aoa";
                        QProcess process;
                        process.start(command, QStringList());
                        if(!process.waitForStarted()) return;
                        if(!process.waitForFinished()) return;
                    }
                    //QMessageBox::warning(this, "Advertencia","extraer res","ok");
                    {

                        QString app_dir = QCoreApplication::applicationDirPath();

                        QString cmp_release = app_dir.mid(app_dir.length()-8, 9);
                        QString str_rel = "";
                        if(cmp_release.compare("/release") == 0){
                            str_rel = "/release";
                        }

                        app_dir = app_dir.mid(0, app_dir.length() - str_rel.length());
                        app_dir.replace("/","\\");
                        QString str_zip_dir = "\"" + app_dir + "\\res\"";

                        QString command = "\"C:\\Program Files\\7-Zip\\7z.exe\" x"
                                          " "+str_zip_dir+" -aoa";

                        QProcess process;
                        process.start(command, QStringList());
                        if(!process.waitForStarted()) return;
                        if(!process.waitForFinished()) return;
                    }
                    int count = 0;
                    QDomDocument dom;
                    QFile file(QString("R-")+QString(fileName_xml.c_str()));
                    while (count < 20000 || !file.open(QIODevice::ReadOnly | QIODevice::Text)){
                        count++;
                    }
                    //count = 0;
                    if (!dom.setContent(&file)) {

                    }
                    file.close();

                    // print out the element names of all elements that are direct children
                    // of the outermost element.
                    QDomElement root = dom.firstChildElement("ar:ApplicationResponse");
                    QDomNodeList items = root.elementsByTagName("cbc:ResponseCode");
                    QDomNode itemnode = items.at(0);

                    QString str_responseCode;
                    if(itemnode.isElement()){
                        QDomElement iteme = itemnode.toElement();
                        str_responseCode = iteme.text();
                    }
                    items = root.elementsByTagName("cbc:Description");
                    itemnode = items.at(0);

                    QString str_description;
                    if(itemnode.isElement()){
                        QDomElement iteme = itemnode.toElement();
                        str_description = iteme.text();
                    }
                    int responseCode = str_responseCode.toInt();
                    if(responseCode >= 100 && responseCode <= 1999){
                        /*QString str_query;
                        str_query = "DELETE FROM resumen";
                        str_query += " WHERE id = '"+id_resumen+"'";
                        qDebug()<<str_query;
                        if(query.exec(str_query)){
                            qDebug()<<"OK :)";
                        }*/
                    }
                    if(responseCode >= 2000 && responseCode <= 3999){
                        if(responseCode == 2323){
                            QString str_query;
                            str_query = "UPDATE resumen SET estado_sunat= 'Activo'";
                            str_query += " WHERE id = '"+id_resumen+"'";
                            qDebug()<<str_query;
                            if(query.exec(str_query)){
                                qDebug()<<"OK :)";
                            }
                            str_query = "UPDATE resumen r";
                            str_query += " JOIN resumen_has_comprobante rc ON r.id = rc.resumen_id";
                            str_query += " JOIN comprobante c ON c.id = rc.comprobante_id";
                            str_query += " SET c.estado_sunat = 'Anulado'";
                            str_query += ", c.estado_item_nombre = 'Anulado'";
                            str_query += " WHERE r.id = '"+id_resumen+"'";
                            qDebug()<<str_query;
                            if(query.exec(str_query)){
                                qDebug()<<"OK :)";
                            }
                        }else{
                            if(responseCode == 2324){
                                QString str_query;
                                str_query = "UPDATE resumen SET estado_sunat= 'Activo'";
                                str_query += " WHERE id = '"+id_resumen+"'";
                                qDebug()<<str_query;
                                if(query.exec(str_query)){
                                    qDebug()<<"OK :)";
                                }
                            }else{
                                /*QString str_query;
                                str_query = "DELETE FROM resumen";
                                str_query += " WHERE id = '"+id_resumen+"'";
                                qDebug()<<str_query;
                                if(query.exec(str_query)){
                                    qDebug()<<"OK :)";
                                }*/
                            }
                        }

                    }
                    if(responseCode >= 4000){
                        QString str_query;
                        str_query = "UPDATE resumen SET estado_sunat= 'Activo'";
                        str_query += " WHERE id = '"+id_resumen+"'";
                        qDebug()<<str_query;
                        if(query.exec(str_query)){
                            qDebug()<<"OK :)";
                        }
                        str_query = "UPDATE resumen r";
                        str_query += " JOIN resumen_has_comprobante rc ON r.id = rc.resumen_id";
                        str_query += " JOIN comprobante c ON c.id = rc.comprobante_id";
                        str_query += " SET c.estado_sunat = 'Anulado'";
                        str_query += ", c.estado_item_nombre = 'Anulado'";
                        str_query += " WHERE r.id = '"+id_resumen+"'";
                        qDebug()<<str_query;
                        if(query.exec(str_query)){
                            qDebug()<<"OK :)";
                        }
                    }
                    if(responseCode == 0){
                        QString str_query;
                        str_query = "UPDATE resumen SET estado_sunat= 'Activo'";
                        str_query += " WHERE id = '"+id_resumen+"'";
                        qDebug()<<str_query;
                        if(query.exec(str_query)){
                            qDebug()<<"OK :)";
                        }
                        str_query = "UPDATE resumen r";
                        str_query += " JOIN resumen_has_comprobante rc ON r.id = rc.resumen_id";
                        str_query += " JOIN comprobante c ON c.id = rc.comprobante_id";
                        str_query += " SET c.estado_sunat= 'Anulado'";
                        str_query += ", c.estado_item_nombre = 'Anulado'";
                        str_query += " WHERE r.id = '"+id_resumen+"'";
                        qDebug()<<str_query;
                        if(query.exec(str_query)){
                            qDebug()<<"OK :)";
                        }
                    }

                }
            }else{
                if(snackBar)
                    ui->statusBar->removeWidget(snackBar);
                snackBar = new SnackBarInfo;
                snackBar->set_data("YA PASARON TODOS LOS DOCUMENTOS", ":/new/Iconos/info.png");
                ui->statusBar->addWidget(snackBar);
                setWindowIcon(QIcon(":/new/Iconos/info.png"));
                setWindowTitle("YA PASARON TODOS LOS DOCUMENTOS");
            }
        }else{

        }
    }
}
void ManagerSystem::on_pushButton_enviarResumen_clicked()
{
    return;
    QSqlQuery query;
    //enviarResumen(query, ui->dateEdit_fechaEmision->dateTime());
    /*
    QString str_query;
    str_query += "SELECT fecha_emision FROM comprobante";
    str_query += " WHERE operacion_item_nombre = '"+QString(VENTA)+"'";
    str_query += " AND tipo_item_nombre = '"+QString(BOLETA)+"'";
    str_query += " AND estado_sunat = 'Resumen' LIMIT 1";

    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            enviarResumen(query, query.value(0).toDateTime());
        }else{
            if(snackBar)
                ui->statusBar->removeWidget(snackBar);
            snackBar = new SnackBarInfo;
            snackBar->set_data("YA PASARON TODOS LOS DOCUMENTOS", ":/new/Iconos/info.png");
            ui->statusBar->addWidget(snackBar);
            setWindowIcon(QIcon(":/new/Iconos/info.png"));
            setWindowTitle("YA PASARON TODOS LOS DOCUMENTOS");
        }

    }else{
        if(snackBar)
            ui->statusBar->removeWidget(snackBar);
        snackBar = new SnackBarInfo;
        snackBar->set_data("ERROR", ":/new/Iconos/info.png");
        ui->statusBar->addWidget(snackBar);
        setWindowIcon(QIcon(":/new/Iconos/info.png"));
        setWindowTitle("YA PASARON TODOS LOS DOCUMENTOS");
    }*/
}
void ManagerSystem::enviarResumen(QSqlQuery& query, QDateTime dt)
{
    QString str_ruc = "20603574380";
    QString id;
    std::string fileName_xml, fileName_zip;
    QString numero;

    QDateTime fecha_resumen = QDateTime::currentDateTime();

    QString str_query = "SELECT 1 FROM resumen WHERE DATE(fecha_creation) = '"+fecha_resumen.date().toString("yyyy-MM-dd")+"'";
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        if(query.next()){
            if(snackBar)
                ui->statusBar->removeWidget(snackBar);
            snackBar = new SnackBarInfo;
            snackBar->set_data("Ese resumen diario ya fue enviado.", ":/new/Iconos/exclamation.png");
            ui->statusBar->addWidget(snackBar);
            setWindowIcon(QIcon(":/new/Iconos/exclamation.png"));
            setWindowTitle("Ese resumen diario ya fue enviado.");

            str_query = "SELECT id, numero FROM resumen WHERE DATE(fecha_creation) = '"+fecha_resumen.date().toString("yyyy-MM-dd")+"'";
            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){
                if(query.next()){
                    id = query.value(0).toString();
                    numero = query.value(1).toString();
                }else{
                    return;
                }
            }else{
                return;
            }
        }else{
            str_query = "SELECT IFNULL(MAX(id)+1, 1), IFNULL(MAX(numero)+1, 1) FROM resumen";
            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){
                if(query.next()){
                    id = query.value(0).toString();
                    numero = query.value(1).toString();
                }else{
                    return;
                }
            }else{
                return;
            }

            str_query = "INSERT INTO resumen(fecha_creation, fecha_emision, numero, ticket)VALUES('"+QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
                    +"', '"+dt.date().toString("yyyy-MM-dd")+"', "+numero+", '')";
            if(query.exec(str_query)){
                /*
                if(query.next()){
                    numero = query.value(0).toString();
                }else{
                    return;
                }*/
            }else{
                return;
            }
        }
    }else{
        return;
    }


    fileName_xml = QString(str_ruc+"-RC-"+fecha_resumen.date().toString("yyyyMMdd")+"-"+numero+".XML").toStdString();
    fileName_zip = QString(str_ruc+"-RC-"+fecha_resumen.date().toString("yyyyMMdd")+"-"+numero+".ZIP").toStdString();

    str_query = "SELECT c.serie, c.numero, c.tipo_item_nombre, c.fecha_emision, SUM(c_prod.precio), SUM(c_prod.icbper), c_per.persona_cod, c.id FROM comprobante c";
    str_query += " JOIN comprobante_has_producto c_prod ON c_prod.comprobante_id = c.id";
    str_query += " JOIN comprobante_has_persona c_per ON c_per.comprobante_id = c.id";
    str_query += " WHERE c.operacion_item_nombre = '"+QString(VENTA)+"'";
    str_query += " AND c.tipo_item_nombre = '"+QString(BOLETA)+"'";
    str_query += " AND DATE(c.fecha_emision) = '"+dt.date().toString("yyyy-MM-dd")+"'";
    str_query += " AND c.estado_sunat = 'Resumen'";
    str_query += " ORDER BY c.numero";

    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){

        QVector<QString> v_tipo_codigo, v_serie, v_numero, v_codigo;
        QVector<double> v_total, v_icbper;
        while(query.next()){
            v_serie.push_back(query.value(0).toString());
            v_numero.push_back(query.value(1).toString());
            v_tipo_codigo.push_back("03");//QString documento = query.value(2).toString();
            if(query.value(6).toString().compare("00000002") == 0)
                v_codigo.push_back("");
            else
                v_codigo.push_back(query.value(6).toString());
            v_total.push_back(query.value(4).toDouble());
            v_icbper.push_back(query.value(5).toDouble());
        }

        SoapSunatCall obj;
        obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
        obj.set_str_keyfile((char *)"mykey.pem");
        obj.set_str_password((char *)"Valeria123");
        obj.set_str_cafile((char *)"myca.pem");
        obj.set_str_certfile((char *)"mycert.pem");
        obj.set_str_sec_username((char *)"20603574380ELBIBAM9");
        obj.set_str_sec_password((char *)"nArputo5");


        obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
        obj.set_str_zip_xml_out_filename((char *)"res.zip");
        obj.set_str_xml_file((char *)fileName_xml.c_str());
        obj.set_str_id_signature((char *)QString("SRC-"+fecha_resumen.date().toString("yyyyMMdd")+"-"+numero).toStdString().c_str());

        /*
        if(!SYSTEM->resumen_boleta("", "", numero, fecha_resumen, dt
                                   , v_tipo_codigo, v_total, v_serie, v_numero, v_codigo, v_icbper)){
            return;
        }

        /*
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
        }*/
        QFile file("error.txt");
        if(obj.sendXML_summary()<0){
            std::string str;
            if(obj.get_str_ticket())
                str = *obj.get_str_ticket();
            str_query = "UPDATE resumen SET ticket = '"+QString::fromStdString(str)+"' WHERE DATE(fecha_emision) = '"
                    +dt.date().toString("yyyy-MM-dd")+"'";
            if(query.exec(str_query)){

            }
            if(file.open(QIODevice::ReadOnly | QIODevice::Text)){
                QString error = file.readAll().toStdString().c_str();
                //QMessageBox::critical(this, "Informacion", error, "Aceptar");

                if(snackBar)
                    ui->statusBar->removeWidget(snackBar);
                snackBar = new SnackBarInfo;
                snackBar->set_data(error, ":/new/Iconos/exclamation.png");
                ui->statusBar->addWidget(snackBar);

                setWindowIcon(QIcon(":/new/Iconos/exclamation.png"));
                setWindowTitle(error);

                file.close();
            }
            file.setFileName(fileName_xml.c_str());
            //file.remove();
            file.setFileName(fileName_zip.c_str());
            //file.remove();

        }else{
            std::string str;
            if(obj.get_str_ticket())
                str = *obj.get_str_ticket();
            str_query = "UPDATE resumen SET ticket = '"+QString::fromStdString(str)+"' WHERE DATE(fecha_emision) = '"
                    +dt.date().toString("yyyy-MM-dd")+"'";
            if(query.exec(str_query)){
                if(snackBar)
                    ui->statusBar->removeWidget(snackBar);
                snackBar = new SnackBarInfo;
                snackBar->set_data(QString::fromStdString(str)+ "-" + dt.date().toString("yyyy-MM-dd"), ":/new/Iconos/info.png");
                ui->statusBar->addWidget(snackBar);
                setWindowIcon(QIcon(":/new/Iconos/info.png"));
                setWindowTitle("YA PASARON TODOS LOS DOCUMENTOS");
            }
            file.setFileName(fileName_xml.c_str());
            //file.remove();
            file.setFileName(fileName_zip.c_str());
            //file.remove();
        }
    }else{


    }
}
void ManagerSystem::on_threadNube_started()
{
    QProcess* p = pNube;

    //p<<"/usr/bin/mysql -h 127.0.0.1 -p -u sapinvug_remaxsur sapinvug_polleria -P 3306"<<endl;
}
void ManagerSystem::on_threadNube_finished()
{
    QProcess* p = pNube;



}
void ManagerSystem::on_thread_finished()
{    
    ((QThread*)sender())->exit(0);
    delete sender();
}
void ManagerSystem::on_timer_timeout_closing()
{
    close();
    delete sender();
}
void ManagerSystem::on_thread_started()
{
    QString str_query;
    str_query += "SELECT c.serie, c.numero, c.tipo_item_nombre, c_d.xmlContent, c.fecha_emision, c.id FROM comprobante c";
    str_query += " JOIN comprobante_data c_d ON c_d.comprobante_id = c.id";
    str_query += " WHERE c.operacion_item_nombre = '"+QString(VENTA)+"'";
    str_query += " AND (c.tipo_item_nombre = '"+QString(BOLETA)+"'";
    str_query += " OR c.tipo_item_nombre = '"+QString(NCREDITO)+"'";
    str_query += " OR c.tipo_item_nombre = '"+QString(FACTURA)+"')";
    str_query += " AND c.estado_sunat = 'Pendiente'";
    str_query += " ORDER BY c.id LIMIT 1";

    QSqlQuery query;
    //QMessageBox::information(this, "Informacion", str_query, "Aceptar");
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        //QMessageBox::information(this, "Informacion", "si", "Aceptar");
        if(query.next()){
            QString str_ruc = "20603574380";
            std::string fileName_xml, fileName_zip;
            QString serie = query.value(0).toString();
            QString numero = query.value(1).toString();
            QString documento = query.value(2).toString();
            QDateTime fecha_emision = query.value(4).toDateTime();
            QString id = query.value(5).toString();

            if(documento.compare(BOLETA) == 0){
                fileName_xml = QString(str_ruc+"-"+"03"+"-"+serie+"-"+numero+".XML").toStdString();
                fileName_zip = QString(str_ruc+"-"+"03"+"-"+serie+"-"+numero+".ZIP").toStdString();
            }
            if(documento.compare(FACTURA) == 0){
                fileName_xml = QString(str_ruc+"-"+"01"+"-"+serie+"-"+numero+".XML").toStdString();
                fileName_zip = QString(str_ruc+"-"+"01"+"-"+serie+"-"+numero+".ZIP").toStdString();
            }
            if(documento.compare(NCREDITO) == 0){
                fileName_xml = QString(str_ruc+"-"+"07"+"-"+serie+"-"+numero+".XML").toStdString();
                fileName_zip = QString(str_ruc+"-"+"07"+"-"+serie+"-"+numero+".ZIP").toStdString();
            }


            SoapSunatCall obj;
            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
            obj.set_str_keyfile((char *)"mykey.pem");
            obj.set_str_password((char *)"Valeria123");
            obj.set_str_cafile((char *)"myca.pem");
            obj.set_str_certfile((char *)"mycert.pem");
            obj.set_str_sec_username((char *)"20603574380ELBIBAM9");
            obj.set_str_sec_password((char *)"nArputo5");


            obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
            obj.set_str_zip_xml_out_filename((char *)"res.zip");
            obj.set_str_xml_file((char *)fileName_xml.c_str());
            if(documento.compare(BOLETA) == 0){
                obj.set_str_id_signature((char *)"SignatureKG");
            }
            if(documento.compare(FACTURA) == 0){
                obj.set_str_id_signature((char *)"SignatureSP");
            }
            if(documento.compare(NCREDITO) == 0){
                obj.set_str_id_signature((char *)"SignatureST");
            }

            {
                QFile file(fileName_xml.c_str());
                if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
                    return;
                }
                QXmlStreamWriter xmlWriter(&file);
                xmlWriter.setAutoFormatting(true);

                //xmlWriter.setCodec("UTF-8");
                //xmlWriter.writeStartDocument("1.0", false);

                xmlWriter.device()->write(query.value(3).toString().toStdString().c_str());
                xmlWriter.device()->close();
                //QTextStream out(&file);
                //out << textXML;
                //file.flush();
                file.close();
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
                while (!file.open(QIODevice::ReadOnly | QIODevice::Text)){

                    //return;
                }
            }
            QFile file(QString(fileName_xml.c_str()));
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){

            }

            QXmlStreamReader xml_reader(&file);

            QString str_content = xml_reader.device()->readAll().toStdString().c_str();

            //str_content = SYSTEM->replace_quotes_simple(str_content);
            QSqlQuery query;
            QString str_query = "UPDATE comprobante_data SET xmlContent='"+str_content+"'";
            str_query += " WHERE comprobante_id = '"+id+"'";
            //qDebug()<<str_query<<endl;
            if(query.exec(str_query)){
                //QMessageBox::warning(this, "Advertencia", "Si copio", "Aceptar");
            }else{
                //QMessageBox::warning(this, "Advertencia", "No copio", "Aceptar");
                return;
            }
            file.close();

            try{
                if(obj.sendXML()<0){
                    QFile file("error.txt");
                    if(file.open(QIODevice::ReadOnly | QIODevice::Text)){
                        QString error = file.readAll().toStdString().c_str();
                        //QMessageBox::critical(this, "Informacion", error, "Aceptar");

                        if(snackBar)
                            ui->statusBar->removeWidget(snackBar);
                        snackBar = new SnackBarInfo;
                        snackBar->set_data(error, ":/new/Iconos/exclamation.png");
                        ui->statusBar->addWidget(snackBar);

                        setWindowIcon(QIcon(":/new/Iconos/exclamation.png"));
                        setWindowTitle(error);

                        if(error.indexOf("1033") != -1
                                || error.indexOf("1032") != -1
                                //|| error.indexOf("1034") != -1
                                || error.indexOf("3235") != -1){
                            QSqlQuery query;
                            QString str_query = "UPDATE comprobante SET estado_sunat='Activo'";
                            str_query += " WHERE id = '"+id+"'";
                            if(query.exec(str_query)){
                                //QMessageBox::warning(this, "Advertencia", "Response Code: "+str_responseCode
                                //                     + "\nDescripción: "+str_description, "Aceptar");
                            }
                            QTimer* tT = new QTimer(this);
                            tT->setSingleShot(true);
                            tT->start(5000);

                            connect(tT, SIGNAL(timeout()), this, SLOT(on_timer_timeout_closing()));
                        }
                        if(error.indexOf("2335") != -1){
                            QSqlQuery query;
                            QString str_query = "UPDATE comprobante SET estado_sunat='Anulado'";
                            str_query += " WHERE id = '"+id+"'";
                            if(query.exec(str_query)){

                            }
                            /*
                            str_query = "UPDATE comprobante_data SET xmlContent='', xmlResponse=''";
                            str_query += " WHERE comprobante_id = '"+id+"'";
                            if(query.exec(str_query)){

                            }*/
                        }
                        if(error.indexOf("2022") != -1){
                            QSqlQuery query;
                            QString str_query = "UPDATE comprobante SET estado_sunat='Anulado'";
                            str_query += " WHERE id = '"+id+"'";
                            if(query.exec(str_query)){

                            }
                        }
                        if(error.indexOf("1079") != -1){
                            QSqlQuery query;
                            QString str_query = "UPDATE comprobante SET estado_sunat='Resumen'";
                            str_query += " WHERE id = '"+id+"'";
                            if(query.exec(str_query)){

                            }
                            /*
                            str_query = "UPDATE comprobante_data SET xmlContent='', xmlResponse=''";
                            str_query += " WHERE comprobante_id = '"+id+"'";
                            if(query.exec(str_query)){

                            }*/
                        }
                        file.close();
                    }
                    file.setFileName(fileName_xml.c_str());
                    //file.remove();
                    file.setFileName(fileName_zip.c_str());
                    //file.remove();

                }else{

                    //cout << "ha sido enviado a la sunat" <<endl;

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
                        QString str_zip_dir = "\"" + app_dir + "\\res.zip\"";

                        QString command = "\"C:\\Program Files\\7-Zip\\7z.exe\" x"
                                          " "+str_zip_dir+ " -aoa";

                        //qDebug()<<command<<endl;

                        QProcess process;
                        process.start(command);
                        //QProcess::execute(command);
                        process.waitForFinished();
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
                        QString str_zip_dir = "\"" + app_dir + "\\res\"";

                        QString command = "\"C:\\Program Files\\7-Zip\\7z.exe\" x"
                                          " "+str_zip_dir+" -aoa";

                        //qDebug()<<command<<endl;
                        QProcess process;
                        process.start(command);
                        //QProcess::execute(command);
                        process.waitForFinished();
                    }
                    int count = 0;
                    QDomDocument dom;
                    QFile file(QString("R-")+QString(fileName_xml.c_str()));
                    while (count < 20000 || !file.open(QIODevice::ReadOnly | QIODevice::Text)){
                        count++;
                    }
                    //count = 0;
                    if (!dom.setContent(&file)) {

                    }
                    file.close();

                    // print out the element names of all elements that are direct children
                    // of the outermost element.
                    QDomElement root = dom.firstChildElement("ar:ApplicationResponse");
                    QDomNodeList items = root.elementsByTagName("cbc:ResponseCode");
                    QDomNode itemnode = items.at(0);

                    QString str_responseCode;
                    if(itemnode.isElement()){
                        QDomElement iteme = itemnode.toElement();
                        str_responseCode = iteme.text();
                    }
                    items = root.elementsByTagName("cbc:Description");
                    itemnode = items.at(0);

                    QString str_description;
                    if(itemnode.isElement()){
                        QDomElement iteme = itemnode.toElement();
                        str_description = iteme.text();
                    }

                    {
                        QFile file(QString("R-")+QString(fileName_xml.c_str()));
                        if(file.open(QIODevice::ReadOnly | QIODevice::Text)){
                            //QMessageBox::warning(this, "Advertencia", "Si abrio", "Aceptar");
                        }
                        QXmlStreamReader xml_reader(&file);

                        QString str_response = xml_reader.device()->readAll().toStdString().c_str();

                        /*
                        //str_response = SYSTEM->replace_quotes_simple(str_response);
                        QSqlQuery query;
                        QString str_query = "UPDATE comprobante_data SET xmlResponse='"+str_response+"'";
                        str_query += " WHERE comprobante_id = '"+id+"'";

                        //QMessageBox::warning(this, "Advertencia", str_response, "Aceptar");
                        if(query.exec(str_query)){
                            //QMessageBox::warning(this, "Advertencia", "Si copio", "Aceptar");
                        }else{
                            //QMessageBox::warning(this, "Advertencia", "No copio", "Aceptar");
                            return;
                        }*/
                        file.close();
                    }

                    int responseCode = str_responseCode.toInt();
                    if(responseCode >= 100 && responseCode <= 1999){
                        if(snackBar)
                            ui->statusBar->removeWidget(snackBar);
                        snackBar = new SnackBarInfo;
                        snackBar->set_data("Response Code: "+str_responseCode
                                           + "\nDescripción: "+str_description, ":/new/Iconos/exclamation.png");
                        ui->statusBar->addWidget(snackBar);
                        setWindowIcon(QIcon(":/new/Iconos/exclamation.png"));
                        setWindowTitle("Response Code: "+str_responseCode
                                       + "\nDescripción: "+str_description);
                        /*
                        QMessageBox::warning(this, "Advertencia", "Response Code: "+str_responseCode
                                             + "\nDescripción: "+str_description, "Aceptar");*/

                    }
                    if(responseCode >= 2000 && responseCode <= 3999){
                        QSqlQuery query;
                        QString str_query = "UPDATE comprobante SET estado_sunat='Anulado'";
                        str_query += " WHERE id = '"+id+"'";
                        if(query.exec(str_query)){
                            if(snackBar)
                                ui->statusBar->removeWidget(snackBar);
                            snackBar = new SnackBarInfo;
                            snackBar->set_data("Response Code: "+str_responseCode
                                               + "\nDescripción: "+str_description, ":/new/Iconos/exclamation.png");
                            ui->statusBar->addWidget(snackBar);
                            setWindowIcon(QIcon(":/new/Iconos/exclamation.png"));
                            setWindowTitle("Response Code: "+str_responseCode
                                           + "\nDescripción: "+str_description);
                            /*
                            QMessageBox::warning(this, "Advertencia", "Response Code: "+str_responseCode
                                                 + "\nDescripción: "+str_description, "Aceptar");
                                                 */
                        }

                    }
                    if(responseCode >= 4000){
                        QSqlQuery query;
                        QString str_query = "UPDATE comprobante SET estado_sunat='Observacion'";
                        str_query += " WHERE id = '"+id+"'";
                        if(query.exec(str_query)){
                            str_query = "UPDATE comprobante_data SET xmlContent='', xmlResponse=''";
                            str_query += " WHERE comprobante_id = '"+id+"'";
                            if(query.exec(str_query)){

                            }
                            if(snackBar)
                                ui->statusBar->removeWidget(snackBar);
                            snackBar = new SnackBarInfo;
                            snackBar->set_data("Response Code: "+str_responseCode
                                               + "\nDescripción: "+str_description, ":/new/Iconos/info.png");
                            ui->statusBar->addWidget(snackBar);
                            setWindowIcon(QIcon(":/new/Iconos/info.png"));
                            setWindowTitle("Response Code: "+str_responseCode
                                           + "\nDescripción: "+str_description);

                            QTimer* tT = new QTimer(this);
                            tT->setSingleShot(true);
                            tT->start(5000);

                            connect(tT, SIGNAL(timeout()), this, SLOT(on_timer_timeout_closing()));
                            /*
                            QMessageBox::warning(this, "Advertencia", "Response Code: "+str_responseCode
                                                 + "\nDescripción: "+str_description, "Aceptar");
                                                 */
                        }


                    }
                    if(responseCode == 0){
                        QSqlQuery query;
                        QString str_query = "UPDATE comprobante SET estado_sunat='Activo'";
                        str_query += " WHERE id = '"+id+"'";
                        if(query.exec(str_query)){
                            str_query = "UPDATE comprobante_data SET xmlContent='', xmlResponse=''";
                            str_query += " WHERE comprobante_id = '"+id+"'";
                            if(query.exec(str_query)){

                            }
                            if(snackBar)
                                ui->statusBar->removeWidget(snackBar);
                            snackBar = new SnackBarInfo;
                            snackBar->set_data("Response Code: "+str_responseCode
                                               + "\nDescripción: "+str_description, ":/new/Iconos/info.png");
                            ui->statusBar->addWidget(snackBar);
                            setWindowIcon(QIcon(":/new/Iconos/info.png"));
                            setWindowTitle("Response Code: "+str_responseCode
                                           + "\nDescripción: "+str_description);

                            QTimer* tT = new QTimer(this);
                            tT->setSingleShot(true);
                            tT->start(5000);

                            connect(tT, SIGNAL(timeout()), this, SLOT(on_timer_timeout_closing()));
                            /*
                            QMessageBox::warning(this, "Advertencia", "Response Code: "+str_responseCode
                                                 + "\nDescripción: "+str_description, "Aceptar");*/
                        }

                    }

                    file.setFileName(fileName_xml.c_str());
                    //file.remove();
                    file.setFileName(fileName_zip.c_str());
                    //file.remove();
                    file.setFileName(QString("R-")+fileName_xml.c_str());
                    //file.remove();
                    //file.setFileName("res");
                    //file.remove();
                    //file.setFileName("res.zip");
                    //file.remove();
                }
            }catch(QException& ex){
                std::cout << "No answer at all: " << ex.what() << std::endl;
            }
        }else{
            if(snackBar)
                ui->statusBar->removeWidget(snackBar);
            snackBar = new SnackBarInfo;
            snackBar->set_data("YA PASARON TODOS LOS DOCUMENTOS", ":/new/Iconos/info.png");
            ui->statusBar->addWidget(snackBar);
            setWindowIcon(QIcon(":/new/Iconos/info.png"));
            setWindowTitle("YA PASARON TODOS LOS DOCUMENTOS");

        }
    }else{


    }
}
void ManagerSystem::execReportes()
{
    //ui->menuReportes->showTearOffMenu();
}

void ManagerSystem::set_toolBar(QWidget* w)
{
    //ui->mainToolBar->hide();
    ui->mainToolBar->addWidget(w);
    ui->mainToolBar->adjustSize();
    ui->mainToolBar->setFloatable(false);
    ui->mainToolBar->setAllowedAreas(Qt::TopToolBarArea
                                 //|Qt::RightToolBarArea
                                 //|Qt::LeftToolBarArea
                                 |Qt::BottomToolBarArea);

}
void ManagerSystem::showToolBar()
{
    ui->mainToolBar->show();
}
void ManagerSystem::hideToolBar()
{
    ui->mainToolBar->hide();
}
void ManagerSystem::on_shortCut_salir()
{
    this->close();
}

void ManagerSystem::on_application_state_changed(Qt::ApplicationState state)
{
    /*
    if(state == Qt::ApplicationSuspended){
        //qDebug()<<"application suspended"<<endl;
    }
    if(state == Qt::ApplicationHidden){
        //qDebug()<<"application hidden"<<endl;
    }
    if(state == Qt::ApplicationInactive){
        //qDebug()<<"application inactive"<<endl;
        if(QApplication::focusWidget()){
            //qDebug()<<typeid(*QApplication::focusWidget()).name()<<endl;
            if(QString(typeid(*QApplication::focusWidget()).name()) == "18QExpandingLineEdit"){
                //qDebug()<<"QTableWidget"<<endl;
                //qDebug()<<typeid(*QApplication::focusWidget()->parentWidget()).name()<<endl;
                QApplication::focusWidget()->parentWidget()->setFocus();
            }
            /*
            if(typeid(*QApplication::focusWidget()) == typeid(QTableWidget)){
                qDebug()<<"QTableWidget"<<endl;
                QApplication::focusWidget()->parentWidget()->setFocus();
            */
        //}
    //}
/*
    if(state == Qt::ApplicationActive){
        //qDebug()<<"application active"<<endl;

        /*
        if(QApplication::focusWidget()){
            if(typeid(*QApplication::focusWidget()) == typeid(QTableWidget)){
                QApplication::focusWidget()->setFocus(Qt::TabFocusReason);
            }
        }*/
    //}
}
void ManagerSystem::on_process_started()
{
    qDebug()<<"set password"<<endl;

    //thread->deleteLater();
/*
    QTimer* tT = new QTimer(this);

    tT->setSingleShot(true);
    connect(tT, SIGNAL(timeout()), this, SLOT(on_threadNube_started()));

    tT->start(5000);*/
}
void ManagerSystem::on_process_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    //if(exitCode == 0){
        qDebug()<<"finished"<<endl;

        qDebug()<<p->errorString()<<endl;
        qDebug()<<p->readAll()<<endl;
    //}
}
void ManagerSystem::focusInEvent(QFocusEvent *fe)
{

}
void ManagerSystem::focusOutEvent(QFocusEvent *fe)
{

}

void ManagerSystem::showEvent(QShowEvent *se)
{
    se->accept();

    afterShow = true;

}

void ManagerSystem::closeEvent(QCloseEvent *ce)
{
    /*
    if(centralWidget()){
        int ret = QMessageBox::warning(this, "ManagerSystem", "¿Esta seguro que desea salir del sistema?", "Aceptar", "Salir");
        switch(ret){
        case 0:{
            QApplication::closeAllWindows();
            ce->accept();
        }break;
        case 1:{
            ce->ignore();
        }break;
        }
    }else{
        QApplication::closeAllWindows();
        ce->accept();
    }*/

}

bool ManagerSystem::eventFilter(QObject *obj, QEvent *e)
{

    if(e->type() == QEvent::Paint){
        if(afterShow) {
            afterShow = false;
        }
        return true;
    }

    if (e->type() == QEvent::KeyPress){
        if (obj == this){
            QKeyEvent *ke = static_cast<QKeyEvent*>(e);

            if (ke->key()== Qt::Key_F1){
                if(ke->isAutoRepeat()) {
                    ke->ignore();
                    return QWidget::eventFilter(obj, e);
                } else {
                    ke->accept();
                }

                return false;
            }
            /*
            if (ke->key()== Qt::Key_Escape){
                this->close();
                return false;
            }*/
        }
    }
    return QWidget::eventFilter(obj, e);
}


void ManagerSystem::on_actionPor_Producto_triggered()
{
    /*
    ComprobanteBuscar* w = new ComprobanteBuscar;
    w->setWindowFlag(Qt::Dialog);
    w->setAttribute(Qt::WA_DeleteOnClose);

    w->showMaximized();
    w->raise();*/
}


