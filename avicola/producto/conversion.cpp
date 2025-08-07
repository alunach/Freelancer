#include "conversion.h"
#include "ui_conversion.h"

Conversion::Conversion(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Conversion)
{
    ui->setupUi(this);
}

Conversion::~Conversion()
{
    delete ui;
}
