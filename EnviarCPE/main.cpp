#include "mylibrary/mylibrary_global.h"
#include "mylibrary/_startprogram.h"

#include <QtXml>
#include "SoapSunatCall.h"
//#include <openssl/applink.c>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);


    QString tmpDir = QDir::tempPath();
    QLockFile lockFile(tmpDir + "/app_enviarcpe.lock");
    if(!lockFile.tryLock(100)){
        /*QMessageBox msgBox;
        msgBox.setIcon(QMessageBox::Warning);
        msgBox.setText("Ya esta corriendo la aplicación."
                        "\r\nSolo una instancia es permitida.");
        msgBox.exec();*/
        return 1;
    }else{


        //QCoreApplication::setAttribute(Qt::AA_UseSoftwareOpenGL);

        _StartProgram* s = new _StartProgram;
        s->run();

        return a.exec();
    }


    return a.exec();
}
