#include "comprobantehasproducto.h"
#include "ui_comprobantehasproducto.h"

ComprobanteHasProducto::ComprobanteHasProducto(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ComprobanteHasProducto)
{
    ui->setupUi(this);
}

ComprobanteHasProducto::~ComprobanteHasProducto()
{
    delete ui;
}
