#include "comprobantedata.h"
#include "ui_comprobantedata.h"

ComprobanteData::ComprobanteData(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ComprobanteData)
{
    ui->setupUi(this);
}

ComprobanteData::~ComprobanteData()
{
    delete ui;
}
