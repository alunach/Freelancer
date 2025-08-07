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
    // Cargar config database (configuracion de base de datos de un archivo)
    //DATABASE_CONFIG(C_DB_FILE_CONFIG_NAME);

    QString text = getMacAddress();

    qDebug()<<"entro"<<endl;    
    // GETMAC DE LAPTOP COREI7: 60-45-CB-1D-7E-EF
    // GETMAC DE CHOCOLATA: 74-DF-BF-7A-25-13
    QString mac;
    if(SYSTEM->sistema == Sistema::CHOCOLATA_MMELGAR) mac="74-DF-BF-7A-25-13";
    if(SYSTEM->sistema == Sistema::CHOCOLATA_JBL) mac="00-E1-8C-E8-76-55";
    if(SYSTEM->modo_sistema == Sistema::MODO_DESARROLLADOR) mac="60-45-CB-1D-7E-EF";
    if(text.indexOf(mac) != -1){
            //&& QDate::currentDate() >= QDate(2018,7,25) && QDate::currentDate() <= QDate(2019,9,1)){
        APP_MAINWINDOW->setAttribute(Qt::WA_DeleteOnClose);

        APP_MAINWINDOW->set_toolBar(APP_TOOLBAR);

        APP_TOOLBAR->setContextMenuPolicy(Qt::PreventContextMenu);

        APP_MAINWINDOW->show();
    }else{

        QWidget* w = new QWidget();
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();
        return;
    }


}
