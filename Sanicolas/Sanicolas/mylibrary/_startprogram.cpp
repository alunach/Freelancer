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

    qDebug()<<"entro"<<endl;    
    // GETMAC DE LAPTOP COREI7: 60-45-CB-1D-7E-EF
    // GETMAC DE SANICOLAS: 00-D8-61-50-4C-A8
    // GETMAC DE SANICOLAS LAPTOP: 08-9E-01-53-F6-47
    if(text.indexOf("00-D8-61-50-4C-A8") != -1){
        APP_LOGIN->setAttribute(Qt::WA_DeleteOnClose);
        APP_LOGIN->show();
    }else{
        QWidget* w = new QWidget();
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();
        return;
    }


}
