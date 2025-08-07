#ifndef REPORTE_H
#define REPORTE_H

#include "mylibrary/share_static_include.h"
#include "mylibrary/mylibrary_global.h"

#include "mylibrary/adminpass.h"

namespace Ui {
class Reporte;
}

class MYLIBRARYSHARED_EXPORT Reporte : public QWidget
{
    Q_OBJECT

public:
    explicit Reporte(QWidget *parent = 0);
    ~Reporte();

    void setNombreCajero(QString cajero);
private slots:
    void on_pushButton_imprimir_clicked();

    void on_pushButton_cortar_clicked();

private:
    Ui::Reporte *ui;

    QString nombreCajero;
};

#endif // REPORTE_H
