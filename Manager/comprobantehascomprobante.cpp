#include "comprobantehascomprobante.h"
#include "ui_comprobantehascomprobante.h"

ComprobanteHasComprobante::ComprobanteHasComprobante(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ComprobanteHasComprobante)
{
    ui->setupUi(this);
}

ComprobanteHasComprobante::~ComprobanteHasComprobante()
{
    delete ui;
}
