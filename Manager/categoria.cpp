#include "categoria.h"
#include "ui_categoria.h"

Categoria::Categoria(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Categoria)
{
    ui->setupUi(this);
}

Categoria::~Categoria()
{
    delete ui;
}
