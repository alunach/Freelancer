#include "reniecconsultadni.h"

#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <QWebEngineProfile>

ReniecConsultaDNI::ReniecConsultaDNI(QWidget *parent) :
    QWidget(parent)
{
    view_consultaDNI = new QWebEngineView;
    QWebEnginePage* page = view_consultaDNI->page();
    connect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished(bool)));

    timer_consult = new QTimer;
    connect(timer_consult, SIGNAL(timeout()), this, SLOT(show_time_consult()));

    isLoad = false;
    time_transcurred = 0;
    count = 0;
    tt_consult = 0;
}
// document.getElementsByClassName('tecla')[10].click();
ReniecConsultaDNI::~ReniecConsultaDNI()
{
    if (view_consultaDNI)
        delete view_consultaDNI;
    if (timer_consult)
        delete timer_consult;
}

void ReniecConsultaDNI::set_data(QLabel* label_captcha, QLineEdit* lineEdit_dni
    , QLineEdit* lineEdit_codigoCaptcha, QLineEdit* lineEdit_nombre
    , QLineEdit* lineEdit_direccion)
{
    this->le_dni = lineEdit_dni;
    this->le_direccion = lineEdit_direccion;

    this->le_captcha = lineEdit_codigoCaptcha;
    this->le_nombre = lineEdit_nombre;

    //QRegExp regExp_nombre("[0-9]{8,8}");
    QRegularExpression regExp_codigo_captcha("[a-zA-Z]{4,4}");
    //this->le_nombre->setValidator(new QRegExpValidator(regExp_nombre));
    this->le_captcha->setValidator(new QRegularExpressionValidator(regExp_codigo_captcha));

    this->le_captcha->setText("1234");


    connect(this->le_dni, SIGNAL(textEdited(QString)), this, SLOT(on_le_consulta_dni_textEdited()));

    this->label_captcha = label_captcha;
}

void ReniecConsultaDNI::setConsult()
{   
    QWebEngineView* view = view_consultaDNI;
    QWebEnginePage* page = view->page();

    //"document.getElementById('accordionSidebar').getElementsByTagName("li")[0].getElementsByTagName("a")[0].click()"
    QString strJS = "document.getElementsByClassName('text-xs font-weight-bold text-primary text-uppercase mb-1')[0].innerText;";

    page->runJavaScript(strJS, [](const QVariant &v)
    {
        QFile file;
        file.setFileName("dni.txt");
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
            return;

        qDebug()<<"V: "<<v.toString()<<"\n";
        file.flush();
        QTextStream out(&file);
        out.setEncoding(QStringConverter::Utf8);
        out << v.toString();
        file.close();
    });
    QFile file;
    file.setFileName("dni.txt");
    if (!file.open(QIODevice::ReadWrite | QIODevice::Text)){
        //return;
    }
    QString str_dni;
    str_dni = file.readLine();
    QStringList list = str_dni.split("|");
    if(list.size() > 0){
        qDebug()<<str_dni;
        str_dni = list[0].simplified();
    }

    /*if(str_dni.compare("") != 0 && nombre.compare("") == 0){
        nombre = str_dni;
    }*/
    qDebug()<<"nombre: "<<nombre;
    qDebug()<<"str_dni: "<<str_dni;

    if(str_dni.compare("") != 0){
        if(nombre.compare("") == 0){
            nombre = str_dni;
            le_nombre->setText(str_dni);
            le_direccion->setText("");
            tt_consult = 0;
            timer_consult->stop();
        }
        if(nombre.compare(str_dni) != 0){
            nombre = str_dni;
            le_nombre->setText(str_dni);
            le_direccion->setText("");
            tt_consult = 0;
            timer_consult->stop();
        }
    }
    if(tt_consult > 3500){
        tt_consult = 0;
        timer_consult->stop();
    }
    tt_consult += 400;
}


void ReniecConsultaDNI::show_time_consult()
{
    setConsult();
}

void ReniecConsultaDNI::loadFinished(bool b)
{    
    if(b){
        //view_consultaDNI->show();
        QFile file;
        file.setFileName("dni.txt");
        file.remove();
        QWebEngineView* view = view_consultaDNI;
        QWebEnginePage* page = view->page();
        disconnect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished(bool)));
        qDebug()<<le_dni->text();
        QString strJS = "document.getElementById('id_dni').value='"+le_dni->text()+"';"
        "document.getElementsByClassName('btn btn-primary')[0].click();";
        page->runJavaScript(strJS, [](const QVariant &v)
        {
            qDebug()<<v.toString();
        });
        tt_consult = 0;
        timer_consult->start(400);

    }
}

