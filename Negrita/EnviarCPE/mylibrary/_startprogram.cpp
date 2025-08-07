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
    // GETMAC DE BENITA CAYMA2: 18-31-BF-E1-00-A1
    //SYSTEM->modo_sistema = Sistema::MODO_DESARROLLADOR;
    QString mac;
    if(SYSTEM->sistema == Sistema::BENITA_CAYMA) mac="30-9C-23-D0-0A-47";
    if(SYSTEM->sistema == Sistema::AGUSTINA_MIRAFLORES) mac="DC-4A-3E-45-01-E6";
    if(SYSTEM->sistema == Sistema::MORENA_CAYMA) mac="18-31-BF-E1-00-A1";
    if(SYSTEM->sistema == Sistema::MORENA_MIRAFLORES) mac="40-B0-34-FD-CD-48";
    if(SYSTEM->sistema == Sistema::BENITA_CAYMA_SEGUNDO_PISO) mac="18-C0-4D-4D-36-7B";
    if(SYSTEM->sistema == Sistema::MORENITA_LAMBRAMANI) mac="4C-ED-FB-3F-56-41";
    if(SYSTEM->sistema == Sistema::NEGRITA_LAMBRAMANI) mac="18-31-BF-6B-2A-F7";
    if(SYSTEM->modo_sistema == Sistema::MODO_DESARROLLADOR) mac="60-45-CB-1D-7E-EF";

    if(text.indexOf(mac) != -1){
            //&& QDate::currentDate() >= QDate(2018,7,25) && QDate::currentDate() <= QDate(2019,9,1)){
        APP_MAINWINDOW->setAttribute(Qt::WA_DeleteOnClose);

        APP_MAINWINDOW->set_toolBar(APP_TOOLBAR);

        APP_TOOLBAR->setContextMenuPolicy(Qt::PreventContextMenu);

        APP_MAINWINDOW->showMinimized();
    }else{

        QWidget* w = new QWidget();
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();
        return;
    }


}
