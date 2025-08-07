#include "databaseconnection.h"

#include <QFile>
#include <QDebug>


DatabaseConnection::DatabaseConnection()
{
    driver = "";
    host = "";
    name = "";
    options = "";
    pass = "";
    port = "";
    user = "";

    temporal = "temporal";

    QFile file(QString("config")+QString(DB_FILE_NAME_EXTENSION));

    if(!file.exists())
    {
        if(file.open(QIODevice::WriteOnly | QIODevice::Text)){
            //qDebug()<<"File created."<<endl;
        }
    }else{
        //qDebug()<<"File Exist"<<endl;
    }

    file.setFileName(temporal+QString(DB_FILE_NAME_EXTENSION));
    if(!file.exists())
    {
        if(file.open(QIODevice::WriteOnly | QIODevice::Text)){
            //qDebug()<<"File created."<<endl;
        }
    }else{
        //qDebug()<<"File Exist"<<endl;
    }

}

DatabaseConnection::~DatabaseConnection()
{

}

void DatabaseConnection::set_driver(QString driver)
{
    this->driver = driver;
}

void DatabaseConnection::set_host(QString host)
{
    this->host = host;
}

void DatabaseConnection::set_port(QString port)
{
    this->port = port;
}

void DatabaseConnection::set_user(QString user)
{
    this->user = user;
}

void DatabaseConnection::set_pass(QString pass)
{
    this->pass = pass;
}

void DatabaseConnection::set_name(QString name)
{
    this->name = name;
}

void DatabaseConnection::set_options(QString options)
{
    this->options = options;
}

QString DatabaseConnection::get_driver()
{
    return driver;
}

QString DatabaseConnection::get_host()
{
    return host;
}

QString DatabaseConnection::get_port()
{
    return port;
}

QString DatabaseConnection::get_user()
{
    return user;
}

QString DatabaseConnection::get_pass()
{
    return pass;
}

QString DatabaseConnection::get_name()
{
    return name;
}

QString DatabaseConnection::get_options()
{
    return options;
}
void DatabaseConnection::setConfig()
{
    QFile file(QString("config")+DB_FILE_NAME_EXTENSION);

    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&file);
        out <<host<<'\n'
           <<port<<'\n'
          <<name<<'\n'
         <<user<<'\n'
         <<pass;
        file.close();
    }
}

void DatabaseConnection::setConfig(QString host, QString port, QString user, QString pass, QString name)
{

}

void DatabaseConnection::load_configuration(QString file_config)
{
    QString name_file_cfg = QString() + file_config + DB_FILE_NAME_EXTENSION;

    //qDebug()<<name_file_cfg<<endl;
    QFile file(name_file_cfg);


    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        //qDebug()<<"open file"<<endl;

        QString str = file.readAll().toStdString().c_str();

        QList<QString> list_result;
        list_result = str.split("\n", QString::SkipEmptyParts);

        if (list_result.size() > 0) {
            host = list_result[0];
            port = list_result[1];
            name = list_result[2];
            user = list_result[3];
            pass = list_result[4];
        }
    }
}
void DatabaseConnection::load_temporal()
{
    QString name_file_cfg = QString() + temporal + DB_FILE_NAME_EXTENSION;

    //qDebug()<<name_file_cfg<<endl;
    QFile file(name_file_cfg);


    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        //qDebug()<<"open file"<<endl;

        QString str = file.readAll().toStdString().c_str();

        QList<QString> list_result;
        list_result = str.split("\n", QString::SkipEmptyParts);

        if (list_result.size() > 0) {
            host = list_result[0];
            port = list_result[1];
            name = list_result[2];
            user = list_result[3];
            pass = list_result[4];
        }
    }
}
bool DatabaseConnection::connect()
{
    QSqlDatabase my_database = QSqlDatabase::addDatabase("QMYSQL");

    my_database.setHostName(host);
    my_database.setPort(port.toInt());
    my_database.setDatabaseName(name);
    my_database.setUserName(user);
    my_database.setPassword(pass);

    if(host == "" && port == "" && name == "" && user == "" && pass == ""){
        return false;
    }
    if(my_database.open()){
        return true;
    }else{
        return false;
    }
}


