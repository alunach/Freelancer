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
    // GETMAC DE LAPTOP COREI7: 60-45-CB-1D-7E-EF
    // GETMAC DE 48: B4-2E-99-43-F0-66
    if(text.indexOf("B4-2E-99-43-F0-66") != -1){
            //&& QDate::currentDate() >= QDate(2019,8,21) && QDate::currentDate() <= QDate(2019,9,10)){

    }else{

        QWidget* w = new QWidget();
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();
        return;
    }

    APP_LOGIN->setAttribute(Qt::WA_DeleteOnClose);
    APP_LOGIN->show();
}
