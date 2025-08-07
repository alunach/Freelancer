#include "managersystem.h"
#include "ui_managersystem.h"

#include <QtXml>

ManagerSystem::ManagerSystem(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ManagerSystem)
{
    ui->setupUi(this);


    //ui->statusBar->addWidget(new SnackBarInfo);

    afterShow = false;

    snackBar = NULL;
    //QThread* thread = new QThread;
    //connect(thread, SIGNAL (started()), worker, SLOT (process()));

    /*
    QWebEngineView view_consultaRuc;
    view_consultaRuc.load(tr("http://www.sunat.gob.pe/cl-ti-itmrconsruc/jcrS00Alias"));
    QWebEngineView view_consultaDNI;
    view_consultaDNI.load(tr("https://cel.reniec.gob.pe/valreg/valreg.do?accion=ini"));
    */


    process = new QProcess(this);
    connect(process, SIGNAL(finished(int,QProcess::ExitStatus)), this, SLOT(on_myProccess_finished(int,QProcess::ExitStatus)));

    process->start("EnviarCPE.exe", QStringList());


    timer = new QTimer(this);

    connect(timer, SIGNAL(timeout()), this, SLOT(on_timer_timeout()));
    timer->start(30000);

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
    delete process;
}
void ManagerSystem::on_myProccess_finished(int exitCode, QProcess::ExitStatus exitStatus)
{    
    qDebug() << "Exit Code: " << exitCode;
    qDebug() << "Exit Status: " << exitStatus;

    if (exitCode == 0) {

    }
    if(this->isVisible())
        process->start("EnviarCPE.exe", QStringList());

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

    if(state == Qt::ApplicationSuspended){
        //qDebug()<<"application suspended"<<endl;
    }
    if(state == Qt::ApplicationHidden){
        //qDebug()<<"application hidden"<<endl;
    }
    if(state == Qt::ApplicationInactive){
        //qDebug()<<"application inactive"<<endl;
        /*if(QApplication::focusWidget()){
            //qDebug()<<typeid(*QApplication::focusWidget()).name()<<endl;
            QString str_query;
            str_query += "SELECT id FROM comprobante";
            str_query += " WHERE operacion_item_nombre = '"+QString(VENTA)+"'";
            str_query += " AND (tipo_item_nombre = '"+QString(BOLETA)+"'";
            str_query += " OR tipo_item_nombre = '"+QString(NCREDITO)+"'";
            str_query += " OR tipo_item_nombre = '"+QString(FACTURA)+"')";
            str_query += " AND estado_sunat = 'Pendiente'";
            str_query += " ORDER BY id LIMIT 1";

            QSqlQuery query;
            //QMessageBox::information(this, "Informacion", str_query, "Aceptar");
            qDebug()<<str_query<<endl;
            if(query.exec(str_query)){
                if(query.next()){
                    //if(QString(typeid(*QApplication::focusWidget()).name()).compare("class QPushButton") != 0)
                        //QApplication::focusWidget()->activateWindow();
                }else{

                }
            }
        }*/
    }
/*
    if(state == Qt::ApplicationActive){
        //qDebug()<<"application active"<<endl;


        if(QApplication::focusWidget()){
            if(typeid(*QApplication::focusWidget()) == typeid(QTableWidget)){
                QApplication::focusWidget()->setFocus(Qt::TabFocusReason);
            }
        }*/
    //}
}

void ManagerSystem::focusInEvent(QFocusEvent *fe)
{

}
void ManagerSystem::focusOutEvent(QFocusEvent *fe)
{
    qDebug()<<"focus out"<<endl;

}

void ManagerSystem::showEvent(QShowEvent *se)
{
    se->accept();

    afterShow = true;
}

void ManagerSystem::closeEvent(QCloseEvent *ce)
{

    if(centralWidget()){
        int ret = QMessageBox::warning(this, "ManagerSystem", "¿Esta seguro que desea salir del sistema?", "Salir", "Cancelar");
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
    }

}

