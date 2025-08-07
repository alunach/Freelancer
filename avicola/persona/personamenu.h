#ifndef PERSONAMENU_H
#define PERSONAMENU_H

#include "mylibrary/mylibrary_global.h"
#include "mylibrary/menutransaccion.h"

#include "persona.h"
#include "personapagos.h"

namespace Ui {
class PersonaMenu;
}

class MYLIBRARYSHARED_EXPORT PersonaMenu : public QWidget
{
    Q_OBJECT

public:
    explicit PersonaMenu(QWidget *parent = 0);
    ~PersonaMenu();

private slots:
    void on_pushButton_transportista_clicked();

    void on_pushButton_proveedor_clicked();

    void on_pushButton_clienteDNI_clicked();

    void on_pushButton_clienteRUC_clicked();

    void on_pushButton_empleado_clicked();

    void on_menuTransaccion_closing();

    void on_pushButton_almacenero_clicked();

    void on_pushButton_pagos_clicked();

private:
    Ui::PersonaMenu *ui;

    QString str_transaccion_item;
    QString str_persona_item;
};

#endif // PERSONAMENU_H