void ReniecConsultaDNI::on_le_consulta_dni_textEdited()
{


    QString dni = le_dni->text();
    QString captcha = le_captcha->text();

    if (dni.length() == 8){
        QString str_query = "";
        QSqlQuery query;
        str_query += "SELECT nombre, direccion FROM persona";
        str_query += " WHERE cod = '" + dni + "'";

        if(query.exec(str_query)){
            if(query.next()){
                QString nombre = query.value(0).toString();
                QString direccion = query.value(1).toString();

                le_nombre->setText(nombre);
                if(le_direccion)
                    le_direccion->setText(direccion);
                //return;
            }else{
                if(this->dni.compare(le_dni->text()) != 0){
                    this->dni = dni;
                    tt_consult = 0;
                    timer_consult->stop();
                    QWebEngineView* view = view_consultaDNI;
                    connect(view->page(), SIGNAL(loadFinished(bool)), this, SLOT(loadFinished(bool)));
                    view->load(tr("https://dni.optimizeperu.com"));
                    view->show();
                }else{
                    if(nombre.compare("") != 0){
                        le_nombre->setText(nombre);
                        le_direccion->setText("");
                    }else{
                        tt_consult = 0;
                        timer_consult->stop();
                        QWebEngineView* view = view_consultaDNI;
                        connect(view->page(), SIGNAL(loadFinished(bool)), this, SLOT(loadFinished(bool)));
                        view->load(tr("https://dni.optimizeperu.com"));
                    }
                }
                /*if(responseAPI_DNI("https://dni.optimizeperu.com/api/prod/persons/"+le_dni->text())){
                    qDebug()<<"responseAPI_DNI";
                }/*else{
                    responseAPI_DNI("https://api.reniec.cloud/dni/"+le_dni->text());
                }*/
            }
        }

    }else{
        tt_consult = 0;
        timer_consult->stop();
        //le_nombre->setText("");
        //le_direccion->setText("");
    }


}
bool ReniecConsultaDNI::responseAPI_DNI(QString strURL){
    QNetworkAccessManager manager;
    qDebug()<<"init html get"<<"\n";
    QNetworkRequest* request = new QNetworkRequest(QUrl(strURL));
    request->setRawHeader(QByteArray("authorization"), QByteArray("token k4d2956bd531ab61d44f4fa07304b20e13913815"));
    QNetworkReply *response = manager.get(*request);

    qDebug()<<"responseAPI_DNI";
    int i = 5;
    bool returnResponse = false;
    while(i--){
        if(le_dni->text().length() == 11)
            break;
        QEventLoop eventLoop;
        QThread* thread = new QThread();
        //thread->deleteLater();

        QTimer tT;

        tT.setSingleShot(true);
        connect(&tT, SIGNAL(timeout()), &eventLoop, SLOT(quit()));

        connect(thread, SIGNAL(finished()), &eventLoop, SLOT(quit()));
        qDebug()<<"init thread"<<"\n";
        thread->start();
        qDebug()<<"init timer"<<"\n";
        tT.start(3000);

        qDebug()<<"init event loop"<<"\n";
        eventLoop.exec();

        if(tT.isActive()){
            qDebug()<<"timer is active"<<"\n";
            // download complete
            tT.stop();
            //thread->terminate();

        } else {
            qDebug()<<"timeout"<<"\n";
            // timeout
        }


        if (response->error() == QNetworkReply::NoError) {
            QString strReply = (QString)response->readAll();

            //parse json
            qDebug() << "Response:" << strReply;
            QJsonDocument jsonResponse = QJsonDocument::fromJson(strReply.toUtf8());

            QJsonObject jsonObj = jsonResponse.object();
            QString dni;
            QString apellido_paterno;
            QString apellido_materno;
            QString nombres;
            if(strURL.compare("https://api.reniec.cloud/dni/"+le_dni->text()) == 0){
                dni = jsonObj["dni"].toString();
                apellido_paterno = jsonObj["apellido_paterno"].toString();
                apellido_materno = jsonObj["apellido_materno"].toString();
                nombres = jsonObj["nombres"].toString();
                qDebug() << "1:" << dni;
            }else{
                dni = jsonObj["dni"].toString();
                apellido_paterno = jsonObj["first_name"].toString();
                apellido_materno = jsonObj["last_name"].toString();
                nombres = jsonObj["name"].toString();
                qDebug() << "2:" << dni;
            }

            if(dni.compare(le_dni->text()) == 0){
                QString str = apellido_paterno + " " + apellido_materno + " " + nombres;

                //SYSTEM->str_replace_tildes(str);
                le_nombre->setText(str);
                returnResponse = true;
                //for(int i=-255; i<255; i++)
                    //le_direccion->insert(QString((char)i)+QString().setNum(i));
                break;
            }else{
                //break;
            }


        }else {

        }
    }
    delete response;
    return returnResponse;
}
