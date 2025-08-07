#include "comprobante.h"
#include "ui_comprobante.h"

Comprobante::Comprobante(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Comprobante)
{
    ui->setupUi(this);
}

Comprobante::~Comprobante()
{
    delete ui;
}
