#include "reportehojadiaria.h"
#include "ui_reportehojadiaria.h"

ReporteHojaDiaria::ReporteHojaDiaria(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ReporteHojaDiaria)
{
    ui->setupUi(this);
}

ReporteHojaDiaria::~ReporteHojaDiaria()
{
    delete ui;
}
