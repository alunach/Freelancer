#include "sunatconsultaruc.h"

#include <baseapi.h>
#include <allheaders.h>
#include <QWebEngineProfile>

SunatConsultaRUC::SunatConsultaRUC(QWidget *parent) :
    QWidget(parent)
{

}

SunatConsultaRUC::~SunatConsultaRUC()
{

}

void SunatConsultaRUC::set_data(QLabel* label_captcha
    , QLineEdit* le_ruc, QLineEdit* le_captcha
    , QLineEdit* le_razonSocial, QLineEdit* le_tipoContribuyente
    , QLineEdit* le_nombreComercial, QLineEdit* le_direccion
    , QLineEdit* le_estado, QLineEdit* le_condicion, QTableWidget* table_establecimientos)
{
    this->le_ruc = le_ruc;
    QRegExp regExp_ruc("[0-9]{11,11}");
    this->le_ruc->setValidator(new QRegExpValidator(regExp_ruc));

    this->le_captcha = le_captcha;
    QRegExp regExp_codigo_captcha("[a-zA-Z]{4,4}");
    this->le_captcha->setValidator(new QRegExpValidator(regExp_codigo_captcha));
    this->le_captcha->setText("1234");

    connect(this->le_ruc, SIGNAL(textEdited(QString)), this, SLOT(on_le_consulta_ruc_textEdited()));

    this->label_captcha= label_captcha;

    this->le_razonSocial = le_razonSocial;
    this->le_tipoContribuyente = le_tipoContribuyente;
    this->le_nombreComercial = le_nombreComercial;
    this->le_estado = le_estado;
    this->le_condicion = le_condicion;
    this->le_direccion = le_direccion;
    this->table_establecimientos = table_establecimientos;


}

void SunatConsultaRUC::on_le_consulta_ruc_textEdited()
{
    if(le_ruc->text().length() != 11)
        return;

    QString ruc = le_ruc->text();

    if (ruc.length() == 11){
        QString str_query = "";
        QSqlQuery query;
        str_query += "SELECT nombre, direccion FROM persona";
        str_query += " WHERE cod = '" + ruc + "'";

        if(query.exec(str_query)){
            if(query.next()){
                QString nombre = query.value(0).toString();
                QString direccion = query.value(1).toString();

                le_razonSocial->setText(nombre);
                if(le_direccion)
                    le_direccion->setText(direccion);
                //return;
            }else{
                QNetworkAccessManager manager;
                qDebug()<<"init html get"<<endl;
                QNetworkReply *response = manager.get(QNetworkRequest(QUrl("https://api.sunat.cloud/ruc/"+le_ruc->text())));

                int i = 12;
                while(i--){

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

                    tT.start(1000);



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
                        QString ruc = jsonObj["ruc"].toString();
                        QString razon_social = jsonObj["razon_social"].toString();
                        QString domicilio_fiscal = jsonObj["domicilio_fiscal"].toString();

                        if(ruc.compare(le_ruc->text()) == 0){
                            SYSTEM->str_replace_tildes(razon_social);
                            le_razonSocial->setText(razon_social);
                            if(le_direccion){
                                SYSTEM->str_replace_tildes(domicilio_fiscal);
                                le_direccion->setText(domicilio_fiscal);
                            }
                            break;
                        }else{
                            //break;
                        }


                        //delete response;
                    }else {
                        //failure
                        qDebug() << "Failure" <<response->errorString();
                        //delete response;
                    }
                }
                delete response;
            }
        }

    }
}
