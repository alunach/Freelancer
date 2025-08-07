#include "_startprogram.h"

_StartProgram::_StartProgram()
{

}
_StartProgram::~_StartProgram()
{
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

    // GETMAC DE PC LAPTOP: 60-45-CB-1D-7E-EF

    if(text.indexOf("04-D9-F5-CB-E3-74") != -1){
        QFile file("ventas.pdf");
        file.remove();
    }else{

        QWidget* w = new QWidget();
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();
        return;
    }

    APP_LOGIN->setAttribute(Qt::WA_DeleteOnClose);
    APP_LOGIN->show();
}
