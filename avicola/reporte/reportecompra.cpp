#include "reportecompra.h"
#include "ui_reportecompra.h"

ReporteCompra::ReporteCompra(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ReporteCompra)
{
    ui->setupUi(this);
}

ReporteCompra::~ReporteCompra()
{
    delete ui;
}
