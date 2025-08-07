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
    // GETMAC DE PC JORGE MELGAR: A8-A1-59-8F-4A-58
    // GETMAC DE PC JORGE SANCHEZ: A8-A1-59-66-F2-3C
    // GETMAC DE LEAL MIRAFLORES: A8-A1-59-66-F2-34
    if(text.indexOf("A8-A1-59-66-F2-3C") != -1){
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
