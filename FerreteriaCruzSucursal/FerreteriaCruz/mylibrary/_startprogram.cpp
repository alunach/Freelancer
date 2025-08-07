#include "_startprogram.h"

_StartProgram::_StartProgram()
{

}
_StartProgram::~_StartProgram()
{
    qDebug()<<"DELETE _STARTPROGRAM"<<endl;
}
QString _StartProgram::getMacAddress()
{
    QProcess process;
    process.start("getmac /v /nh");
    process.waitForFinished(-1);
    QString out = QString(process.readAllStandardOutput().toStdString().c_str());

    qDebug()<<out<<Qt::endl;
    return out;
}
void _StartProgram::run()
{    
    QString text = getMacAddress();

    qDebug()<<"entro"<<Qt::endl;
    // GETMAC DE LAPTOP COREI7: 60-45-CB-1D-7E-EF
    // GETMAC DE WILSON: 4C-ED-FB-75-F9-71
    // GETMAC DE WILSON LAPTOP: 08-9E-01-D6-87-7D
    QString cmp = "";
    if(SYSTEM->sistema == Sistema::PRINCIPAL){
        cmp = "08-9E-01-D6-87-7D";
    }else{
        cmp = "4C-ED-FB-75-F9-71";
    }
    if(text.indexOf(cmp) != -1){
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
