#include "grupo.h"
#include "ui_grupo.h"

Grupo::Grupo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Grupo)
{
    ui->setupUi(this);
}

Grupo::~Grupo()
{
    delete ui;
}
