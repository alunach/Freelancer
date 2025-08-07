#include "_startprogram.h"
#include <iostream>
#include <ctime>

using namespace std;
_StartProgram::_StartProgram()
{

}
_StartProgram::~_StartProgram()
{
    qDebug()<<"DELETE _STARTPROGRAM";
}
QString _StartProgram::getMacAddress()
{    
    QProcess process;
    process.start("getmac /v /nh");
    process.waitForFinished(-1);
    QString out = QString(process.readAllStandardOutput().toStdString().c_str());

    qDebug()<<out;
    return out;
}
void _StartProgram::run()
{    

    //20498590587POLULURASanchmel2058
    //2022-08-09T16:51:59Z
    //2022-08-09T17:01:59Z
    time_t curr_time;
    tm * curr_tm;
    char date_string[100];
    char time_string[100];

    time(&curr_time);
    curr_time = curr_time + 3600*5;
    //curr_tm = localtime(&curr_time);
    curr_tm = localtime(&curr_time);

    strftime(date_string, 50, "Today is %Y-%M-%dT%TZ", curr_tm);

    cout << date_string << endl;
    cout << time_string << endl;
    QString text = getMacAddress();

    qDebug()<<"entro";
    // GETMAC DE LAPTOP COREI7: 60-45-CB-1D-7E-EF
    // GETMAC DE PC JORGE MELGAR: A8-A1-59-8F-4A-58
    // GETMAC DE PC JORGE SANCHEZ: A8-A1-59-66-F2-3C
    // GETMAC DE LEAL MIRAFLORES: A8-A1-59-66-F2-34
    if(text.indexOf("A8-A1-59-66-F2-3C") != -1){
            //&& QDate::currentDate() >= QDate(2018,7,25) && QDate::currentDate() <= QDate(2019,9,1)){

    }else{

        QWidget* w = new QWidget();
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();
        return;
    }

    APP_LOGIN->setAttribute(Qt::WA_DeleteOnClose);
    APP_LOGIN->show();
}
