#include "unidad.h"
#include "ui_unidad.h"

Unidad::Unidad(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Unidad)
{
    ui->setupUi(this);
}

Unidad::~Unidad()
{
    delete ui;
}
