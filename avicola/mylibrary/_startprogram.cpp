#include "_startprogram.h"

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
    QString text = getMacAddress();

    qDebug()<<"entro";
    // GETMAC DE LAPTOP ALEX I7: 60-45-CB-1D-7E-EF
    // GETMAC DE PC ALEX: D8-50-E6-3D-7B-B4
    if(false){
            //&& QDate::currentDate() >= QDate(2017,12,19) && QDate::currentDate() <= QDate(2018,1,28)){

    }else{
        /*QWidget* w = new QWidget();
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();

        QWidget w2;
        w2.setAttribute(Qt::WA_DeleteOnClose);
        w2.close();
        return;*/
    }

    APP_LOGIN->setAttribute(Qt::WA_DeleteOnClose);
    APP_LOGIN->show();
}
