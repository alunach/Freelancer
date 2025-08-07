#include "medida.h"
#include "ui_medida.h"

Medida::Medida(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Medida)
{
    ui->setupUi(this);
}

Medida::~Medida()
{
    delete ui;
}
