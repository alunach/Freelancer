#include "personahasusuario.h"
#include "ui_personahasusuario.h"

PersonaHasUsuario::PersonaHasUsuario(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PersonaHasUsuario)
{
    ui->setupUi(this);
}

PersonaHasUsuario::~PersonaHasUsuario()
{
    delete ui;
}
