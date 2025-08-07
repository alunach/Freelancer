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

    // GETMAC DE LAPTOP COREI7: 00-11-22-33-44-55
    // GETMAC DE CHOCOLATA MMELGAR: 74-DF-BF-7A-25-13
    // GETMAC DE CHOCOLATA JBL: 00-E1-8C-E8-76-55
    //SYSTEM->modo_sistema = Sistema::MODO_DESARROLLADOR;
    QString mac;
    if(SYSTEM->sistema == Sistema::CHOCOLATA_MMELGAR) mac="74-DF-BF-7A-25-13";
    if(SYSTEM->sistema == Sistema::CHOCOLATA_JBL) mac="54-E1-AD-B3-82-48";
    if(SYSTEM->modo_sistema == Sistema::MODO_DESARROLLADOR) mac="60-45-CB-1D-7E-EF";
    if(text.indexOf(mac) != -1){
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
