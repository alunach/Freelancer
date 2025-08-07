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
    setWindowIcon(QIcon(":/new/Iconos/backup.png"));
    setWindowTitle("ENVIANDO A LA SUNAT...");
    afterShow = false;

    snackBar = NULL;
    DATABASE_CONFIG(C_DB_FILE_CONFIG_NAME);
    if(!DATABASE_CONNECT)// Se conecto a la base de datos.
    {
        qDebug()<<"db open";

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

}
void ManagerSystem::on_process_started()
{
    qDebug()<<"set password";

}
void ManagerSystem::on_timer_timeout()
{
    lower();

    bool hasComprobante = false;
    {
        QString str_query;
        str_query = "SELECT c.id FROM comprobante c";
        str_query += " JOIN (SELECT id FROM comprobante WHERE operacion_item_nombre = '"+QString(VENTA)+"') AS cv ON c.id = cv.id";
        //str_query += " JOIN (SELECT id FROM comprobante WHERE tipo_item_nombre = '"+QString(FACTURA)+"') AS cb ON c.id = cb.id";
        str_query += QString()+" AND c.estado_sunat = 'Pendiente' AND c.tipo_item_nombre <> '"+TICKET+"'";
        str_query += " ORDER BY c.id LIMIT 1";

        QSqlQuery query;
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){
                id = query.value(0).toString();
            }else{

            }
            if(id.compare("") == 0){
                if(snackBar)
                    ui->statusBar->removeWidget(snackBar);
                snackBar = new SnackBarInfo;
                snackBar->set_data("YA PASARON TODOS LOS DOCUMENTOS", ":/new/Iconos/info.png");
                ui->statusBar->addWidget(snackBar);
                setWindowIcon(QIcon(":/new/Iconos/info.png"));
                setWindowTitle("YA PASARON TODOS LOS DOCUMENTOS");
                qDebug()<<"enviando a la pagina web...";


                /*if(QTime::currentTime().hour()<14
                        || QTime::currentTime().hour()>=21){
                //if(true){
                    QProcess* p = new QProcess(this);

                    p->setProcessChannelMode(QProcess::MergedChannels);
                    //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
                    //connect(p, SIGNAL(started()), SLOT(on_process_started()));
                    //connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
                    //        , this, SLOT(on_process_backup_finished(int, QProcess::ExitStatus)));
                    //
                    if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
                        // LEAL MMELGAR
                        p->setStandardOutputFile("b.sql", QIODevice::WriteOnly);
                    }else{
                        // LEAL MIRAFLORES
                        if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                            p->setStandardOutputFile("bmayta.sql", QIODevice::WriteOnly);
                        }else{
                            // ?

                        }
                    }

                    QString program;
                    if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
                        // LEAL MMELGAR
                        QFile file("b.sql");
                        file.remove();
                        snackBar->set_data("inicio", ":/new/Iconos/info.png");
                        program = "\"C:/Program Files/MySQL/MySQL Server 5.7/bin/mysqldump\" --host=127.0.0.1 --user=root --password=1234 --databases sapinvug_polleria --add-drop-database --routines --ignore-table=sapinvug_polleria.comprobante --ignore-table=sapinvug_polleria.comprobante_has_comprobante --ignore-table=sapinvug_polleria.comprobante_data --ignore-table=sapinvug_polleria.comprobante_has_producto --ignore-table=sapinvug_polleria.comprobante_has_persona > b.sql";
                    }else{
                        // LEAL MIRAFLORES
                        if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                            QFile file("bmayta.sql");
                            file.remove();
                            //snackBar->set_data("inicio", ":/new/Iconos/info.png");
                            program = "\"C:/Program Files/MySQL/MySQL Server 8.0/bin/mysqldump\" --host=127.0.0.1 --user=root --password=1234 --default-character-set=utf8 --databases sapinvug_mayta --add-drop-database --routines --ignore-table=sapinvug_mayta.comprobante --ignore-table=sapinvug_mayta.comprobante_has_comprobante --ignore-table=sapinvug_mayta.comprobante_data --ignore-table=sapinvug_mayta.comprobante_has_producto --ignore-table=sapinvug_mayta.comprobante_has_persona > bmayta.sql";
                            qDebug()<<program;
                            //p->start(program);
                        }else{
                            // ?
                            str_query = "?";
                        }
                    }

                    //p->setProgram(program);
                    //p->start();

                }*/
            }else{
                setWindowIcon(QIcon(":/new/Iconos/backup.png"));
                setWindowTitle("ENVIANDO A LA SUNAT...");

                QEventLoop eventLoop;

                QThread* thread = new QThread();
                //thread->deleteLater();

                QTimer tT;

                tT.setSingleShot(true);
                connect(&tT, SIGNAL(timeout()), &eventLoop, SLOT(quit()));

                connect(thread, SIGNAL(started()), this, SLOT(on_thread_started()));
                connect(thread, SIGNAL(finished()), &eventLoop, SLOT(quit()));
                connect(thread, SIGNAL(finished()), this, SLOT(on_thread_finished()));

                thread->start();

                tT.start(0);

                eventLoop.exec();

                if(tT.isActive()){
                    // download complete
                    tT.stop();
                    //thread->terminate();

                } else {
                    // timeout
                }
                hasComprobante = true;
            }
        }else{

        }
    }
    return;

    bool hasResumen = false;
    if(!hasComprobante){
        QString str_query;
        str_query = "SELECT id, empresa, fecha_emision, fecha_resumen, numero, tipo FROM resumen";
        str_query += " WHERE (tipo = 1 OR tipo = 2)";
        str_query += " AND estado_sunat = 'Pendiente'";
        str_query += " ORDER BY id LIMIT 1";

        QSqlQuery query;
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){
                hasResumen = true;
                setWindowIcon(QIcon(":/new/Iconos/backup.png"));
                setWindowTitle("ENVIANDO A LA SUNAT...");

                QString id_resumen = query.value(0).toString();
                int empresa = query.value(1).toInt();
                SoapSunatCall obj;
                QString str_ruc;

                if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
                    // LEAL MMELGAR
                    obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                    obj.set_str_keyfile((char *)"mykey.pem");
                    obj.set_str_password((char *)"d755mdaByqzHBV2");
                    obj.set_str_cafile((char *)"myca.pem");
                    obj.set_str_certfile((char *)"mycert.pem");
                    obj.set_str_sec_username((char *)"20498590587POLULURA");
                    obj.set_str_sec_password((char *)"Sanchmel2058");
                    str_ruc = "20498590587";
                }else{
                    // LEAL MIRAFLORES
                    if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                        obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                        obj.set_str_keyfile((char *)"mykey.pem");
                        obj.set_str_password((char *)"cucuza10467628009");
                        obj.set_str_cafile((char *)"myca.pem");
                        obj.set_str_certfile((char *)"mycert.pem");
                        obj.set_str_sec_username((char *)"10467628009JORGUIZZ");
                        obj.set_str_sec_password((char *)"rateGENTE1");
                        str_ruc = "10467628009";
                    }else{
                        // LEAL SANCHEZ
                        obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                        obj.set_str_keyfile((char *)"mykey.pem");
                        obj.set_str_password((char *)"d755mdaByqzHBV2");
                        obj.set_str_cafile((char *)"myca.pem");
                        obj.set_str_certfile((char *)"mycert.pem");
                        obj.set_str_sec_username((char *)"20498590587POLULURA");
                        obj.set_str_sec_password((char *)"Sanchmel2058");
                        str_ruc = "20498590587";
                    }
                }

                std::string fileName_xml, fileName_zip;
                QDateTime dt_fechaEmision = query.value(2).toDateTime();
                QString numero = query.value(4).toString();
                QString tipo = query.value(5).toString(); // para saber si es resumen o comunicacion de baja

                std::string str_id_signature = "";
                if(tipo.compare("1") == 0){
                    str_id_signature += "SRA-";
                }
                if(tipo.compare("2") == 0){
                    str_id_signature += "SRC-";
                }
                str_id_signature += dt_fechaEmision.date().toString("yyyyMMdd").toStdString();
                str_id_signature += "-";
                str_id_signature += numero.toStdString();
                obj.set_str_id_signature((char *)str_id_signature.c_str());

                if(tipo.compare("1") == 0){
                    fileName_zip = QString(str_ruc+"-"+"RA"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".ZIP").toStdString();
                    fileName_xml = QString(str_ruc+"-"+"RA"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".XML").toStdString();
                }
                if(tipo.compare("2") == 0){
                    fileName_zip = QString(str_ruc+"-"+"RC"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".ZIP").toStdString();
                    fileName_xml = QString(str_ruc+"-"+"RC"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".XML").toStdString();
                }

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
                    qDebug()<<"error send summary comunicacion de baja or resumen de boletas";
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
                hasResumen = false;
                if(snackBar)
                    ui->statusBar->removeWidget(snackBar);
                snackBar = new SnackBarInfo;
                snackBar->set_data("RESUMEN REQUEST PROCESANDO...", ":/new/Iconos/info.png");
                ui->statusBar->addWidget(snackBar);
                setWindowIcon(QIcon(":/new/Iconos/info.png"));
                setWindowTitle("YA PASARON TODOS LOS DOCUMENTOS");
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
    }

    if(!hasResumen){

        QString str_query;
        str_query = "SELECT id, empresa, fecha_emision, numero, tipo, ticket FROM resumen";
        str_query += " WHERE (tipo = 1 OR tipo = 2)";
        str_query += " AND estado_sunat = 'Enviado'";
        str_query += " ORDER BY id LIMIT 1";

        QSqlQuery query;
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){
                hasResumen=true;
                setWindowIcon(QIcon(":/new/Iconos/backup.png"));
                setWindowTitle("Esperando Respuesta...");

                QString id_resumen = query.value(0).toString();
                int empresa = query.value(1).toInt();
                SoapSunatCall obj;
                QString str_ruc;

                if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
                    // LEAL MMELGAR
                    obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                    obj.set_str_keyfile((char *)"mykey.pem");
                    obj.set_str_password((char *)"d755mdaByqzHBV2");
                    obj.set_str_cafile((char *)"myca.pem");
                    obj.set_str_certfile((char *)"mycert.pem");
                    obj.set_str_sec_username((char *)"20498590587POLULURA");
                    obj.set_str_sec_password((char *)"Sanchmel2058");
                    str_ruc = "20498590587";

                }else{
                    // LEAL MIRAFLORES
                    if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                        obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                        obj.set_str_keyfile((char *)"mykey.pem");
                        obj.set_str_password((char *)"cucuza10467628009");
                        obj.set_str_cafile((char *)"myca.pem");
                        obj.set_str_certfile((char *)"mycert.pem");
                        obj.set_str_sec_username((char *)"10467628009JORGUIZZ");
                        obj.set_str_sec_password((char *)"rateGENTE1");
                        str_ruc = "10467628009";
                    }else{
                        // LEAL MMELGAR
                        obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                        obj.set_str_keyfile((char *)"mykey.pem");
                        obj.set_str_password((char *)"d755mdaByqzHBV2");
                        obj.set_str_cafile((char *)"myca.pem");
                        obj.set_str_certfile((char *)"mycert.pem");
                        obj.set_str_sec_username((char *)"20498590587POLULURA");
                        obj.set_str_sec_password((char *)"Sanchmel2058");
                        str_ruc = "20498590587";
                    }
                }


                std::string fileName_xml, fileName_zip;
                QDateTime dt_fechaEmision = query.value(2).toDateTime();
                QString numero = query.value(3).toString();
                QString tipo = query.value(4).toString(); // para saber si es resumen o comunicacion de baja
                QString ticket = query.value(5).toString();

                std::string str_id_signature = "";
                if(tipo.compare("1") == 0){
                    str_id_signature += "SRA-";
                }
                if(tipo.compare("2") == 0){
                    str_id_signature += "SRC-";
                }
                str_id_signature += dt_fechaEmision.date().toString("yyyyMMdd").toStdString();
                str_id_signature += "-";
                str_id_signature += numero.toStdString();
                obj.set_str_id_signature((char *)str_id_signature.c_str());
                if(tipo.compare("1") == 0){
                    fileName_zip = QString(str_ruc+"-"+"RA"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".ZIP").toStdString();
                    fileName_xml = QString(str_ruc+"-"+"RA"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".XML").toStdString();
                }
                if(tipo.compare("2") == 0){
                    fileName_zip = QString(str_ruc+"-"+"RC"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".ZIP").toStdString();
                    fileName_xml = QString(str_ruc+"-"+"RC"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".XML").toStdString();
                }

                obj.set_str_ticket((char*)ticket.toStdString().c_str());
                obj.set_str_zip_xml_out_filename((char *)"res.zip");

                if(obj.getStatus() < 0){
                    QMessageBox::warning(this, "Advertencia",QString("error antes de enviar\n")+fileName_zip.c_str(),"ok");
                    qDebug()<<"error :(";
                    qDebug()<<"eNVIANDO";
                    QFile file("error_"+str_ruc+"-"+"RC"+"-"+dt_fechaEmision.date().toString("yyyyMMdd")+"-"+numero+".txt");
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
                            str_query = "DELETE FROM resumen";
                            str_query += " WHERE id = '"+id_resumen+"'";
                            qDebug()<<str_query;
                            if(query.exec(str_query)){
                                qDebug()<<"OK :)";
                            }
                        }
                    }
                }else{
                    qDebug()<<"OK :)";
                    //QMessageBox::warning(this, "Advertencia",QString("que pasa")+fileName_zip.c_str(),"ok");
                    QFile file_error_dentro("error_dentro.txt");
                    if(! file_error_dentro.open(QIODevice::WriteOnly | QIODevice::Text)){
                        return;
                    }
                    QTextStream out(&file_error_dentro);
                    if(obj.get_str_statusCode())
                        out << "statusCode: " << obj.get_str_statusCode()->c_str();
                    file_error_dentro.close();
                    if(obj.get_str_statusCode() && obj.get_str_statusCode()->compare("0098") == 0){
                        return;
                    }
                    if(obj.get_str_statusCode() && obj.get_str_statusCode()->compare("0099") == 0){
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
                    while (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
                        return;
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
                        QString str_query;
                        str_query = "DELETE FROM resumen";
                        str_query += " WHERE id = '"+id_resumen+"'";
                        qDebug()<<str_query;
                        if(query.exec(str_query)){
                            qDebug()<<"OK :)";
                        }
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
                                QString str_query;
                                str_query = "DELETE FROM resumen";
                                str_query += " WHERE id = '"+id_resumen+"'";
                                qDebug()<<str_query;
                                if(query.exec(str_query)){
                                    qDebug()<<"OK :)";
                                }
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
                        str_query += " SET c.estado_sunat = 'Enviado'";
                        //str_query += ", c.estado_item_nombre = 'Activo'";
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
                        str_query += " SET c.estado_sunat= 'Enviado'";
                        //str_query += ", c.estado_item_nombre = 'Activo'";
                        str_query += " WHERE r.id = '"+id_resumen+"'";
                        qDebug()<<str_query;
                        if(query.exec(str_query)){
                            qDebug()<<"OK :)";
                        }
                    }

                }
            }else{
                hasResumen = false;
                if(snackBar)
                    ui->statusBar->removeWidget(snackBar);
                snackBar = new SnackBarInfo;
                snackBar->set_data("RESUMEN RESPONSE PROCESANDO...", ":/new/Iconos/info.png");
                ui->statusBar->addWidget(snackBar);
                setWindowIcon(QIcon(":/new/Iconos/info.png"));
                setWindowTitle("YA PASARON TODOS LOS DOCUMENTOS");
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
    }

    /*if(!hasResumen){
        QDateTime dt_current = QDateTime::currentDateTime();
        QDateTime dt_fecha_emision_resumen = QDateTime::currentDateTime();
        QString str_query = "SELECT c.fecha_emision FROM comprobante c WHERE c.estado_sunat='Anulado'";
        str_query += " AND c.operacion_item_nombre='Venta'";
        str_query += " AND c.tipo_item_nombre='Boleta'";
        str_query += " AND YEAR(c.fecha_emision)='"+QString().setNum(dt_fecha_emision_resumen.date().year())+"'";
        str_query += " AND MONTH(c.fecha_emision)='"+QString().setNum(dt_fecha_emision_resumen.date().addMonths(-1).month())+"'";
        str_query += " ORDER BY id ASC LIMIT 1";
        qDebug()<<str_query;
        QSqlQuery query;
        if(query.exec(str_query)){
            query.next();
            qDebug()<<"fecha_emision = "+dt_fecha_emision_resumen.date().toString("yyyy-MM-dd");
            //dt_fecha_emision_resumen = QDateTime::fromString(query.value(0).toString(), "yyyy-MM-dd hh:mm:ss");
            dt_fecha_emision_resumen = query.value(0).toDateTime();
            qDebug()<<"fecha_emision = "+dt_fecha_emision_resumen.date().toString("yyyy-MM-dd");
            qDebug()<<"current_date = "+dt_current.date().toString("yyyy-MM-dd");
        }
        if(dt_current.date().year() == dt_fecha_emision_resumen.date().year()
                && dt_current.date().addMonths(-1).month() == dt_fecha_emision_resumen.date().month()){
            qDebug()<<dt_current.date();
            qDebug()<<dt_fecha_emision_resumen.date();
        }else{
            return;
        }
        QString numero = "1";
        str_query = "SELECT IFNULL(MAX(numero), 0)+1 FROM resumen";
        str_query += " WHERE tipo = '2'";

        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(!query.next()){
                return;
            }
            numero = QString().setNum(query.value(0).toInt());
            qDebug()<<numero;
        }
        str_query = "SELECT SUM(ch_prod.precio), c.serie, c.numero, ch_per.persona_cod, SUM(ch_prod.icbper), c.id FROM comprobante c";
        str_query += " JOIN comprobante_has_persona ch_per ON ch_per.comprobante_id = c.id";
        str_query += " JOIN comprobante_has_producto ch_prod ON ch_prod.comprobante_id = c.id";
        str_query += " WHERE c.estado_sunat='Anulado'";
        str_query += " AND c.operacion_item_nombre='Venta'";
        str_query += " AND c.tipo_item_nombre='Boleta'";
        str_query += " AND DATE(c.fecha_emision)='"+dt_fecha_emision_resumen.date().toString("yyyy-MM-dd")+"'";
        str_query += " GROUP BY c.id";
        qDebug()<<str_query;

        QVector<QString> v_comprobantes_ids;
        if(query.exec(str_query)){
            QString note = "CONSOLIDADO DE BOLETAS DE VENTA";
            qDebug()<<" num_records = "+QString().setNum(query.size());
            QDateTime fecha_resumen = dt_fecha_emision_resumen; QDateTime fecha_emision = QDateTime::currentDateTime();
            QVector<QString> v_tipo_codigo;
            QVector<double> v_total;
            QVector<QString> v_serie;
            QVector<QString> v_numero;
            QVector<QString> v_codigo;
            QVector<QString> v_conditionCode;
            QVector<QString> v_exoneradas;
            QVector<QString> v_inafectas;
            QVector<QString> v_cargos;
            QVector<double> v_icbper;
            while(query.next()) {
                v_tipo_codigo.push_back("03");
                v_total.push_back(query.value(0).toDouble());
                v_serie.push_back(query.value(1).toString());
                v_numero.push_back(query.value(2).toString());
                if(query.value(3).toString().compare("00000002") == 0)
                    v_codigo.push_back("-");
                else
                    v_codigo.push_back(query.value(3).toString());
                v_conditionCode.push_back("1");
                v_exoneradas.push_back("0.0");
                v_inafectas.push_back("0.0");
                v_cargos.push_back("0.0");
                v_icbper.push_back(query.value(4).toDouble());
                v_comprobantes_ids.push_back(query.value(5).toString());
            }

            SYSTEM->resumen_boleta("", note, numero, fecha_resumen, fecha_emision
                                   , v_tipo_codigo, v_total
                                   , v_serie, v_numero, v_codigo, v_conditionCode
                                   , v_exoneradas, v_inafectas, v_cargos, v_icbper);
        }

        str_query = "UPDATE comprobante SET";
        str_query += " estado_sunat='Enviado'";
        str_query += " WHERE estado_sunat='Anulado'";
        str_query += " AND operacion_item_nombre='Venta'";
        str_query += " AND tipo_item_nombre='Boleta'";
        str_query += " AND DATE(fecha_emision)='"+dt_fecha_emision_resumen.date().toString("yyyy-MM-dd")+"'";

        qDebug()<<str_query;
        if(query.exec(str_query)){
            qDebug()<<" estado_sunat='Enviado'";
        }

        QDateTime fecha_emision = QDateTime::currentDateTime();
        QDateTime fecha_resumen = dt_fecha_emision_resumen;
        //QString str_fecha_resumen = QDateTime::fromString(table->item(item->row(), 7)->text(), "dd-MM-yyyy hh:mm:ss").toString("yyyy-MM-dd");
        QString str_fecha_emision = QDateTime::currentDateTime().toString("yyyyMMdd");

        SoapSunatCall obj;
        QString str_ruc;

        if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
            // LEAL MMELGAR
            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
            obj.set_str_keyfile((char *)"mykey.pem");
            obj.set_str_password((char *)"leal20587cert");
            obj.set_str_cafile((char *)"myca.pem");
            obj.set_str_certfile((char *)"mycert.pem");
            obj.set_str_sec_username((char *)"20498590587POLALARA");
            obj.set_str_sec_password((char *)"Leal20587ce");
            str_ruc = "20498590587";

        }else{
            // LEAL MIRAFLORES
            if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                obj.set_str_keyfile((char *)"mykey.pem");
                obj.set_str_password((char *)"cucuza10467628009");
                obj.set_str_cafile((char *)"myca.pem");
                obj.set_str_certfile((char *)"mycert.pem");
                obj.set_str_sec_username((char *)"10467628009JORGUIZZ");
                obj.set_str_sec_password((char *)"rateGENTE1");
                str_ruc = "10467628009";
            }else{

            }
        }

        std::string fileName_zip = "";
        std::string fileName_xml = "";
        std::string str_id_signature = "";
        str_id_signature += "SRC-";
        str_id_signature += str_fecha_emision.toStdString();
        str_id_signature += "-";
        str_id_signature += numero.toStdString();
        obj.set_str_id_signature((char *)str_id_signature.c_str());
        qDebug()<<str_id_signature.c_str();
        fileName_zip = QString(str_ruc+"-"+"RC"+"-"+str_fecha_emision+"-"+numero+".ZIP").toStdString();
        fileName_xml = QString(str_ruc+"-"+"RC"+"-"+str_fecha_emision+"-"+numero+".XML").toStdString();

        obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
        obj.set_str_zip_xml_out_filename((char *)"res.zip");
        obj.set_str_xml_file((char *)fileName_xml.c_str());

        if(obj.xmlDSig() < 0){
            QMessageBox::information(this, "Informacion", "No se puede firmar el/los documento","Aceptar");
            return;
        }else{
            qDebug() << "Se firmo el doc";
        }


        QString id_resumen = "";
        str_query = "INSERT INTO resumen(empresa, fecha_emision, fecha_resumen, numero, tipo, estado_sunat) VALUES(";
        str_query += "'"+QString().setNum(Sistema::sistema)+"', ";
        str_query += "'"+fecha_emision.toString("yyyy-MM-dd")+"', ";
        str_query += "'"+fecha_resumen.toString("yyyy-MM-dd")+"', ";
        str_query += "'"+numero+"', ";
        str_query += "'2', ";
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

        for(int i=0; i<v_comprobantes_ids.size(); ++i){
            str_query += "INSERT INTO resumen_has_comprobante(resumen_id, comprobante_id)";
            str_query += "VALUES(";
            str_query += "'"+id_resumen+"', ";
            str_query += "'" + v_comprobantes_ids[i] + "'";
            str_query += ")";
            str_query += "&&END_QUERY&&";

        }
        SYSTEM->multiple_query(str_query);
        qDebug()<<str_query;
        if(query.exec(str_query)){

        }else{
            return;
        }
    }*/

}
void ManagerSystem::on_process_backup_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    snackBar->set_data("2?", ":/new/Iconos/info.png");
    qDebug()<<exitCode;
    if(exitCode == 2){
        qDebug()<<"finished backup";

        QProcess* p = new QProcess(this);
        //pNube = p;
        //p->setProcessChannelMode(QProcess::MergedChannels);
        //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
        //connect(p, SIGNAL(started()), SLOT(on_process_started()));
        connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
                , this, SLOT(on_process_backup2_finished(int, QProcess::ExitStatus)));
        //p->setProgram("");
        //p->setStandardOutputFile("b.sql", QIODevice::ReadWrite);

        snackBar->set_data("2", ":/new/Iconos/info.png");
        // MNO MELGAR
        //p->start("cmd /c \"C:/Program Files/MySQL/MySQL Server 5.7/bin/mysqldump\" --host=127.0.0.1 --user=root --password=1234 --databases sapinvug_polleria --no-create-db --no-set-names --no-tablespaces --lock-all-tables --tables comprobante --where=\"(tipo_item_nombre='Factura')OR(tipo_item_nombre='Boleta')\" >> b.sql");
        // MIRAFLORES
        p->start("cmd /c \"C:/Program Files/MySQL/MySQL Server 8.0/bin/mysqldump\" --host=127.0.0.1 --user=root --password=1234 --default-character-set=utf8 --databases sapinvug_mayta --no-create-db --no-set-names --no-tablespaces --lock-all-tables --tables comprobante --where=\"(tipo_item_nombre='Factura')OR(tipo_item_nombre='Boleta')\" >> bmayta.sql");

        delete sender();
        //qDebug()<<p->errorString();
        //qDebug()<<p->readAll();
    }else{
        qDebug()<<"errorString: "<<p->errorString();
        qDebug()<<"readAll: "<<p->readAll();
    }
}
void ManagerSystem::on_process_backup2_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    qDebug()<<"?"<<exitCode;
    if(exitCode == 0){
        qDebug()<<"finished backup2";

        QProcess* p = new QProcess(this);
        //pNube = p;
        //p->setProcessChannelMode(QProcess::MergedChannels);
        //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
        //connect(p, SIGNAL(started()), SLOT(on_process_started()));
        connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
                , this, SLOT(on_process_backup3_finished(int, QProcess::ExitStatus)));
        //p->setProgram("");
        //p->setStandardOutputFile("b.sql", QIODevice::Append);
        snackBar->set_data("3", ":/new/Iconos/info.png");

        // MNO MELGAR
        //p->start("cmd /c \"C:/Program Files/MySQL/MySQL Server 5.7/bin/mysqldump\" --host=127.0.0.1 --user=root --password=1234 --databases sapinvug_polleria --no-create-db --no-set-names --no-tablespaces --lock-all-tables --tables comprobante_data comprobante_has_producto comprobante_has_persona >> b.sql");
        // MIRAFLORES
        p->start("cmd /c \"C:/Program Files/MySQL/MySQL Server 8.0/bin/mysqldump\" --host=127.0.0.1 --user=root --password=1234 --default-character-set=utf8 --databases sapinvug_mayta --no-create-db --no-set-names --no-tablespaces --lock-all-tables --tables comprobante_data comprobante_has_producto comprobante_has_persona >> bmayta.sql");

        // --where=\"(comprobante_id IN (SELECT id FROM comprobante WHERE tipo_item_nombre='Factura'))
        delete sender();
        //qDebug()<<p->errorString();
        //qDebug()<<p->readAll();
    }else{
        qDebug()<<p->errorString();
        qDebug()<<p->readAll();
    }
}
void ManagerSystem::on_process_backup3_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    qDebug()<<"?"<<exitCode;
    if(exitCode == 0){
        qDebug()<<"finished backup3";

        QProcess* p = new QProcess(this);
        //pNube = p;
        //p->setProcessChannelMode(QProcess::MergedChannels);
        //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
        //connect(p, SIGNAL(started()), SLOT(on_process_started()));
        connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
                , this, SLOT(on_process_backup4_finished(int, QProcess::ExitStatus)));

        snackBar->set_data("4", ":/new/Iconos/info.png");

        // MNO MELGAR
        //p->start("perl -p -i.bak -e \"s/DEFINER=`root`@`localhost`|mysqldump: \\[Warning\\] Using a password on the command line interface can be insecure.|mysqldump: Got error: 1049: Unknown database '>' when selecting the database//g\" b.sql");
        // MIRAFLORES
        p->start("perl -p -i.bak -e \"s/DEFINER=`root`@`localhost`|mysqldump: \\[Warning\\] Using a password on the command line interface can be insecure.|mysqldump: Got error: 1049: Unknown database '>' when selecting the database//g\" bmayta.sql");

        delete sender();
        //qDebug()<<p->errorString();
        //qDebug()<<p->readAll();
    }else{
        qDebug()<<p->errorString();
        qDebug()<<p->readAll();
    }
}
void ManagerSystem::on_process_backup4_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    qDebug()<<"?"<<exitCode;
    if(exitCode == 0){
        qDebug()<<"finished backup4";

        QProcess* p = new QProcess(this);
        //pNube = p;
        //p->setProcessChannelMode(QProcess::MergedChannels);
        //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
        //connect(p, SIGNAL(started()), SLOT(on_process_started()));
        connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
                , this, SLOT(on_process_backup5_finished(int, QProcess::ExitStatus)));

        snackBar->set_data("5", ":/new/Iconos/info.png");

        // MNO MELGAR
        p->start("perl -p -i.bak -e \"s/DEFINER=`root`@`localhost`|mysqldump: \\[Warning\\] Using a password on the command line interface can be insecure.|mysqldump: Got error: 1049: Unknown database '>' when selecting the database//g\" b.sql");
        // MIRAFLORES
        //p->start("perl -p -i.bak -e \"s/utf8mb4_0900_ai_ci/utf8mb4_general_ci/g\" bmayta.sql");

        delete sender();
        //qDebug()<<p->errorString();
        //qDebug()<<p->readAll();
    }else{
        qDebug()<<p->errorString();
        qDebug()<<p->readAll();
    }
}
void ManagerSystem::on_process_backup5_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    qDebug()<<"backup 5: ?"<<exitCode;
    if(exitCode == 0){
        qDebug()<<"finished backup5";

        QProcess* p = new QProcess(this);
        //pNube = p;
        p->setProcessChannelMode(QProcess::MergedChannels);
        //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
        connect(p, SIGNAL(started()), SLOT(on_process_started()));
        connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
                , this, SLOT(on_process_ftp_finished(int, QProcess::ExitStatus)));

        // MNO MELGAR
        p->setStandardInputFile("b.sql");
        // MIRAFLORES
        //p->setStandardInputFile("bmayta.sql");

        snackBar->set_data("6", ":/new/Iconos/info.png");

        // MNO MELGAR
        p->start("plink -ssh -P 21098 server65.web-hosting.com -l sapinvug -pw J42qg-WWgDnNK \"cat > elpolloleal.com/databases/b.sql\"");
        // MIRAFLORES
        //p->start("plink -no-antispoof -ssh -P 21098 server65.web-hosting.com -l sapinvug -pw J42qg-WWgDnNK \"cat > elpolloleal.com/databases/bmayta.sql\"");

        delete sender();
        //qDebug()<<p->errorString();
        //qDebug()<<p->readAll();
    }else{
        qDebug()<<p->errorString();
        qDebug()<<p->readAll();
    }
}
void ManagerSystem::on_process_ftp_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    qDebug()<<"hola ftp";
    qDebug()<<"?"<<exitCode;
    if(exitCode == 0){
        qDebug()<<"finished ftp";

        QProcess* p = new QProcess(this);
        //pNube = p;
        //p->setProcessChannelMode(QProcess::MergedChannels);
        //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
        //connect(p, SIGNAL(started()), SLOT(on_process_started()));
        connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
                , this, SLOT(on_process_restore_finished(int, QProcess::ExitStatus)));

        snackBar->set_data("7", ":/new/Iconos/info.png");
        // MNO MELGAR
        //p->start("plink -ssh -P 21098 server65.web-hosting.com -l sapinvug -pw J42qg-WWgDnNK"
        //         " \"/usr/bin/mysql -h 127.0.0.1 -P 3306 -u sapinvug_remaxsur sapinvug_polleria -pleal123 < 'elpolloleal.com/databases/b.sql'\"");
        // MIRAFLORES
        p->start("plink -no-antispoof -ssh -P 21098 server65.web-hosting.com -l sapinvug -pw J42qg-WWgDnNK"
                 " \"/usr/bin/mysql -h 127.0.0.1 -P 3306 -u sapinvug_remaxsur sapinvug_mayta -pleal123 < 'elpolloleal.com/databases/bmayta.sql'\"");

        delete sender();
        //qDebug()<<p->errorString();
        //qDebug()<<p->readAll();
    }else{
        qDebug()<<"error";
        qDebug()<<p->errorString();
        qDebug()<<p->readAll();
    }
}
void ManagerSystem::on_process_restore_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    qDebug()<<"?"<<exitCode;
    if(exitCode == 0){
        qDebug()<<"finished restore";
        snackBar->set_data("Sincronizado", ":/new/Iconos/info.png");
        //QMessageBox::information(this, "Informacion", "Se sincronizo con la página web", "Aceptar");
        delete sender();
        //qDebug()<<p->errorString();
        //qDebug()<<p->readAll();
    }else{
        qDebug()<<p->errorString();
        qDebug()<<p->readAll();
    }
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
    str_query += " WHERE c.id = "+id;

    QSqlQuery query;
    //QMessageBox::information(this, "Informacion", str_query, "Aceptar");
    qDebug()<<str_query;
    if(query.exec(str_query)){
        //QMessageBox::information(this, "Informacion", "si", "Aceptar");
        if(query.next()){

            qDebug()<<"haber 1";
            SoapSunatCall obj;
            QString str_ruc;
            if(SYSTEM->sistema == SYSTEM->LEAL_MMELGAR){
                // LEAL MMELGAR
                obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                obj.set_str_keyfile((char *)"mykey.pem");
                obj.set_str_password((char *)"d755mdaByqzHBV2");
                obj.set_str_cafile((char *)"myca.pem");
                obj.set_str_certfile((char *)"mycert.pem");
                obj.set_str_sec_username((char *)"20498590587POLULURA");
                obj.set_str_sec_password((char *)"Sanchmel2058");
                str_ruc = "20498590587";

            }else{
                // LEAL MIRAFLORES
                if(SYSTEM->sistema == SYSTEM->LEAL_MIRAFLORES){
                    obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                    obj.set_str_keyfile((char *)"mykey.pem");
                    obj.set_str_password((char *)"AsGdfF50AZWYVpOl1");
                    obj.set_str_cafile((char *)"myca.pem");
                    obj.set_str_certfile((char *)"mycert.pem");
                    obj.set_str_sec_username((char *)"10467628009YORCHBAR");
                    obj.set_str_sec_password((char *)"Miraflor8590");
                    str_ruc = "10467628009";
                }else{
                    // LEAL SANCHEZ
                    obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
                    obj.set_str_keyfile((char *)"mykey.pem");
                    obj.set_str_password((char *)"d755mdaByqzHBV2");
                    obj.set_str_cafile((char *)"myca.pem");
                    obj.set_str_certfile((char *)"mycert.pem");
                    obj.set_str_sec_username((char *)"20498590587POLULURA");
                    obj.set_str_sec_password((char *)"Sanchmel2058");
                    str_ruc = "20498590587";
                }
            }
            std::string fileName_xml, fileName_zip;
            QString serie = query.value(0).toString();
            QString numero = query.value(1).toString();
            QString documento = query.value(2).toString();
            QDateTime fecha_emision = query.value(4).toDateTime();
            QString id = query.value(5).toString();

            if(documento.compare(BOLETA) == 0 || documento.compare(BOLETA_CONTINGENCIA) == 0){
                fileName_xml = QString(str_ruc+"-"+"03"+"-"+serie+"-"+numero+".XML").toStdString();
                fileName_zip = QString(str_ruc+"-"+"03"+"-"+serie+"-"+numero+".ZIP").toStdString();
            }
            if(documento.compare(FACTURA) == 0 || documento.compare(FACTURA_CONTINGENCIA) == 0){
                fileName_xml = QString(str_ruc+"-"+"01"+"-"+serie+"-"+numero+".XML").toStdString();
                fileName_zip = QString(str_ruc+"-"+"01"+"-"+serie+"-"+numero+".ZIP").toStdString();
            }
            if(documento.compare(NCREDITO) == 0){
                fileName_xml = QString(str_ruc+"-"+"07"+"-"+serie+"-"+numero+".XML").toStdString();
                fileName_zip = QString(str_ruc+"-"+"07"+"-"+serie+"-"+numero+".ZIP").toStdString();
            }

            obj.set_str_zip_xml_filename((char *)fileName_zip.c_str());
            obj.set_str_zip_xml_out_filename((char *)"res.zip");
            obj.set_str_xml_file((char *)fileName_xml.c_str());
            if(documento.compare(BOLETA) == 0){
                obj.set_str_id_signature((char *)"SignatureKG");
            }
            if(documento.compare(BOLETA_CONTINGENCIA) == 0){
                obj.set_str_id_signature((char *)"SignatureKG");
            }
            if(documento.compare(FACTURA) == 0){
                obj.set_str_id_signature((char *)"SignatureSP");
            }
            if(documento.compare(FACTURA_CONTINGENCIA) == 0){
                obj.set_str_id_signature((char *)"SignatureSP");
            }
            if(documento.compare(NCREDITO) == 0){
                obj.set_str_id_signature((char *)"SignatureST");
            }
            QFile file_remove;
            file_remove.setFileName(fileName_xml.c_str());
            file_remove.remove();
            file_remove.setFileName(fileName_zip.c_str());
            file_remove.remove();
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

                qDebug()<<command;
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
            //qDebug()<<str_query;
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

                        if(error.indexOf("1032") != -1
                                //|| error.indexOf("1034") != -1
                                || error.indexOf("1033") != -1
                                || error.indexOf("3235") != -1){
                            QSqlQuery query;
                            QString str_query = "UPDATE comprobante SET estado_sunat='Activo'";
                            str_query += " WHERE id = '"+id+"'";
                            if(query.exec(str_query)){
                                //QMessageBox::warning(this, "Advertencia", "Response Code: "+str_responseCode
                                //                     + "\nDescripción: "+str_description, "Aceptar");
                            }
                            /*QTimer* tT = new QTimer(this);
                            tT->setSingleShot(true);
                            //tT->start(5000);
                            tT->start(0);

                            connect(tT, SIGNAL(timeout()), this, SLOT(on_timer_timeout_closing()));*/
                        }else{
                            /*QSqlQuery query;
                            QString str_query = "UPDATE comprobante SET estado_sunat='Anulado'";
                            str_query += " WHERE id = '"+id+"'";
                            if(query.exec(str_query)){

                            }*/
                        }
                        if(error.indexOf("2335") != -1){
                            /*QSqlQuery query;
                            QString str_query = "UPDATE comprobante SET estado_sunat='Anulado'";
                            str_query += " WHERE id = '"+id+"'";
                            if(query.exec(str_query)){

                            }*/
                            /*
                            str_query = "UPDATE comprobante_data SET xmlContent='', xmlResponse=''";
                            str_query += " WHERE comprobante_id = '"+id+"'";
                            if(query.exec(str_query)){

                            }*/
                        }
                        if(error.indexOf("2022") != -1){
                            /*QSqlQuery query;
                            QString str_query = "UPDATE comprobante SET estado_sunat='Anulado'";
                            str_query += " WHERE id = '"+id+"'";
                            if(query.exec(str_query)){

                            }*/
                        }
                        if(error.indexOf("1079") != -1){
                            /*QSqlQuery query;
                            QString str_query = "UPDATE comprobante SET estado_sunat='Anulado'";
                            str_query += " WHERE id = '"+id+"'";
                            if(query.exec(str_query)){

                            }*/
                        }                        
                        /*
                        if(error.indexOf("0306") != -1){

                        }*/
                        file.close();
                    }
                    QSqlQuery query;
                    QString str_query = "UPDATE comprobante SET estado_sunat='Activo'";
                    str_query += " WHERE id = '"+id+"'";
                    if(query.exec(str_query)){
                        //QMessageBox::warning(this, "Advertencia", "Response Code: "+str_responseCode
                        //                     + "\nDescripción: "+str_description, "Aceptar");
                    }
                    file.setFileName(fileName_xml.c_str());
                    //file.remove();
                    file.setFileName(fileName_zip.c_str());
                    //file.remove();

                }else{

                    //cout << "ha sido enviado a la sunat" ;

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

                        //qDebug()<<command;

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

                        //qDebug()<<command;
                        QProcess process;
                        process.start(command);
                        //QProcess::execute(command);
                        process.waitForFinished();
                    }
                    QDomDocument dom;
                    QFile file(QString("R-")+QString(fileName_xml.c_str()));
                    while (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
                        //return;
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
                        }
                        file.close();
                    }

                    int responseCode = str_responseCode.toInt();
                    if(responseCode >= 100 && responseCode <= 1999){
                        if(responseCode == 1033){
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


                            }
                        }else{
                            if(snackBar)
                                ui->statusBar->removeWidget(snackBar);
                            snackBar = new SnackBarInfo;
                            snackBar->set_data("Response Code: "+str_responseCode
                                               + "\nDescripción: "+str_description, ":/new/Iconos/exclamation.png");
                            ui->statusBar->addWidget(snackBar);
                            setWindowIcon(QIcon(":/new/Iconos/exclamation.png"));
                            setWindowTitle("Response Code: "+str_responseCode
                                           + "\nDescripción: "+str_description);
                        }

                        /*
                        QMessageBox::warning(this, "Advertencia", "Response Code: "+str_responseCode
                                             + "\nDescripción: "+str_description, "Aceptar");*/

                    }
                    if(responseCode >= 2000 && responseCode <= 3999){
                        /*QSqlQuery query;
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

                        }*/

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


                        }

                    }


                    file.setFileName(fileName_xml.c_str());
                    //file.remove();
                    file.setFileName(fileName_zip.c_str());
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
