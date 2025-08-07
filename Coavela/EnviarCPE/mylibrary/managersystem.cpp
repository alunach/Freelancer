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
    //ui->statusBar->addWidget(new SnackBarInfo);

    afterShow = false;

    snackBar = NULL;
    DATABASE_CONFIG(C_DB_FILE_CONFIG_NAME);
    if(!DATABASE_CONNECT)// Se conecto a la base de datos.
    {
        qDebug()<<"db open"<<endl;

        //return;
    }

    //QThread* thread = new QThread;
    //connect(thread, SIGNAL (started()), worker, SLOT (process()));

    /*
    QWebEngineView view_consultaRuc;
    view_consultaRuc.load(tr("http://www.sunat.gob.pe/cl-ti-itmrconsruc/jcrS00Alias"));
    QWebEngineView view_consultaDNI;
    view_consultaDNI.load(tr("https://cel.reniec.gob.pe/valreg/valreg.do?accion=ini"));
    */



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

}
void ManagerSystem::on_process_started()
{

}
void ManagerSystem::on_process_backup_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    qDebug()<<"?"<<endl;
    if(exitCode == 0){
        qDebug()<<"finished backup"<<endl;

        QProcess* p = new QProcess(this);
        //pNube = p;
        //p->setProcessChannelMode(QProcess::MergedChannels);
        //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
        //connect(p, SIGNAL(started()), SLOT(on_process_started()));
        connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
                , this, SLOT(on_process_backup2_finished(int, QProcess::ExitStatus)));
        //p->setProgram("");
        //p->setStandardOutputFile("b.sql", QIODevice::Append);

        snackBar->set_data("2", ":/new/Iconos/info.png");
        //p->start("cmd /c \"C:/Program Files/MySQL/MySQL Server 8.0/bin/mysqldump\" --host=127.0.0.1 --user=root --password=1234 --databases sapinvug_polleria --no-create-db --no-set-names --no-tablespaces --lock-all-tables --tables comprobante --where=\"(tipo_item_nombre='Factura')OR(tipo_item_nombre='Boleta')\" >> b.sql");
        p->start("cmd /c mysqldump --host=127.0.0.1 --user=root --password=1234 --databases sapinvug_polleria --no-create-db --no-set-names --no-tablespaces --lock-all-tables --tables comprobante --where=\"(tipo_item_nombre='Factura')OR(tipo_item_nombre='Boleta')\" >> b.sql");
        // --where=\"(tipo_item_nombre='Factura' || tipo_item_nombre='Boleta')\"
        delete sender();
        //qDebug()<<p->errorString()<<endl;
        //qDebug()<<p->readAll()<<endl;
    }else{
        qDebug()<<p->errorString()<<endl;
        qDebug()<<p->readAll()<<endl;
    }
}
void ManagerSystem::on_process_backup2_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    qDebug()<<"?"<<endl;
    if(exitCode == 0){
        qDebug()<<"finished backup2"<<endl;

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
        p->start("cmd /c mysqldump --host=127.0.0.1 --user=root --password=1234 --add-drop-table --no-create-db --disable-keys --no-set-names --no-tablespaces --lock-all-tables --databases sapinvug_polleria --tables comprobante_data comprobante_has_producto comprobante_has_persona comprobante_has_comprobante --where=\"(comprobante_id IN (SELECT id FROM comprobante WHERE tipo_item_nombre='Factura' OR tipo_item_nombre='Boleta'))\" >> b.sql");
        // --where=\"(comprobante_id IN (SELECT id FROM comprobante WHERE tipo_item_nombre='Factura'))
        delete sender();
        //qDebug()<<p->errorString()<<endl;
        //qDebug()<<p->readAll()<<endl;
    }else{
        qDebug()<<p->errorString()<<endl;
        qDebug()<<p->readAll()<<endl;
    }
}
void ManagerSystem::on_process_backup3_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    qDebug()<<"?"<<endl;
    if(exitCode == 0){
        qDebug()<<"finished backup3"<<endl;

        QProcess* p = new QProcess(this);
        //pNube = p;
        //p->setProcessChannelMode(QProcess::MergedChannels);
        //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
        //connect(p, SIGNAL(started()), SLOT(on_process_started()));
        connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
                , this, SLOT(on_process_backup4_finished(int, QProcess::ExitStatus)));

        snackBar->set_data("4", ":/new/Iconos/info.png");
        p->start("perl -p -i.bak -e \"s/DEFINER=`root`@`localhost`//g\" b.sql");

        delete sender();
        //qDebug()<<p->errorString()<<endl;
        //qDebug()<<p->readAll()<<endl;
    }else{
        qDebug()<<p->errorString()<<endl;
        qDebug()<<p->readAll()<<endl;
    }
}
void ManagerSystem::on_process_backup4_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    qDebug()<<"?"<<endl;
    if(exitCode == 0){
        qDebug()<<"finished backup4"<<endl;

        QProcess* p = new QProcess(this);
        //pNube = p;
        //p->setProcessChannelMode(QProcess::MergedChannels);
        //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
        //connect(p, SIGNAL(started()), SLOT(on_process_started()));
        connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
                , this, SLOT(on_process_ftp_finished(int, QProcess::ExitStatus)));

        p->setStandardInputFile("b.sql");
        snackBar->set_data("5", ":/new/Iconos/info.png");
        p->start("plink -ssh -P 21098 server65.web-hosting.com -l sapinvug -pw J42qg-WWgDnNK \"cat > elpolloleal.com/databases/b.sql\"");

        delete sender();
        //qDebug()<<p->errorString()<<endl;
        //qDebug()<<p->readAll()<<endl;
    }else{
        qDebug()<<p->errorString()<<endl;
        qDebug()<<p->readAll()<<endl;
    }
}
void ManagerSystem::on_process_ftp_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    if(exitCode == 0){
        qDebug()<<"finished ftp"<<endl;

        QProcess* p = new QProcess(this);
        //pNube = p;
        //p->setProcessChannelMode(QProcess::MergedChannels);
        //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
        //connect(p, SIGNAL(started()), SLOT(on_process_started()));
        connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
                , this, SLOT(on_process_restore_finished(int, QProcess::ExitStatus)));

        snackBar->set_data("6", ":/new/Iconos/info.png");
        //p->start("plink -ssh -P 21098 server65.web-hosting.com -l sapinvug -pw J42qg-WWgDnNK"
        //         " \"/usr/bin/mysql -h 127.0.0.1 -P 3306 -u sapinvug_remaxsur sapinvug_polleria -pleal123 -e 'select * from comprobante limit 2'\"");
        p->start("plink -ssh -P 21098 server65.web-hosting.com -l sapinvug -pw J42qg-WWgDnNK"
                 " \"/usr/bin/mysql -h 127.0.0.1 -P 3306 -u sapinvug_remaxsur sapinvug_polleria -pleal123 < 'elpolloleal.com/databases/b.sql'\"");

        delete sender();
        //qDebug()<<p->errorString()<<endl;
        //qDebug()<<p->readAll()<<endl;
    }else{
        qDebug()<<p->errorString()<<endl;
        qDebug()<<p->readAll()<<endl;
    }
}
void ManagerSystem::on_process_restore_finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    QProcess*p = (QProcess*)sender();
    if(exitCode == 0){
        qDebug()<<"finished restore"<<endl;
        snackBar->set_data("Sincronizado", ":/new/Iconos/info.png");
        //QMessageBox::information(this, "Informacion", "Se sincronizo con la página web", "Aceptar");
        //delete sender();
        qDebug()<<p->errorString()<<endl;
        qDebug()<<p->readAll()<<endl;
    }else{
        qDebug()<<p->errorString()<<endl;
        qDebug()<<p->readAll()<<endl;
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

void ManagerSystem::on_timer_timeout()
{
    lower();
    //if (!timer->isActive()) { return; }

    QString str_query;
    str_query += "SELECT id FROM comprobante";
    str_query += " WHERE operacion_item_nombre = '"+QString(VENTA)+"'";
    str_query += " AND (tipo_item_nombre = '"+QString(BOLETA)+"'";
    str_query += " OR tipo_item_nombre = '"+QString(NCREDITO)+"'";
    str_query += " OR tipo_item_nombre = '"+QString(FACTURA)+"')";
    str_query += " AND estado_sunat = 'Pendiente'";    
    str_query += " ORDER BY id LIMIT 1";

    QSqlQuery query;
    qDebug()<<str_query<<endl;
    if(query.exec(str_query)){
        //QMessageBox::information(this, "Informacion", "exec", "Aceptar");
        if(query.next()){
            setWindowIcon(QIcon(":/new/Iconos/backup.png"));
            setWindowTitle("ENVIANDO A LA SUNAT...");
            //QMessageBox::information(this, "Informacion", "next", "Aceptar");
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
        }else{
            if(snackBar)
                ui->statusBar->removeWidget(snackBar);
            snackBar = new SnackBarInfo;
            snackBar->set_data("YA PASARON TODOS LOS DOCUMENTOS", ":/new/Iconos/info.png");
            ui->statusBar->addWidget(snackBar);
            setWindowIcon(QIcon(":/new/Iconos/info.png"));
            setWindowTitle("YA PASARON TODOS LOS DOCUMENTOS");
            qDebug()<<"enviando a la pagina web..."<<endl;
            /*
            int minute = QDateTime::currentDateTime().time().minute();
            qDebug()<<minute<<endl;

            timer->setSingleShot(false);
            timer->start();
            if((minute%5)==0){
                int second = QDateTime::currentDateTime().time().second();
                qDebug()<<second<<endl;
                if((minute%5)== 0 && (second >= 0 && second <= 59)){
                    timer->setSingleShot(true);
                    timer->stop();
                }else{
                    return;
                }


            }else{
                return;
            }*/
            //QProcess* p = new QProcess(this);
            //pNube = p;
            //p->setProcessChannelMode(QProcess::MergedChannels);
            //connect(p, SIGNAL(channelReadyRead(int)), SLOT(on_process_channelReadyRead()));
            //connect(p, SIGNAL(started()), SLOT(on_process_started()));
            //connect(p, SIGNAL(finished(int,QProcess::ExitStatus))
            //        , this, SLOT(on_process_backup_finished(int, QProcess::ExitStatus)));
            //p->setProgram("");
            //p->setStandardOutputFile("b.sql", QIODevice::WriteOnly);
/*
            QFile file("b.sql");
            file.remove();
            snackBar->set_data("1", ":/new/Iconos/info.png");
            QString program = "cmd /c mysqldump --host=127.0.0.1 --user=root --password=1234 --databases sapinvug_polleria --add-drop-database --routines --ignore-table=sapinvug_polleria.comprobante --ignore-table=sapinvug_polleria.comprobante_has_comprobante --ignore-table=sapinvug_polleria.comprobante_data --ignore-table=sapinvug_polleria.comprobante_has_producto --ignore-table=sapinvug_polleria.comprobante_has_persona > b.sql";

            qDebug()<<program<<endl;
            p->start(program);
*/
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

            SoapSunatCall obj;
            obj.set_str_certificatekeyfile((char *)"mycertificate.pem");
            obj.set_str_keyfile((char *)"mykey.pem");

            obj.set_str_password((char *)"mze9yiEtjCv2fBK9");

            obj.set_str_cafile((char *)"myca.pem");
            obj.set_str_certfile((char *)"mycert.pem");

            obj.set_str_sec_username((char *)"20603770774COAVELA2");
            obj.set_str_sec_password((char *)"YA93wxC@YS8E");

            QString str_ruc = "20603770774";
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

                    return;
                }
            }
            QFile file(QString(fileName_xml.c_str()));
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){

            }

            QXmlStreamReader xml_reader(&file);

            QString str_content = xml_reader.device()->readAll().toStdString().c_str();
            if(str_content.length() < 10)
                return;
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
            //return;
            qDebug()<<"Antes de enviar"<<endl;

            try{
                if(obj.sendXML()<0){
                    qDebug()<<"eNVIANDO"<<endl;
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
                                || error.indexOf("2075") != -1
                                || error.indexOf("3235") != -1){
                            QSqlQuery query;
                            QString str_query = "UPDATE comprobante SET estado_sunat='Activo'";
                            str_query += " WHERE id = '"+id+"'";
                            if(query.exec(str_query)){
                                //QMessageBox::warning(this, "Advertencia", "Response Code: "+str_responseCode
                                //                     + "\nDescripción: "+str_description, "Aceptar");
                            }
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
                        /*
                        if(error.indexOf("0306") != -1){

                        }*/
                        file.close();
                    }
                    file.setFileName(fileName_xml.c_str());
                    file.remove();
                    file.setFileName(fileName_zip.c_str());
                    file.remove();

                }else{

                    std::cout << "no se pudo" <<endl;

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
                    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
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
                        //if(responseCode != 2075){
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

                        //}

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

                            /*
                            QMessageBox::warning(this, "Advertencia", "Response Code: "+str_responseCode
                                                 + "\nDescripción: "+str_description, "Aceptar");*/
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
