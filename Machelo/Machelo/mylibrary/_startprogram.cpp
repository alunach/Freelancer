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
    process.start("getmac", QStringList()<<"/v"<<"/nh");
    process.waitForFinished(-1);
    QString out = QString(process.readAllStandardOutput().toStdString().c_str());

    qDebug()<<out;
    return out;
}
void _StartProgram::run()
{    
    QString text = getMacAddress();

    // GETMAC DE LAPTOP COREI7: 60-45-CB-1D-7E-EF
    // GETMAC DE MACHELO: A0-F3-C1-DF-D4-74

    //SYSTEM->modo_sistema = Sistema::MODO_DESARROLLADOR;
    QString mac;
    if(SYSTEM->sistema == Sistema::XIARITO_8_DE_SEPTIEMBRE_APLAO) mac="A0-F3-C1-DF-D4-7A";
    if(SYSTEM->modo_sistema == Sistema::MODO_DESARROLLADOR) mac="60-45-CB-1D-7E-EF";

    /*if(text.indexOf(mac) != -1){
        //if(QDate::currentDate() >= QDate(2021,2,15) && QDate::currentDate() <= QDate(2021,4,1)){

    }else{
        QWidget* w = new QWidget();
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();
        return;
    }*/

    APP_LOGIN->setAttribute(Qt::WA_DeleteOnClose);
    APP_LOGIN->show();
}
