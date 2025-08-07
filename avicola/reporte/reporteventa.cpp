#include "reporteventa.h"
#include "ui_reporteventa.h"

ReporteVenta::ReporteVenta(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ReporteVenta)
{
    ui->setupUi(this);
}

ReporteVenta::~ReporteVenta()
{
    delete ui;
}
