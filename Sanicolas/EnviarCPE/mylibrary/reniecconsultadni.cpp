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
    QRegExp regExp_codigo_captcha("[a-zA-Z]{4,4}");
    //this->le_nombre->setValidator(new QRegExpValidator(regExp_nombre));
    this->le_captcha->setValidator(new QRegExpValidator(regExp_codigo_captcha));

    this->le_captcha->setText("1234");


    connect(this->le_dni, SIGNAL(textEdited(QString)), this, SLOT(on_le_consulta_dni_textEdited()));

    this->label_captcha = label_captcha;

    //QThread* thread = new QThread;
    //connect(thread, SIGNAL(started()), this, SLOT(on_thread_loadWeb()));
    //connect(thread, SIGNAL(finished()), this, SLOT(on_thread_finished()));

    //thread->start();

}
void ReniecConsultaDNI::on_thread_loadWeb()
{
    view_consultaDNI->load(tr("apiperu.xyz/reniec/"));
    view_consultaDNI->show();
}
void ReniecConsultaDNI::on_thread_finished()
{
    delete sender();
}
void ReniecConsultaDNI::setConsult()
{
    count++;
    QWebEngineView* view = view_consultaDNI;
    QWebEnginePage* page = view->page();

    QString strJS = "document.getElementById(\"ndni\").value = '"+le_dni->text()+"';"
        "document.getElementById(\"btn-dni\").click();"
        "var table = document.getElementById(\"tbody\");txt=\"\";"
            "for (var i = 0, row; row = table.rows[i]; i++) {"
               //iterate through rows
               //rows would be accessed using the "row" variable assigned in the for loop
               "for (var j = 0, col; col = row.cells[j]; j++) {"
                 "txt += row.cells[j].innerHTML+\"&&\";"
                 //columns would be accessed using the "col" variable assigned in the for loop
               "}"
            "};txt;";

    //qDebug() << strJS << endl;
    page->runJavaScript(strJS, [](const QVariant &v)
    {
        QFile file("consult_dni.txt");
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
            return;
        file.flush();
        QTextStream out(&file);
        out.setCodec("UTF-8"); // ...
        out.setGenerateByteOrderMark(false);
        out << v.toString();
        file.close();
    });
    QString dni;
    QList<QString> list_result;

    QFile file;
    file.setFileName("consult_dni.txt");
    if (!file.open(QIODevice::ReadWrite | QIODevice::Text))
        return;
    QString str_result;
    str_result = file.readLine();

    list_result = str_result.split("&&", QString::SkipEmptyParts);
    if(list_result.length() > 7){
        dni = list_result[1];
        if(dni.compare(le_dni->text()) == 0){
            timer_consult->stop();
            count = 0;
            QString nombre = list_result[3];
            QString apellido_paterno = list_result[5];
            QString apellido_materno = list_result[7];
            QString nombre_completo = apellido_paterno + " " + apellido_materno + " " + nombre;
            //SYSTEM->str_replace_tildes(QString::fromUtf8(nombre_completo.toStdString().c_str()));
            le_nombre->setText(QString::fromUtf8(nombre_completo.toStdString().c_str()));
            le_direccion->setText("");
        }
    }
    file.close();
    if(count >= 5){
        timer_consult->stop();
        count = 0;
    }
}


void ReniecConsultaDNI::show_time_consult()
{
    setConsult();
}

void ReniecConsultaDNI::loadFinished(bool b)
{

}

void ReniecConsultaDNI::on_le_consulta_dni_textEdited()
{

    if(le_dni->text().length() != 8)
        return;
    qDebug()<<le_nombre->text()<<Qt::endl;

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
                if(responseAPI_DNI("https://dni.optimizeperu.com/api/persons/"+le_dni->text())){

                }else{
                    responseAPI_DNI("https://api.reniec.cloud/dni/"+le_dni->text());
                }
            }
        }

    }


}
bool ReniecConsultaDNI::responseAPI_DNI(QString strURL){
    QNetworkAccessManager manager;
    qDebug()<<"init html get"<<Qt::endl;
    QNetworkReply *response = manager.get(QNetworkRequest(QUrl(strURL)));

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
        qDebug()<<"init thread"<<Qt::endl;
        thread->start();
        qDebug()<<"init timer"<<Qt::endl;
        tT.start(3000);

        qDebug()<<"init event loop"<<Qt::endl;
        eventLoop.exec();

        if(tT.isActive()){
            qDebug()<<"timer is active"<<Qt::endl;
            // download complete
            tT.stop();
            //thread->terminate();

        } else {
            qDebug()<<"timeout"<<Qt::endl;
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
