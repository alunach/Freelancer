#ifndef DATABASECONNECTION_H
#define DATABASECONNECTION_H

#include "managerglobal.h"

#define DB_FILE_NAME_EXTENSION ".cfg"

class MANAGERSHARED_EXPORT DatabaseConnection
{
private:

    QString driver;

    QString host;
    QString port;

    QString user;
    QString pass;
    QString name;
    QString options;

    QString temporal;
public:
    DatabaseConnection();
    ~DatabaseConnection();

public:
    void set_driver(QString driver);
    void set_host(QString host);
    void set_port(QString port);
    void set_user(QString user);
    void set_pass(QString pass);
    void set_name(QString name);
    void set_options(QString options);

    QString get_driver();
    QString get_host();
    QString get_port();
    QString get_user();
    QString get_pass();
    QString get_name();
    QString get_options();

    //void mf_set_configuration(QString host, QString db_name, QString user, QString pass);
    void setConfig();
    void setConfig(QString host, QString port, QString user, QString pass, QString name);
    void load_temporal();
    void load_configuration(QString file_config);

    bool connect();
};
template class MANAGERSHARED_EXPORT Singleton<DatabaseConnection>;
#endif // DATABASECONNECTION_H
