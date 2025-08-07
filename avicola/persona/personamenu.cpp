#include "personamenu.h"
#include "ui_personamenu.h"

PersonaMenu::PersonaMenu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PersonaMenu)
{
    ui->setupUi(this);

    ui->pushButton_pagos->hide();
    ui->pushButton_transportista->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(255, 255, 0); }");
    ui->pushButton_proveedor->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(255, 255, 0); }");
    ui->pushButton_clienteDNI->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(255, 255, 0); }");
    ui->pushButton_clienteRUC->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(255, 255, 0); }");
    ui->pushButton_empleado->setStyleSheet("QPushButton{color: rgb(0, 0, 0); background-color: rgb(255, 255, 0); }");
}

PersonaMenu::~PersonaMenu()
{
    delete ui;
}

void PersonaMenu::on_pushButton_transportista_clicked()
{
    Persona* w = new Persona();
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setTipoPersona("", Persona::str_transportista);

    w->show();
    this->close();
    /*
    MenuTransaccion* w = new MenuTransaccion;
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_persona_item = Persona::str_transportista;

    connect(w, SIGNAL(closing()), this, SLOT(on_menuTransaccion_closing()));

    w->show();
    this->hide();*/
}

void PersonaMenu::on_pushButton_proveedor_clicked()
{
    Persona* w = new Persona();
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setTipoPersona("", Persona::str_proveedor);

    w->show();
    this->close();
    /*
    MenuTransaccion* w = new MenuTransaccion;
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_persona_item = Persona::str_proveedor;

    connect(w, SIGNAL(closing()), this, SLOT(on_menuTransaccion_closing()));

    w->show();
    this->hide();*/
}

void PersonaMenu::on_pushButton_clienteDNI_clicked()
{
    Persona* w = new Persona();
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setTipoPersona("", Persona::str_clienteDNI);

    w->show();
    this->close();
    /*
    MenuTransaccion* w = new MenuTransaccion;
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_persona_item = Persona::str_clienteDNI;

    connect(w, SIGNAL(closing()), this, SLOT(on_menuTransaccion_closing()));

    w->show();
    this->hide();*/
}

void PersonaMenu::on_pushButton_clienteRUC_clicked()
{
    Persona* w = new Persona();
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setTipoPersona("", Persona::str_clienteRUC);

    w->show();
    this->close();
    /*
    MenuTransaccion* w = new MenuTransaccion;
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_persona_item = Persona::str_clienteRUC;

    connect(w, SIGNAL(closing()), this, SLOT(on_menuTransaccion_closing()));

    w->show();
    this->hide();*/
}

void PersonaMenu::on_pushButton_empleado_clicked()
{
    Persona* w = new Persona();
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setTipoPersona("", Persona::str_empleado);

    w->show();
    this->close();
    /*
    MenuTransaccion* w = new MenuTransaccion;
    w->setAttribute(Qt::WA_DeleteOnClose);

    str_persona_item = Persona::str_empleado;

    connect(w, SIGNAL(closing()), this, SLOT(on_menuTransaccion_closing()));

    w->show();
    this->hide();*/
}

void PersonaMenu::on_menuTransaccion_closing()
{
    /*
    MenuTransaccion* menuTran = (MenuTransaccion*)sender();
    QString transaccionEscogida = menuTran->get_transaccionItem();

    Persona* w = new Persona();
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setTipoPersona(transaccionEscogida, str_persona_item);

    w->show();
    this->close();*/
}

void PersonaMenu::on_pushButton_almacenero_clicked()
{
    Persona* w = new Persona();
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->setTipoPersona("", Persona::str_almacenero);

    w->show();
    this->close();
}

void PersonaMenu::on_pushButton_pagos_clicked()
{
    PersonaPagos* w = new PersonaPagos();
    w->setAttribute(Qt::WA_DeleteOnClose);

    w->show();
    this->close();
}
