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

void ManagerSystem::execReportes()
{

}

void ManagerSystem::set_toolBar(QWidget* w)
{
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

        }
    }
    return QWidget::eventFilter(obj, e);
}


void ManagerSystem::on_actionPor_Producto_triggered()
{

}

void ManagerSystem::on_timer_timeout()
{
    bool hasComprobante = false;
    {
        QString str_query;
        str_query += "SELECT id, empresa FROM comprobante";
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
        str_query += "SELECT id, empresa, fecha_emision, fecha_resumen, numero, tipo FROM resumen";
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

                QString str_ruc = "";
                QString id_resumen = query.value(0).toString();
                int empresa = query.value(1).toInt();
                SYSTEM->sistema = empresa;
                if(SYSTEM->sistema == Sistema::GOMEZ) str_ruc = "20455163006";
                if(SYSTEM->sistema == Sistema::NECAG) str_ruc = "20604048312";
                SoapSunatCall obj;

                qDebug()<<str_ruc;
                int company = Sistema::sistema;
                switch(company){
                case Sistema::NECAG:
                    obj.set_str_certificatekeyfile((char *)"necag/mycertificate.pem");
                    obj.set_str_keyfile((char *)"necag/mykey.pem");

                    obj.set_str_password((char *)"jNQ2NBLcf21F9UE");

                    obj.set_str_cafile((char *)"necag/myca.pem");
                    obj.set_str_certfile((char *)"necag/mycert.pem");
                    // el pollo leal
                    obj.set_str_sec_username((char *)"20604048312ATERECIP");
                    obj.set_str_sec_password((char *)"Sandra2021");
                    break;
                case Sistema::GOMEZ:
                    obj.set_str_certificatekeyfile((char *)"gomez/mycertificate.pem");
                    obj.set_str_keyfile((char *)"gomez/mykey.pem");

                    obj.set_str_password((char *)"p4z47WLU3cQvPQA");

                    obj.set_str_cafile((char *)"gomez/myca.pem");
                    obj.set_str_certfile((char *)"gomez/mycert.pem");
                    // el pollo leal
                    obj.set_str_sec_username((char *)"20455163006PREELTAG");
                    obj.set_str_sec_password((char *)"Cohickin9");
                    break;
                }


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
        str_query += "SELECT id, empresa, fecha_emision, numero, tipo, ticket FROM resumen";
        str_query += " WHERE tipo = 1";
        str_query += " AND estado_sunat = 'Enviado'";
        str_query += " ORDER BY id LIMIT 1";

        QSqlQuery query;
        qDebug()<<str_query;
        if(query.exec(str_query)){
            if(query.next()){

                setWindowIcon(QIcon(":/new/Iconos/backup.png"));
                setWindowTitle("Esperando Respuesta...");

                QString str_ruc = "";
                QString id_resumen = query.value(0).toString();
                int empresa = query.value(1).toInt();
                SYSTEM->sistema = empresa;
                if(SYSTEM->sistema == Sistema::GOMEZ) str_ruc = "20455163006";
                if(SYSTEM->sistema == Sistema::NECAG) str_ruc = "20604048312";
                SoapSunatCall obj;

                qDebug()<<str_ruc;
                int company = Sistema::sistema;
                switch(company){
                case Sistema::NECAG:
                    obj.set_str_certificatekeyfile((char *)"necag/mycertificate.pem");
                    obj.set_str_keyfile((char *)"necag/mykey.pem");

                    obj.set_str_password((char *)"jNQ2NBLcf21F9UE");

                    obj.set_str_cafile((char *)"necag/myca.pem");
                    obj.set_str_certfile((char *)"necag/mycert.pem");
                    // el pollo leal
                    obj.set_str_sec_username((char *)"20604048312ATERECIP");
                    obj.set_str_sec_password((char *)"Sandra2021");
                    break;
                case Sistema::GOMEZ:
                    obj.set_str_certificatekeyfile((char *)"gomez/mycertificate.pem");
                    obj.set_str_keyfile((char *)"gomez/mykey.pem");

                    obj.set_str_password((char *)"p4z47WLU3cQvPQA");

                    obj.set_str_cafile((char *)"gomez/myca.pem");
                    obj.set_str_certfile((char *)"gomez/mycert.pem");
                    // el pollo leal
                    obj.set_str_sec_username((char *)"20455163006PREELTAG");
                    obj.set_str_sec_password((char *)"Cohickin9");
                    break;
                }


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
                        QString str_query;
                        str_query = "DELETE FROM resumen";
                        str_query += " WHERE id = '"+id_resumen+"'";
                        qDebug()<<str_query;
                        if(query.exec(str_query)){
                            qDebug()<<"OK :)";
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
                        str_query += " AND c.estado_item_nombre = 'Anulado'";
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
                        str_query += " AND c.estado_item_nombre = 'Anulado'";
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

void ManagerSystem::on_threadNube_started()
{
    //QProcess* p = pNube;
}
void ManagerSystem::on_threadNube_finished()
{
    //QProcess* p = pNube;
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
    str_query += "SELECT c.serie, c.numero, c.tipo_item_nombre, c_d.xmlContent, c.fecha_emision, c.id, c.empresa FROM comprobante c";
    str_query += " JOIN comprobante_data c_d ON c_d.comprobante_id = c.id";
    str_query += " WHERE c.operacion_item_nombre = '"+QString(VENTA)+"'";
    str_query += " AND (c.tipo_item_nombre = '"+QString(BOLETA)+"'";
    str_query += " OR c.tipo_item_nombre = '"+QString(NCREDITO)+"'";
    str_query += " OR c.tipo_item_nombre = '"+QString(FACTURA)+"')";
    str_query += " AND c.estado_sunat = 'Pendiente'";
    str_query += " ORDER BY c.id LIMIT 1";

    QSqlQuery query;
    qDebug()<<str_query;
    if(query.exec(str_query)){
        if(query.next()){
            QString str_ruc = "";
            int empresa = query.value(6).toInt();
            SYSTEM->sistema = empresa;
            if(SYSTEM->sistema == Sistema::GOMEZ) str_ruc = "20455163006";
            if(SYSTEM->sistema == Sistema::NECAG) str_ruc = "20604048312";
            SoapSunatCall obj;

            qDebug()<<str_ruc;
            int company = Sistema::sistema;
            switch(company){
            case Sistema::NECAG:
                obj.set_str_certificatekeyfile((char *)"necag/mycertificate.pem");
                obj.set_str_keyfile((char *)"necag/mykey.pem");

                obj.set_str_password((char *)"jNQ2NBLcf21F9UE");

                obj.set_str_cafile((char *)"necag/myca.pem");
                obj.set_str_certfile((char *)"necag/mycert.pem");
                // el pollo leal
                obj.set_str_sec_username((char *)"20604048312ATERECIP");
                obj.set_str_sec_password((char *)"Sandra2021");
                break;
            case Sistema::GOMEZ:
                obj.set_str_certificatekeyfile((char *)"gomez/mycertificate.pem");
                obj.set_str_keyfile((char *)"gomez/mykey.pem");

                obj.set_str_password((char *)"p4z47WLU3cQvPQA");

                obj.set_str_cafile((char *)"gomez/myca.pem");
                obj.set_str_certfile((char *)"gomez/mycert.pem");
                // el pollo leal
                obj.set_str_sec_username((char *)"20455163006PREELTAG");
                obj.set_str_sec_password((char *)"Cohickin9");
                break;
            }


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

                if(xmlWriter.device()->write(query.value(3).toString().toStdString().c_str()) == -1) return;
                xmlWriter.device()->close();
                file.close();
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
                process.start(command, QStringList());
                if(!process.waitForStarted()) return;
                if(!process.waitForFinished()) return;

                QFile file(QString(fileName_zip.c_str()));
                while (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
                    return;
                }
            }
            QFile file(QString(fileName_xml.c_str()));
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){

            }

            QXmlStreamReader xml_reader(&file);

            QString str_content = xml_reader.device()->readAll().toStdString().c_str();

            QSqlQuery query;
            QString str_query = "UPDATE comprobante_data SET xmlContent='"+str_content+"'";
            str_query += " WHERE comprobante_id = '"+id+"'";
            if(query.exec(str_query)){
            }else{
                return;
            }
            file.close();

            qDebug()<<"Antes de enviar";

            if(obj.sendXML()<0){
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

                    if(error.indexOf("1033") != -1
                            || error.indexOf("1032") != -1
                            //|| error.indexOf("1034") != -1
                            || error.indexOf("3235") != -1){
                        QSqlQuery query;
                        QString str_query = "UPDATE comprobante SET estado_sunat='Activo'";
                        str_query += " WHERE id = '"+id+"'";
                        if(query.exec(str_query)){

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
                    }
                    if(error.indexOf("2022") != -1){
                        QSqlQuery query;
                        QString str_query = "UPDATE comprobante SET estado_sunat='Anulado'";
                        str_query += " WHERE id = '"+id+"'";
                        if(query.exec(str_query)){

                        }
                    }

                    file.close();
                }
                file.setFileName(fileName_xml.c_str());
                file.remove();
                file.setFileName(fileName_zip.c_str());
                file.remove();

            }else{

                std::cout << "no se pudo";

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

                    QProcess process;
                    process.start(command, QStringList());
                    if(!process.waitForStarted()) return;
                    if(!process.waitForFinished()) return;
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
                    }
                    QXmlStreamReader xml_reader(&file);

                    QString str_response = xml_reader.device()->readAll().toStdString().c_str();

                    QSqlQuery query;
                    QString str_query = "UPDATE comprobante_data SET xmlResponse='"+str_response+"'";
                    str_query += " WHERE comprobante_id = '"+id+"'";

                    if(query.exec(str_query)){
                    }else{
                        return;
                    }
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
                file.remove();
                file.setFileName(fileName_zip.c_str());
                file.remove();
                file.setFileName(QString("R-")+fileName_xml.c_str());
                file.remove();
                //file.setFileName("res");
                //file.remove();
                //file.setFileName("res.zip");
                //file.remove();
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
