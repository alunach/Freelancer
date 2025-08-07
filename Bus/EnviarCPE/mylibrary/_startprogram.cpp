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
    // GETMAC DE ANDINO: B8-AE-ED-36-BB-9A
    // GETMAC DE BETO: 74-E5-43-35-74-BA
    if(text.indexOf("74-E5-43-35-74-BA") != -1){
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
