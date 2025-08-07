#include "comprobantehaspersona.h"
#include "ui_comprobantehaspersona.h"

ComprobanteHasPersona::ComprobanteHasPersona(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ComprobanteHasPersona)
{
    ui->setupUi(this);
}

ComprobanteHasPersona::~ComprobanteHasPersona()
{
    delete ui;
}
