#include "croquis.h"
#include "ui_croquis.h"

Croquis::Croquis(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Croquis)
{
    ui->setupUi(this);
}

Croquis::~Croquis()
{
    delete ui;
}
void Croquis::clean_croquis()
{

}
void Croquis::clean_void_croquis()
{

}
void Croquis::insert_tb(int x, int y)
{

}
