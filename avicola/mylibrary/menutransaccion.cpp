#include "menutransaccion.h"
#include "ui_menutransaccion.h"

MenuTransaccion::MenuTransaccion(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MenuTransaccion)
{
    ui->setupUi(this);
}

MenuTransaccion::~MenuTransaccion()
{
    delete ui;
}


void MenuTransaccion::on_pushButton_ingresar_clicked()
{
    str_transaccion_item = str_ingresar;
    this->close();
}

void MenuTransaccion::on_pushButton_modificar_clicked()
{
    str_transaccion_item = str_modificar;
    this->close();
}

void MenuTransaccion::on_pushButton_eliminar_clicked()
{
    str_transaccion_item = str_eliminar;
    this->close();
}

void MenuTransaccion::on_pushButton_buscar_clicked()
{
    str_transaccion_item = str_buscar;
    this->close();
}

void MenuTransaccion::closeEvent(QCloseEvent *event)
{    
    emit closing();
    event->accept();
}
