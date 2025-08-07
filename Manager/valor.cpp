#include "valor.h"
#include "ui_valor.h"

Valor::Valor(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Valor)
{
    ui->setupUi(this);
}

Valor::~Valor()
{
    delete ui;
}
