#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    view_consultaRuc = new QWebEngineView;
    QWebEnginePage* page = view_consultaRuc->page();
    connect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished(bool)));
    //view_consultaRuc->page()->profile()->setPersistentCookiesPolicy(QWebEngineProfile::ForcePersistentCookies);

    view_iFrameApplication = new QWebEngineView;
    //view_iFrameApplication->page()->profile()->setPersistentCookiesPolicy(QWebEngineProfile::ForcePersistentCookies);

    view_downloader = new QWebEngineView;
    //view_downloader->page()->profile()->setPersistentCookiesPolicy(QWebEngineProfile::ForcePersistentCookies);

    timer_formConsultar = new QTimer(this);
    connect(timer_formConsultar, SIGNAL(timeout()), this, SLOT(on_timer_formConsultar_timeout()));

/*
    view_downloader->load(tr("https://ww1.sunat.gob.pe/cl-ti-itconsulta-envios-gem/consultaEnviosCpe/descargarXML/201802735701128/20498590587-03-B004-2754"));
    view_downloader->show();*/
    view_consultaRuc->load(tr("https://e-menu.sunat.gob.pe/cl-ti-itmenu/MenuInternet.htm?pestana=*&agrupacion=*"));
    view_consultaRuc->show();
}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::loadFinished(bool b)
{
    QWebEngineView* view = view_consultaRuc;
    QWebEnginePage* page = view->page();

    disconnect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished(bool)));

    QString strJS;
    strJS += "document.getElementById('btnPorRuc').click();";

    page->runJavaScript(strJS, [](const QVariant &v) { //qDebug() << v.toString();
    });

    strJS += "document.getElementById('txtRuc').value = '20498590587';";

    page->runJavaScript(strJS, [](const QVariant &v) { //qDebug() << v.toString();
    });

    strJS += "document.getElementById('txtUsuario').value = 'POLLERIA';";

    page->runJavaScript(strJS, [](const QVariant &v) { //qDebug() << v.toString();
    });

    strJS += "document.getElementById('txtContrasena').value = 'leal20587';";

    page->runJavaScript(strJS, [](const QVariant &v) { //qDebug() << v.toString();
    });

    strJS += "document.getElementById('btnAceptar').click();";

    page->runJavaScript(strJS, [](const QVariant &v) { //qDebug() << v.toString();
    });

    connect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished_login(bool)));
}
void MainWindow::loadFinished_login(bool b)
{
    QWebEngineView* view = view_consultaRuc;
    QWebEnginePage* page = view->page();

    disconnect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished_login(bool)));

    QString strJS;
    strJS += "document.getElementById('divOpcionServicio2').click();";

    page->runJavaScript(strJS, [](const QVariant &v) { //qDebug() << v.toString();
    });

    strJS += "document.getElementById('nivel1_11').click();";

    page->runJavaScript(strJS, [](const QVariant &v) { //qDebug() << v.toString();
    });

    strJS += "document.getElementById('nivel2_11_7').click();";

    page->runJavaScript(strJS, [](const QVariant &v) { //qDebug() << v.toString();
    });

    strJS += "document.getElementById('nivel3_11_7_3').click();";

    page->runJavaScript(strJS, [](const QVariant &v) { //qDebug() << v.toString();
    });

    strJS += "document.getElementById('nivel4_11_7_3_1_1').click();";

    page->runJavaScript(strJS, [](const QVariant &v) { //qDebug() << v.toString();
    });

    //timer_formConsultar->setSingleShot(true);
    //timer_formConsultar->start(5000);
    qDebug()<<"haber"<<endl;
    page = view_iFrameApplication->page();

    connect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished_consultarCPE(bool)));
    view_iFrameApplication->load(tr("https://e-menu.sunat.gob.pe/cl-ti-itmenu/MenuInternet.htm?action=execute&code=11.7.3.1.1&s=ww1"));
    view_iFrameApplication->show();
}
void MainWindow::loadFinished_consultarCPE(bool b)
{
    qDebug()<<"llegamos"<<endl;
    QWebEngineView* view = view_iFrameApplication;
    QWebEnginePage* page = view->page();

    disconnect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished_consultarCPE(bool)));

    QString strJS;
    //strJS += "document.getElementById('txtFechaEnvio').value = '25/09/2018';";
    strJS += "document.getElementById('txtFechaEnvio').value = '25/09/2018';";

    page->runJavaScript(strJS, [](const QVariant &v) { qDebug() << v.toString();
    });

    strJS += "document.getElementById('cmbEstado').value = '0';";

    page->runJavaScript(strJS, [](const QVariant &v) { qDebug() << v.toString();
    });

    strJS += "document.getElementById('btnBuscar').click();";

    page->runJavaScript(strJS, [](const QVariant &v) { qDebug() << v.toString();
    });


    page->profile()->cookieStore();

    //DownloadManager* manager = new DownloadManager;
    //QTimer::singleShot(0, manager, SLOT(execute()));
    //QUrl url = QUrl::fromEncoded(QString("https://ww1.sunat.gob.pe/cl-ti-itconsulta-envios-gem/consultaEnviosCpe/descargarXML/201802735701128/20498590587-03-B004-2754").toLocal8Bit());
    //manager->doDownload(url);
    //manager->saveFileName("");


        //app.exec();
    timer_formConsultar->setSingleShot(true);
    timer_formConsultar->start(5000);



    //connect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished_downloader(bool)));

    //QWebEnginePage* page;

    /*
    page = view_downloader->page();


    view_downloader->load(tr("https://ww1.sunat.gob.pe/cl-ti-itconsulta-envios-gem/consultaEnviosCpe/descargarXML/201802735701128/20498590587-03-B004-2754"));
    view_downloader->show();*/

}
void MainWindow::loadFinished_downloader(bool b)
{

}
void MainWindow::downloadRequested(QWebEngineDownloadItem* download)
{
    if (download->savePageFormat() != QWebEngineDownloadItem::UnknownSaveFormat)  {
        qDebug() << "Format: " <<  download->savePageFormat();
        qDebug() << "Path: " << download->path();
        // If you want to modify something like the default path or the format
        download->setSavePageFormat(QWebEngineDownloadItem::SingleHtmlSaveFormat);
        download->setPath("https://ww1.sunat.gob.pe/cl-ti-itconsulta-envios-gem/consultaEnviosCpe/descargarXML/201802735701128/20498590587-03-B004-2754");
        // Check your url to accept/reject the download
        download->accept();
    }
}
 void MainWindow::on_timer_formConsultar_timeout()
 {
     QWebEnginePage* page;
     page = view_consultaRuc->page();

     //view_downloader->load(tr("https://ww1.sunat.gob.pe/cl-ti-itconsulta-envios-gem/consultaEnviosCpe/descargarXML/201802735701128/20498590587-03-B004-2754"));
     //view_downloader->show();

     connect(page->profile(), SIGNAL(downloadRequested(QWebEngineDownloadItem*)),
                     this, SLOT(downloadRequested(QWebEngineDownloadItem*)));
     page->download(QUrl("https://ww1.sunat.gob.pe/cl-ti-itconsulta-envios-gem/consultaEnviosCpe/descargarXML/201802735701128/20498590587-03-B004-2754"));
     /*
     qDebug()<<"ok"<<endl;

     QWebEngineView* view = view_consultaRuc;
     QWebEnginePage* page = view->page();

     //disconnect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished_consultarCPE(bool)));

     QString strJS;
     //strJS += "document.getElementById('iDivApplication').innerHTML = 'whatever';";
     strJS += "document.getElementById('txtFechaEnvio');";

     page->runJavaScript(strJS, [](const QVariant &v) { qDebug() << v.toString();
     });*/
 }
