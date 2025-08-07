#ifndef FILECOMPROBANTE_H
#define FILECOMPROBANTE_H
#include <QFile>
class FileComprobante : public QFile {
public:
    FileComprobante(): QFile() {

    }
    explicit FileComprobante(const QString& name):QFile("../comprobantes/"+name){

    }
    explicit FileComprobante(const QString& name, QObject* obj):QFile("../comprobantes/"+name, obj) {

    }
    void setFileName(const QString &name){
        QFile::setFileName("../comprobantes/"+name);
    }
};
#endif // FILECOMPROBANTE_H
