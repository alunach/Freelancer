#include "rutas.h"
#include "ui_rutas.h"

Rutas::Rutas(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Rutas)
{
    ui->setupUi(this);
}

Rutas::~Rutas()
{
    delete ui;
}
