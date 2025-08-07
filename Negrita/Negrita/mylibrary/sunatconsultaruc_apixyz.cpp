#include "sunatconsultaruc.h"

#include <baseapi.h>
#include <allheaders.h>
#include <QWebEngineProfile>

SunatConsultaRUC::SunatConsultaRUC(QWidget *parent) :
    QWidget(parent)
{	
    view_consultaRuc = new QWebEngineView;
    QWebEnginePage* page = view_consultaRuc->page();
    connect(page, SIGNAL(loadFinished(bool)), this, SLOT(loadFinished(bool)));

    timer_consult = new QTimer;
    connect(timer_consult, SIGNAL(timeout()), this, SLOT(show_time_consult()));

    count = 0;
    tt_consult = 0;
}

SunatConsultaRUC::~SunatConsultaRUC()
{    
    if (view_consultaRuc)
        delete view_consultaRuc;
    if (timer_consult)
        delete timer_consult;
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

    QThread* thread = new QThread;
    connect(thread, SIGNAL(started()), this, SLOT(on_thread_loadWeb()));
    connect(thread, SIGNAL(finished()), this, SLOT(on_thread_finished()));

    thread->start();

}

void SunatConsultaRUC::on_thread_loadWeb()
{
    view_consultaRuc->load(tr("https://www.apiperu.xyz/sunat/"));
    //view_consultaRuc->show();
}
void SunatConsultaRUC::on_thread_finished()
{
    delete sender();
}
void SunatConsultaRUC::setConsult()
{
    qDebug()<<"set consult"<<endl;
    count++;
    QWebEngineView* view = view_consultaRuc;
    QWebEnginePage* page = view->page();

    QString strJS = "document.getElementById(\"nruc\").value = '"+le_ruc->text()+"';"
        "document.getElementById(\"btn-submit\").click();"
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
        QFile file("consult_ruc.txt");
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
            return;
        file.flush();
        QTextStream out(&file);
        out.setCodec("UTF-8"); // ...
        out.setGenerateByteOrderMark(false);
        out << v.toString();
        file.close();
    });
    QString ruc;
    QList<QString> list_result;

    QFile file;
    file.setFileName("consult_ruc.txt");
    if (!file.open(QIODevice::ReadWrite | QIODevice::Text))
        return;
    QString str_result;
    str_result = file.readLine();

    list_result = str_result.split("&&", QString::SkipEmptyParts);
    if(list_result.length() > 15){
        ruc = list_result[1];
        if(ruc.compare(le_ruc->text()) == 0){
            timer_consult->stop();
            count = 0;
            QString nombre = list_result[3];
            QString direccion= list_result[15];

            //SYSTEM->str_replace_tildes(QString::fromUtf8(nombre_completo.toStdString().c_str()));
            le_razonSocial->setText(QString::fromUtf8(nombre.toStdString().c_str()));
            le_direccion->setText(QString::fromUtf8(direccion.toStdString().c_str()));
        }
    }
    file.close();
    if(count >= 5){
        timer_consult->stop();
        count = 0;
    }
}


void SunatConsultaRUC::show_time_consult()
{
    qDebug()<<"set consult"<<endl;
    setConsult();
}

void SunatConsultaRUC::loadFinished(bool b)
{

}

void SunatConsultaRUC::on_le_consulta_ruc_textEdited()
{
    QString ruc = le_ruc->text();
    QString captcha = le_captcha->text();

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
                qDebug()<<"count 0"<<endl;
                count = 0;
                timer_consult->start(1000);
                qDebug()<<"uhm"<<endl;
            }
        }

    }

}