bool ManagerSystem::eventFilter(QObject *obj, QEvent *e)
{

    if(e->type() == QEvent::Paint){
        if(afterShow) {

            afterShow = false;
        }
        return true;
    }

    if(e->type() == QEvent::WindowDeactivate){
        qDebug()<<"wheel"<<endl;
        //activateWindow();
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
    ComprobanteBuscar* w = new ComprobanteBuscar;
    w->setWindowFlag(Qt::Dialog);
    w->setAttribute(Qt::WA_DeleteOnClose);

    w->showMaximized();
    w->raise();
}

void ManagerSystem::on_timer_timeout()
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
    //QMessageBox::information(this, "Informacion", str_query, "Aceptar");
    qDebug()<<str_query;
    if(query.exec(str_query)){
        if(query.next()){
            process->kill();
        }else{

        }
    }

    str_query = "SELECT id, empresa, fecha_emision, fecha_resumen, numero, tipo FROM resumen";
    str_query += " WHERE tipo = 1";
    str_query += " AND estado_sunat = 'Pendiente'";
    str_query += " ORDER BY id LIMIT 1";

    qDebug()<<str_query;
    if(query.exec(str_query)){
        if(query.next()){
            process->kill();
        }
    }

    str_query = "SELECT id, empresa, fecha_resumen, numero, tipo, ticket FROM resumen";
    str_query += " WHERE tipo = 1";
    str_query += " AND estado_sunat = 'Enviado'";
    str_query += " ORDER BY id LIMIT 1";

    qDebug()<<str_query;
    if(query.exec(str_query)){
        if(query.next()){
            process->kill();
        }
    }
    /*
    if (!timer->isActive()) { return; }

    QString str_query;
    str_query += "SELECT * FROM comprobante";
    str_query += " WHERE operacion_item_nombre = '"+QString(VENTA)+"'";
    str_query += " AND (tipo_item_nombre = '"+QString(BOLETA)+"'";
    str_query += " OR tipo_item_nombre = '"+QString(FACTURA)+"')";
    str_query += " AND estado_sunat = 'Pendiente'";
    str_query += " ORDER BY id LIMIT 1";

    QSqlQuery query;
    //QMessageBox::information(this, "Informacion", str_query, "Aceptar");
    if(query.exec(str_query)){
        //QMessageBox::information(this, "Informacion", "exec", "Aceptar");
        if(query.next()){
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

            tT.start(7000);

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
        }
    }
    */
}
void ManagerSystem::on_thread_started()
{
    QString str_query;
    str_query += "SELECT serie, numero, tipo_item_nombre, xmlContent, fecha_emision, id FROM comprobante";
    str_query += " WHERE operacion_item_nombre = '"+QString(VENTA)+"'";
    str_query += " AND (tipo_item_nombre = '"+QString(BOLETA)+"'";
    str_query += " OR tipo_item_nombre = '"+QString(NCREDITO)+"'";
    str_query += " OR tipo_item_nombre = '"+QString(FACTURA)+"')";
    str_query += " AND estado_sunat = 'Pendiente'";
    str_query += " ORDER BY id LIMIT 1";

    QSqlQuery query;
    //QMessageBox::information(this, "Informacion", str_query, "Aceptar");
    if(query.exec(str_query)){
        //QMessageBox::information(this, "Informacion", "si", "Aceptar");
        if(query.next()){

            QString str_ruc = "20498590587";
            QString fileName_xml, fileName_zip;
            QString serie = query.value(0).toString();
            QString numero = query.value(1).toString();
            QString documento = query.value(2).toString();
            QDateTime fecha_emision = query.value(4).toDateTime();
            QString id = query.value(5).toString();


        }else{
            if(snackBar)
                ui->statusBar->removeWidget(snackBar);
            snackBar = new SnackBarInfo;
            snackBar->set_data("YA PASARON TODOS LOS DOCUMENTOS", ":/new/Iconos/info.png");
            ui->statusBar->addWidget(snackBar);

        }
    }else{


    }
}
void ManagerSystem::on_thread_finished()
{
    ((QThread*)sender())->exit(0);
    delete sender();
}
