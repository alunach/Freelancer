#include "reniecconsultadni.h"

#include "baseapi.h"
#include "allheaders.h"
#include <QWebEngineProfile>
#include <QtCore>
ReniecConsultaDNI::ReniecConsultaDNI(QWidget *parent) :
    QWidget(parent)
{

}
// document.getElementsByClassName('tecla')[10].click();
ReniecConsultaDNI::~ReniecConsultaDNI()
{

}
void ReniecConsultaDNI::set_data(QLabel* label_captcha, QLineEdit* lineEdit_dni
    , QLineEdit* lineEdit_codigoCaptcha, QLineEdit* lineEdit_nombre
    , QLineEdit* lineEdit_direccion)
{
    this->le_dni = lineEdit_dni;
    this->le_direccion = lineEdit_direccion;

    this->le_captcha = lineEdit_codigoCaptcha;
    this->le_nombre = lineEdit_nombre;

    connect(le_dni, SIGNAL(textEdited(QString)), this, SLOT(on_le_consulta_dni_textEdited()));
    QRegExp regExp_codigo_captcha("[a-zA-Z]{4,4}");

    this->le_captcha->setValidator(new QRegExpValidator(regExp_codigo_captcha));

    this->le_captcha->setText("1234");

}
void ReniecConsultaDNI::on_le_consulta_dni_textEdited()
{

    //for(int i=0; i < le_nombre->text().length(); i++)
        //qDebug()<<(int)(le_nombre->text().toStdString()[i])<<endl;

    if(le_dni->text().length() != 8)
        return;
    qDebug()<<le_nombre->text()<<endl;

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
                QNetworkAccessManager manager;
                qDebug()<<"init html get"<<endl;
                QNetworkReply *response = manager.get(QNetworkRequest(QUrl("https://api.reniec.cloud/dni/"+le_dni->text())));

                int i = 5;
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
                    qDebug()<<"init thread"<<endl;
                    thread->start();
                    qDebug()<<"init timer"<<endl;
                    tT.start(3000);

                    qDebug()<<"init event loop"<<endl;
                    eventLoop.exec();

                    if(tT.isActive()){
                        qDebug()<<"timer is active"<<endl;
                        // download complete
                        tT.stop();
                        //thread->terminate();

                    } else {
                        qDebug()<<"timeout"<<endl;
                        // timeout
                    }


                    if (response->error() == QNetworkReply::NoError) {
                        QString strReply = (QString)response->readAll();

                        //parse json
                        qDebug() << "Response:" << strReply;
                        QJsonDocument jsonResponse = QJsonDocument::fromJson(strReply.toUtf8());

                        QJsonObject jsonObj = jsonResponse.object();
                        QString dni = jsonObj["dni"].toString();
                        QString apellido_paterno = jsonObj["apellido_paterno"].toString();
                        QString apellido_materno = jsonObj["apellido_materno"].toString();
                        QString nombres = jsonObj["nombres"].toString();

                        if(dni.compare(le_dni->text()) == 0){
                            QString str = apellido_paterno + " " + apellido_materno + " " + nombres;
                            SYSTEM->str_replace_tildes(str);
                            le_nombre->setText(str);

                            //for(int i=-255; i<255; i++)
                                //le_direccion->insert(QString((char)i)+QString().setNum(i));
                            break;
                        }else{
                            //break;
                        }


                    }
                    else {
                        qDebug() << "Failure" <<response->errorString();
                    }
                }
                delete response;
            }
        }

    }
}
