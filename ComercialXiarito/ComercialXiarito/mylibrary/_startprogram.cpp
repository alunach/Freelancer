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
    // GETMAC DE AGUSTINA: DC-4A-3E-45-01-E6
    // GETMAC DE MORENA: DC-4A-3E-45-01-E6
    // GETMAC DE BENITA CAYMA: 30-9C-23-D0-0A-47
    // GETMAC DE EVELYN_APLAO_2: 64-6C-80-88-3C-CD
    //SYSTEM->modo_sistema = Sistema::MODO_DESARROLLADOR;
    QString mac;
    if(SYSTEM->sistema == Sistema::XIARITO_8_DE_SEPTIEMBRE_APLAO) mac="58-20-B1-DA-7D-30";
    if(SYSTEM->sistema == Sistema::AGUSTINA_MIRAFLORES) mac="DC-4A-3E-45-01-E6";
    // EVELYN APLOA TIENDA 1: 64-6C-80-87-9D-31
    // EVELYN CORIRE TIENDA: 64-6C-80-88-33-B3
    if(SYSTEM->sistema == Sistema::EVELYN_CORIRE) mac="64-6C-80-88-33-B3";
    if(SYSTEM->sistema == Sistema::EVELYN_APLAO_1) mac="64-6C-80-87-9D-31";
    if(SYSTEM->sistema == Sistema::EVELYN_APLAO_2) mac="64-6C-80-88-3C-CD";

    if(SYSTEM->modo_sistema == Sistema::MODO_DESARROLLADOR) mac="60-45-CB-1D-7E-EF";

    if(text.indexOf(mac) != -1){
    //if(QDate::currentDate() >= QDate(2021,2,15) && QDate::currentDate() <= QDate(2021,4,1)){

    }else{

        QWidget* w = new QWidget();
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();
        return;
    }


    APP_LOGIN->setAttribute(Qt::WA_DeleteOnClose);
    APP_LOGIN->show();
}
