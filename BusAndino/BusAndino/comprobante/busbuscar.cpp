#include "busbuscar.h"
#include "ui_busbuscar.h"

BusBuscar::BusBuscar(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::BusBuscar)
{
    ui->setupUi(this);
}

BusBuscar::~BusBuscar()
{
    delete ui;
}
