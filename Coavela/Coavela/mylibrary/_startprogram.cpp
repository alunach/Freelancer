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

    qDebug()<<out<<endl;
    return out;
}
void _StartProgram::run()
{
    QString text = getMacAddress();

    qDebug()<<"entro";
    // GETMAC DE LAPTOP COREI7: 60-45-CB-1D-7E-EF
    // GETMAC DE LAPTOP IVAN: 3C-A0-67-07-30-84
    // GETMAC PC IVAN: D8-50-E6-3D-7B-B4

    if(text.indexOf("D8-50-E6-3D-7B-B4") != -1){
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
