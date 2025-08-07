#include "reniecconsultadni.h"

#include "baseapi.h"
#include "allheaders.h"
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

    QThread* thread = new QThread;
    connect(thread, SIGNAL(started()), this, SLOT(on_thread_loadWeb()));
    connect(thread, SIGNAL(finished()), this, SLOT(on_thread_finished()));

    thread->start();

}
void ReniecConsultaDNI::on_thread_loadWeb()
{
    view_consultaDNI->load(tr("https://www.apiperu.xyz/reniec/"));
    //view_consultaDNI->show();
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
                count = 0;
                timer_consult->start(500);
            }
        }

    }

}
